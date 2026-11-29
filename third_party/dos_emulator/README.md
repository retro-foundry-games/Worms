# dos_emulator: the C runner

`runner/` and `LICENSE` of <https://github.com/borancar/dos_emulator>,
unmodified, at commit

    96f449d2b4fcc1abf9b735d9ccde99ae8f48caf0

GPL-2.0-only. `runner/README.md` there is its manual. It is built with the
Lua in `../lua`.

Do not edit these files here: change them in dos_emulator, commit, and take
the new commit from the repository's root:

```sh
rm -rf third_party/dos_emulator/runner
git -C ../../dos_emulator archive COMMIT runner LICENSE | tar x -C third_party/dos_emulator
```

then put COMMIT's hash above.
