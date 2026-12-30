"""Verify the current XP2 scalar and UTF-8 JSON conversions and shared allocation code."""
from pathlib import Path
import sys
import struct

import cmp
import winregistrations
from winreplay import bind

# Reviewed in the startup initializer for Data::c_VariantSerializers.
METHODS = {
    'ReadBool':0x9a8790, 'WriteBool':0x9a8470,
    'ReadInt32':0x9a86d0, 'WriteInt32':0x9a8420,
    'ReadUInt32':0x9a8500, 'WriteUInt32':0x9a8660,
    'ReadInt64':0x9a8800, 'WriteInt64':0x9a8580,
    'ReadUInt64':0x9a8770, 'WriteUInt64':0x9a86f0,
    'ReadFloat':0x9a85b0, 'WriteFloat':0x9a8620,
    'SignedWriter':0x9a8930,
    'ReadUTF8':0x9a8520, 'WriteUTF8':0x9a87b0,
    'SetString':0x6153e0, 'Allocate':0x614db0, 'AddChunk':0x614520,
}


def check():
    sizes={}
    image,_,_=winregistrations.pd.load(cmp.DLL['new'])
    obj='obj6/DataVariant_Data_Variant_JSONSerialization.cpp.obj'
    rows=cmp.objfuncs(obj)[1]
    found={}
    for n,c,rs,_ in rows:
        if n.startswith('??R<lambda_') and 'JSONResult@Data@@' in n and 'JSONOptions@' in n:
            name='SignedWriter'
        elif n.startswith('?<lambda_invoker_cdecl>@') and 'JSONResult@Data@@' in n and 'JSONOptions@' in n:
            name='WriteInt64'
        elif '@VariantJSON@Data@@' in n:
            name=n[1:].split('@')[0]
        else:
            continue
        if name in METHODS:
            assert name not in found
            found[name]=n,c,rs
    assert found.keys()==METHODS.keys()
    targets={'__real@43f0000000000000':0xa1f4b0,'??BTypedVariant@Data@@QEBAMXZ':0x113910,
             '?Set@ArrayVariant@Data@@QEAAXPEBDI@Z':0x5fd870,
             '??2@YAPEAX_K@Z':0x990900, '__imp_malloc':0x9b7670,
             'memcpy':0x9b0f94, '??_C@_00CNPNBAHC@?$AA@':0x9bf4e0}
    assert image[0x9bf4e0] == 0
    for method in ('SignedWriter','SetString','Allocate','AddChunk'):
        targets[found[method][0]]=METHODS[method]
    assert struct.unpack_from('<d',image,0xa1f4b0)[0]==2.0**64
    total=fields=0
    for method,a in METHODS.items():
        n,c,rs=found[method]
        if method.startswith(('Read','Write')):
            # LEA of each actual callback in the startup routine.
            assert any(image[p:p+2] in (b'\x48\x8d',b'\x4c\x8d') and image[p+2]&0xc7==5
                       and p+7+struct.unpack_from('<i',image,p+3)[0]==a for p in range(0x9200,0x9970)),method
        assert bind(c,rs,a,None,targets)==image[a:a+len(c)],(method,hex(a))
        sizes[a]=(len(c),len(rs))
        total+=len(c)
        fields+=len(rs)
    print('Checked',len(found),'JSON bodies,',total,'bytes including',fields,'address fields.')
    return sizes


if __name__=='__main__':
    check()
