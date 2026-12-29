"""Verify RapidJSON document, formatted output and typed member specializations."""
from pathlib import Path
import sys

import check_windows_writer
import cmp
import wincoverage
import winregistrations
import winsymbols

METHODS = {
    '??$Accept@V?$PrettyWriter@':0x70b500,
    '??$AddMember@H@':0x70b8d0, '??$AddMember@_N@':0x70b9e0,
    '?AddMember@?$GenericValue@':0x70bc00, '?Destroy@?$GenericDocument@':0x70bcd0,
    '?EndArray@?$PrettyWriter@':0x70bd50, '?EndObject@?$PrettyWriter@':0x70bde0,
    '?Int64@?$PrettyWriter@':0x70c830, '?PrettyPrefix@?$PrettyWriter@':0x70c860,
    '?PushBack@?$GenericValue@':0x70c9a0, '?Put@?$GenericStringBuffer@':0x70cb90,
    '?Realloc@?$MemoryPoolAllocator@':0x70cbe0, '?Reserve@?$GenericValue@':0x70cd20,
    '?StartArray@?$PrettyWriter@':0x70cd90, '?StartObject@?$PrettyWriter@':0x70ce20,
    '?String@?$PrettyWriter@':0x70ceb0, '?Uint64@?$PrettyWriter@':0x70cef0,
    '?WriteIndent@?$PrettyWriter@':0x70cf20,
    '??$AddMember@UVariantTypeName@Data@@':0x9a8820,
    '?FindMember@?$GenericValue@':0x9a8af0,
    '?Malloc@?$MemoryPoolAllocator@':0x614db0, '?AddChunk@?$MemoryPoolAllocator@':0x614520,
}


def check(path=Path('obj6/DataVariant_Data_Variant_JSONSerialization.cpp.obj')):
    dll = Path(cmp.DLL['new'])
    image = winregistrations.pd.load(dll)[0]
    imports = winsymbols.pe_symbols(dll,image)[0]
    inventory = wincoverage.inventory()
    targets = {n:imports[n][0] for n in ('__imp_free','__imp_malloc','__ImageBase','memcpy','memset','memcmp')}
    targets.update({'??2@YAPEAX_K@Z':0x990900,'??3@YAXPEAX_K@Z':0x9afea8})
    found = {}
    prefixes = dict(check_windows_writer.METHODS, **METHODS)
    for n,c,rs,_ in cmp.objfuncs(path)[1]:
        if '@rapidjson@@' not in n:
            continue
        for prefix,a in prefixes.items():
            if not n.startswith(prefix) or inventory[a][-1]!=len(c):
                continue
            targets[n] = a
            if prefix in METHODS:
                assert a not in found,(hex(a),n)
                found[a] = n,c,rs
    assert set(found)==set(METHODS.values()),set(METHODS.values())-set(found)
    size = fields = 0
    for a,(n,c,rs) in found.items():
        result = wincoverage.check_body(image,a,len(c),a+len(c),n,c,rs,{},targets,None)
        assert result[0]=='match', (hex(a),result)
        size += len(c)
        fields += len(rs)
    print('JSON document and formatted output',len(found),'functions,',size,'bytes,',fields,'address fields')


if __name__=='__main__':
    check()
