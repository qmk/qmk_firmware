// KeyboardHelper: Windows side of the wulkan_split keyboard's PC-control keys.
//
//   Lower+Raise+S        -> F13 -> audio output: Speakers
//   Lower+Raise+H        -> F14 -> audio output: headphones (JBL TUNE 310C USB-C earbuds)
//   Lower+Raise+D        -> F18 -> audio output: the monitor (Dell AW3420DW, over the display cable)
//   Lower+D, then Up / = -> F15 -> monitor brightness +10%  (DDC/CI over the display cable)
//   Lower+D, then Down/- -> F16 -> monitor brightness -10%
//   Lower+D, then n      -> F17 -> Windows Night light on/off
//
// Runs in the background (no window, no tray icon) and shows a short banner after each action.
// Audio: sets the default output for all three roles (console, multimedia, communications), the
// same as picking it in the taskbar's sound menu.
// Night light: Windows has no API for it; this writes the registry setting exactly the way Windows 11
// (26H2) writes it when you toggle Night light in Quick Settings (format captured 2026-12-12). The format is checked first; on anything unexpected
// it shows an error and changes nothing. The first toggle saves the original value next to the exe
// (nightlight-backup.bin).
//
// Build:  build.cmd  (uses the C# compiler that ships with Windows; output: bin\KeyboardHelper.exe)
// Test:   bin\KeyboardHelper.exe --list   checks audio device names, monitor brightness and the
//                                         Night light setting, without changing anything.
//         bin\KeyboardHelper.exe --nightlight   toggles Night light once (no banner).
// Stop:   Task Manager -> KeyboardHelper -> End task.

using System;
using System.Drawing;
using System.IO;
using Microsoft.Win32;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows.Forms;

static class KeyboardHelper
{
    // Exact names as shown in the taskbar sound menu / Settings > System > Sound.
    const string SpeakersName   = "Speakers (Realtek(R) Audio)";
    const string HeadphonesName = "Headphones (JBL TUNE 310C USB-C)";
    const string MonitorName    = "Dell AW3420DW (NVIDIA High Definition Audio)";

    const int VK_F13 = 0x7C, VK_F14 = 0x7D, VK_F15 = 0x7E, VK_F16 = 0x7F, VK_F17 = 0x80, VK_F18 = 0x81;
    const int HOTKEY_SPEAKERS = 1, HOTKEY_HEADPHONES = 2, HOTKEY_BRIGHTER = 3, HOTKEY_DIMMER = 4, HOTKEY_NIGHTLIGHT = 5, HOTKEY_MONITOR_AUDIO = 6;
    const int BrightnessStep = 10; // percent

    static Banner banner;

    [STAThread]
    static int Main(string[] args)
    {
        if (args.Length > 0 && args[0] == "--list")
            return ListDevices();
        if (args.Length > 0 && args[0] == "--nightlight")
        {
            if (GetStdHandle(-11) == IntPtr.Zero) AttachConsole(-1);
            bool isError;
            Console.WriteLine(ToggleNightLightCore(out isError));
            return isError ? 1 : 0;
        }

        bool firstInstance;
        using (new Mutex(true, "wulkan_split.KeyboardHelper", out firstInstance))
        {
            if (!firstInstance)
                return 0; // already running

            Application.EnableVisualStyles();
            banner = new Banner();
            using (var hotkeys = new HotkeyWindow(OnHotkey))
            {
                bool ok = hotkeys.Register(HOTKEY_SPEAKERS, VK_F13);
                ok &= hotkeys.Register(HOTKEY_HEADPHONES, VK_F14);
                ok &= hotkeys.Register(HOTKEY_BRIGHTER, VK_F15);
                ok &= hotkeys.Register(HOTKEY_DIMMER, VK_F16);
                ok &= hotkeys.Register(HOTKEY_NIGHTLIGHT, VK_F17);
                ok &= hotkeys.Register(HOTKEY_MONITOR_AUDIO, VK_F18);
                if (!ok)
                    banner.Flash("KeyboardHelper: one of F13-F18 is already used by another program", true);
                Application.Run();
            }
        }
        return 0;
    }

