"""Locate simulator classes that correspond to native class method records.

This is an indexer only: it never edits C++ files.  Each result points just
before the closing brace of an existing class definition.
"""
from collections import Counter
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
_RAW = re.compile(r'(?:u8|u|U|L)?R"([^ ()\\\t\r\n]{0,16})\(')


def _rows(path):
    with path.open(newline="") as f:
        yield from csv.DictReader(f, delimiter="\t")


def _mask(text):
    """Replace comments and literals by spaces, preserving offsets/newlines."""
    out = list(text)
    n, i = len(text), 0
    def blank(a, b):
        for k in range(a, b):
            if out[k] not in "\r\n":
                out[k] = " "
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            blank(i, j); i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            blank(i, j); i = j
        else:
            # C++ raw string, including custom delimiters.
            m = _RAW.match(text, i)
            if m:
                endmark = ")" + m.group(1) + '"'
                j = text.find(endmark, m.end())
                j = n if j < 0 else j + len(endmark)
                blank(i, j); i = j
            elif text[i] in "\"'":
                quote, j = text[i], i + 1
                while j < n:
                    if text[j] == "\\": j += 2
                    elif text[j] == quote:
                        j += 1; break
                    else: j += 1
                blank(i, min(j, n)); i = min(j, n)
            else:
                i += 1
    return "".join(out)


def _pairs(mask):
    stack, result = [], {}
    for i, c in enumerate(mask):
        if c == "{": stack.append(i)
        elif c == "}" and stack:
            result[stack.pop()] = i
    return result


def _classes(text, rel):
    mask = _mask(text)
    close_for = _pairs(mask)
    # Namespace blocks and class blocks provide lexical qualification.
    namespaces = []
    for m in re.finditer(r"\bnamespace\s+([A-Za-z_]\w*(?:\s*::\s*[A-Za-z_]\w*)*)?\s*\{", mask):
        op = mask.find("{", m.start(), m.end())
        cl = close_for.get(op)
        if cl is not None:
            name = (m.group(1) or "").replace(" ", "").split("::") if m.group(1) else []
            namespaces.append((op, cl, name))
    found = []
    pat = re.compile(r"(?<!\benum )\b(class|struct)\s+([A-Za-z_]\w*)\b")
    for m in pat.finditer(mask):
        # Skip forward declarations; scan through bases/attributes to body.
        j, paren, angle, bracket = m.end(), 0, 0, 0
        while j < len(mask):
            c = mask[j]
            if c == "(" : paren += 1
            elif c == ")" and paren: paren -= 1
            elif c == "<": angle += 1
            elif c == ">" and angle: angle -= 1
            elif c == "[": bracket += 1
            elif c == "]" and bracket: bracket -= 1
            elif not (paren or angle or bracket) and c in "{;": break
            j += 1
        if j == len(mask) or mask[j] != "{":
            continue
        end = close_for.get(j)
        if end is None: continue
        parents = [(a, b, nm) for a, b, nm in namespaces if a < m.start() < b]
        qualified = [part for _, _, names in sorted(parents) for part in names]
        enclosing = [(a, b, name) for a, b, name in found if a < m.start() < b]
        qualified += [x[2] for x in sorted(enclosing)]
        qualified.append(m.group(2))
        found.append((j, end, m.group(2)))
        yield "::".join(qualified), rel, end


def _owner(implementation):
    # Qualified method names may carry arguments after the final method name.
    match = re.match(r"(.+)::(?:~?[A-Za-z_]\w*|operator[^ (]+)(?:\s*\(|$)", implementation)
    return match.group(1) if match else None


def locate(root, *, details=False):
    """Return native qualified owner -> (relative path, insertion byte offset).

    Only exact RVA joins between target/classes/methods.tsv and docs/functions
    are used. Ambiguous class definitions or RVA joins are omitted.
    """
    root = Path(root)
    methods = {}
    for row in _rows(root / "target/classes/methods.tsv"):
        if row["rva"]:
            methods.setdefault(int(row["rva"], 16), []).append(row["owner"])
    impls = {}
    for path in sorted((root / "docs/functions").glob("*.tsv")):
        for row in _rows(path):
            try: rva = int(row["rva"], 16)
            except (ValueError, KeyError): continue
            impls.setdefault(rva, set()).add(_owner(row.get("implementation", "")))
    # Candidate native owners must be anchored to a single original owner
    # through the same RVA; repeated modules are naturally folded here.
    anchors = {}
    for rva, old in methods.items():
        actual = {x for x in impls.get(rva, ()) if x}
        if len(old) == 1 and len(actual) == 1:
            anchors.setdefault(old[0], []).append(next(iter(actual)))
    definitions = {}
    for folder, suffix in ((root / "include/c6", ".hpp"), (root / "src", ".cpp")):
        for path in sorted(folder.glob("*" + suffix)):
            rel = path.relative_to(root).as_posix()
            text = path.read_text(errors="replace")
            for name, file, close in _classes(text, rel):
                definitions.setdefault(name, []).append((file, close))
    result = {}
    for owner, actual_owners in anchors.items():
        # Explicit project-level homes for native instances split across adapters.
        primary = {
            "GameCore::Game::Instance": "c6::Game",
            "GameCore::City::Instance": "c6::found_city::Record",
            "GameCore::Unit::Instance": "c6::initialization::StartingUnit",
            "GameCore::Map::Instance": "c6::map::Instance",
            "GameCore::Player::Instance": "c6::initialization::Player",
            "GameCore::Boost::Manager": "c6::research::BoostManager",
            "GameEffects::GameEventHandler": "c6::modifiers::GameEventHandler",
            "GameCore::Reporting::Notification::Instance": "c6::Notification",
        }
        votes = Counter(actual_owners)
        actual_owner, weight = votes.most_common(1)[0]
        if owner in primary and details:
            actual_owner = primary[owner]
        elif len(votes) > 1 and (not details or weight < 3 or weight * 2 <= len(actual_owners)):
            continue
        hits = definitions.get(actual_owner, ())
        if details and actual_owner == "c6::Game":
            hits = [hit for hit in hits if hit[0] == "include/c6/game.hpp"]
        if len(hits) == 1:
            result[owner] = (*hits[0], actual_owner) if details else hits[0]
    return result


if __name__ == "__main__":
    for owner, (path, offset) in sorted(locate(ROOT).items()):
        print(f"{owner}\t{path}\t{offset}")
