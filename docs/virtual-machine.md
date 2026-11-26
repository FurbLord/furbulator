# Run Furbulator in a Linux VM

The VM launcher targets an **Ubuntu 24.04 amd64 cloud image** on a Linux QEMU host.
It copies the cloud disk into a new VM directory and builds the SDL2 `furbulator` window
and the `furbulator-romc` ROM compiler inside the guest. First boot needs Internet access for Ubuntu
packages. Supply your own `.fcrom` pack and an OpenSSH public key. The VM directory
includes a read-only cloud-init seed ISO with a copy of the pack and emulator source.

Install the host tools with APT on Ubuntu or Linux Mint.

```sh
sudo apt install qemu-system-x86 qemu-utils genisoimage openssh-client
```

Download the amd64 QCOW2 disk and verify it using the published checksums.
[Ubuntu 24.04 cloud images](https://cloud-images.ubuntu.com/noble/current/)

Create and start the VM from the Furbulator project root.

```sh
./tools/furbulator-vm create ./furby-vm /path/to/noble-server-cloudimg-amd64.img \
  ./roms/furby-connect.fcrom ~/.ssh/id_ed25519.pub
./tools/furbulator-vm run ./furby-vm
```

The launcher tries KVM first and falls back to QEMU's software accelerator, TCG.
Use `--accel kvm` to require hardware acceleration or `--accel tcg` to select software
emulation. TCG can take longer to build and run the emulator. Use `--ssh-port PORT`
if loopback port 2222 is already in use.

Use a second terminal to wait for provisioning and verify the installed ROM pack.

```sh
ssh -p 2222 furbulator@127.0.0.1 'cloud-init status --wait'
ssh -p 2222 furbulator@127.0.0.1 \
  'furbulator-romc info /opt/furbulator/furby-connect.fcrom'
```

If SSH is still starting, retry after the guest console reaches its login prompt. For
first-boot errors, inspect `/var/log/cloud-init-output.log` inside the guest. Pass
`-i /path/to/private_key` to SSH if the matching key isn't loaded or at a default path.

If the VM shuts down during provisioning, restart it and wait for cloud-init to
finish before retrying. Inside the guest, run `sudo dpkg --configure -a` and then
`sudo bash /var/lib/cloud/instance/scripts/runcmd`. If dpkg reports broken
dependencies, run `sudo apt-get -f install` before retrying. The provisioning
script prints `Furbulator is ready.` after it installs the programs and verifies the ROM pack.

Open the SDL2 window from a host desktop with X11 or XWayland. On Ubuntu or
Linux Mint, install Xephyr and xauth on the host.

```sh
sudo apt install xserver-xephyr xauth
./tools/furbulator-vm gui
```

The GUI command opens a nested display and forwards the guest window and input
over SSH. The nested display disables X11 shared memory so SDL2 can render
across the VM boundary. Pass the same `--ssh-port PORT` used with `run` if you
changed ports, `--identity KEY` if you use a non-default SSH key, or application
options after `--`. The forwarded desktop uses silent audio. Real Bluetooth LE
requires an adapter available to the guest and BlueZ running there. Shut down the guest with
`ssh -p 2222 furbulator@127.0.0.1 'sudo poweroff'` and start it again with
`furbulator-vm run` using the same VM directory.
