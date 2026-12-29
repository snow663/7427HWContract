# Stock transmission reference build

`stock-transmission.patch` supplies the two Batch 54 corrections against the
frozen C reference. The patch applies to a staging copy of `pseudo-source`.
It can be applied from the parent of that copy with
`patch --fuzz=0 -p1 < /path/to/stock-transmission.patch`.

To reproduce the host differential from the repository root, build the
frozen library and run the replay:

```sh
cmake -S pseudo-source -B build/stock-transmission -DCMAKE_BUILD_TYPE=Release
cmake --build build/stock-transmission --parallel --target pcm_pseudo_source
python tests/replay_factory_stock_transmission.py build/stock-transmission/libpcm_pseudo_source.a
```

The replay stages the two corrected translation units and links their objects
before the frozen archive. It exercises the resident pressure opt-in,
nonelectronic TCC, and AE85 with the resident input opt-in enabled.
This build is a host reference for scope-limited C/ROM comparison.
Target assembly, HC11 C linking and physical board validation are separate
from this build.
