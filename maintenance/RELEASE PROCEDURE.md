# Release Procedure

## 1. During development

- test regularly
  - server
  - desktop client
  - command-line client
  - latest client with older server
  - latest server with older client
- fix build warnings (CI build, deprecations etc.)
- keep changelog up to date

## 2. Preparation

- create screenshot(s)
- finalize changelog
- test release scripts

## 3. Release

### 1. Create release commit

* update README.md
  * point to new screenshot
  * update features list
* update CHANGELOG: replace "unreleased" with the version number and the date
* update PMPVersion.cmake: adjust version numbers if necessary

### 2. Add release tag to that commit

* tag name: "v" followed by version

### 3. Build release based on that tagged commit

* Create [ZIP file for Windows](./BUILDING%20WINDOWS%20BINARIES.md)
* Create [Debian package](./BUILDING%20DEBIAN%20PACKAGE.md)

### 4. Create release in GitHub

* title: PMP x.y.z
* copy changelog information from CHANGELOG.md
* add assets:
  * ZIP file for Windows
  * Debian package

### 5. Create next-version commit

* add placeholders for unreleased changes

### 6. Update downloads section on the website

### 7. Announce the release
