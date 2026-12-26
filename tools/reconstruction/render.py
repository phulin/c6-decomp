"""Render a native record in its enclosing namespace, using class_types declarators."""

import re
from textwrap import indent


def infer_access(records, problems):
    """Recover visible nested types where omitted DWARF access fell back to private.

    Friends can name private aliases too, so keep the original observation
    and a witness for each inference.
    """
    aliases = {r["name"] + "::" + m["name"]: (r["name"], m)
               for r in records for m in r["members"]
               if m["kind"] in ("typedef", "enum", "nested") and m["access"] == "private"}
    # Free functions and uses in method bodies are outside the signature scan.
    # InitializeHexGridData names Grid::DATA_T twice. Several unrelated
    # callers of GetData pass the DataTypes enumerator CITY_ID (zero).
    for name, witness in (
            ("Types::Vector::value_type",
             "std::back_insert_iterator in GameCore::AI::Diplomatic::TryBuildDeal 0x2067ec0"),
            ("Hex::DynamicHexGrid::DATA_T", "Hex::InitializeHexGridData"),
            ("GameCore::Player::Techs::InsertMode",
             "GameCore::Player::Operations::Manager::Process 0x2b581a6, 0x2b58c5f"),
            ("GameCore::Player::Culture::InsertMode",
             "GameCore::Player::Operations::Manager::Process 0x2b5847c, 0x2b58c39"),
            ("GameCore::Messages::CivicsCommand::CivicsCommandType",
             "GameCore::Cache::Player::Culture request methods 0x27ca9b5, 0x27caa2b, 0x27caaac, 0x27cad5a"),
            ("GameCore::Map::Improvement::Yields::YieldContributionsList",
             "GameCore::Unit::Operations::BuildImprovement::CanStart 0x2d972f0, contributions at line 175"),
            ("GameCore::Game::GreatPeople::RejectionEntry",
             "Serialization::operator<< 0x29cde50, Serialization::operator>> 0x29cde90"),
            ("GameCore::Game::GreatPeople::GuaranteeEntry",
             "Serialization::operator<< 0x29cded0, Serialization::operator>> 0x29cdf20"),
            ("GameCore::AI::Economic::SAVINGS_TYPE",
             "GameCore::AI::Diplomatic::ProcessActionResult calls Economic::Spend at 0x206980d"),
            ("GameCore::AI::Control::Contract::ContractProgress",
             "GameCore::AI::Control stream operators 0x2018d60, 0x2018d90"),
            ("GameCore::Barbarian::Instance::ClanPlayerStats",
             "Serialization::operator<< 0x2825230, Serialization::operator>> 0x28252e0"),
            ("GameCore::Game::Eras::PlayerScores",
             "Serialization::operator<< 0x2993570, Serialization::operator>> 0x29936b0"),
            ("GameCore::Map::Player::Visibility::Instance::Layer",
             "Visibility::operator<< 0x2bba950, Visibility::operator>> 0x2bba9c0"),
            ("GameCore::Game::Eras::PlayerChoices",
             "Serialization::operator<< 0x2993ae0, Serialization::operator>> 0x2993b40"),
            ("GameCore::Game::Eras::PlayerThresholds",
             "Serialization::operator<< 0x2993c70, Serialization::operator>> 0x2993cd0"),
            ("GameCore::Game::GreatPeople::TimelineEntry",
             "Serialization::operator<< 0x29cdd50, Serialization::operator>> 0x29cddc0"),
            ("GameCore::Emergency::Instance::DataTypes", "GameEffects::Objects::Emergency::GetCity 0x23eb3ee")):
        if entry := aliases.pop(name, None):
            owner, alias = entry
            problems.append(dict(name=owner, reason="inferred public " + alias["kind"] + " " + alias["name"],
                                 original_access=alias["access"], witness=witness))
            alias["access"] = "public"
    qualified = re.compile(r"\b\w+(?:::\w+)+")
    inner = re.compile(r"<[^<>]*>")
    for record in records:
        witness = record["name"]
        for member in record.get("bases", []) + list(record["members"]):
            if member.get("artificial") or member.get("kind") == "template":
                continue
            text = member["decl"]
            while "::" in text:
                for name in qualified.findall(text):
                    if name not in aliases:
                        continue
                    owner, alias = aliases[name]
                    if witness == owner or witness.startswith(owner + "::"):
                        continue
                    problems.append(dict(name=owner, reason="inferred public " + alias["kind"] + " " + alias["name"],
                                         original_access=alias["access"], witness=witness))
                    alias["access"] = "public"
                    del aliases[name]
                # Scan nested references first, then Container<...>::alias.
                text, count = inner.subn("", text)
                if not count:
                    break


def infer_factory_leaves(raw, records, archetypes, problems):
    """Infer final products from XP2 factory calls and shared ownership cleanup."""
    # The canonical template merges Create RVAs. Join the individual
    # instantiations to the GNU objdump groups in docs/templates/factories.
    # All 768 effect leaves with direct or elided Initialize also have direct
    # destructor jumps in __on_zero_shared (e.g. 0x25e1324). F25 calls
    # slot zero at 0x24f48d9 and 0x261f7a9 and destroys through +0x58
    # at 0x24f4b38 and 0x261f9f8. Keep both of those products open.
    # All 324 requirements, two sets and 59 collections have direct destructor
    # jumps (0x24507b4, 0x244d414, 0x243e834). CollectionFactory calls
    # Initialize through IModifierCollection (0x2456d1d), even on a final leaf.
    forms = {"EffectFactory": {"F17", "F20", "F21", "F22", "F23", "F24"},
             "RequirementFactory": {"F30", "F33"},
             "RequirementSetFactory": {"F41"},
             "CollectionFactory": {"F07"}}
    bases = {b["name"] for r in records for b in r.get("bases", [])}
    leaves = {r["name"]: r for r in records if r["name"] not in bases}
    for factory in raw:
        name = factory["name"]
        if not name.startswith("GameEffects::Factories::") or "<" not in name:
            continue
        family = name.partition("<")[0].split("::")[-1]
        if family not in forms:
            continue
        product = _arguments(name)[0]
        if product not in leaves:
            continue
        address = next((m.get("rva") for m in factory["members"] if m["name"] == "Create"), None)
        form = archetypes.get(address)
        if form in forms[family]:
            leaves[product]["final"] = True
            problems.append(dict(name=product, reason="inferred final factory product",
                                 witness=f"{family}::Create {address:#x} ({form})"))


def _arguments(name):
    """Split an extracted method template-id, respecting nested type arguments."""
    depth = 0
    args = []
    start = name.index("<") + 1
    for index in range(start, len(name)):
        char = name[index]
        if depth == 0 and char in ",>":
            args.append(name[start:index].strip())
            start = index + 1
        elif char in "<([":
            depth += 1
        elif char in ">)]":
            depth -= 1
    return args


def _argument_type(value):
    # DW_AT_name prints these aliases/defaults, whereas the parameter DIE
    # spells the corresponding concrete types out in full.
    if value in {"long", "unsigned long"}:
        return "long int" if value == "long" else "long unsigned int"
    if value == "String::BasicT<String::BasicStringAlloc, ASCII>":
        return "String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"
    for ns in ("std::__1::", "std::"):
        if value == ns + "basic_string<char>":
            return f"{ns}basic_string<char, {ns}char_traits<char>, {ns}allocator<char> >"
    return value


