# Building PMP Binaries for Windows

## 1. Build requirements

Make sure `vcpkg` and [CMake](https://cmake.org/download/) are
installed. See [how to install vcpkg](#installing-vcpkg) below.

The script that creates a ZIP file with the binaries requires
[7-Zip](https://www.7-zip.org/).

## 2. Run build script

Both build scripts will install PMP's dependencies using `vcpkg`.

### Script for development builds

The script `create-debug-build-for-windows-x64.cmd` in the top-level
directory creates a plain development build, with configuration
"Debug":

```
.\create-debug-build-for-windows-x64.cmd
```

### Script for release builds

The script `create-release-zip-for-windows-x64.cmd` in the
`maintenance` directory builds PMP with configuration "Release" and
creates a ZIP file with the PMP binaries.

Creating an official release:

```
.\create-release-zip-for-windows-x64.cmd -clean -release
```

Creating an official prerelease (beta, rc, etc.):

```
.\create-release-zip-for-windows-x64.cmd -clean -release -prerelease -suffix beta2
```

Creating a development version:

```
.\create-release-zip-for-windows-x64.cmd -suffix dev
```

If `-release` is not specified and no version suffix is specified, then
`dev` will be used.

The `-prerelease` option does not have any effect when creating
binaries for Windows. It is provided for compatibility with the script
that creates a Debian package. However, when using `-prerelease`,
specifying a version suffix with `-suffix` is mandatory.

## Extra information

### Installing `vcpkg`

If you do not have `vcpkg` installed yet, open a terminal and run the
following commands:

```PS
mkdir C:\src
cd C:\src
git clone https://github.com/Microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat
```

### Refreshing PMP dependencies installed with `vcpkg`

Every now and then one would want to use a newer version of PMP's
dependencies.

Check how far you are behind:

```PS
cd C:\src\vcpkg
git fetch
git status
```

Update the ports tree and the `vcpkg` tool:

```PS
git pull
.\bootstrap-vcpkg.bat
```

Delete installed packages and the list of installed packages:

```PS
Remove-Item -Recurse -Force .\installed
```

You may want to keep track of the `vcpkg` commit used for building PMP:

```PS
git rev-parse HEAD
```

Store the output above in a file.

Now go to the PMP source directory and remove existing build directories:

```PS
Remove-Item -Recurse -Force .\x64-windows-debug-bin
Remove-Item -Recurse -Force .\x64-windows-release-bin
```

After this you can run one of the PMP build scripts, which will install
the necessary packages again.

```
.\create-debug-build-for-windows-x64.cmd
```
