# Bundled Ogg and Vorbis

The game links the Xiph Ogg and Vorbis libraries statically, so their code is part of what LIJ1 has to
match. Their sources are in the tree, unlike the compiler and SDKs, which are fetched
([docs/setup.md](docs/setup.md)).

| folder | release | archive sha256 |
|---|---|---|
| `src/lib/libogg/` | [libogg 1.1.3](https://downloads.xiph.org/releases/ogg/libogg-1.1.3.tar.gz) | `bae29e79fbc50bbedf1235852094b71c8c910a1ef0cd42fe4163b7b545630b65` |
| `src/lib/libvorbis/` | [libvorbis 1.2.0](https://downloads.xiph.org/releases/vorbis/libvorbis-1.2.0.tar.gz) | `6eb7040048e35448fe224fa3fd993eb4e49a905c57893886082f1674d43b0e73` |

Only the files the game needs are kept. They are the released files but for include paths and a header
that says so, and they are exempt from `make fmt`. No LIJ1 function in them has an address yet. The exe names
its version itself: `Xiph.Org libVorbis I 20070622` is 1.2.0. The licenses are in each folder's `COPYING`.

The libvorbis core is compiled with `/GS-`; `vorbisfile.c` and libogg use the game's flags
(`NO_GS` in `tools/match.py`). `lib/os.h` holds the one piece of inline assembly the checks allow,
pinned by hash in `tools/manifest.py`.
