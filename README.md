# Party Music Player [![license][license-badge]][LICENSE]

Copyright © 2011-2026  Kevin André

Party Music Player, abbreviated as PMP, is a multi-user client-server music system. The _server_ is responsible for playing music, and a separate program, a _client_ or _remote_, is used to connect to the server and instruct it what to do. PMP has an advanced file tracking mechanism; it can deal with moved/renamed and duplicate files without any problems.

PMP is designed to be portable software and should be compatible with most popular operating systems in use today. Only Windows has been tested recently. Linux has been tested in the past. Others like Mac OS X, BSD... have never been tested but should work as well.

### Development Status

PMP is currently under active development and should be considered an **early version** of the software. The core functionality is stable and usable, but some features commonly found in other music players may not be available yet — either because they are planned for future releases or are intentionally not included due to PMP’s design goals.

Although PMP has not yet been tested on a large scale, it should build and run on most major platforms. Feedback, suggestions, and bug reports are welcome and will help guide future improvements.

### Screenshot

A screenshot of the desktop client:

![screenshot](screenshots/desktop-remote-v0.3-screenshot.png)

## Table of Contents
Contents of this file:
  1. [Features](#1-features)
  2. [Dependencies](#2-dependencies)
  3. [Running PMP](#3-running-pmp)
  4. [Building on Linux](#4-building-on-linux)
  5. [Building on Windows](#5-building-on-windows)
  6. [Caveats / limitations](#6-caveats--limitations)
  7. [Planned features](#7-planned-features--to-dos)
  8. [More information](#8-more-information)
  9. [Feedback](#9-feedback)


## 1. Features

 * **Client-server**
   * Server executable without graphical user-interface
   * Client executable to connect to and control the server
   * Multiple clients can be connected to the same server at the same time
 * **Multi-user**
   * Creation of user accounts on the server
   * Authentication with username and password when connecting to the server
   * Each user has their own playback history, track scores, and preferences
   * Scrobbling to Last.fm for each user independently
 * **Advanced file tracking**
   * Tracks are identified by file contents, ignoring irrelevant bits like metadata
   * Known tracks are still recognized after moving or renaming files
   * Duplicate files (created by a file copy operation) are recognized as being the same track
 * **Queue-based**
   * Tracks to be played are added to a queue
   * The top entry in the queue is the next track to be played
   * Breakpoints can be added to the queue, to stop playback when they are reached
 * **Dynamic mode** with track repetition avoidance
   * Dynamic mode adds random tracks to the queue
   * Tracks with a higher score are more likely to be selected
   * Avoids adding tracks that were played recently
 * **Automatic scoring** based on playback history of each track
 * Distinction between *personal* and *public* mode
   * *Public* mode allows playing music for someone else without affecting your personal track scores
 * Does not modify music files
 * Light and dark mode (unreleased – available in dev builds)


## 2. Dependencies

### Common Dependencies

 * Qt 6 (at least 6.2)
   * modules: Core, Gui, Multimedia, Network, Sql, Test, Widgets, Xml
   * database driver for MySQL/MariaDB
 * TagLib 1.12 or higher

### Build-time Dependencies

 * C++ compiler with support for C++ 2020
 * CMake 3.21 or higher

Building on Windows is done using [vcpkg](https://github.com/microsoft/vcpkg).

### Runtime Dependencies

 * MySQL/MariaDB client library (libmysql/libmariadb)
 * Codecs
 * OpenSSL

PMP currently uses MySQL for storing its data. MariaDB is probably a valid replacement, but this has not been tested yet. The MySQL server should be configured as a developer installation (it uses less memory that way) and should be set to use Unicode (UTF-8) by default. Default storage engine should be InnoDB.

Windows users will need to install the [Xiph codecs](https://xiph.org/dshow/downloads/) or some other more generic codec pack if they need support for FLAC audio.

Linux users may need to install a GStreamer plugin to get support for MP3 files.

OpenSSL is required for Last.fm scrobbling.


## 3. Running PMP

First make sure MySQL is installed and running.

### Running the server for the first time

Run the server so it can generate an empty configuration file:

1. Run the server executable (_PMP-Server_)
2. Kill the server (use ctrl-C)
3. Edit the server configuration file (see below)

### Configuring the server

On Windows the configuration file can be found here:

```
  C:\Users\username\AppData\Roaming\Party Music Player\Party Music Player - Server.ini
```

On a Unix platform the file should be in your home directory with a similar path and filename.

Open the file with a text editor of your choice. You will need to configure the connection
to your MySQL database server. And you will probably need to configure the path(s) where your
music is located.

An example configuration for Windows:

```ini
    [database]
    hostname=localhost
    username=root
    password=mysecretpassword
  
    [media]
    scan_directories=C:/Users/myname/Music, C:/Users/Public/Music
```

All other configuration parameters are optional and can be left alone.

### Running PMP

After configuring the server you can run PMP for real:

1. Make sure MySQL is running
2. Make sure the PMP server is running (_PMP-Server_)
3. Run the PMP desktop client (_PMP-Desktop-Remote_)
4. Log in; create a new user account first if necessary


## 4. Building On Linux

Building PMP on Linux and other Unix-like operating systems should be relatively simple:

1. Make sure you have installed a C++ compiler and CMake
2. Install development packages for MySQL, Qt 6 and TagLib using your package manager
3. Download and unpack the PMP sourcecode
4. Open a terminal, change current directory into the 'bin' directory of the PMP sourcecode
5. Run the following commands:  
  cmake ..  
  make  

These instructions might need some tweaks, as they haven't been tested (at least not recently).


## 5. Building On Windows

Some tools that are used in the build procedure on Windows may have trouble with special characters in path names, like àéïñôü. So try to have only plain ascii characters in your source path and build path.

Make sure [CMake](https://cmake.org/download/) and [Git](https://git-scm.com/downloads) are installed.

These build instructions use [vcpkg](https://github.com/microsoft/vcpkg) to build PMP's dependencies.
A 64-bit build is necessary because libmysql does not support a 32-bit build.
Install [Visual Studio](https://visualstudio.microsoft.com/vs/community/) if you want to use the
_x64-windows_ triplet like in the build instructions listed here. It may be possible to use MinGW
instead, but this has not been tested.

**Installing vcpkg.** If you do not have vcpkg installed yet, open a terminal and run the following commands:  
```cmd
> mkdir C:\src
> cd C:\src
> git clone https://github.com/Microsoft/vcpkg.git
> .\vcpkg\bootstrap-vcpkg.bat
```

**Automatic building by a batch script.** For convenience, you can now run one of the following scripts:
 * `create-debug-build-for-windows-x64.cmd` for a debug build; after a successful build the executables can be found in _x64-windows-debug-bin\src\Debug_
 * `maintenance\create-release-zip-for-windows-x64.cmd` for creating a zip file containing a release build (requires 7-zip); this will create a file called _PMP-win64.zip_

Before running them you may need to edit the scripts and adjust the installation paths for CMake, vcpkg, 7-zip, and the version of Visual Studio used for building.

If you want to build things manually, the rest of the build steps are as follows:

**Building dependencies.** We need to build the vcpkg packages that PMP depends on. Open a terminal and run the following commands:
```cmd
> cd C:\src\vcpkg
> .\vcpkg install taglib --triplet x64-windows
> .\vcpkg install qtbase[sql-mysql] --triplet x64-windows
> .\vcpkg install qtdoc --triplet x64-windows
> .\vcpkg install qttools --triplet x64-windows
> .\vcpkg install qtmultimedia --triplet x64-windows
> .\vcpkg install qtsvg --triplet x64-windows
> .\vcpkg install qtimageformats --triplet x64-windows
```

**Building PMP.**  Run the following commands in a terminal. Adjust paths and Visual Studio version as needed. Change _Debug_ to _Release_ (in both lines) if you prefer.

```cmd
> cd PMP\bin
> "C:\Program Files\CMake\bin\cmake" -G "Visual Studio 17 2022" -D "VCPKG_TARGET_TRIPLET:STRING=x64-windows" -D "CMAKE_TOOLCHAIN_FILE:FILEPATH=C:\src\vcpkg\scripts\buildsystems\vcpkg.cmake" -D "CMAKE_BUILD_TYPE:STRING=Debug" ..
> "C:\Program Files\CMake\bin\cmake" --build . --config Debug -j 4
```

As a final step, you probably need to run _windeployqt_ so the executables can find the necessary Qt plugins. See the batch scripts mentioned earlier for how to do this. This used to happen automatically for Qt 5, but vcpkg no longer does this since we upgraded to Qt 6.


## 6. Caveats / Limitations

Some features usually found in music player software are still missing.
Existing features may be incomplete or have some limitations.

 * File formats supported: only MP3 and FLAC  
   → each (new) file format requires its own implementation of file tracking
 * MySQL database is required for the server, SQLite is not an option
 * Playlists are not supported yet
 * No auto-detection yet of new/modified/deleted files while the server is running
 * Limited queue manipulation in the clients: only move/delete/insert of single items
 * Dynamic mode does not support custom filters yet
 * ...


## 7. Planned Features / To-Do's

Only a list of ideas.  **No promises!**

Effort is a rough estimate. Priorities can still change.

| Feature                                                   | Priority | Effort       |
| --------------------------------------------------------- | -------- | ------------ |
| Artist-based track repetition avoidance                   | High     | Medium       |
| Server to server database synchronization                 | High     | Large        |
| Group song duplicates together and treat them as one      | High     | Large        |
| Identify song duplicates which have different hash values | High     | Large        |
| Keyboard shortcuts for adjusting volume                   | Medium   | Small        |
| Fuzzy matching when searching the music collection        | Medium   | Medium       |
| Server to server remote music access                      | Medium   | Medium       |
| Identify artist by something better than text             | Medium   | Large        |
| Android app for controlling the server (only a remote)    | Medium   | Large        |
| Time-based auto-stop function                             | Low      | Medium       |
| Support for other database providers than MySQL           | Low      | Medium       |
| Support for other music formats than MP3 and FLAC         | Low      | Medium/Large |
| Manual playback to a second audio device (for headphones) | Low      | Medium/Large |
| Silence detection at the start and end of each track      | Low      | Large        |
| Crossfading                                               | Low      | Large        |
| ReplayGain support                                        | Low      | Large(?)     |

See also: [maintenance/TODOs.txt](maintenance/TODOs.txt)


## 8. More information

Rudimentary project website:  https://hyperquantum.be/pmp/

GitHub repository:  https://github.com/hyperquantum/PMP

[LICENSE]: ./LICENSE
[license-badge]: https://img.shields.io/badge/License-GPLv3-blue.svg


## 9. Feedback

PMP is developed primarily for my own use, but feedback from other users is very welcome.
If you encounter any problems, have suggestions for improvements, or simply want to share
your experience with PMP, feel free to contact me by e-mail.

Please understand that PMP is a personal hobby project, and I cannot guarantee a response
or commit to implementing requested features.

**Contact**: hyperquantum@gmail.com
