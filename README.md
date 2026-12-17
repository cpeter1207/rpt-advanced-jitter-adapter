# RPT Advanced Jitter adapter

This library exposes the released RPT Advanced C ABI for SpeexDSP.
The independently versioned Debian packages install the existing SONAME in
the standard multiarch directory instead of replacing the legacy private copy.

Run make quality and make platform-verify with the pinned Debian quality
environment. The AMD64 platform runs the full instrumented suite once and
checks strict production coverage; packaging checks exercise the ordinary DSO.

The production sources and header retain their alpha36 bytes. The release
provenance records also describe the pre-extraction test sources; the
standalone tests add live-bound drain and widening checks without network I/O.

A version tag on a verified merged revision uses the shared native release
workflow. It builds the same source archive and split Debian artifacts as the
platform check without re-running the full test suite. Independent signed
archive intake and any controller migration are separate changes; this
workflow requests neither archive refresh nor image build.
