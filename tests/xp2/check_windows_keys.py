"""Check the 2024 key initializers independently of the symbol database."""
from pathlib import Path
import re
import sys

import cmp
import cmp2
import winregistrations
import winreplay
import winreview
import winsymbols


def check():
    image = winregistrations.pd.load(cmp.DLL['new'])[0]
    areas = ('Game', 'Map', 'Player')
    targets = {
        '?DefaultKeyCreator@VariantManager@Data@@SAIPEBD@Z': 0x9a3740,
        '?snprintf@Platform@@YAHPEAD_KPEBDZZ': 0x9913d0,
        '?Key_Players@Player@Configuration@GameCore@@3U?$VariantKeyPairArray@$0EA@$0EA@@Data@@A': 0xb8c500,
    }
    # Predict the output locations from the reviewed start of the Game
    # block and the array's 64 (key, name[64]) pairs, in declaration order.
    headers = [Path(f'src/Civ6/Src/GameCore/Interfaces/GameCore_ConfigurationKeys_{area}.h')
               for area in areas]
    source = ''.join(h.read_text() for h in headers)
    address = 0xb8c400
    for line in source.splitlines():
        if line.startswith('namespace GameCore::Configuration::'):
            area = line.split('::')[-1].split()[0]
        if 'Key_Players(64,' in line:
            assert address == 0xb8c4f8
            address = 0xb8c500 + 64*68
        decl = re.match(r'Data::VariantKey (Key_\w+) = ',line)
        if decl:
            targets[f'?{decl[1]}@{area}@Configuration@GameCore@@3IA'] = address
            address += 4
    # The order of code in .text is independent of the data layout.
    entries = {int(a,16):int(size) for a,_,_,_,size in
               winreview.read(Path('matches/current-report'),'mapping.csv')
               if 0x1600 <= int(a,16) < 0x2500}
    seen = set()
    for owner in areas:
        obj = Path(f'obj6/Configuration_{owner}.cpp.obj')
        pool = cmp2.lits(obj)
        for n,c,rs,_ in cmp.objfuncs(obj)[1]:
            if not n.startswith('??__EKey_'):
                continue
            assert f'@{owner}@Configuration@' in n
            hits = []
            for a,size in entries.items():
                if len(c)!=size:
                    continue
                bound = dict(targets)
                for field in rs:
                    op = winsymbols.decode(image,a,c,field,None)
                    if op.name in pool:
                        if not image.startswith(pool[op.name],op.address):
                            break
                        bound[op.name] = op.address
                else:
                    if winreplay.bind(c,rs,a,None,bound)==image[a:a+size]:
                        hits.append(a)
            assert len(hits)==1 and hits[0] not in seen, (n,hits)
            seen.add(hits[0])
    assert len(seen)==102 and 0x2220 in seen
    print('Checked 101 scalar configuration keys and the 64-player array,',
          sum(entries[a] for a in seen),'bytes.')


if __name__ == '__main__':
    check()
