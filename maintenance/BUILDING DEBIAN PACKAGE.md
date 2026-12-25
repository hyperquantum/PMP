# Building Debian Package

Script for creating the deb package: `create-deb-package.sh`.

The script covers steps 2, 3, and 4 below.

## 1. Install the packaging tools

Install the `dpkg-dev` package if it isn't already present.

```
sudo apt install dpkg-dev
```

## 2. Configure the packaging build

From the PMP source directory:

```
cmake -S . -B bin-deb \
    -DPMP_BUILD_DEB_PACKAGE=ON \
    -DCMAKE_BUILD_TYPE=Release
```

## 3. Compile PMP

```
cmake --build bin-deb -j4
```

## 4. Create the Debian package

```
cd bin-deb
cpack -G DEB
```

## 5. Inspect the package

```
dpkg-deb --info <package_file>
dpkg-deb --contents <package_file>
```

## 6. Optional: installing and testing the package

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
