# Target HAL status: not implemented

The portable game and launcher code depends on the interface in `source/common/hal.h`.

A real Qmax backend must provide:
- a verified graphics/OSD or framebuffer path for fill, text, and present;
- a verified IR input source and raw-code event reader;
- a monotonic millisecond clock and delay function;
- correct initialization and teardown for the actual runtime.

None of those hardware interfaces has been established for this exact Qmax MST-999 H2 Mini board/firmware revision. This document is a requirements list, not a driver. Do not invent register addresses or install this source on the receiver.
