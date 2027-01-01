# Building a deb package for Debian

## 1. Install the packaging tools

Install the `dpkg-dev` package if it isn't already present.

```
sudo apt install dpkg-dev
```

## 2. Run the packaging script

The script `create-deb-package.sh` builds PMP and creates a Debian
package file. It also handles version suffixes. That's why the manual
CMake and CPack steps are no longer in this how-to file. You should run
the script instead.

Creating an official release:

```
./create-deb-package.sh -clean -release
```

Creating an official prerelease (beta, rc, etc.):

```
./create-deb-package.sh -clean -release -prerelease -suffix beta2
```

Creating a development version:

```
./create-deb-package.sh -suffix dev
```

OR with `-prerelease` for changing version ordering:

```
./create-deb-package.sh -suffix dev -prerelease
```

If `-release` is not specified and no version suffix is specified, then
`dev` will be used.

The `-prerelease` option triggers the use of "~" instead of "-" in the
version suffix of the Debian package, so prerelease versions are sorted
before real releases. When using `-prerelease`, specifying a version
suffix with `-suffix` is mandatory.

## 3. Inspect the package

```
dpkg-deb --info <package_file>
dpkg-deb --contents <package_file>
```

## 4. Optional: installing and testing the package

From the `bin-deb` directory:

```
sudo apt install ./<package_file>
```

Check the installed files with:

```
dpkg -L pmp
```

Removing the package again:

```
sudo apt remove pmp
```