def _infer_method(record, group, problems):
    """Walk signatures from one source line together.

    A template argument can replace a type only at positions where every
    observed instantiation matches its corresponding argument. For example,
    this preserves a fixed int parameter even when T is sometimes int.
    """
    base = group[0]["name"].split("<")[0]
    # The XP2 allocator and map command wrappers have repeated parameters
    # named args, with both lvalue and rvalue reference instantiations.
    pack = (base == "construct" and record["name"].split("<")[0] == "GameEffects::Memory::Allocator")
    vector_pack = record["name"] == "Types::Vector" and base == "emplace_back"
    pack |= vector_pack
    pack |= record["name"] == "TrackedValue" and base in ("AddStep", "PushArguments") and any(
        p["name"] == "args" for m in group for p in m.get("params", ())
    )
    pack |= base == "Do" and any(
        sum(p["name"] == "args" for p in m.get("params", ())) > 1 for m in group
    )
    rows = []
    for member in group:
        name = member["name"]
        args = _arguments(name)
        decl = member["decl"].replace(name, base, 1)
        if record["name"] == "GameCore::Lua::MethodWrapper" and base == "BasicLuaMethod":
            # Match by position even when several method arguments coincide.
            types = [_argument_type(a) if _argument_type(a) in decl else a for a in args]
            returns_void = ", void (InstanceType::*" in decl
            result = "void" if returns_void else types[0]
            params = types if returns_void else types[1:]
            concrete = result + " (InstanceType::* func)(" + ", ".join(params) + ")"
            decl = decl.replace("*(InstanceType::*", "* (InstanceType::*")
            if concrete in decl:
                variables = [f"MethodT{i}" for i in range(len(args))]
                result = "void" if returns_void else variables.pop(0)
                decl = decl.replace(concrete, result + " (InstanceType::* func)(" + ", ".join(variables) + ")")
        if base == record["short_name"].split("<")[0]:
            decl = re.sub(r"^\w+ (?=" + re.escape(base) + r"\()", "", decl)
            if re.fullmatch("FastDelegate[0-9]+", base) and len(args) == 2:
                # X and Y are often equal in the observed X::* / Y* pair.
                # The function signature follows the enclosing delegate.
                arity = int(base.removeprefix("FastDelegate"))
                types = ", ".join(f"Param{i+1}" for i in range(arity))
                if all(t in record.get("template_decl", "") for t in types.split(", ")):
                    decl = re.sub(r"(?<=function_to_bind\)\()[^()]*", types, decl)
                decl = decl.replace(args[1] + " * pthis", "MethodT1 * pthis")
        if (base == "GetAs" and decl.startswith("const ") and args[0].startswith("const ")
                and decl.endswith("() const;") and not args[0].endswith("*")):
            args[0] = args[0].removeprefix("const ")
        if base == "Convert" and len(args) == 3 and "::*" in args[1] and "::*" in args[2]:
            # The pointer identifier and reference qualifier split the type
            # spelling. Match both abstract declarators before substitution.
            for i, (param, qualifier) in enumerate(zip(member["params"][1:], ("", "&")), 1):
                concrete = args[i].replace("::*)", "::*" + qualifier + " " + param["name"] + ")")
                decl = decl.replace(concrete, f"MethodT{i} {qualifier}{param['name']}")
        # Unnamed lambda types are printed as bare class specifiers.
        for arg in args:
            if arg.startswith("(lambda at "):
                decl = decl.replace("class  ", arg + " ", 1)
        if pack:
            prefix, sep, params = decl.partition(base + "(")
            if not sep or not params.endswith(");"):
                return None
            if base == "construct":
                first = re.match(r"(.+?\*\s*p)(?:, |\))", params)
                if not first:
                    return None
                params = first[1] + ", "
            elif record["name"] == "TrackedValue":
                last = "arg1" if base == "PushArguments" else "szDescription"
                fixed, sep, _ = params.partition(last + ", ")
                if not sep:
                    return None
                params = fixed + sep
            else:
                params = ""
            label = "constructionParameters" if vector_pack else "args"
            decl = prefix + base + "(" + params + "MethodArgs &&... " + label + ");"
            args = [] if vector_pack or base == "AddStep" else args[:1]
        if member["kind"] == "typedef":
            args = ["String::BasicT<String::BasicStringAlloc, ASCII>" if a == "String::Basic" else a for a in args]
        rows.append(([_argument_type(a) if _argument_type(a) in decl else a for a in args], decl))

    args, example = rows[0]
    if (not args and not pack) or any(len(values) != len(args) for values, _ in rows):
        return None
    pattern = re.compile(r"\w+|::|[^\s]")
    tokens = list(pattern.finditer(example))
    signatures = [pattern.findall(decl) for _, decl in rows]
    arguments = [[pattern.findall(value) for value in values] for values, _ in rows]
    variables = [f"MethodT{i}" for i in range(len(args))]
    params = []
    for value, var in zip(args, variables):
        # XP2's unscoped enum constants appear as qualified non-type
        # arguments without their enum type. C++17 can deduce that type.
        non_type = re.fullmatch(r"(?:\w+::)*[A-Z][A-Z0-9]*_[A-Z0-9_]+|-?\d+|true|false", value)
        if value in {"String::UTF8", "String::UTF16", "String::UTF32", "String::ASCII", "String::WIDE_CHAR"}:
            params.append("String::Encoding " + var)
        elif value == "SIZE" and record["name"] == "String::Buffer":
            params.append("unsigned int " + var)
        else:
            params.append(("auto " if non_type else "class ") + var)

    if pack:
        params.append("class... MethodArgs")

    cursors = [0] * len(rows)
    result = []
    end = 0
    while cursors[0] < len(tokens):
        token = tokens[cursors[0]]
        result.append(example[end:token.start()])
        matches = []
        for i in range(len(args)):
            if all(values[i] and sig[pos:pos + len(values[i])] == values[i]
                   for pos, sig, values in zip(cursors, signatures, arguments)):
                matches.append(i)
        if matches:
            index = max(matches, key=lambda i: len(arguments[0][i]))
            result.append(variables[index])
            cursors = [pos + len(values[index]) for pos, values in zip(cursors, arguments)]
        elif all(pos < len(sig) and sig[pos] == token.group() for pos, sig in zip(cursors, signatures)):
            result.append(token.group())
            cursors = [pos + 1 for pos in cursors]
        else:
            return None
        end = tokens[cursors[0] - 1].end()
    if any(pos != len(sig) for pos, sig in zip(cursors, signatures)):
        return None
    if len(group) == 1 or len(set(args)) < len(args) or pack:
        problems.append({"name": record["name"], "reason": "ambiguous member template inference " + group[0]["name"]})
    decl = re.sub(r"(?<!typename )\b((?:std::(?:__1::)?underlying_type|String::EncodingTraits)<MethodT\d+>::)",
                  r"typename \1", "".join(result))
    return "template<" + ", ".join(params) + ">\n" + re.sub(r"MethodT(\d+) +>", r"MethodT\1>", decl)


def _methods(record, members, problems):
    groups = {}
    for member in members:
        if member["kind"] != "method":
            continue
        name = member["name"]
        if re.match(r"^(?!operator<)(?:\w+|operator(?:\(\)|\[\]|=|>>))<", name):
            key = (name.split("<")[0], member.get("file"), member.get("line"), member["access"])
            if record["name"] == "Lua::Details::ToLuaAnalog" and key[0] == "Convert":
                # The const char * specialization repeats the same function template.
                key = (key[0], key[1], None, key[3])
            groups.setdefault(key, []).append(member)
        else:
            yield _method(member), [member]
    for key, group in groups.items():
        inferred = _infer_method(record, group, problems)
        if not inferred:
            problems.append({"name": record["name"], "reason": f"unresolved member template {key[0]} at line {key[2]}"})
            for member in group:
                yield member["decl"], [member]
        else:
            yield inferred, group


def _method(member):
    name = member["name"]
    decl = member["decl"]
    # cvT_I encodes conversion to the template parameter itself. The
    # four Field conversions share one template at Lua_Types.h:300.
    if (name.startswith("operator ") and "cvT_I" in member.get("linkage", "")
            and decl == "operator " + member["type"] + "() const;"):
        return "template<class MethodT0>\noperator MethodT0() const;"
    # The specialization name contains the concrete pointee, but cvPT_
    # encodes the conversion target as a pointer to the template parameter.
    if (name.startswith("operator ") and "cvPT_I" in member.get("linkage", "")
            and decl == "operator " + member["type"] + "();"):
        return "template<class MethodT0>\noperator MethodT0 *();"
    if name.startswith("operator ") and not name.startswith(("operator new", "operator delete")):
        # Clang often gives only the unqualified basename in DW_AT_name.
        return decl.replace(name + "(", "operator " + member["type"] + "(", 1)
    return decl


