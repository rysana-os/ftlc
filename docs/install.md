# Install, upgrade, remove

Each release's files are under `https://rysana.com/ftlc/releases/<version>/`. Or [build from source](build.md).

The x86-64 release `ftlc` needs a CPU with AVX2 and BMI2: Intel Haswell (2013) or AMD Excavator, or newer.

```sh
curl -fsSL https://ftlc.sh | bash   # install the newest release in ~/.ftlc/bin
```

```sh
ftlc upgrade   # the newest release (ftlc upgrade 0.4.22: that version)
```

```sh
rm -rf ~/.ftlc ~/.cache/ftlc   # remove FTLC and its compile cache
```
