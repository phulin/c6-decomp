"""Check out-of-line defaulted GameCore lifetimes against XP2 and C++ callers.

Use the actual headers for both builds. The reference uses explicit empty
out-of-line bodies for the verified return-only entries. Keeping the definitions
out of line preserves nontriviality even when destruction emits no instructions.
"""
from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, compare_callers, compile_probe, require_return


def verify(native):
    records = list(read_tsv(ROOT / "docs/functions/default_lifetimes.tsv"))
    addresses = {row["rva"] for row in records}
    require(addresses and len(addresses) == len(records), "missing or duplicate lifetime records")
    sizes = {r["owner"]: r["size"] for r in read_tsv(native.folder / "classes.tsv")}
    methods = [r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in addresses]
    require(len(methods) == len(records), "ambiguous DWARF lifetimes")
    by_address = {r["rva"]: r for r in methods}

    headers = ["#include <new>"]
    modules, reference, calls = {}, [], []
    entries, direct, indirect = [], [], []
    for row in records:
        address = row["rva"]
        method = by_address[address]
        owner, name = method["owner"], method["method"]
        namespace, _, cls = owner.rpartition("::")
        require(name in (cls, "~" + cls) and method["declaration"] == name + "();"
                and row["implementation"] == owner + "::" + name, f"{address}: wrong DWARF method")
        entries.extend(native.ordinary_pair(address, owner, name))

        module = owner.replace("::", "/")
        modules[module] = f'#include "{ROOT}/src/{module}.cpp"'
        source = (ROOT / f"src/{module}.cpp").read_text()
        signature = f"{cls}::{name}()"
        definition = signature + " = default;"
        require(source.count(f"// Linux XP2 RVA {address}\n{definition}\n") == 1,
                f"{address}: expected out-of-line definition")
        reference.append(f"namespace {namespace} {{ {signature} {{}} }}")

        # Probe by-value arguments and results as well as direct invocation.
        calls.append(f"""
namespace probe_{address} {{
using T = {owner};
static_assert(sizeof(T) == {sizes[owner]});
extern "C" void sink_{address}(T);
extern "C" void pass_{address}(T x) {{ sink_{address}(x); }}
extern "C" T give_{address}(const T& x) {{ return x; }}
""")
        indirect.extend(("pass_" + address, "give_" + address))
        expressions = ("::new (p) T", "::new (p) T()") if name == cls else ("p->~T()",)
        for index, expression in enumerate(expressions):
            probe = f"invoke_{address}_{index}"
            calls.append(f'extern "C" void {probe}(T* p) {{ {expression}; }}')
            direct.append(probe)
        calls.append("}")

    def build(bodies):
        return compile_probe("\n".join(headers + bodies + calls), ROOT / "include")

    headers.extend(f'#include "{mod}.hpp"' for mod in modules)
    expected = build(reference)
    actual = build(list(modules.values()))
    compare_callers(expected, actual, entries + direct + indirect)
    for symbol in entries + direct:
        require_return(actual[symbol], symbol)
    print(f"{len(records)} return-only XP2 addresses, {len(entries)} ABI entries, "
          f"{len(direct)} direct calls and {len(indirect)} argument/return probes passed.")


if __name__ == "__main__":
    verify(Native())
