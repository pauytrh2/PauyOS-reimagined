# PauyOS Reimagined

A complete rewrite of PauyOS, now with docker!

> [!IMPORTANT]
> This has only been tested on linux systems, and you *will* need to modify the commands below for this to work on windows.

## Setup
```bash
docker build buildenv -t pauyos-buildenv
```

## Usage
To enter the docker container that builds the OS:
```bash
docker run --rm -it -v "$(pwd)":/root/env pauyos-buildenv;qemu-system-x86_64 -drive format=raw,file=dist/x86_64/kernel.iso
```
And now in the docker container:
```bash
make build-x86_64;exit
```
