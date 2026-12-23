# Load the Game modules' data from the owner's disc image

Much of the Game modules' static data is only referenced by the matched C (`extern` declarations), not defined in it: the bytes stay in the Original files. The Native port loads those data sections from the Game modules on the owner's Disc image at startup, applies their relocations, pointing function references at the port's own functions, and resolves the C `extern`s to the loaded addresses. No game data is added to the repo or to a release ([ADR 0008](0008-assets-from-the-owners-disc-image.md)). Writing the data out as C was rejected: it is a large job and would publish game content.

## What the prototype showed (KERNEL, 2026-12-23)

An `extern` is bound when the program is linked, so the data has to sit at addresses the linker knows. `tools/module_data.py` generates, from the owner's XFF at build time, one zeroed block per data section with the module's data symbols defined inside it, and a relocation map; `port/runtime/module_data.c` fills the blocks from the XFF on the Disc image and applies the pointers. It refuses a file other than the one the map was made from. So building the port needs the owner's modules, not only running it.

Left for M3:

- Function pointers in data are resolved by name. Statics have to be reachable by the resolver, so it needs a generated table, or those functions lose `static` on the port.
- A data symbol that the C also defines without `static` would clash with the block's once the two link together.
- Data a C file defines itself lives in the C object; pointers to it from loaded data still point into the block.
- MANAGER's and GAMECORE's maps generate but aren't linked yet. GAMECORE's imports are resolved by name like functions, and must reach the other modules' blocks.