def enum_decl(decl: str, name: str = "") -> str:
    # Clang 6 also sets DW_AT_enum_class for unscoped fixed-base enums.
    # At 0x2981d01 and 0x2981d77, std::function adapts a uint callback
    # to an AllianceTypes signal, which requires implicit conversion.
    if name == "GameCore::AllianceTypes":
        decl = decl.replace("enum class AllianceTypes :", "enum AllianceTypes :", 1)
    # An anonymous enum cannot be scoped. The DWARF printer also reports
    # some unsigned enumerators as signed (notably WorldBuilder hashes).
    decl = re.sub(r"^enum class\s+(?=[:{])", "enum ", decl)
    underlying = re.search(r" : (bool|uint(?:8|16|32|64)?(?:_t)?|unsigned(?: \w+)*) \{", decl)
    if underlying:
        target = underlying[1]
        decl = re.sub(r"= (-\d+)(?=\s*[,}])", rf"= static_cast<{target}>(\1)", decl)
    return decl


def _head(record, anonymous=False):
    prefix = record.get("template_decl") or ""
    name = "" if anonymous else " " + record["short_name"] + record.get("template_suffix", "")
    alignment = f' alignas({record["alignment"]})' if "alignment" in record else ""
    return (prefix + "\n" if prefix else "") + record["kind"] + alignment + name


def render(record: dict, records: dict[str, dict], problems: list[dict]) -> str:
    """Return a definition including children. The caller supplies the namespace."""
    return _render(record, records, problems, (), False)


# Clang 6 does not emit an unused in-class defaulted special member.
# These exported weak entries have no retained caller. Their owning .inl
# files request emission of the defaulted definitions without dummy callers.
EXPORTED_DEFAULT_CTORS = {
    "GameCore::AI::SettleScoreInformation",
    "GameCore::Cache::AiGrandStrategic::EventStream::Manager",
    "GameCore::Cache::Game::Gossip::OccurenceString",
    "GameCore::Cache::Lua::IPlayer",
    "GameCore::Cache::Lua::IPlayerVisibility",
    "GameCore::Cache::Lua::XP1::IPlayer",
    "GameCore::Cache::Lua::XP2::IPlayer",
    "GameCore::Cache::PlayerAi::EventStream::Manager",
    "GameCore::Cache::Unit::MovementNodeArray",
    "GameCore::Unit::MovementNodeArray",
}
EXPORTED_DESTRUCTORS = {
    "GameCore::AI::BeliefAnalysisJob",
    "GameCore::AI::EspionageAnalyzer",
    "GameCore::XP2::Cache::Context::Instance",
}
EXPORTED_ASSIGNMENTS = {
    "GameCore::AI::PlotEvaluation": "move",
    "GameCore::Emergency::Reflection::Constants1": "copy",
    "GameCore::Emergency::Reflection::DynamicData1": "copy",
    "GameCore::Emergency::Reflection::Status1": "copy",
}


def exported_members(owner):
    if owner in EXPORTED_DEFAULT_CTORS:
        yield owner.rsplit("::", 1)[-1] + "();"
        return
    assignment = EXPORTED_ASSIGNMENTS.get(owner)
    if owner not in EXPORTED_DESTRUCTORS and not assignment:
        return
    name = owner.rsplit("::", 1)[-1]
    if owner in EXPORTED_DESTRUCTORS:
        yield f"virtual ~{name}();"
    # A declared destructor or assignment operator suppresses implicit
    # operations. Keep the others defaulted on their first declarations.
    # The two AI jobs already have user-provided constructors.
    if assignment or owner == "GameCore::XP2::Cache::Context::Instance":
        yield f"{name}() = default;"
    yield f"{name}(const {name}&) = default;"
    yield f"{name}({name}&&) = default;"
    for kind, param in (("copy", f"const {name}&"), ("move", f"{name}&&")):
        default = "" if assignment == kind else " = default"
        yield f"{name}& operator=({param}){default};"


# Classes whose const ToString stores its text in m_String, with that method's address.
STRING_CACHES = {
    "GameEffects::Requirements::SimpleRequirement": "0x233ae30",
    "GameEffects::Requirements::ConstRequirement": "0x233a7c0",
    "GameEffects::RequirementSets::SimpleRequirementSet": "0x23372b0",
    "GameEffects::Modifiers::DynamicModifier": "0x2333060",
}


