# keyword and condition tables, gizmo callbacks

Parser keyword tables, condition tables, gizmo registration and how to name the callbacks they point at.

- [confirmed] **Keyword tables name parser callbacks exactly**: .data holds {string,
  code pointer} pairs (through the incremental-link `jmp` thunks).
- [confirmed] **Callbacks that differ only by a field offset: the keyword names
  them, not the saga-pc twin** (`tools/decomp.py sagapc_match --names` can be wrong
  there). When a struct block sits at another offset than in saga-pc, one game's
  callback is byte-identical to a different one of the other's. `make match` cannot
  see the mix-up.
- [confirmed] **Condition tables**: {keyword, condition, init} triples.
- [confirmed] **The table fixes a callback's signature; check it first**. An Action handler takes `sys,
  processor, packet, params, count, init`. A "float parameter" in a dead argument slot means the
  signature is wrong (0x00501c60).
- [confirmed] **Table entries can be far apart**: a condition's init may live in another
  file (GotCnxCapabilityInit at 0x475e20).
- [confirmed] **Half of all keyword-table callbacks are missing from ghidra**: don't
  filter tables by `functions.tsv` sizes.
- [confirmed] **Gizmo callbacks are statics** referenced by `*_RegisterGizmo`; the
  ADDGIZMOTYPE slot order names them.
- [confirmed] **Gizmo name/prefix strings are often `static char *` globals**
  (`mov eax, [g]`).
- [confirmed] **RegisterGizmo fills named slots** of `ADDGIZMOTYPE`/`GIZMOFNS`
  (`addtype.fns.load_fn = X_Load;`). Cast to the slot's typedef only if VC8 rejects the
  callback: it usually means the signature is wrong. Prove the slots from LIJ1's own
  stores: the sibling games do not all have the same ones.
- [confirmed] **RegisterGizmo**: write only the NULL stores the original makes.
- [confirmed] **RegisterGizmo store order follows the source**: NULL stores, then
  `id = type_id`, then name; a NULL-filling loop unrolls to the same bytes.
- [confirmed] **RegisterGizmo slot stores in slot order**, whatever saga's order.
