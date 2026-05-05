# shade-synth-daisy
Implementation of the shade synth based around the Daisy Seed

# Disclaimer for W*ndows users
Anything you can do on a Mac you can do on a PC too. I promise!!! But it will be way more difficult and annoying.

Install WSL2 if you don't have it installed already. This spins up a linux VM on your windows machine, allowing you to use make.

# Initializing Project Environment
``` Terminal
git clone [url]                             # Clone into the project on your local machine
git submodule update --init --recursive     # Update all submodules, pulling from other git 
                                            # repositories. This will take a few minutes.
make -C lib/libDaisy                        # Build the libDaisy library. This will take a 
                                            # few minutes
make -C lib/DaisySP                         # Build DaisySP library                                      
```

# Build
[in unix-like (macos, wsl, linux, etc.)]

Compile your project: Go to the project directory containing the `Makefile` and run command `make`. Handle any errors that occur.

# Pre-flash: Extra step for windows
[in powershell]

0. Put the daisy seed into boot mode by holding `boot`, pressing `reset`, then releasing `boot`
1. Download the usb-ipd utility from [https://github.com/dorssel/usbipd-win/releases](https://github.com/dorssel/usbipd-win/releases). Download the `.msi` to easily install it.
2. Run the usb-ipd executable you just downloaded.
3. Open a new powershell instance, running as ADMINISTRATOR
4. Run `usbipd list`
5. Find the device named `DFU in FS Mode (COMXX)` and record the BUSID
6. With your wsl instance running (but still in powershell) attach the USB port to wsl:
```
usbipd bind --busid [BUSID]
usbipd attach --wsl --busid [BUSID]
```

# Flash
[in unix-like (macos, wsl, linux, etc.)]

1. Put the daisy seed into boot mode by holding `boot`, pressing `reset`, then releasing `boot` (skip if you already did this for windows)
2. Run `make program-dfu`
You should see the download progress to `Download done`. If it throws an error afterwards, ignore it.

# Test
The easiest way to monitor the serial port is just to use the arduino IDE. Open up the serial monitor, select the serial port daisy is connected to, and watch the output.