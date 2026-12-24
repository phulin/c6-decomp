# Staging verified leaf definitions

These optional tools require a separate source audit. The [current build](README.md)
uses `src/` directly.

Run from the repository root after the source audit and declaration generator.
Use the same source revision for AST extraction and staging. The source audit
needs the definition index and zero AST errors. A focused audit is useful for
development but will report missing signatures outside its input files.
The pinned Linux XP2 image, original GNU objdump listing and symbol index
used by `tools/special_members.py` must also be available.

```sh
python3 -B tools/reconstruction/test_port.py
python3 -B tools/reconstruction/port.py \
  --audit target/reconstruction/audit \
  --include target/reconstruction/generated/include \
  --out target/reconstruction/ports
```

Choose a new output directory for each run. The tool refuses existing
directories and paths under the source, include, test and tool directories. It writes one `src/<owner>.cpp` per
accepted owner and a `ports.jsonl` decision log. Each audited method has
one row. Source or record addresses outside the native method table have
additional rows with reason `no-native-method`. Skips include the first
failed check and retain the audit reasons. Staged rows name the original
source, XP2 linkage, output path and any native field. The summary counts rows, including
declarations without an RVA. A run with no accepted bodies emits only the log.

## Evidence and limits

The tool joins one tagged AST definition and one implemented record to a
unique native method and ELF linkage by RVA. It accepts exact and mechanically
equivalent signatures, including fixed-width aliases. It reopens the source
at the AST byte range and checks the address marker and statement. Methods
with Simulation references, multiple candidates, complex types or unsupported
statements stay out of the staged sources.

For each supported statement, the entire pinned instruction sequence must
agree. The accepted forms are empty void bodies, selected literal returns,
scalar member loads and stores, boolean constant stores and packed boolean
accessors. Field access requires a unique DWARF match for the operation,
width, displacement and, where applicable, bit mask. Renaming a field also
requires matching source and native byte offsets for ordinary scalar fields.
Parameter names come from DWARF, falling back to the source name or a
generated name for unnamed arguments. The setter uses explicit `this->`
to handle shadowing.

The generator must list the owner header in `XP2.hpp`. The owner header
must contain the exact declaration after its RVA marker and any required
field declaration. A source class can have a different overall layout
because the staged code uses the proven native member by name. The log
retains the class audit findings. Staging alone establishes neither a
compilable dependency tree nor whole-class ABI or runtime equivalence.
Run the incremental Clang 6 checks on generated declarations and review
the staged sources before integration.
