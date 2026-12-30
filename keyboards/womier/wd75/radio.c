// SPDX-License-Identifier: GPL-2.0-or-later
#include "radio.h"
#include <string.h>

wd_status_t wd;
typedef struct {
    uint8_t size, bytes[50];
} frame_t;
static frame_t  queue[40];
static uint8_t  head, tail, retries, sent_mode;
static bool     pending;
static uint32_t sent_at;
bool            wd_empty(void) {
    return head == tail;
}

/* Link maintenance, FCF4/EAC4. All identifiers are local to the two controllers. */
static uint32_t link_at, wait_at, clock_now;
static uint16_t link_delay;
static uint8_t  peer[12], stamp_index;
static uint32_t seen[20];
static bool     waiting;

static uint8_t stamp_offset(const uint8_t *stamp) {
    uint8_t crc = 0;
    for (int i = 0; i < 4; i++) {
        crc ^= stamp[i];
        for (int bit = 0; bit < 8; bit++) {
            crc = (crc << 1) ^ ((crc & 0x80) ? 0x19 : 0);
        }
    }
    return crc + 0x19;
}

static void link_receive(const uint8_t *payload) {
    uint32_t stamp;
    memcpy(&stamp, payload + 12, sizeof stamp);
    for (unsigned i = 0; i < 20; i++) {
        if (seen[i] && seen[i] == stamp) {
            return;
        }
    }
    seen[stamp_index] = stamp;
    stamp_index       = (stamp_index + 1) % 20;

    uint8_t value[12], offset = stamp_offset(payload + 12);
    for (int i = 0; i < 12; i++) {
        value[i] = payload[i] - offset;
    }
    if (!memcmp(peer, (uint8_t[12]){0}, 12)) {
        memcpy(peer, value, 12);
    }
    if (!memcmp(peer, value, 12)) {
        waiting = false;
    }
}

static void link_send(uint32_t now) {
    const volatile uint8_t *uid = (const volatile uint8_t *)0x1ffff204u;
    uint8_t                 body[16];
    memcpy(body + 12, &now, sizeof now);
    uint8_t offset = stamp_offset(body + 12);
    for (int i = 0; i < 12; i++) {
        body[i] = uid[i] + offset;
    }
    wd_report(0xaa, body, sizeof body);
    link_delay = 0;
    if (wd.version > 54) {
        waiting = true;
        wait_at = now;
    }
}

static uint8_t boot[8], overflow[14];

static uint8_t sum(const uint8_t *data, uint8_t n) {
    uint8_t s = 0;
    while (n--) {
        s += *data++;
    }
    return s;
}

static void enqueue(uint8_t id, const uint8_t *data, uint8_t len, bool sized) {
    uint8_t next = (tail + 1) % 40;
    if (next == head || len > 48 - sized) {
        wd.dropped++;
        return;
    }
    frame_t *f  = &queue[tail];
    f->size     = len + 2 + sized;
    f->bytes[0] = id;
    if (sized) {
        f->bytes[1] = len;
    }
    memcpy(f->bytes + 1 + sized, data, len);
    f->bytes[f->size - 1] = sum(f->bytes, f->size - 1);
    tail                  = next;
}

void wd_report(uint8_t id, const uint8_t *data, uint8_t len) {
    /* E2E4 suppresses one A1 after a missed reply. Keep the timer local */
    /* to the current wireless connection, including across 32-bit wrap. */
    if (id == 0xa1 && waiting && clock_now - wait_at > 1000) {
        waiting = false;
        return;
    }
    enqueue(id, data, len, false);
}

void wd_command(uint8_t cmd) {
    wd_report(0xa6, &cmd, 1);
}

/* 4AA8/48F4: B3 goes directly to UART, A6 stays in the normal queue. */
void wd_service(uint8_t index) {
    if (index > 2) {
        return;
    }
    wd_command(0x60);
    uint8_t packet[] = {0xb3, index * 19, 5, 1, 0};
    packet[4]        = sum(packet, 4);
    wd_tx(packet, sizeof packet);
}

static void identity(uint8_t id, const char *name) {
    uint8_t data[46], n = 0;
    while (*name && n < 45) {
        data[n++] = *name++;
        if (wd.version > 47) {
            data[n++] = 0;
        }
    }
    enqueue(id, data, n, true);
}

void wd_select(uint8_t mode, bool pair) {
    if (mode > 3 && mode != 6) {
        return;
    }
    link_delay = 0;
    waiting    = false;
    wd.mode    = mode;
    wd.state   = mode ? 3 : 0;
    wd.leds = sent_mode = 0;
    memset(boot, 0, sizeof boot);
    memset(overflow, 0, sizeof overflow);
    wd_command(!mode ? 0x11 : mode == 6 ? 0x30 : 0x30 + mode);
    if (!pair || !mode) {
        return;
    }
    if (mode == 6) {
        identity(0xab, "Womier");
        identity(0xac, "Womier WD75 2.4G");
        wd_report(0xad, (uint8_t[]){0x88, 0x88, 0x22, 0x22}, 4);
        wd_command(0x52);
    } else {
        uint8_t name[] = "Womier WD75 BT1";
        name[sizeof name - 2] += mode - 1;
        wd_command(0x52);
        enqueue(0xa9, name, sizeof name - 1, true);
    }
    wd_command(0x51);
}

