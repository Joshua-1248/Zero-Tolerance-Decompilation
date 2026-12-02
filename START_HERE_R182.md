# Zero Tolerance — RE #8 R182

**Latest revision:** R182, direct successor to R181 (`3d4f50d`). See `R182_STATUS.md` for precise behavior, limitations, sources and test evidence.

New in R182: correct Genesis Mode-5 register-11 horizontal-scroll mode `01` (first eight lines repeat), shared by normal and shadow/highlight compositors. Test with `make test-r182-hscroll`. The source ZIP includes complete Git history and freshly rebuilt `zt_pc` / `zt_pc_clang`. All existing PC enhancements and recovered game routines are preserved. Retail ROM excluded.
