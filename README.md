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
