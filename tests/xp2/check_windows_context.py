"""Compare all six XP2 context lifetime functions, including their address fields."""
from pathlib import Path
import sys

import cmp
import winevidence
import winreviewed


def check():
    paths = [Path('obj6') / (name + '.cpp.obj') for name in
             ('Export_Context','Host_Windows_Exports_Context')]
    funcs, literals = winevidence.definitions(paths)
    image = winevidence.reg.pd.load(cmp.DLL['new'])[0]
    methods, _ = winreviewed.context_methods(image,funcs,literals)
    bodies = [next(iter(funcs[n])) for n in methods]
    total = sum(len(code) for code,rs in bodies)
    fields = sum(len(rs) for code,rs in bodies)
    assert len(methods)==6 and total==1010
    print('Context lifetime',len(methods),'methods,',total,'bytes,',fields,'address fields')


if __name__ == '__main__':
    check()
