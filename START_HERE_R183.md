# Start here — R183

Parent: **R182 `66c296f`**. Check `R183_STATUS.md` for changes and ROM-independent validation.

The Genesis Mode-5 VDP now consumes disabled-display scanlines without creating retrospective sprite collision/overflow events. The playable 68000 adapter and standalone VDP use one shared implementation. All previously implemented features remain included.

Run `make -j2 all` to rebuild GCC and Clang Linux executables. Run `make test-r183-blank test-r174-sprite test-r178-sprite` for focused checks. Private retail ROM is not provided or bundled.