def _render(record, records, problems, parents, anonymous):
    owner = record["name"]
    head = _head(record, anonymous)
    if record.get("final"):
        head += " final"
    if record.get("bases"):
        head += " : " + ", ".join(base["decl"] for base in record["bases"])
    lines = []
    if owner == "RecycledIDContainer":
        lines.extend([
            "template<class T, unsigned N, unsigned Bits> class RecycledIDContainer;",
            "namespace Serialization {",
            "template<class T, unsigned N, unsigned Bits>",
            "OStream& operator<<(OStream&, const RecycledIDContainer<T, N, Bits>&);",
            "template<class T, unsigned N, unsigned Bits>",
            "IStream& operator>>(IStream&, RecycledIDContainer<T, N, Bits>&);",
            "}", "",
        ])
    if record.get("template_forward") and not parents:
        lines.append(record["template_forward"])
    if "pack" in record:
        lines.append(f'#pragma pack(push, {record["pack"]})')
    lines.append(head + " {")
    if owner == "FAutoVariable":
        # FAutoVariable.h:379-383 checks the value address and owner, then
        # calls FAutoArchive::touch directly before copying the stored value.
        problems.append(dict(name=owner, reason="inferred copy assignment friendship",
                             witness="0x2a1c670, 0x2b750d0, 0x2c2d4d0"))
        problems.append(dict(name=owner, reason="inferred move assignment friendship",
                             witness="0x1fd2af0, 0x2053020, 0x243b240"))
        lines.extend([
            "    template<class T, class Variable>",
            "    friend void CopyAssignmentDo(Variable&, const T&, std::true_type);",
            "    template<class T, class Variable>",
            "    friend void MoveAssignmentDo(Variable&, T&&, std::true_type);",
        ])
    # Both stream operators touch the container's protected free list directly.
    if owner == "RecycledIDContainer":
        problems.append(dict(name=owner, reason="inferred stream operator friendship",
                             witness="0x2b04ff8, 0x2b0516b"))
        lines.extend([
            "    friend ::Serialization::OStream& ::Serialization::operator<< <>(",
            "        ::Serialization::OStream&, const RecycledIDContainer&);",
            "    friend ::Serialization::IStream& ::Serialization::operator>> <>(",
            "        ::Serialization::IStream&, RecycledIDContainer&);",
        ])
    if owner == "GameCore::Utilities::WeightedVector::WeightedElement":
        # These are non-template overloads for a private nested type.
        # Each specialization defines its own pair, found by ADL.
        problems.append(dict(name=owner, reason="inferred stream operator friendship",
                             witness="0x282a330, 0x282b770"))
        lines.extend([
            "    // Linux XP2 RVA 0x282a330",
            "    friend ::Serialization::OStream& operator<<(::Serialization::OStream& out, const WeightedElement& item) {",
            "        item.Write(out);",
            "        return out;",
            "    }",
            "    // Linux XP2 RVA 0x282b770",
            "    friend ::Serialization::IStream& operator>>(::Serialization::IStream& in, WeightedElement& item) {",
            "        item.Read(in);",
            "        return in;",
            "    }",
        ])
    if owner in ("Types::HashTableForwardIterator", "Types::ConstHashTableForwardIterator"):
        witness = "0x2bfd87f, 0x2bfd83a" if owner.startswith("Types::Const") else "0x28e8cea, 0x28e8d4f"
        problems.append(dict(name=owner, reason="inferred access to protected iterator constructor", witness=witness))
        lines.append("    template<class> friend struct HashTable_Base;")
    if owner == "Types::HashTable":
        problems.append(dict(name=owner, reason="inferred public base operations",
                             witness="0x2bf99c0, 0x2bfa860"))
        for method in ("begin", "end", "Clear"):
            lines.append(f"    using ::Types::HashTable_Base<VALUE_T>::{method};")
    if owner == "GameCore::Unit::Instance":
        # The two-argument initializer calls the one-argument overload
        # virtually at +0x20. A qualified base call would skip dispatch.
        problems.append(dict(name=owner, reason="inferred base Initialize overload",
                             witness="0x2c26b09"))
        lines.append("    using CInstance::Initialize;")
    # DWARF preserves access levels but omits the friendship that lets
    # these callers use their collaborators' nonpublic members.
    friends = {
        # These Civ6 methods pass the variant's array directly.
        "Data::TypedVariant": [("TypedVariantManager", "Civ6 0x395e3d1, 0x395e3fa"),
                               ("TypedVariantMap", "Civ6 0x3960742, 0x3960891"),
                               ("TypedVariantVectorMap", "Civ6 0x3965a70, 0x3965ffa")],
        "Lua::Table::Field": [("Table", "0x27754d0, 0x2785eb0, 0x278b810")],
        "Lua::Table::iterator": [("Table", "Civ6 0x3bf9160, 0x3bf9230")],
        "GameCore::AI::BehaviorTree::SharedData": [
            ("Factory", "0x26e1a88, 0x26e1b9b, 0x26e1dc8")],
        "GameCore::AI::BehaviorTree::BehaviorTree": [
            ("Factory", "0x26e0ebb, 0x26e0ee1, 0x26e0ef8, 0x26e0f48"),
            ("Manager", "0x26e4e70, 0x26e4f0e, 0x26e53fe, 0x26e546e")],
        "GameCore::Shared::GameSummaryRepository": [
            ("GameCore::GameSummary::Instance", "0x2a21588, 0x2a21685")],
        "GameCore::Game::GreatPeople": [
            ("GameCore::Lua::IGameGreatPeople", "0x2cbd854, 0x2cbd86a"),
            ("GameCore::Cache::Game::GreatPeople", "0x2757bfc, 0x2757cf9"),
        ],
        "GameCore::Game::Culture": [("GameCore::Cache::Game::Culture", "0x27464a5")],
        "GameCore::Game::Techs": [("GameCore::Cache::Game::Techs", "0x2769f75")],
        "GameCore::Game::VictoryManager": [("GameCore::Cache::Game::VictoryManager", "0x276acb0")],
        "GameCore::Game::Religion": [("GameCore::Cache::Game::Religion", "0x2766d26")],
        "GameCore::Game::History::Manager": [("GameCore::Cache::Game::History::Manager", "0x275dd92, 0x275e167")],
        "GameCore::Game::Fallout::Manager": [("GameCore::Cache::Game::Fallout::Manager", "0x275213a")],
        "GameCore::Player::Heroes": [("GameCore::Cache::Game::HeroesManager", "0x275acb7")],
        "GameCore::Game::History::Moment": [("GameCore::Cache::Game::History::Manager", "0x275e0b2")],
        "GameCore::Game::Gossip::Manager": [("GameCore::Cache::Game::Gossip::Manager", "0x2756156, 0x275621c")],
        "GameCore::ObjectPairing::Manager": [("GameCore::Cache::ObjectPairing::Manager", "0x27c46ca, 0x27c46d6")],
        "GameCore::Player::Techs": [("GameCore::Cache::Player::Techs", "0x27ec7fa, 0x27ec869, 0x27ec8dd")],
        "GameCore::Player::Stats": [("GameCore::Cache::Player::Stats", "0x27ea532")],
        "GameCore::Player::GreatPeoplePoints": [("GameCore::Cache::Player::GreatPeoplePoints", "0x27dae71")],
        "GameCore::Player::Governors": [("GameCore::Cache::Player::Governors", "0x27d78ab")],
        "GameCore::Unit::Experience": [("GameCore::Cache::Unit::Experience", "0x28014e4, 0x28014fe")],
        "GameCore::Governor::Instance": [("GameCore::Cache::Governor::Instance", "0x276ce71, 0x276ce8c")],
        "GameCore::Game::NationalParks": [("GameCore::Cache::Game::NationalParks", "0x276422d")],
        # The managers call the protected registration slot on a BaseHandler*.
        "GameCore::City::Commands::BaseHandler": [("Manager", "0x281b462")],
        "GameCore::City::Commands::Destroy": [
            ("GameCore::Player::TurnManager", "0x2ba12b2, 0x2ba12c3"),
            ("GameCore::Player::Cities", "0x2a5b3c6"),
            ("GameCore::Combat::Manager", "0x28d87a0, 0x28d8821, 0x28d895c, 0x28d8970"),
        ],
        "GameCore::Unit::Commands::BaseHandler": [("Manager", "0x2d8bcb2")],
        "GameCore::City::Operations::BaseHandler": [("Manager", "0x2823192")],
        "GameCore::Context::Globals": [("Instance", "0x290c410, 0x290c417")],
        "GameCore::District::Instance": [("GameCore::Cache::District::Instance", "0x2728154, 0x27281b1"), ("Combat", "0x291cb60"),
                                         ("GameCore::Player::Districts", "0x2ae11f8, 0x2ae1261")],
        "GameCore::Unit::Archaeology": [("GameCore::Cache::Unit::Archaeology", "0x27fccc0")],
        "GameCore::City::Citizens": [("GameCore::Cache::City::Citizens", "0x2710420")],
        "GameCore::City::Religion": [("GameCore::Cache::City::Religion", "0x271f6fb")],
        "GameCore::Cache::Map::Plot::Instance": [
            ("GameCore::Cache::Map::CityPlots", "0x27bb2d2, 0x27bb332")],
        "GameCore::Cache::Map::Player::Visibility::Instance": [("Manager", "0x27f5710")],
        "GameCore::Map::Plot::CityAttributes": [
            ("GameCore::Cache::Map::Plot::Instance", "0x27f8670"),
            ("GameCore::Map::CityPlots", "0x2a41900")],
        "GameCore::Diplomacy::Deal::Instance": [("Manager", "0x2c74399, 0x2c7439d, 0x2c74793")],
        "GameCore::Diplomacy::Session::Instance": [
            ("GameCore::Diplomacy::Manager", "0x2911c34, 0x2911cc9, 0x2911ce5, 0x2912d52"),
        ],
        "GameCore::Congress::Discussion": [("Manager", "0x2c4dbf0")],
        "GameCore::Congress::Policy": [("Manager", "0x2c4dbf8")],
        "GameCore::Game::CivicNode": [("Culture", "0x2977270")],
        "GameCore::Game::SecretSociety": [("SecretSocietyManager", "0x2dcc7f2, 0x2dcc8c0, 0x2dcd310")],
        "GameCore::Player::IInstance": [("Manager", "0x2b51b4e, 0x2b51b9e")],
        "GameCore::Player::Instance": [("GameCore::Cache::Player::Instance", "0x27e277a, 0x27e27be, 0x27e2827"), 
            ("GameCore::Barbarian::ClansManager", "0x2637c74, 0x2637ca1, 0x2637ca9"),
            ("GameCore::Game::Initializer", "0x29f7046, 0x29f707c, 0x29f7084"),
            ("Processor", "0x2b5ae01, 0x2b5ae0d"),
            ("Manager", "0x2b511ad, 0x2b51882, 0x2b51ee6")],
        "GameCore::Game::TechNode": [("Techs", "0x2a2c3a0")],
        "String::Buffer::Writer": [("Buffer", "0x2c6a3b0")],
        "String::Tokenizer::iterator": [("Tokenizer", "0x2d70bf0")],
        "GameCore::Emergency::Instance": [("GameCore::Cache::Emergency::Manager", "0x272ce48, 0x272cf15, 0x272cf31"), 
            ("Manager", "0x2930220, 0x29308a0"),
            ("GameCore::Congress::Manager", "0x2c4cc81, 0x2c4cc87")],
        "GameCore::City::Buildings": [
            ("GameCore::Cache::City::Buildings", "0x270dd70"),
            ("GameCore::Exports::CityBuildings", "0x2c7ae3c, 0x2c7ae7d, 0x2c7af30")],
        "GameCore::Cache::City::Buildings": [
            ("GameCore::Exports::CityBuildings", "0x2c7ae49, 0x2c7aeb3, 0x2c7af3a")],
        "GameCore::Formation::Instance": [
            ("GameCore::Combat::Manager", "0x28d70a4, 0x28d7ec0, 0x28de377"),
            ("GameCore::Player::Formations", "0x2b04e66, 0x2b04e7b"),
            ("GameCore::Unit::Placement", "0x2c41735"),
            ("Movement", "0x2947745, 0x2948ddb, 0x2948de7"),
        ],
        "GameCore::City::IInstance": [("Placement", "0x28bd1fe, 0x28bd208, 0x28bd83a, 0x28bd848")],
        "GameCore::City::Instance": [
            ("BuildQueue", "0x284defa, 0x284df2c"),
            ("GameCore::Cache::City::Instance", "0x271abb0"),
            ("GameCore::Exports::City", "0x2c79e2f, 0x2c79f0f"),
            ("GameCore::Player::Cities", "0x2a58ead, 0x2a58ec1, 0x2a59226, 0x2a59237"),
        ],
        "GameCore::Map::Instance": [
            ("GameCore::Map::Terrain::Builder", "0x2d14821, 0x2d14b04"),
            ("GameCore::Cache::Map::Instance", "0x27c3480, 0x27c34a0"),
            ("GameCore::Map::Resource::Builder", "0x2d0bf87, 0x2d0bfa7")],
        "GameCore::AI::EspionageCityAnalysis": [
            ("GameCore::AI::EspionageAnalyzer", "0x20b0210, 0x20b05b7, 0x20b132a")],
        "GameCore::AI::DiplomaticTransition": [
            ("DiplomaticSupport", "SetupFunctions 0x209c947, 0x209c983, 0x209c98f, 0x209c9cc")],
        "GameCore::AI::Military": [("GameCore::Barbarian::Manager", "0x2830e28")],
        "GameCore::AI::MilitaryDefense": [
            ("Military", "AnalyzeDefenses tests CITY at 0x214d442 and CHOKE at 0x214d482")],
        "GameCore::AI::Move": [("MoveList", "0x215a7b8, 0x215a7c6")],
        "GameCore::AI::CityKnowledge": [("CivKnowledge", "0x20014c0, 0x20014d4, 0x2000c46")],
        "GameCore::AI::BarbarianKnowledge": [("CivKnowledge", "0x2000920")],
        "GameCore::AI::Control::UnitRequestContract": [("Factory", "0x201ca67")],
        "GameCore::AI::Control::Factory": [("Manager", "0x201d1de")],
        "GameCore::AI::Control::Contract": [
            ("Handle", "0x2018310, 0x2018430"),
            ("Factory", "0x201cb53, 0x201cb75"),
            ("Manager", "0x201d048")],
        "GameCore::AI::DiplomaticActionHandler": [
            ("ActionEvalVector", "Execute reads m_owner at 0x2086420 and m_opponent at 0x2086426")],
        "GameCore::AI::DiplomaticState": [
            ("Diplomatic", "Trigger calls at 0x2061eb4, 0x2061f3e, 0x20621be"),
            ("StateVector", "Execute reads m_opponent at 0x20966f8 and iterates m_transitions at 0x2096702")],
        "GameCore::AI::Trade::Player": [
            ("GameCore::AI::Economic", "ManageTradeRoutes call at 0x20a63a4")],
        "GameCore::AI::CityBuild": [
            ("GameCore::City::Instance", "0x2898780"),
            ("CityManager", "0x1fcfaed, 0x1fcfa60"),
        ],
        "GameCore::Cache::Map::Player::Visibility::Instance::Layer": [
            ("Instance", "0x27f4a10, 0x27f4ba0")],
        "GameCore::Map::RegionCell": [("MapAnalysis", "0x2cf7458, 0x2cf88e8, 0x2cf891b")],
        "GameCore::Map::River::Instance": [("Manager", "0x2de6c50, 0x2de6fa0")],
        "GameCore::Map::Player::Visibility::Instance": [
            ("GameCore::Cache::Map::Player::Visibility::Instance", "0x27f4aa0"),
            ("Manager", "0x2bc1880, 0x2bc1910, 0x2bc3030, 0x2bc3080"),
            ("Builder", "0x2a4fdb0, 0x2a4fe30")],
        "GameCore::Map::Player::Visibility::Instance::Layer": [
            ("Instance", "0x2bbb780, 0x2bc54a0"),
            ("Manager", "0x2bc4188, 0x2bc4521, 0x2bc4533, 0x2bc4868"),
            ("GameCore::Cache::Map::Player::Visibility::Instance", "0x27f4b68")],
        "GameCore::Player::Culture": [("GameCore::Cache::Player::Culture", "0x27ca1f0")],
        "GameCore::Game::Instance": [("Processor", "0x2a0c192, 0x2a0c3f7")],
        "GameCore::Game::Eras": [("GameCore::Cache::Game::Eras", "0x274a250, 0x274a2b0")],
        "GameCore::City::CulturalIdentity": [("GameCore::Cache::City::CulturalIdentity", "0x271225b"),
                                             ("Manager", "0x28ba86b, 0x28ba87a")],
        "GameCore::Map::Terrain::Builder": [("GameCore::Unit::Placement", "0x2c430e5, 0x2c430f9")],
        "GameCore::Map::Plot::Instance": [
            ("GameCore::Unit::Placement", "0x2c42c60"),
            ("GameCore::Map::Area::Builder", "0x2cec02e, 0x2cec178, 0x2cec320"),
            ("GameCore::Map::Improvement::Builder", "0x2a3927a, 0x2a392ec, 0x2a395c4"),
            ("GameCore::Map::Region::Builder", "0x2d04c8b"),
            ("GameCore::Map::Resource::Builder", "0x2d0bf57, 0x2d0c023"),
            ("GameCore::Map::Terrain::Builder", "0x2d16d50"),
            ("GameCore::Map::Route::Builder", "0x2bcd4e4, 0x2bcd525, 0x2bcd54e, 0x2bcd62e"),
            ("GameCore::Map::Landmass::Builder", "0x2cee7e8, 0x2cee925, 0x2ceea4f"),
            ("GameCore::Map::CityPlots", "0x2a41bb0, 0x2a41c30"),
            ("GameCore::Map::FeaturePlots", "0x2a429b0"),
            ("GameCore::Map::UnitContainer", "0x2a4eb4d, 0x2a4eb78"),
            ("GameCore::Cache::Map::Plot::Instance", "0x27f7e90, 0x27f81c0, 0x27f7f40, 0x27f8040")],
        "GameCore::Map::Territory::Builder": [("OceanSplitter", "0x2d1d91d")],
        "GameCore::FreeCities::Instance": [("Manager", "0x294e273, 0x294e3e5, 0x294e8d7, 0x294e930")],
        "GameCore::Barbarian::Instance": [("Manager", "0x282eac0, 0x282eaa0, 0x282eb60"),
                                          ("ClansManager", "0x263c573")],
        "GameCore::Unit::IInstance": [("GameCore::Cache::Unit::Instance", "0x28050e0, 0x28050f1"), ("GameCore::Player::Units", "0x2ba5028, 0x2ba5051")],
        "GameCore::Unit::CInstance": [("GameCore::Cache::Unit::Instance", "0x280512c, 0x280527c"), 
            ("GameCore::Unit::Operations::Manager", "0x2da180c, 0x2da1867"),
            ("GameCore::Player::Units", "0x2ba54c8, 0x2ba54e6")],
        "GameCore::Unit::Instance": [("GameCore::Cache::Unit::Instance", "0x280510e, 0x2805118"), 
            ("GameCore::Player::Units", "0x2ba7430, 0x2ba743a"),
            ("GameCore::Unit::Sight::Manager", "0x2c45a58, 0x2c45c5f, 0x2c46b04"),
            ("Manager", "0x26afbea, 0x26afc86"),
            ("GameCore::Unit::Operations::Manager", "0x2da2602, 0x2da2698, 0x2da2a31")],
        "GameCore::Unit::Operations::BaseHandler": [("Manager", "0x2da1577")],
        "GameCore::Trade::Manager": [
            ("GameCore::Unit::Operations::MakeTradeRoute", "0x2da0b8a, 0x2da0bba"),
            ("GameCore::Map::Route::Builder", "0x2bce0c7, 0x2bce0dd, 0x2bce0ed")],
        "GameCore::Trade::Graph": [("GameCore::Unit::Operations::MakeTradeRoute", "0x2da0bba")],
        "GameCore::Trade::Route": [("GameCore::Cache::City::Trade", "0x2720f04")],
        "GameCore::Trade::Vertex": [("Graph", "0x2bfabd0")],
        "GameCore::Trade::Edge": [("Graph", "0x2bfc690")],
        "GameCore::Formation::MovementPathFinder": [("Movement", "0x29453ee, 0x2945477, 0x29454a1")],
        "GameCore::Trade::MovementPathFinder": [("Movement", "0x2c106c0")],
        "GameCore::Reporting::Notification::Instance": [
            ("PlayerNotifications", "0x2d30b90"), ("Manager", "0x2d2f700")],
        "GameCore::Reporting::Notification::PlayerNotifications": [("Manager", "0x2d2f640")],
        "GameCore::City::BuildQueue": [
            ("GameCore::Exports::CityBuildQueue", "0x2c7aacc, 0x2c7aaec, 0x2c7ab0c"),
            ("GameCore::Rules::Cities::Instance", "0x2bd683f, 0x2bd68bc")],
        "GameCore::Game::PlayerRandomDamageArray": [("RandomEvents", "0x2a0fd1c, 0x2a0ff95")],
    }
    for friend, witness in friends.get(owner, ()):
        problems.append(dict(name=owner, reason=f"inferred {friend} friendship", witness=witness))
        lines.append(f"    friend class {friend};")
    if owner == "GameCore::City::BuildQueue":
        problems.append(dict(name=owner, reason="inferred cache access to protected queue methods",
                             witness="0x2709730, 0x2709a90"))
        lines.append("    friend class GameCore::Cache::City::BuildQueue;")
    if owner == "Serialization::IStream":
        # XP2 never reads this type, so its records leave the overload out.
        problems.append(dict(name=owner, reason="overload declared from the host", witness="Civ6 0x2f68a60"))
        lines.append("    void ReadObject(uint64& value);")
    if owner in ("GameCore::Cache::City::BuildQueue", "GameCore::Cache::City::Citizens"):
        witness = "0x270c380" if owner.endswith("BuildQueue") else "0x2710920"
        manager = "GameCore::Cache::City" + owner.split("::")[-1] + "::EventStream::Manager"
        problems.append(dict(name=owner, reason="inferred event stream friendship", witness=witness))
        lines.append(f"    friend class {manager};")
    access = "private" if record["kind"] == "class" else "public"

    def emit(member, text):
        nonlocal access
        if member.get("access", access) != access:
            access = member["access"]
            lines.append(access + ":")
        lines.append(indent(text, "    "))

    members = []
    for member in record["members"]:
        if member.get("artificial") or member["kind"] == "template":
            continue
        if member["kind"] == "nested" and "<" in member["name"]:
            # An ordinary parent can reference a concrete instance even
            # after its nested child has been canonicalized.
            family = owner + "::" + member["name"].split("<")[0]
            if records.get(family, {}).get("template_decl"):
                member = dict(member, qualified=family)
        members.append(member)
    # Methods can precede the definitions of nested types in the merged
    # index. Forward declarations also support mutually referring siblings.
    # A named data member whose type is an unnamed aggregate declares
    # the aggregate at its field position, including the trailing identifier.
    inline = {m["type_name"] for m in members if m["kind"] == "field"
              and m.get("type_name", "").startswith(owner + "::(anonymous ")}
    nested = {}
    aliases = {}
    for member in members:
        if member["kind"] == "typedef" and "<" in member["name"]:
            aliases.setdefault(member["name"].split("<")[0], []).append(member)
        if member["kind"] != "nested":
            continue
        key = member["qualified"]
        if key in inline:
            continue
        child = records.get(key)
        if key in nested:
            continue
        nested[key] = child
        if not child:
            problems.append({"name": owner, "reason": "missing nested definition " + key})
        if member["name"]:
            emit(member, (child.get("template_forward") or _head(child) + ";") if child else member["decl"])

    # Keep field order and virtual order. Hoist type declarations so that
    # methods can use aliases regardless of the DIE order.
    methods = {}
    for member in sorted(members, key=lambda m: m["kind"] not in ("typedef", "enum")):
        kind = member["kind"]
        if kind == "nested":
            key = member["qualified"]
            child = nested.pop(key, None)
            if child:
                if key in parents or key == owner:
                    problems.append({"name": owner, "reason": "recursive nested definition " + key})
                    continue
                emit(member, _render(child, records, problems, parents + (owner,), not member["name"]))
        elif kind == "typedef" and "<" in member["name"]:
            base = member["name"].split("<")[0]
            group = aliases.pop(base, [])
            if group:
                alias = _infer_method(record, group, problems)
                if alias:
                    emit(member, alias)
                else:
                    problems.append(dict(name=owner, reason="unresolved alias template " + base))
                    for original in group:
                        emit(original, original["decl"])
        elif kind == "method":
            continue
        elif owner == "Serialization::Bitfield" and kind == "enum" and "BYTE_COUNT" in member["decl"]:
            # The only DWARF instantiation is Bitfield<24>. Read rounds
            # its bit count up to whole bytes at 0x2bcabc9.
            emit(member, "enum { BITS_PER_BYTE = 8, BYTE_COUNT = (BITS + BITS_PER_BYTE - 1) / BITS_PER_BYTE };")
        elif owner == "Serialization::Bitfield" and kind == "field" and member["name"] == "m_kBits":
            emit(member, "uchar m_kBits[BYTE_COUNT];")
        elif owner == "Types::StaticBitField" and kind == "field" and member["name"] == "m_ints":
            # Types_BitField.h:134, member DIE 0x0170b1f8 has DW_AT_alignment 16.
            # The single int in StaticBitField<int, 16> occupies a 16-byte object.
            emit(member, "alignas(16) " + member["decl"])
        elif kind == "field" and owner == "Types::HashTable_Base":
            # XP2 value-initializes the base, then its implicit constructor
            # clears the counters and both storage pointers.
            problems.append(dict(name=owner, reason="inferred initializer for " + member["name"],
                                 witness="0x2c03980, 0x2c039b0"))
            emit(member, member["decl"].removesuffix(";") + "{};")
        elif (kind == "field" and owner == "GameCore::Player::Resources::ConvertResourceResults"
              and member["name"] in ("iNumResourcesConverted", "xTotalPowerGenerated", "xPowerRemainder")):
            # The implicit constructor stores zero at +0 and invokes
            # FixedPointT(int) with zero for both power fields at +4 and +8.
            problems.append(dict(name=owner, reason="inferred initializer for " + member["name"],
                                 witness="0x2b74f10"))
            emit(member, member["decl"].removesuffix(";") + "{0};")
        elif kind == "field" and owner == "GameCore::Trade::PathTransportationFeatures":
            # The implicit constructor clears all six counters with a 16-byte
            # store and an 8-byte store before either path traversal.
            problems.append(dict(name=owner, reason="inferred initializer for " + member["name"],
                                 witness="0x2c0d710"))
            emit(member, member["decl"].removesuffix(";") + "{};")
        elif kind == "field" and owner == "GameCore::UnitRockBand::Reflection::Variants1":
            # DWARF marks the default constructor artificial. Its two stores
            # initialize level and sales together, then the two flags.
            defaults = {"m_iRockBandLevel": "1", "m_iAlbumSales": "0",
                        "m_bMaxLevel": "false", "m_bMaxPromotions": "false"}
            value = defaults.get(member["name"])
            decl = member["decl"]
            if value is not None:
                problems.append(dict(name=owner, reason="inferred initializer for " + member["name"],
                                     witness="0x2808180"))
                decl = decl.removesuffix(";") + " = " + value + ";"
            emit(member, decl)
        elif (kind == "field" and owner == "GameCore::InitializeOnUse"
              and member["name"] in ("m_Value", "m_bInitialized")):
            # Get() const sets the flag at +0x34 before invoking the initializer
            # and then stores its result at +0x30.
            problems.append(dict(name=owner, reason="inferred mutable " + member["name"],
                                 witness="0x2c0d740"))
            emit(member, "mutable " + member["decl"])
        elif (kind == "field" and owner == "GameCore::CachedValue"
              and member["name"] in ("m_Value", "m_bIsCached")):
            # Set is const but assigns the value and stores true at +4.
            problems.append(dict(name=owner, reason="inferred mutable " + member["name"],
                                 witness="0x289c400"))
            emit(member, "mutable " + member["decl"])
        elif (kind == "field" and member["name"] == "m_String"
              and owner in STRING_CACHES):
            # Each const ToString method stores the text it builds.
            witness = STRING_CACHES[owner]
            problems.append(dict(name=owner, reason="inferred mutable m_String", witness=witness))
            emit(member, "mutable " + member["decl"])
        elif kind == "field" and member.get("type_name") in inline:
            child = records.get(member["type_name"])
            if child:
                body = _render(child, records, problems, parents + (owner,), True)
                suffix = " " + member["name"] if member["name"] else ""
                emit(member, body.removesuffix(";") + suffix + ";")
            else:
                problems.append(dict(name=owner, reason="missing anonymous type " + member["type_name"]))
                emit(member, member["decl"])
        elif kind == "field" and "(anonymous namespace" in member.get("type_name", ""):
            emit(member, member["decl"].replace("(anonymous namespace)::", ""))
        elif kind == "field" and not member["name"] and "/* anonymous */" in member["decl"]:
            # The accompanying anonymous nested definition declares this field.
            continue
        elif kind == "enum":
            emit(member, enum_decl(member["decl"]))
        else:
            emit(member, member["decl"])

    for decl, group in _methods(record, members, problems):
        # The FixedPoint specialization and other instances expose the
        # same Initialize signature on different source lines. Retain
        # both sets of addresses on the shared declaration.
        if (owner == "GameCore::AI::Lists::Handler" and group[0]["name"].startswith("Initialize<")
                and "const GameCore::FixedPoint && defaultVal" in decl):
            problems.append(dict(name=owner, reason="inferred T for FixedPoint Initialize defaultVal",
                                 line=group[0].get("line")))
            decl = decl.replace("const GameCore::FixedPoint && defaultVal", "const T && defaultVal")
        addresses = methods.setdefault((group[0]["access"], decl), set())
        for member in group:
            addresses.update(member.get("rvas", ()))
            if member.get("rva"):
                addresses.add(member["rva"])
    for (visibility, decl), addresses in methods.items():
        markers = "".join(f"// XP2 declaration {address:#x}\n" for address in sorted(addresses))
        decl = re.sub(r"typename (\w+::\*)", r"\1", decl)
        if (owner in ("GameCore::Lua::ScopedInstance", "GameCore::Lua::ScopedVirtualInstance")
                and decl == "static InstanceType * GetInstance(lua_State * L, int idx, bool bErrorOnFail);"):
            problems.append(dict(name=owner, reason="inferred Lua instance error flag default",
                                 witness="0x2ca2f60, 0x2ca2fb0"))
            decl = decl.replace("bool bErrorOnFail", "bool bErrorOnFail = true")
        # The two AI interfaces have weak base and deleting destructors,
        # both emitted with their derived classes. Clang supplies the
        # deleting variant appropriate to each interface's abstractness.
        if (owner in {"GameCore::AI::IDiplomatic", "GameCore::AI::IReligious"}
                and decl == "virtual ~" + owner.split("::")[-1] + "();"):
            problems.append(dict(name=owner, reason="inferred inline AI interface destructor",
                                 witness=", ".join(f"{a:#x}" for a in sorted(addresses))))
            decl = decl.removesuffix(";") + " = default;"
        # ModifierFlags holds four bits. The SimpleModifierDefinition
        # constructors clean up strings and arguments but never the flags.
        if owner == "GameEffects::ModifierFlags" and not addresses and decl == "~ModifierFlags();":
            problems.append(dict(name=owner, reason="inferred trivial flags destructor",
                                 witness="0x233b160, 0x233b240"))
            decl = "~ModifierFlags() = default;"
        # Only a parent pointer and scalar arrays. InstanceValues skips
        # this member entirely when unwinding after a later constructor.
        if (owner == "GameCore::Cache::AI::Diplomatic" and not addresses
                and decl == "~Diplomatic();"):
            problems.append(dict(name=owner, reason="inferred trivial cached diplomacy destructor",
                                 witness="0x27e2060"))
            decl = "~Diplomatic() = default;"
        # These providers store references only. Their owner emits no calls
        # to destroy them, even when construction of another member fails.
        if (owner in {"GameEffects::DatabaseUtility", "GameEffects::MetaDataProvider",
                      "GameEffects::TextProvider"} and not addresses
                and decl == "~" + owner.split("::")[-1] + "();"):
            problems.append(dict(name=owner, reason="inferred trivial reference-holder destructor",
                                 witness="0x23282d0, 0x23284e0"))
            decl = decl.removesuffix(";") + " = default;"
        # XP2 value-initializes these two stateless factory families before
        # calling their constructors. An out-of-class default suppresses that
        # initial zero store. Keep the default on the first declaration.
        if (owner, decl) in {
                ("GameEffects::Factories::RequirementFactory", "RequirementFactory();"),
                ("GameEffects::Factories::RequirementSetFactory", "RequirementSetFactory();")}:
            problems.append(dict(name=owner, reason="inferred in-class default constructor",
                                 witness="0x244cd30, 0x244ff60"))
            decl = decl.removesuffix(";") + " = default;"
        # DiplomacySimpleEffect has subclasses and virtual destruction
        # (0x24df8a8), yet its factory directly calls the same Initialize
        # as all 55 derived factories. They override separate hooks.
        if (owner == "GameEffects::Effects::DiplomacyBaseEffect" and 0x2365ee0 in addresses
                and decl == "virtual bool Initialize(const GameEffects::EffectParameters & parameters);"):
            problems.append(dict(name=owner, reason="inferred final diplomacy initializer",
                                 witness="0x24df606, 0x24d3626"))
            decl = decl.removesuffix(";") + " final;"
        # All 203 SimpleRequirement and 71 ConstRequirement derived vtables
        # reuse their respective base slots (+0x30, +0x38). XP2 calls these
        # directly. Keep the IRequirement slots virtual for other implementations.
        if decl.endswith((" GetContext() const;", " GetSubject() const;")):
            witness = None
            if owner == "GameEffects::Requirements::SimpleRequirement" and addresses & {0x233ad90, 0x2339b70}:
                witness = "0x23b7d80, 0x23beed0"
            if owner == "GameEffects::Requirements::ConstRequirement" and addresses & {0x233a5f0, 0x233a600}:
                witness = "0x2385eb0, 0x2386420"
            if witness:
                problems.append(dict(name=owner, reason="inferred final requirement accessor", witness=witness))
                decl = decl.removesuffix(";") + " final;"
        # These getters are direct integer loads. Preserve the absence of
        # unwind edges in the original unity build's property resolvers.
        if (owner.startswith("GameCore::Definition::") and addresses
                and decl == "int32 GetDatabaseRowId() const;"):
            problems.append(dict(name=owner, reason="inferred nonthrowing definition row getter",
                                 witness=f"{min(addresses):#x}, 0x221fcb0, 0x2220860"))
            decl = "int32 GetDatabaseRowId() const noexcept;"
        # The 152 definition resolvers with the unused 'db' parameter are
        # single ret instructions. Their collection loops have no unwind
        # cleanup. The other 172 resolvers use 'pQuery' and can throw.
        if (owner.startswith("GameCore::Definition::") and addresses
                and decl == "void ResolveProperties(Database::IDatabaseQuery1 * db);"):
            problems.append(dict(name=owner, reason="inferred nonthrowing empty property resolver",
                                 witness=f"{min(addresses):#x}, 0x2260d20"))
            decl = decl.removesuffix(";") + " noexcept;"
        # LogAllReferences holds two live lists when it reads the requirement
        # system, and that call has no unwind cleanup.
        if owner == "GameEffects::Instance" and 0x23291e0 in addresses:
            problems.append(dict(name=owner, reason="inferred nonthrowing requirement system getter",
                                 witness="0x23291e0, 0x233d8d0"))
            decl = decl.removesuffix(";") + " noexcept;"
        # Four victory requirements read the city hits while a list of tied
        # players or teams is live, and that call has no unwind cleanup.
        if owner == "GameCore::Player::Stats" and 0x2425f30 in addresses:
            problems.append(dict(name=owner, reason="inferred nonthrowing city hit getter",
                                 witness="0x2425f30, 0x2384500"))
            decl = decl.removesuffix(";") + " noexcept;"
        # TurnVisibility reads a signed byte. The loop in AddTurnVisibility
        # has no unwind cleanup for the live dynamic visibility list.
        if owner == "GameCore::Game::Gossip::TurnVisibility" and 0x29b3130 in addresses:
            problems.append(dict(name=owner, reason="inferred nonthrowing visibility source getter",
                                 witness="0x29b3130, 0x29b1bb0"))
            decl = decl.removesuffix(";") + " noexcept;"
        # The area boundary initializer stores four edge sentinels. The final
        # tail call in Area::Instance has no cleanup for either live vector.
        if owner == "GameCore::Map::Area::Boundaries" and 0x2cec430 in addresses:
            problems.append(dict(name=owner, reason="inferred nonthrowing area boundary constructor",
                                 witness="0x2cec430, 0x2d013b9"))
            decl = "Boundaries() noexcept;"
        # The base constructor only stores the vptr. RangeAttack then sets the
        # command hash. Its factory has no unwind cleanup, unlike MakeParameters
        # in the same translation unit with the same placement delete available.
        if (owner, decl) in {
                ("GameCore::City::Commands::BaseHandler", "BaseHandler();"),
                ("GameCore::City::Commands::RangeAttack", "RangeAttack();")}:
            problems.append(dict(name=owner, reason="inferred nonthrowing command constructor",
                                 witness="0x28198c0, 0x281de10, 0x281ddd0, 0x281e470"))
            decl = decl.removesuffix(";") + " noexcept;"
        # Unit commands have the same vptr-only base constructor. Airlift
        # and Jump allocate with placement delete available but no cleanup.
        if owner == "GameCore::Unit::Commands::BaseHandler" and decl == "BaseHandler();":
            problems.append(dict(name=owner, reason="inferred nonthrowing command constructor",
                                 witness="0x2d7d0c0, 0x2d7d310, 0x2d8a990"))
            decl = "BaseHandler() noexcept;"
        # This overload is a single coordinate copy. The request builders
        # keep a shared_ptr alive over the call without an unwind path.
        if owner == "GameCore::SharedParameters::Location0" and 0x281acb0 in addresses:
            problems.append(dict(name=owner, reason="inferred nonthrowing location setter",
                                 witness="0x281acb0, 0x2d7de10, 0x2d8b090"))
            decl = decl.removesuffix(";") + " noexcept;"
        # The XP2 base constructor stores only the vptr. Both factories
        # omit placement-delete cleanup after calling their constructors.
        if owner == "GameCore::City::Operations::BaseHandler" and decl == "BaseHandler();":
            problems.append(dict(name=owner, reason="inferred nonthrowing city operation constructor",
                                 witness="0x2822940, 0x2821a10, 0x28219d0"))
            decl = "BaseHandler() noexcept;"
        if owner == "GameCore::Unit::Operations::BaseHandler" and decl == "BaseHandler();":
            problems.append(dict(name=owner, reason="inferred nonthrowing operation constructor",
                                 witness="0x2d95600, 0x2d94cf0, 0x2d97110"))
            decl = "BaseHandler() noexcept;"
        if owner == "GameCore::Unit::Operations::PreOperationState" and decl == "PreOperationState();":
            # Just two enum stores. Node transfers control to it without
            # an unwind path to destroy the already constructed Operation.
            problems.append(dict(name=owner, reason="inferred nonthrowing pre-operation state constructor",
                                 witness="0x2da3390, 0x2da30b0"))
            decl = "PreOperationState() noexcept;"
        # The compiler-generated Game::Signals constructor materializes an
        # empty std::function for each member, then destroys it after the call.
        if owner == "GameCore::Message::Signal" and decl == "Signal(const Signal::CallbackFunction & method);":
            problems.append(dict(name=owner, reason="inferred empty signal callback default",
                                 witness="0x2662484, 0x2662492, 0x266249c"))
            decl = "Signal(const Signal::CallbackFunction & method = {});"
        if owner == "GameCore::AI::ExplorationInfo" and 0x21ac7e0 in addresses:
            # The default EASTL pair constructor passes zero to the sole
            # ExplorationInfo constructor when the map creates an entry.
            problems.append(dict(name=owner, reason="inferred default arguments",
                                 witness="0x21ad57a, 0x21ad57c"))
            decl = decl.replace("uint cells);", "uint cells = 0);")
        if owner == "TrackedValue" and 0x2128a20 in addresses:
            problems.append(dict(name=owner, reason="inferred default arguments",
                                 witness="0x2b87a70, 0x2b882b0"))
            decl = decl.replace("bool includeSteps,", "bool includeSteps = true,")
            decl = decl.replace("base);", "base = 0);")
        if owner == "GameAttribute" and 0x2126a00 in addresses:
            # DWARF omits default arguments. The implicit constructors of
            # PlayerReligion::EventStream::Entry and PlayerStats::Reflection::Variants1
            # pass true and two integer zeroes.
            problems.append(dict(name=owner, reason="inferred default arguments",
                                 witness="0x27e6ae0, 0x27ea810"))
            decl = decl.replace("bool includeSteps,", "bool includeSteps = true,")
            decl = decl.replace("baseValue,", "baseValue = 0,").replace("modifier);", "modifier = 0);")
        emit({"access": visibility}, markers + decl)
    for declaration in exported_members(owner):
        emit({"access": "public"}, declaration)
    if owner == "Database::IDatabaseLogger":
        # The logger constructor calls the separately emitted base constructor.
        problems.append(dict(name=owner, reason="out-of-line default constructor",
                             witness="0x2d328e0, 0x2d32a30"))
        emit({"access": "public"}, "IDatabaseLogger();")
    # Clang 6 cannot explicitly instantiate an implicit special member.
    # Default the destructor in the .inl so that explicit class instantiation
    # emits it with the other observed event pool operations.
    if owner == "GameCore::Cache::KeyedBlockContainer":
        emit({"access": "public"}, "~KeyedBlockContainer();")
    if owner == "GameCore::IndexList":
        # Keep both copies defaulted on the first declaration. The quest
        # list owns unique_ptrs, so its copy operations must stay deleted.
        for decl in ("IndexList(const IndexList&) = default;", "IndexList(IndexList&&);",
                     "IndexList& operator=(const IndexList&) = default;", "IndexList& operator=(IndexList&&);",
                     "~IndexList();"):
            emit({"access": "public"}, decl)
    lines.append("};")
    if "pack" in record:
        lines.append("#pragma pack(pop)")
    return "\n".join(lines)
