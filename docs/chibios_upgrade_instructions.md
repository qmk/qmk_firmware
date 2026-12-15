# ChibiOS Upgrade Procedure

ChibiOS and ChibiOS-Contrib need to be updated in tandem -- the latter has a branch tied to the ChibiOS version in use and should not be mixed with different versions.

## Getting ChibiOS and ChibiOS-Contrib

* The `mirror/master` and `mirror/stable-21.11.x` branches of [qmk/ChibiOS](https://github.com/qmk/ChibiOS) track `master` and `stable-21.11.x` of [chibios-upstream/chibios](https://github.com/chibios-upstream/chibios).
* The `mirror/chibios-21.11.x` branch of [qmk/ChibiOS-Contrib](https://github.com/qmk/ChibiOS-Contrib) tracks `chibios-21.11.x` of [ChibiOS/ChibiOS-Contrib](https://github.com/ChibiOS/ChibiOS-Contrib).

::: info
Both mirrors are kept in sync automatically. If either is behind upstream, ask a QMK maintainer to execute the "QMK ChibiOS Maintenance workflow".
:::

## Updating submodules

* Update the submodules
    * `cd $QMK_FIRMWARE`
    * `git checkout develop`
    * `git pull --ff-only`
    * `git checkout -b chibios-version-bump`
    * `cd lib/chibios`
    * `git fetch --all --prune`
    * `git checkout origin/mirror/stable-21.11.x`
    * `cd ../chibios-contrib`
    * `git fetch --all --prune`
    * `git checkout origin/mirror/chibios-21.11.x`
* Update ChibiOS configs within QMK
    * `cd $QMK_FIRMWARE`
    * `./util/chibios_conf_updater.sh`
* Build everything
    * `cd $QMK_FIRMWARE`
    * `qmk mass-compile -j 4`
    * Make sure there are no errors
* Push to the repo
    * `git commit -am 'Update ChibiOS to 99.9.9'`
    * `git push --set-upstream origin chibios-version-bump`
* Make a PR to qmk_firmware with the new branch

## When merging a PR containing an upgrade of ChibiOS/ChibiOS-Contrib:

The `qmk-master` and `qmk-develop` branches of each mirror need to match the commits used by `master` and `develop`. In both `lib/chibios` and `lib/chibios-contrib`:

* Update the target branch if the merge target was `master`:
    * `git checkout qmk-master`
    * `git reset --hard <commit hash>`
    * `git push origin qmk-master --force-with-lease`
* Update the target branch if the merge target was `develop`:
    * `git checkout qmk-develop`
    * `git reset --hard <commit hash>`
    * `git push origin qmk-develop --force-with-lease`

Note that when merging `develop` to `master`, the first workflow should still be followed.