/* Keep held usages in the same six slots. A2 covers extra usages up to 111. */
static bool held(const uint8_t *bits, uint8_t len, uint8_t k) {
    return k && k / 8 < len && (bits[k / 8] & (1u << (k % 8)));
}

void wd_nkro(uint8_t mods, const uint8_t *bits, uint8_t len) {
    uint8_t next[8] = {mods}, more[14] = {0};
    memcpy(next + 2, boot + 2, 6);
    for (int i = 0; i < 240 && i < len * 8; ++i) {
        int k = i ^ 7; // E1E8 takes the highest set bit of the first nonempty byte.
        if (!held(bits, len, k) || memchr(next + 2, k, 6)) {
            continue;
        }
        uint8_t *slot = memchr(next + 2, 0, 6);
        if (slot) {
            *slot = k;
        } else if (k < 112) {
            more[k / 8] |= 1u << (k % 8);
        }
    }
    /* E418 checks releases only after assigning new usages. */
    for (int i = 2; i < 8; ++i) {
        if (!held(bits, len, next[i])) {
            next[i] = 0;
        }
    }
    if (memcmp(next, boot, 8)) {
        wd_report(0xa1, next, 8);
        memcpy(boot, next, 8);
    }
    if (memcmp(more, overflow, 14)) {
        wd_report(0xa2, more, 14);
        memcpy(overflow, more, 14);
    }
}

static void pop(void) {
    head    = (head + 1) % 40;
    pending = false;
    retries = 0;
}

void wd_tick(uint32_t now) {
    clock_now = now;
    if (link_delay && now - link_at >= link_delay && (tail + 1) % 40 != head) {
        link_send(now);
    }
    if (head == tail) {
        return;
    }
    frame_t *f  = &queue[head];
    uint8_t  id = f->bytes[0], cmd = f->bytes[1];
    bool     hid = (id >= 0xa1 && id <= 0xa5) || id == 0xa8;
    if (pending) {
        /* AF 61 is a VIA response. A lost UART ACK does not mean the host */
        /* missed the response. Replaying it can shift every subsequent read. */
        /* Keep the ACK slot briefly, then let the host initiate a new request. */
        if (id == 0xaf && cmd == 0x61 && wd.mode == 6) {
            if (now - sent_at >= 40) {
                wd.dropped++;
                pop();
            }
            return;
        }
        if (now - sent_at <= (hid ? 5u : 10u)) {
            return;
        }
        if (++retries > ((id == 0xa6 && cmd == 0x53) ? 1 : 40)) {
            wd.dropped++;
            pop();
            return;
        }
    }
    if (id == 0xa6 && cmd >= 0x30 && cmd <= 0x35) {
        sent_mode = cmd == 0x30 ? 6 : cmd - 0x30;
    }
    wd_tx(f->bytes, f->size);
    pending = true;
    sent_at = now;
}

static uint8_t  rx[68], rx_used, wanted;
static uint32_t rx_at;

bool wd_receiving(uint32_t now) {
    return rx_used && now - rx_at <= 25;
}

void wd_receive(uint8_t byte, uint32_t now) {
    clock_now = now;
    if (!wd_receiving(now)) {
        rx_used = 0;
    }
    rx_at = now;
    if (!rx_used) {
        if ((byte < 0x5a || byte > 0x5e) && byte != 0x60 && byte != 0x61 && byte != 0xaa && byte != 0xaf) {
            return;
        }
        wanted = byte == 0xaa ? 18 : 3;
    }
    rx[rx_used++] = byte;
    if (rx_used != wanted) {
        return;
    }
    if (rx_used == 3 && rx[0] == 0xaf && rx[1] == 0x60) {
        if (byte <= 64) {
            wanted = byte + 4;
            return;
        }
        wd.invalid++;
        rx_used = 0;
        return;
    }
    rx_used                    = 0;
    static const uint8_t ack[] = {0x61, 13, 10};
    if (!memcmp(rx, ack, 3)) {
        if (pending) {
            pop();
        }
        return;
    }
    if (sum(rx, wanted - 1) != byte) {
        wd.invalid++;
        return;
    }
    wd_tx(ack, 3);
    uint8_t v = rx[1];
    switch (rx[0]) {
        case 0x5a:
            wd.leds = v;
            break;
        case 0x5b: {
            static const uint8_t states[] = {1, 2, 3, 0, 0, 5, 4};
            if (sent_mode == wd.mode && v >= 0x31 && v <= 0x37 && states[v - 0x31]) {
                wd.state = states[v - 0x31];
                if (wd.state == 2 && wd.mode) {
                    /* First rand() after srand(tick), as in 13A8 and 140C. */
                    uint64_t r = (uint64_t)now * UINT64_C(0x5851f42d4c957f2d) + 1;
                    link_at    = now;
                    link_delay = 1000 + ((r >> 32) & 0x7fffffffU) % 20000;
                }
            }
            break;
        }
        case 0x5c:
            wd.battery = v;
            break;
        case 0x5d:
            wd.version = v;
            break;
        case 0x5e:
            wd.status = v;
            break;
        case 0x60:
            wd.power_event = v == 1 ? 1 : 2;
            break;
        case 0xaa:
            link_receive(rx + 1);
            break;
#ifdef RAW_ENABLE
        case 0xaf:
            if (v == 0x60 && rx[2] == 32 && wd.mode) {
                wd.via_activity = true;
                wd_raw(rx + 3, 32);
            }
            break;
#endif
    }
}
