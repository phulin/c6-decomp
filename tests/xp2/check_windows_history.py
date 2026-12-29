"""Check the history registration chain and the six reconstructed setup methods."""
from pathlib import Path
import sys

import cmp
import cmp2
import wincoverage
import winregistrations
from winreview import read


# Setup, event subscription, definition collection, lookup. The lookup is
# shared by several types whose collections have identical implementations.
SETUP = {
    'DistrictConstructedMomentDispatcher': (0x2192a0,0x21c510,'District',0x7d08e0,0x1aeec0),
    'GovernmentEnactedMomentDispatcher': (0x218230,0x21c5f0,'GovernmentTier',0x7d0c20,None),
    'ImprovementConstructedMomentDispatcher': (0x216c80,0x21c6c0,'Improvement',0x7d0ee0,0x1aeec0),
    'ProjectCompletedMomentDispatcher': (0x21a980,0x21c220,'Project',0x7d13a0,0x1aeec0),
    'RouteChangedDispatched': (0x216920,0x21bfa0,'Route',0x7d1760,0x2209a0),
    'UnitPromotedMomentDispatcher': (0x216680,0x21cad0,'Unit',0x7d1b00,0x678d0),
}


def check():
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    path = Path('obj6/Game_History_MomentHandlers.cpp.obj')
    funcs = {n:(c,rs) for n,c,rs,_ in cmp.objfuncs(path)[1]}
    literals = cmp2.lits(path)
    mapping = wincoverage.inventory()
    total = fields = 0
    for cls,(a,listen,kind,getter,find) in SETUP.items():
        name = f'?Initialize@{cls}@History@Game@GameCore@@UEAA_NXZ'
        c,rs = funcs[name]
        addresses = {
            '?MakeHash@Utilities@GameCore@@': 0x606270,
            '?ms_pkCurrentGame@Globals@Context@GameCore@@': 0xb8aa68,
            f'?Get{kind}Definitions@Definitions@GameCore@@': getter,
            f'?Find@?$DefinitionCollectionWithTypeIndex@V{kind}@Definition@': find,
            '??$Listen@U?$Signal@': listen,
        }
        targets = {}
        for _,_,n,_,_ in rs:
            if n not in literals:
                targets[n], = [v for key,v in addresses.items() if v and n.startswith(key)]
        assert mapping[a][-1]==len(c)
        status,reason = wincoverage.check_body(image,a,len(c),a+len(c),name,c,rs,literals,targets,None)
        assert status=='match', (cls,status,reason)
        total += len(c)
        fields += len(rs)
    print('History setup',len(SETUP),'methods,',total,'bytes,',fields,'address fields')


def check_report():
    rows = {int(row[0],16):row for row in read(wincoverage.REPORT,'coverage.csv')}
    names = set()
    for a in range(0x2dd0,0x3040,16):
        row = rows[a]
        assert row[1]=='match' and row[6].startswith('??__Eautoreg'),row
        names.add(row[6].split('@')[0][12:])
    registrations = set()
    for a in range(0x21cc80,0x21e000,128):
        row = rows[a]
        assert row[1]=='match' and row[6].startswith('??$Register@V'),row
        registrations.add(row[6].split('@')[1][1:])
    assert names == registrations and len(names)==39 and SETUP.keys() <= names
    print('39 startup jumps and 39 historic moment registrations verified')


if __name__ == '__main__':
    check()
    check_report()
