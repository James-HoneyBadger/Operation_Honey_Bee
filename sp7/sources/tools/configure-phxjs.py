#!/usr/bin/env python3
"""Configure a disposable, independently extracted Duktape 2.7.0 tree."""
from pathlib import Path
import shutil
import sys

source = Path(sys.argv[1]).resolve(strict=True)
dest = Path(sys.argv[2])
assert not dest.exists(), "never modify an existing extraction"
dest.mkdir(parents=True)
for name in ("duktape.c", "duktape.h", "duk_config.h"):
    shutil.copyfile(source / name, dest / name)
p = dest / "duk_config.h"
text = p.read_text()
for old, new in (
    ("#undef DUK_USE_INTERRUPT_COUNTER", "#define DUK_USE_INTERRUPT_COUNTER"),
    ("#undef DUK_USE_EXEC_TIMEOUT_CHECK",
     "#define DUK_USE_EXEC_TIMEOUT_CHECK(udata) phoenix_js_timeout_check((udata))"),
):
    assert text.count(old) == 1, old
    text = text.replace(old, new)
p.write_text(text)