    static void OnHotkey(int id)
    {
        if (id == HOTKEY_SPEAKERS)   SwitchTo(SpeakersName, "Speakers");
        if (id == HOTKEY_HEADPHONES) SwitchTo(HeadphonesName, "Headphones");
        if (id == HOTKEY_MONITOR_AUDIO) SwitchTo(MonitorName, "Monitor");
        if (id == HOTKEY_BRIGHTER)   ChangeBrightness(+BrightnessStep);
        if (id == HOTKEY_DIMMER)     ChangeBrightness(-BrightnessStep);
        if (id == HOTKEY_NIGHTLIGHT) ToggleNightLight();
    }

    // ---- Monitor brightness (DDC/CI, VCP code 0x10) ----

    static void ChangeBrightness(int deltaPercent)
    {
        string result = null;
        ForEachPhysicalMonitor(h =>
        {
            uint type, current, max;
            if (!GetVCPFeatureAndVCPFeatureReply(h, 0x10, out type, out current, out max) || max == 0) return;
            int step = (int)Math.Max(1, max * Math.Abs(deltaPercent) / 100);
            int value = Math.Max(0, Math.Min((int)max, (int)current + Math.Sign(deltaPercent) * step));
            if (SetVCPFeature(h, 0x10, (uint)value))
                result = "Brightness: " + (value * 100 / (int)max) + "%";
        });
        if (result != null) banner.Flash(result, false);
        else banner.Flash("Brightness: the monitor did not respond", true);
    }

    static void ForEachPhysicalMonitor(Action<IntPtr> act)
    {
        EnumDisplayMonitors(IntPtr.Zero, IntPtr.Zero, (hMon, hdc, r, d) =>
        {
            uint n;
            if (!GetNumberOfPhysicalMonitorsFromHMONITOR(hMon, out n) || n == 0) return true;
            var mons = new PHYSICAL_MONITOR[n];
            if (GetPhysicalMonitorsFromHMONITOR(hMon, n, mons))
            {
                foreach (var m in mons) act(m.handle);
                DestroyPhysicalMonitors(n, mons);
            }
            return true;
        }, IntPtr.Zero);
    }

    // ---- Night light (registry setting written by Settings > Display > Night light) ----

    const string NightLightKey = @"Software\Microsoft\Windows\CurrentVersion\CloudStore\Store\DefaultAccount\Current\" +
        @"default$windows.data.bluelightreduction.bluelightreductionstate\windows.data.bluelightreduction.bluelightreductionstate";

    static void ToggleNightLight()
    {
        bool isError;
        string message = ToggleNightLightCore(out isError);
        banner.Flash(message, isError);
    }

