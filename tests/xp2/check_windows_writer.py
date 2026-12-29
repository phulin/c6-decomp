"""Verify the RapidJSON string-buffer writer, including its six constant arrays."""
from pathlib import Path
import sys

import cmp
import cmp2
import wincoverage
import winregistrations
import winsymbols

METHODS = {
    '??$Expand@D@':0x6143a0, '??$Expand@ULevel@':0x614440,
    '?CountDecimalDigit32@':0x6147c0, '?DigitGen@':0x614830, '?Grisu2@':0x614ba0,
    '?Prettify@':0x614e30, '?WriteDouble@':0x615500, '?WriteExponent@':0x6155b0,
    '?WriteInt64@':0x615640, '?WriteInt@':0x6156d0, '?WriteNull@':0x615e70,
    '?WriteString@':0x616040, '?WriteUint64@':0x616190, '?WriteUint@':0x616210,
    '?dtoa@':0x616290, '?u32toa@':0x616340, '?u64toa@':0x616570,
}


def check():
    path = Path('obj6/DataVariant_Data_Variant_JSONSerialization.cpp.obj')
    dll = Path(cmp.DLL['new'])
    image = winregistrations.pd.load(dll)[0]
    imports = winsymbols.pe_symbols(dll,image)[0]
    inventory = wincoverage.inventory()
    targets = {n:imports[n][0] for n in ('__imp_memmove','__imp_realloc','__imp_free','__ImageBase')}
    targets['??2@YAPEAX_K@Z'] = 0x990900
    literals = cmp2.lits(path)
    found = {}
    for n,c,rs,_ in cmp.objfuncs(path)[1]:
        for prefix,a in METHODS.items():
            if n.startswith(prefix) and '@rapidjson@@' in n:
                assert a not in found
                found[a] = n,c,rs
                targets[n] = a
    assert set(found)==set(METHODS.values())
    arrays = set()
    total = fields = 0
    for a,(n,c,rs) in found.items():
        size = inventory[a][-1]
        result = wincoverage.check_body(image,a,size,a+size,n,c,rs,literals,targets,None)
        assert result[0]=='match',(hex(a),result)
        arrays.update(symbol for _,_,symbol,_,_ in rs if symbol.startswith('?') and symbol in literals)
        total += size
        fields += len(rs)
    assert sorted(len(literals[n]) for n in arrays)==[16,40,174,200,256,696]
    print('JSON writer',len(found),'functions,',total,'bytes,',fields,'address fields,',
          sum(len(literals[n]) for n in arrays),'bytes of constant arrays')


if __name__=='__main__':
    check()
