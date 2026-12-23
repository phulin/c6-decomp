"""Refine String declarations whose template arguments collapse in the XP2 index."""

import re


# String_Encoding.h lines 18-22. Only instantiate the four CharacterType
# typedefs seen in the complete records. UTF32 lacks a corresponding DIE.
_CHARACTERS = {"ASCII": "char", "UTF8": "char", "UTF16": "char16", "WIDE_CHAR": "wchar_t"}
_ENCODING = "template<String::Encoding TEncoding>"


def _traits(record, problems):
    lines = [_ENCODING + " struct EncodingTraits;"]
    for instance in record["instances"]:
        encoding = instance.removeprefix("String::EncodingTraits<String::").removesuffix(">")
        if encoding not in _CHARACTERS:
            problems.append(dict(name=instance, reason="unknown EncodingTraits specialization"))
            continue
        lines.append(f"template<> struct EncodingTraits<String::{encoding}> {{\n"
                     f"    using CharacterType = {_CHARACTERS[encoding]};\n}};")
    record.update(kind="forward", decl="\n".join(lines))


def _base(instances):
    # XP2 String_Base.h:33 provides CharType. Civ6 VA 0x3862693
    # registers "m_sz" (0x463af3b) at offset 0 via Reflection::Field
    # <String::Base<ASCII>, Types::ptr64<const char>> (0x38627d0).
    # XP2 0x2d47bb0 converts that ptr64, and 0x2c729f0 constructs
    # the base from the inline buffer before writing length at +8.
    char = "typename String::EncodingTraits<TEncoding>::CharacterType"
    storage = "Types::ptr64<const CharType>"
    members = [
        dict(kind="typedef", name="CharType", type=char, access="public", decl=f"using CharType = {char};"),
        # Host UTF8 EmptyString (0x53d2910) points at Terminator (0x468f908).
        # XP2 NameUnit::CanStart loads that exported pointer at 0x2d938c1.
        dict(kind="static", name="EmptyString", type="const CharType * const", access="public",
             decl="static const CharType * const EmptyString;"),
        dict(kind="static", name="Terminator", type="const CharType", access="protected",
             decl="static const CharType Terminator;"),
        dict(kind="field", name="m_sz", type=storage, access="protected", offset=0, decl=storage + " m_sz;"),
    ]
    # ASCII host exports at 0x3c77874, 0x3c77880, 0x3c77884,
    # 0x3c774f8 and 0x3c774fc. Both accessors load m_sz directly.
    for name, decl in (
        ("Base", "Base();"), ("Base", "Base(const CharType *);"), ("~Base", "~Base();"),
        ("operator const CharType *", "operator const CharType *() const;"),
        ("c_str", "const CharType * c_str() const;"),
    ):
        members.append(dict(kind="method", name=name,
                            type="void" if name in ("Base", "~Base") else "const CharType *",
                            decl=decl, access="public"))
    members.append(dict(kind="method", name="IsEmpty", type="bool", access="public",
                        decl="bool IsEmpty() const;"))
    # XP2 0x20f1f7b tail-calls the ASCII overload. The host exports
    # both byte encodings at 0x3c77528 (ASCII) and 0x3c77d12 (UTF8).
    members.append(dict(kind="method", name="Equals", type="bool", access="public",
                        decl="bool Equals(const CharType * text) const;"))
    # Civ6 VA 0x3c775e8 (ASCII) and 0x3c77dd2 (UTF8) both tail-call
    # Platform::strcmp, returning 1 for a null argument.
    members.append(dict(kind="method", name="Compare", type="int", access="public",
                        decl="int Compare(const CharType * text) const;"))
    # XP2 0x28ea934 calls the wide host overload at Civ6 VA 0x3c7799e.
    members.append(dict(kind="method", name="CompareNoCase", type="int", access="public",
                        decl="int CompareNoCase(const CharType * text) const;"))
    return dict(name="String::Base", short_name="Base", namespace="String", kind="class",
                template_decl=_ENCODING, instances=instances, members=members, bases=[], size=8)


def _method(owner, member):
    """Restore independent method parameters from the instantiated signatures."""
    name, _, tail = member["name"].partition("<")
    args = tail.removesuffix(">").strip()
    decl = member["decl"].replace(member["name"] + "(", name + "(", 1)
    if name in ("TranslateFrom", "TranslateTo", "Translate", "GetRequiredCharCount"):
        params = ["String::Encoding OtherEncoding"]
        if "," in args:
            if "String::Buffer<" in decl:
                params.append("unsigned int OtherSize")
                decl = re.sub(r"String::Buffer<[^>]+>", "String::Buffer<OtherSize, OtherEncoding>", decl)
            else:
                params.append("String::Encoding SourceEncoding")
        for value, param in zip(args.split(", "), params):
            decl = decl.replace(f"String::EncodingTraits<{value}>",
                                f"typename String::EncodingTraits<{param.split()[-1]}>")
        template = ", ".join(params)
    elif name == "AppendLiteral":
        # Buffer's linkage contains Lj (unsigned int), BasicT's Lm (size_t).
        template = ("unsigned int" if owner == "Buffer" else "size_t") + " Count"
        decl = decl.replace(f"[{args}]", "[Count]")
    elif name in ("Assign", "Append", "operator+="):
        # Buffer<260, WIDE_CHAR>::Assign<260> mangles the argument
        # as RKNS0_IXT_ELS1_4EEE. Its extent is independent of SIZE.
        if owner == "Buffer" or "String::Buffer<" in decl:
            template = "unsigned int OtherSize"
            arg = "String::Buffer<OtherSize, TEncoding>"
        else:
            template = "class OtherAlloc"
            arg = "String::BasicT<OtherAlloc, TEncoding>"
        decl = decl.split("(")[0] + f"(const {arg} & sRhs);"
    else:
        return
    member.update(name=name, decl=f"template<{template}>\n{decl}")


def refine(records: list[dict], incomplete: list[dict], problems: list[dict]) -> None:
    by_name = {r["name"]: r for r in records}
    for family in ("Base", "TempT"):
        name = "String::" + family
        instances = [r["name"] for r in incomplete if re.fullmatch(name + r"<String::\w+>", r["name"])]
        if not instances or name in by_name:
            continue
        if family == "Base":
            records.append(_base(instances))
            problems.append(dict(name=name, reason="partial host API, inferred access for CharType and m_sz"))
        else:
            records.append(dict(name=name, short_name=family, namespace="String", kind="forward",
                                decl=_ENCODING + " class TempT;", members=[], bases=[], instances=instances))

    if "String::EncodingTraits" in by_name:
        _traits(by_name["String::EncodingTraits"], problems)

    # The heap instances contribute methods absent from the complete
    # StaticTempAllocator class. Keep their original declaration RVAs.
    basic = by_name.get("String::BasicT")
    if basic:
        for r in incomplete:
            if not r["name"].startswith("String::BasicT<") or not r["name"].endswith(">"):
                continue
            for m in r["members"]:
                if m["kind"] == "method":
                    basic["members"].append(dict(m, decl=m["decl"].replace(r["name"], "BasicT")))

    for r in records:
        if r["name"] == "String::PaletteAllocator":
            # PaletteT's public constructor names TAlloc::BaseAllocator.
            for m in r["members"]:
                if m["name"] == "BaseAllocator":
                    m["access"] = "public"
        if r["name"] in ("String::Buffer", "String::BasicT", "String::Translator::Details::TranslatorHelper"):
            for m in r["members"]:
                if m["kind"] == "method" and "<" in m["name"]:
                    _method(r["short_name"], m)
