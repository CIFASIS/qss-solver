**Release procedure**

- Checkout `qss-solver-release` branch.
- Create branch `release-X.X.X`.
- Merge `qss-solver-dev` -> `qss-solver-release`.
- Update `version` file to `X.X.X`.
- Run `update.sh`.
- Commit update changes with `-n`.
- Update `CHANGELOG` and `README.md` files.
- Commit changes with `-n`.
- Push branch.
- Merge pushed branch in `qss-solver-release` with `--squash`.
- Push `qss-solver-release` branch.
- Merge `qss-solver-release` in `qss-solver-dev`.

**Building the deb packages**

`build.sh` detects the Ubuntu release from `/etc/os-release` and selects the matching control file and package name:

| Ubuntu | Control file             | Package                     |
|--------|--------------------------|-----------------------------|
| 24.04  | `deb/DEBIAN/control.amd64`     | `qss-solver-X.X.X.deb`     |
| 26.04  | `deb/DEBIAN/control.amd64.u26` | `qss-solver-X.X.X-u26.deb` |

Run it once on each target release to produce each package; for 26.04 you can use
`containers/Containerfile.ubuntu26` (or the `.devcontainer/ubuntu-26.04` dev container).
Other releases are rejected.
