"""Reproduce the XP2 scalar setter overloads with the reviewed helper addresses."""
from pathlib import Path
import sys

import cmp
import winregistrations
import winreplay


SCALARS = ('H', 'I', 'M', '_J', '_K', '_N')
SETTERS = {
    'TypedVariantMap': dict(zip(SCALARS, (0x99fee0, 0x9a0000, 0x9a0120, 0x9a0b20, 0x9a0c40, 0x9a0d30))),
    'TypedVariantVectorMap': {
        **dict(zip(SCALARS, (0x9a64f0, 0x9a6640, 0x9a6790, 0x9a72d0, 0x9a7430, 0x9a7590))),
        '$$QEAV32@': 0x9a6260,
        'AEBV32@': 0x9a63a0,
    },
}
HELPERS = {
    '??0TypedVariant@Data@@QEAA@$$QEAV01@@Z': 0x9a1220,
    '??0TypedVariant@Data@@QEAA@AEBV01@@Z': 0x9a1250,
    '??1TypedVariant@Data@@QEAA@XZ': 0x9a1270,
    '??4TypedVariant@Data@@QEAAAEAV01@$$QEAV01@@Z': 0x9a12f0,
    '??4TypedVariant@Data@@QEAAAEAV01@AEBV01@@Z': 0x9a1310,
    '?Copy@TypedVariant@Data@@QEAAXAEBV12@PEAVTypedVariantManager@2@@Z': 0x9a1320,
    '?DestroySelf@TypedVariant@Data@@QEAAXPEAVVariantManager@2@@Z': 0x9a1560,
    '?DoInsertValue@?$vector@UKeyedTypedVariant@Data@@Vallocator@eastl@@@eastl@@'
    'IEAAXPEAUKeyedTypedVariant@Data@@$$QEAU34@@Z': 0x9a5bb0,
    '?DoInsertValue@?$rbtree@IU?$pair@$$CBIVTypedVariant@Data@@@eastl@@U?$less@I@2@Vallocator@2@'
    'U?$use_first@U?$pair@$$CBIVTypedVariant@Data@@@eastl@@@2@$00$00@eastl@@IEAA?AU?$pair@'
    'U?$rbtree_iterator@U?$pair@$$CBIVTypedVariant@Data@@@eastl@@PEAU12@AEAU12@@eastl@@_N@2@'
    'AEBU?$pair@$$CBIVTypedVariant@Data@@@2@U?$integral_constant@_N$00@2@@Z': 0x99f140,
}


def check():
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    seen = {}
    for cls, methods in SETTERS.items():
        obj = 'obj6/Host_Windows_Data_' + cls + '.cpp.obj'
        funcs = cmp.objfuncs(obj)[1]
        for suffix, a in methods.items():
            name = f'?SetVariant@{cls}@Data@@UEAAPEAVTypedVariant@2@I{suffix}@Z'
            (code, rs), = [(c, r) for n, c, r, _ in funcs if n == name]
            linked = winreplay.bind(code, rs, a, None, HELPERS)
            assert linked == image[a:a+len(code)], (hex(a), name)
            assert image[a+len(code):(a+len(code)+15)&~15].strip(b'\xcc') == b''
            seen[a] = len(code), len(rs)
    assert len(seen) == 14
    print('Checked', len(seen), 'setters,', sum(c for c, _ in seen.values()),
          'bytes including', sum(r for _, r in seen.values()), 'address fields.')
    return seen


if __name__ == '__main__':
    check()
