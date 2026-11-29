# dos_emulator: the C runner

`src/runner/`, kept here as `runner/`, and `LICENSE` of
<https://github.com/borancar/dos_emulator>, unmodified, at commit

    f58c84632aa9a195fef90a5df6f746004d49f881

GPL-2.0-only. `runner/README.md` there is its manual; the paths it gives are
dos_emulator's. It is built with the Lua in `../lua`.

Do not edit these files here: change them in dos_emulator, commit, and take
the new commit from the repository's root:

```sh
rm -rf third_party/dos_emulator/runner
git -C ../../dos_emulator archive COMMIT:src runner | tar x -C third_party/dos_emulator
git -C ../../dos_emulator show COMMIT:LICENSE > third_party/dos_emulator/LICENSE
```

then put COMMIT's hash above.
