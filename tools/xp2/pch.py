"""Build the VS2015 precompiled header from common engine headers."""
from pathlib import Path
import os

import run
import winunits


def main():
    run.LIM = 1500
    stamp = Path('_pch0.hash')
    header = Path('_pch0.hpp')
    header.write_text(
        '#include "CivTech/SDKSources/HavokScript/source/lua.h"\n'
        '#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"\n'
        '#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"\n'
        '#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"\n'
    )
    digest = winunits.dh([str(header)])
    if (stamp.is_file() and stamp.read_text() == digest
            and Path('_pch0.pch').is_file() and Path('_pch0.obj').is_file()):
        print('current')
        return

    stamp.unlink(missing_ok=True)
    source = Path('_pch0.cpp')
    source.write_text('#include "_pch0.hpp"\n')
    flags = ['/Yc_pch0.hpp', '/Fp' + run.w(os.path.join(run.R, '_pch0.pch'))]
    _, status, log, _ = run.run(source.name, str(Path('_pch0.obj').resolve()), flags)
    if status != 0:
        raise SystemExit(log[-3000:] + '\nSee _pch0.obj.log')
    stamp.write_text(digest)


if __name__ == '__main__':
    main()