    // Flips Night light; returns the message to show.
    static string ToggleNightLightCore(out bool isError)
    {
        isError = true;
        try
        {
            using (var key = Registry.CurrentUser.OpenSubKey(NightLightKey, true))
            {
                var data = key == null ? null : key.GetValue("Data") as byte[];
                bool isOn = false;
                byte[] toggled = data == null ? null : ToggledNightLightData(data, out isOn);
                if (toggled == null)
                    return "Night light: unknown settings format\n(nothing changed)";
                string backup = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "nightlight-backup.bin");
                if (!File.Exists(backup)) File.WriteAllBytes(backup, data);
                key.SetValue("Data", toggled, RegistryValueKind.Binary);
                isError = false;
                return isOn ? "Night light: off" : "Night light: on";
            }
        }
        catch (Exception e)
        {
            return "Night light failed:\n" + e.Message;
        }
    }

    // Layout (as written by Windows 11 26H2 itself when toggling Night light in Quick Settings):
    //   43 42 01 00 | 0A 02 01 00 | 2A 06 <unix seconds varint> | 2A 2B 0E <len> | inner | rest
    //   inner: 43 42 01 00 [10 00 = on] [D0 0A 02] C6 14 <FILETIME varint of the change> 00
    // Returns the toggled blob (with fresh timestamps), or null if the layout isn't exactly that.
    static byte[] ToggledNightLightData(byte[] d, out bool isOn)
    {
        isOn = false;
        byte[] header = { 0x43, 0x42, 0x01, 0x00, 0x0A, 0x02, 0x01, 0x00, 0x2A, 0x06 };
        if (d.Length < 24 || !StartsWith(d, 0, header)) return null;
        int p = SkipVarint(d, header.Length);
        if (p < 0 || p + 4 > d.Length || d[p] != 0x2A || d[p + 1] != 0x2B || d[p + 2] != 0x0E) return null;
        int lenPos = p + 3, innerStart = p + 4, innerLen = d[lenPos], innerEnd = innerStart + innerLen;
        if (innerEnd > d.Length || !StartsWith(d, innerStart, new byte[] { 0x43, 0x42, 0x01, 0x00 })) return null;

        // Walk the inner fields: optional "10 00" (on), optional "D0 0A 02", then "C6 14 <varint>".
        int q = innerStart + 4;
        if (StartsWith(d, q, new byte[] { 0x10, 0x00 })) { isOn = true; q += 2; }
        if (StartsWith(d, q, new byte[] { 0xD0, 0x0A, 0x02 })) q += 3;
        if (!StartsWith(d, q, new byte[] { 0xC6, 0x14 })) return null;
        int afterTime = SkipVarint(d, q + 2);
        if (afterTime < 0 || afterTime > innerEnd) return null;

        var inner = new MemoryStream();
        inner.Write(header, 0, 4);                                   // 43 42 01 00
        if (!isOn) { inner.WriteByte(0x10); inner.WriteByte(0x00); } // turning on
        inner.WriteByte(0xD0); inner.WriteByte(0x0A); inner.WriteByte(0x02);
        inner.WriteByte(0xC6); inner.WriteByte(0x14);
        WriteVarint(inner, (ulong)DateTime.UtcNow.ToFileTimeUtc());
        inner.Write(d, afterTime, innerEnd - afterTime);              // trailing 00
        if (inner.Length > 0x7F) return null;

        var o = new MemoryStream();
        o.Write(header, 0, header.Length);
        WriteVarint(o, (ulong)(DateTime.UtcNow - new DateTime(1970, 1, 1)).TotalSeconds);
        o.WriteByte(0x2A); o.WriteByte(0x2B); o.WriteByte(0x0E);
        o.WriteByte((byte)inner.Length);
        inner.WriteTo(o);
        o.Write(d, innerEnd, d.Length - innerEnd);                    // trailing 00 00 00 00
        return o.ToArray();
    }

    // Index just past the varint at 'at', or -1 if it runs off the end.
    static int SkipVarint(byte[] d, int at)
    {
        while (at < d.Length && (d[at] & 0x80) != 0) at++;
        return at < d.Length ? at + 1 : -1;
    }

    static void WriteVarint(Stream s, ulong v)
    {
        do { byte b = (byte)(v & 0x7F); v >>= 7; s.WriteByte((byte)(v != 0 ? b | 0x80 : b)); } while (v != 0);
    }

    static bool StartsWith(byte[] d, int at, byte[] prefix)
    {
        if (at + prefix.Length > d.Length) return false;
        for (int i = 0; i < prefix.Length; i++) if (d[at + i] != prefix[i]) return false;
        return true;
    }

    static void SwitchTo(string deviceName, string label)
    {
        try
        {
            string id = FindOutputDeviceId(deviceName);
            if (id == null)
            {
                banner.Flash("Audio device not found:\n" + deviceName, true);
                return;
            }
            var policy = (IPolicyConfig)Activator.CreateInstance(Type.GetTypeFromCLSID(new Guid("870AF99C-171D-4F9E-AF0D-E63DF40C2BC9")));
            try
            {
                for (int role = 0; role < 3; role++) // console, multimedia, communications
                    Marshal.ThrowExceptionForHR(policy.SetDefaultEndpoint(id, role));
            }
            finally { Marshal.ReleaseComObject(policy); }
            banner.Flash("Audio: " + label, false);
        }
        catch (Exception e)
        {
            banner.Flash("Audio switch failed:\n" + e.Message, true);
        }
    }

    // ---- Device lookup (Windows Core Audio API) ----

    const int eRender = 0, DEVICE_STATE_ACTIVE = 1, STGM_READ = 0;
    static PROPERTYKEY PKEY_Device_FriendlyName = new PROPERTYKEY(new Guid("A45C254E-DF1C-4EFD-8020-67D146A850E0"), 14);

    // Calls visit(name, id) for every active output device.
    static void ForEachOutputDevice(Action<string, string> visit)
    {
        var enumerator = (IMMDeviceEnumerator)Activator.CreateInstance(Type.GetTypeFromCLSID(new Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")));
        IMMDeviceCollection devices;
        Marshal.ThrowExceptionForHR(enumerator.EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, out devices));
        int count;
        Marshal.ThrowExceptionForHR(devices.GetCount(out count));
        for (int i = 0; i < count; i++)
        {
            IMMDevice device;
            Marshal.ThrowExceptionForHR(devices.Item(i, out device));
            string id;
            Marshal.ThrowExceptionForHR(device.GetId(out id));
            IPropertyStore store;
            Marshal.ThrowExceptionForHR(device.OpenPropertyStore(STGM_READ, out store));
            PROPVARIANT value;
            string name = null;
            if (store.GetValue(ref PKEY_Device_FriendlyName, out value) == 0)
            {
                if (value.vt == 31 /* VT_LPWSTR */) name = Marshal.PtrToStringUni(value.pointer);
                PropVariantClear(ref value);
            }
            Marshal.ReleaseComObject(store);
            Marshal.ReleaseComObject(device);
            visit(name, id);
        }
        Marshal.ReleaseComObject(devices);
        Marshal.ReleaseComObject(enumerator);
    }

    static string FindOutputDeviceId(string wantName)
    {
        string found = null;
        ForEachOutputDevice((name, id) => { if (found == null && name == wantName) found = id; });
        return found;
    }

    static int ListDevices()
    {
        if (GetStdHandle(-11) == IntPtr.Zero) AttachConsole(-1); // started from a console window
        var report = new StringBuilder();
        bool speakers = false, headphones = false, monitor = false;
        report.AppendLine("Active output devices:");
        ForEachOutputDevice((name, id) =>
        {
            report.AppendLine("  " + name);
            if (name == SpeakersName) speakers = true;
            if (name == HeadphonesName) headphones = true;
            if (name == MonitorName) monitor = true;
        });
        report.AppendLine("F13 -> " + SpeakersName + ": " + (speakers ? "FOUND" : "NOT FOUND"));
        report.AppendLine("F14 -> " + HeadphonesName + ": " + (headphones ? "FOUND" : "NOT FOUND"));
        report.AppendLine("F18 -> " + MonitorName + ": " + (monitor ? "FOUND" : "NOT FOUND"));
        int monitors = 0;
        ForEachPhysicalMonitor(h =>
        {
            uint type, cur, max;
            monitors++;
            report.AppendLine("F15/F16 -> monitor " + monitors + " brightness: " +
                (GetVCPFeatureAndVCPFeatureReply(h, 0x10, out type, out cur, out max) ? cur + " of " + max : "no reply"));
        });
        if (monitors == 0) report.AppendLine("F15/F16 -> no monitor found");
        using (var key = Registry.CurrentUser.OpenSubKey(NightLightKey))
        {
            var data = key == null ? null : key.GetValue("Data") as byte[];
            bool isOn;
            report.AppendLine("F17 -> Night light setting: " +
                (data == null ? "NOT FOUND" : ToggledNightLightData(data, out isOn) == null ? "UNKNOWN FORMAT" : (isOn ? "on" : "off") + " (format OK)"));
        }
        Console.Write(report.ToString());
        return speakers && headphones && monitor ? 0 : 1;
    }

    // ---- Hotkeys ----

    sealed class HotkeyWindow : NativeWindow, IDisposable
    {
        const int WM_HOTKEY = 0x0312, MOD_NOREPEAT = 0x4000;
        readonly Action<int> onHotkey;

        public HotkeyWindow(Action<int> onHotkey)
        {
            this.onHotkey = onHotkey;
            CreateHandle(new CreateParams());
        }

        public bool Register(int id, int vk) { return RegisterHotKey(Handle, id, MOD_NOREPEAT, vk); }

        protected override void WndProc(ref Message m)
        {
            if (m.Msg == WM_HOTKEY) onHotkey(m.WParam.ToInt32());
            base.WndProc(ref m);
        }

        public void Dispose()
        {
            UnregisterHotKey(Handle, HOTKEY_SPEAKERS);
            UnregisterHotKey(Handle, HOTKEY_HEADPHONES);
            UnregisterHotKey(Handle, HOTKEY_BRIGHTER);
            UnregisterHotKey(Handle, HOTKEY_DIMMER);
            UnregisterHotKey(Handle, HOTKEY_NIGHTLIGHT);
            UnregisterHotKey(Handle, HOTKEY_MONITOR_AUDIO);
            DestroyHandle();
        }
    }

    // ---- On-screen banner: bottom-center, never takes focus, clicks pass through ----

    sealed class Banner : Form
    {
        readonly Label label = new Label();
        readonly System.Windows.Forms.Timer hideTimer = new System.Windows.Forms.Timer();

        public Banner()
        {
            FormBorderStyle = FormBorderStyle.None;
            ShowInTaskbar = false;
            StartPosition = FormStartPosition.Manual;
            Opacity = 0.9;
            label.AutoSize = true;
            label.Font = new Font("Segoe UI", 18f);
            label.ForeColor = Color.White;
            label.Padding = new Padding(28, 14, 28, 14);
            label.TextAlign = ContentAlignment.MiddleCenter;
            Controls.Add(label);
            hideTimer.Tick += (s, e) => { hideTimer.Stop(); Hide(); };
        }

        protected override bool ShowWithoutActivation { get { return true; } }

        protected override CreateParams CreateParams
        {
            get
            {
                var cp = base.CreateParams;
                // TOOLWINDOW (no taskbar/Alt+Tab), TOPMOST, NOACTIVATE, TRANSPARENT (click-through)
                cp.ExStyle |= 0x80 | 0x8 | 0x08000000 | 0x20;
                return cp;
            }
        }

        public void Flash(string text, bool isError)
        {
            label.Text = text;
            BackColor = isError ? Color.FromArgb(0x8B, 0x1A, 0x1A) : Color.FromArgb(0x20, 0x20, 0x20);
            ClientSize = label.PreferredSize;
            var area = Screen.PrimaryScreen.WorkingArea;
            Location = new Point(area.Left + (area.Width - Width) / 2, area.Bottom - Height - 100);
            Show();
            hideTimer.Stop();
            hideTimer.Interval = isError ? 4000 : 1500;
            hideTimer.Start();
        }
    }

    // ---- Win32 / COM declarations ----

    [DllImport("user32.dll", SetLastError = true)] static extern bool RegisterHotKey(IntPtr hWnd, int id, int fsModifiers, int vk);
    [DllImport("user32.dll")] static extern bool UnregisterHotKey(IntPtr hWnd, int id);
    [DllImport("kernel32.dll")] static extern bool AttachConsole(int processId);
    [DllImport("kernel32.dll")] static extern IntPtr GetStdHandle(int stdHandle);
    [DllImport("ole32.dll")] static extern int PropVariantClear(ref PROPVARIANT pvar);

    delegate bool MonitorEnumProc(IntPtr hMonitor, IntPtr hdc, IntPtr rect, IntPtr data);
    [DllImport("user32.dll")] static extern bool EnumDisplayMonitors(IntPtr hdc, IntPtr clip, MonitorEnumProc proc, IntPtr data);
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    struct PHYSICAL_MONITOR { public IntPtr handle; [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 128)] public string description; }
    [DllImport("dxva2.dll")] static extern bool GetNumberOfPhysicalMonitorsFromHMONITOR(IntPtr hMonitor, out uint count);
    [DllImport("dxva2.dll")] static extern bool GetPhysicalMonitorsFromHMONITOR(IntPtr hMonitor, uint count, [Out] PHYSICAL_MONITOR[] monitors);
    [DllImport("dxva2.dll")] static extern bool DestroyPhysicalMonitors(uint count, PHYSICAL_MONITOR[] monitors);
    [DllImport("dxva2.dll")] static extern bool GetVCPFeatureAndVCPFeatureReply(IntPtr h, byte code, out uint type, out uint current, out uint max);
    [DllImport("dxva2.dll")] static extern bool SetVCPFeature(IntPtr h, byte code, uint value);

    [StructLayout(LayoutKind.Sequential)]
    struct PROPERTYKEY
    {
        public Guid fmtid; public int pid;
        public PROPERTYKEY(Guid fmtid, int pid) { this.fmtid = fmtid; this.pid = pid; }
    }

    [StructLayout(LayoutKind.Explicit, Size = 24)] // 24 bytes covers both 32- and 64-bit layouts
    struct PROPVARIANT
    {
        [FieldOffset(0)] public short vt;
        [FieldOffset(8)] public IntPtr pointer;
    }

    [ComImport, Guid("A95664D2-9614-4F35-A746-DE8DB63617E6"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IMMDeviceEnumerator
    {
        [PreserveSig] int EnumAudioEndpoints(int dataFlow, int stateMask, out IMMDeviceCollection devices);
    }

    [ComImport, Guid("0BD7A1BE-7A1A-44DB-8397-CC5392387B5E"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IMMDeviceCollection
    {
        [PreserveSig] int GetCount(out int count);
        [PreserveSig] int Item(int index, out IMMDevice device);
    }

    [ComImport, Guid("D666063F-1587-4E43-81F1-B948E807363F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IMMDevice
    {
        [PreserveSig] int Activate(ref Guid iid, int clsCtx, IntPtr activationParams, [MarshalAs(UnmanagedType.IUnknown)] out object iface);
        [PreserveSig] int OpenPropertyStore(int access, out IPropertyStore store);
        [PreserveSig] int GetId([MarshalAs(UnmanagedType.LPWStr)] out string id);
    }

    [ComImport, Guid("886D8EEB-8CF2-4446-8D02-CDBA1DBDCF99"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IPropertyStore
    {
        [PreserveSig] int GetCount(out int count);
        [PreserveSig] int GetAt(int index, out PROPERTYKEY key);
        [PreserveSig] int GetValue(ref PROPERTYKEY key, out PROPVARIANT value);
    }

    // Undocumented but stable since Windows 7; it's what Windows' own sound settings use.
    // Only the slot order matters for the methods we don't call.
    [ComImport, Guid("F8679F50-850A-41CF-9C72-430F290290C8"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
    interface IPolicyConfig
    {
        void GetMixFormat(); void GetDeviceFormat(); void ResetDeviceFormat(); void SetDeviceFormat();
        void GetProcessingPeriod(); void SetProcessingPeriod(); void GetShareMode(); void SetShareMode();
        void GetPropertyValue(); void SetPropertyValue();
        [PreserveSig] int SetDefaultEndpoint([MarshalAs(UnmanagedType.LPWStr)] string deviceId, int role);
    }
}
