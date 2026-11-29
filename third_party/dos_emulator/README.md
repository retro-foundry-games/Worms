# dos_emulator: the C runner

`src/runner/`, kept here as `runner/`, and `LICENSE` of
<https://github.com/borancar/dos_emulator>, unmodified, at commit

    2ad08a34f7121edef6193f1ff3a0458412bb92cb

GPL-2.0-or-later. `runner/README.md` there is its manual; the paths it gives are
dos_emulator's. It is built with the Lua in `../lua`.

Do not edit these files here: change them in dos_emulator, commit, and take
the new commit from the repository's root:

```sh
rm -rf third_party/dos_emulator/runner
git -C ../../dos_emulator archive COMMIT:src runner | tar x -C third_party/dos_emulator
git -C ../../dos_emulator show COMMIT:LICENSE > third_party/dos_emulator/LICENSE
```

then put COMMIT's hash above.
