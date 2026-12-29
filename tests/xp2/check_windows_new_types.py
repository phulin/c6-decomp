"""Link the nine manually reconstructed methods using reviewed XP2 addresses."""
from pathlib import Path
import struct
import sys

import cmp
import winregistrations as reg
from winreplay import bind

# These are independent inputs to the comparison. Never recover a missing
# displacement by reading the operand we are testing.
TARGETS = {
    '?Unsubscribe@Handle@': 0x6029c0,
    '??1Handle@': 0x6029a0,
    '??1SimpleRequirement@': 0x933d20,
    '?edit@?$FAutoVariable@VCombatModifiers@': 0x72a920,
    '??_7ArgumentProcessor@': 0xaa39e0,
    '??4?$shared_ptr@VIModifierObject@': 0x6d8de0,
    '?GetBooleanValue@ArgumentProcessor@': 0x950900,
    '?GetGreatPersonClassDefinitions@': 0x7d0d40,
    '??$GetDefinitionIndex@V?$DefinitionCollectionWithTypeIndex@VGreatPersonClass@': 0x487e90,
    '?ms_pkCurrentGame@': 0xb8aa68,
    '?EnsureRing@?$ProtoSignal@': 0x620660,
    '?AddBefore@SignalLink@': 0x2208e0,
    '??0Handle@': 0x602990,
    '??4Handle@': 0x602960,
    '?id@?1??GetInterfaceTypeId@IPlayerInterface@': 0xa9a4f8,
    '?SetState@SimpleRequirement@': 0x9755e0,
}


def check():
    sizes={}
    obj = Path('obj6/_unit_all.cpp.obj')
    dll = Path(cmp.DLL['new'])
    img = reg.pd.load(dll)[0]
    catalog = reg.collect(dll,obj)
    effect = 'EFFECT_ADJUST_UNIT_NO_BARB_XP_LIMIT'
    requirement = 'REQUIREMENT_PLAYER_HAS_GREAT_PERSON_CLASS'
    slots = {(m.label,m.slot): m for m in catalog.methods if m.role=='instance'}
    targets = dict(TARGETS)
    targets['??_7PlayerHasGreatPersonClass@'] = catalog.entries[requirement].instance
    for text in (b'NoLimit',b'GreatPersonClass'):
        literal=b'\0'+text+b'\0'
        assert img.count(literal)==1
        targets[text.decode()+'?$AA@'] = img.index(literal)+1
    # Each callback's _Do_call takes the stored this pointer and tail-calls
    # the same OnUnitChanged implementation. Confirm all four addresses.
    callbacks = iter([0xab8c88,0xab8cb8,0xab8ce8,0xab8d18])
    for p in range(0xab8c88,0xab8d48,48):
        call = struct.unpack_from('<Q',img,p+16)[0]-0x180000000
        assert img[call:call+8]==bytes.fromhex('488b12488b4908e9')
        assert call+12+struct.unpack_from('<i',img,call+8)[0]==0x96d4f0
    # The deleting destructor in slot 0 calls the class destructor.
    delete = slots[requirement,0].target
    assert img[delete+15]==0xe8
    assert delete+20+struct.unpack_from('<i',img,delete+16)[0]==0x931c80
    methods = {slots[label,i].symbol:slots[label,i].target
               for label,indices in ((effect,(0,12,13)),(requirement,(21,22))) for i in indices}
    getters = {effect:0x7f6420,requirement:0x7fde90}
    for label, address in getters.items():
        assert any(m.label==label and m.role=='factory' and m.target==address and
                   m.symbol.startswith('?GetTypeName@') for m in catalog.methods)
    seen = set()
    total = fields = 0
    for n,c,rs,_ in cmp.objfuncs(obj)[1]:
        if n.startswith('??1PlayerHasGreatPersonClass@'):
            a=0x931c80
        elif n.startswith('?OnUnitChanged@PlayerHasGreatPersonClass@'):
            a=0x96d4f0
        elif n.startswith(('?GetTypeName@PlayerHasGreatPersonClass@','?GetTypeName@AdjustUnitNoBarbXPLimit@')):
            label = requirement if 'PlayerHasGreatPersonClass' in n else effect
            a = getters[label]
            text = label.encode()+bytes(1)
            assert img.count(text)==1
            assert len(rs)==1 and rs[0][2].startswith('??_C@')
            targets[rs[0][2]]=img.index(text)
        elif n in methods:
            a=methods[n]
        else:
            continue
        values = {}
        for _,_,t,*_ in rs:
            if t.startswith('??_7?$_Func_impl@V<lambda_'):
                values[t]=next(callbacks)
            else:
                values[t],=[b for k,b in targets.items() if t.startswith(k) or
                            (t.startswith('??_C@') and t.endswith(k))]
        actual=bind(c,rs,a,None,values)
        assert actual==img[a:a+len(c)],(n,hex(a))
        assert a not in seen
        seen.add(a)
        sizes[a]=(len(c),len(rs))
        total+=len(c)
        fields+=len(rs)
    assert len(seen)==9 and next(callbacks,None) is None
    print('Compared',len(seen),'methods,',total,'bytes including',fields,'address fields.')
    return sizes


if __name__=='__main__':
    check()
