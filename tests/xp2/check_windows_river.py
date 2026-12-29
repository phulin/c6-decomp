"""Check all four directional river operations against their gameplay callees."""
from pathlib import Path
import sys

import cmp
import winbindings
import wincoverage
import winregistrations

METHODS = {'AddRiverEdge':0x72c660, 'RemoveRiverEdge':0x7307d0,
           'GetRiverEdgeIndex':0x72e480, 'GetRiverIDAtEdge':0x72e600}


def check():
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    inventory = wincoverage.inventory()
    funcs = {n:(c,rs) for n,c,rs,_ in cmp.objfuncs('obj6/XP2_Map_River_Manager.cpp.obj')[1]}
    targets = winbindings.adjacent_plot_index(image,funcs)
    assert set(targets.values()) == {0x60d810}
    targets.update({
        '?Get@Map@GameCore@@YAAEBVInstance@12@XZ':0x526c0,
        '?InsertRiverEdge@Manager@River@Map@GameCore@@QEAAXHHHH@Z':0x72f3e0,
        '?RemoveRiverEdge@Manager@River@Map@GameCore@@QEAAXHHH@Z':0x730650,
        '?GetRiverEdgeIndex@Instance@River@Map@GameCore@@QEBAHHH@Z':0x72e3f0,
        '?GetRiverIDs@RiverDataModel@River@Map@GameCore@@UEBAAEBV?$vector@HVallocator@eastl@@@eastl@@H@Z':0x72e720,
        '?IsPlotInRiver@Instance@River@Map@GameCore@@QEBA_NH@Z':0x72f7c0,
    })
    size = fields = 0
    for method,a in METHODS.items():
        n, = [n for n in funcs if n.startswith('?'+method+'@') and 'DirectionTypes' in n]
        code,rs = funcs[n]
        length = inventory[a][-1]
        assert sum(targets[r[2]]==0x60d810 for r in rs)==1
        result = wincoverage.check_body(image,a,length,a+length,n,code,rs,{},targets,None)
        assert result[0]=='match', (hex(a),result)
        size += length
        fields += len(rs)
    print('River operations',len(METHODS),'functions,',size,'bytes,',fields,'address fields')


if __name__=='__main__':
    check()
