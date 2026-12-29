"""Write the XP2 methods compared byte for byte with reviewed link targets."""
from pathlib import Path
import sys

import check_windows_new_types as gameplay
import check_windows_json as json
import winreviewed
from winreview import save, read


def check():
    seen=gameplay.check()
    conversions=json.check()
    assert not seen.keys() & conversions.keys()
    seen.update(conversions)
    assert (len(seen),sum(x for x,y in seen.values()),sum(y for x,y in seen.values()))==(27,2951,67)
    methods={}
    for cls,kind,source,items in [
        ('AdjustUnitNoBarbXPLimit','Effects','XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitIgnoreRangedVsDistrictPenalty.cpp',[(0x8f3a40,'Initialize'),(0x8f4100,'Apply'),(0x8f49f0,'Remove'),(0x7f6420,'GetTypeName')]),
        ('PlayerHasGreatPersonClass','Requirements','Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasGreatPerson.cpp',[(0x7efbe0,'OnInitialize'),(0x7f01b0,'Test'),(0x96d4f0,'OnUnitChanged'),(0x931c80,'~PlayerHasGreatPersonClass'),(0x7fde90,'GetTypeName')])]:
        for a,member in items:
            methods[a]=(f'GameEffects::{kind}::{cls}::{member}',f'src/Civ6/Src/GameCore/{source}')
    for key,a in json.METHODS.items():
        member={'SignedWriter':'WriteInt64 closure','AddChunk':'Pool::AddChunk','Allocate':'Pool::Allocate'}.get(key,key)
        methods[a]=('Data::VariantJSON::'+member,'src/CivTech/Libs/DataVariant/Data_Variant_JSONSerialization.cpp')
    out=Path('matches/current-report')
    seen.update(winreviewed.check())
    names={int(a,16):n for a,n,*_ in read(out,'source-audit.csv')}
    for a,(src,key) in winreviewed.METHODS.items():
        label=names[a]
        if a == 0x9a9480:
            label='Data::VariantJSON::ToJSON(TypedVariantVector)'
        methods[a]=(label,winreviewed.source_path(src))
    assert seen.keys()==methods.keys()
    assert len(seen)==39
    rows=[]
    for a,(n,src) in sorted(methods.items()):
        note='shared with factory' if n.endswith('GetTypeName') else 'shared callback' if a==0x96d4f0 else ''
        assert Path(src).is_file() and hex(a) in Path(src).read_text()
        rows.append([hex(a),n,src,*seen[a],'all bytes match',note])
    save(out,'reconstructed.csv',['2024 RVA','C++ name','Source','Bytes','Address fields','Compared with XP2 2024','Notes'],rows)

if __name__=='__main__':
    check()
