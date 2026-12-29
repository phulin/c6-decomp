"""Index type declarations for the VS2015 include retries."""
import re
from pathlib import Path
DEF={}
for p in [*Path('src').rglob('*.h'),*Path('src').rglob('*.hpp')]:
    ns=''
    for l in p.read_text(errors='replace').split('\n'):
        m=re.match(r'namespace ([\w:]+) \{$',l)
        if m:ns=m[1];continue
        m=re.match(r'(?:struct|class) (?:alignas\(\d+\) )?(\w+)[^;{]*\{',l)
        if m:DEF.setdefault((ns+'::'+m[1]).lstrip(':'),str(p.relative_to(p.parts[0])))
