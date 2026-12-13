// Offline LLVM 18 reader. Each line on stdout describes one complete DWARF
// record. Keep the generated reference data under target/classes/.
#include <llvm/DebugInfo/DWARF/DWARFContext.h>
#include <llvm/DebugInfo/DWARF/DWARFDie.h>
#include <llvm/DebugInfo/DWARF/DWARFTypePrinter.h>
#include <llvm/Object/ObjectFile.h>
#include <llvm/Support/Error.h>
#include <llvm/Support/JSON.h>
#include <llvm/Support/LEB128.h>
#include <llvm/Support/Path.h>
#include <llvm/Support/raw_ostream.h>

#include <algorithm>
#include <map>
#include <set>
#include <unordered_map>

using namespace llvm;
using namespace llvm::dwarf;
using std::string;
using std::vector;

namespace {
using Die = DWARFDie;
using json::Array;
using json::Object;

string kind(Die d) {
    switch (d.getTag()) {
    case DW_TAG_class_type: return "class";
    case DW_TAG_structure_type: return "struct";
    case DW_TAG_union_type: return "union";
    default: return {};
    }
}

string source(Die d) {
    SmallString<128> path(d.getDeclFile(DILineInfoSpecifier::FileLineInfoKind::AbsoluteFilePath));
    sys::path::remove_dots(path, true);
    return path.str().str();
}

string nameOf(Die d) {
    if (auto name = d.getShortName()) return name;
    return {};
}

string linkage(Die d) {
    if (auto name = d.getLinkageName()) return name;
    return {};
}

string component(Die d) {
    if (auto name = d.getShortName()) return name;
    auto file = source(d);
    if (file.empty()) file = nameOf(d.getDwarfUnit()->getUnitDIE());
    return "(anonymous " + (d.getTag() == DW_TAG_namespace ? "namespace" :
                            d.getTag() == DW_TAG_enumeration_type ? "enum" : kind(d)) +
           " in " + sys::path::filename(file).str() + ":" + std::to_string(d.getDeclLine()) + ")";
}

string qualified(Die d) {
    string name;
    while (d && d.getTag() != DW_TAG_compile_unit) {
        if (d.getTag() != DW_TAG_namespace && kind(d).empty()) return {};
        name = component(d) + (name.empty() ? "" : "::" + name);
        d = d.getParent();
    }
    return name;
}

Die typeOf(Die d) {
    return d.getAttributeValueAsReferencedDie(DW_AT_type);
}

// Insert the identifier inside the declarator so arrays, references to
// arrays and pointers to functions keep their precedence.
string render(Die type, StringRef identifier = {}) {
    if (!type) return identifier.empty() ? "void" : "void " + identifier.str();
    string result;
    raw_string_ostream os(result);
    DWARFTypePrinter printer(os);
    Die inner = printer.appendQualifiedNameBefore(type);
    if (!identifier.empty()) os << ' ' << identifier;
    printer.appendUnqualifiedNameAfter(type, inner);
    // LLVM 18 intentionally prints typedefs as unqualified identifiers.
    // Restore the declaring scope, particularly for aliases of the same
    // spelling in another class (e.g. using iterator = Container::iterator).
    while (type && (type.getTag() == DW_TAG_pointer_type || type.getTag() == DW_TAG_array_type ||
                    type.getTag() == DW_TAG_const_type || type.getTag() == DW_TAG_volatile_type ||
                    type.getTag() == DW_TAG_reference_type || type.getTag() == DW_TAG_rvalue_reference_type))
        type = typeOf(type);
    if (type && type.getTag() == DW_TAG_typedef) {
        auto scope = qualified(type.getParent());
        auto alias = nameOf(type);
        auto prefix = StringRef(result);
        while (prefix.consume_front("const ") || prefix.consume_front("volatile ")) {}
        if (!scope.empty() && !alias.empty() && prefix.starts_with(alias))
            result.insert(result.size() - prefix.size(), scope + "::");
    }
    return result;
}

string access(Die d) {
    switch (toUnsigned(d.find(DW_AT_accessibility)).value_or(0)) {
    case DW_ACCESS_private: return "private";
    case DW_ACCESS_public: return "public";
    case DW_ACCESS_protected: return "protected";
    default: return d.getParent().getTag() == DW_TAG_class_type ? "private" : "public";
    }
}

void offset(Die d, Object &out) {
    if (auto n = toUnsigned(d.find(DW_AT_data_member_location))) out["offset"] = *n;
    else if (d.getParent().getTag() == DW_TAG_union_type && !d.find(DW_AT_external)) out["offset"] = 0;
    else if (d.find(DW_AT_data_member_location)) out["offset_gap"] = "location expression";
}

string constant(Die d) {
    auto value = d.find(DW_AT_const_value);
    if (!value) return {};
    if (value->getForm() == DW_FORM_sdata) {
        if (auto n = value->getAsSignedConstant()) return std::to_string(*n);
    }
    if (auto n = value->getAsUnsignedConstant()) return std::to_string(*n);
    return "/* unsupported DW_AT_const_value */";
}

string enumDecl(Die d) {
    string out = d.find(DW_AT_enum_class) ? "enum class " : "enum ";
    out += nameOf(d);
    if (auto base = typeOf(d)) out += " : " + render(base);
    if (!d.find(DW_AT_declaration)) {
        out += " { ";
        for (auto value : d.children()) {
            if (value.getTag() == DW_TAG_enumerator)
                out += nameOf(value) + " = " + constant(value) + ", ";
        }
        out += "}";
    }
    return out + ";";
}

struct Member {
    Die declaration;
    vector<Die> definitions;
};

struct ClassIndex {
    std::set<string> namespaces{"GameCore", "GameEffects", "Hex"};
    std::map<string, vector<Die>> records;
    std::map<string, Die> enums;
    std::unordered_map<uint64_t, vector<Die>> definitions;
    std::unordered_map<string, std::set<uint64_t>> symbols;

    void visit(Die d) {
        if (d.getTag() == DW_TAG_subprogram) {
            // Concrete instances can reference an abstract definition which
            // in turn specifies the method declared inside its owner.
            Die spec = d;
            while (true) {
                auto next = spec.getAttributeValueAsReferencedDie(DW_AT_specification);
                if (!next) next = spec.getAttributeValueAsReferencedDie(DW_AT_abstract_origin);
                if (!next) break;
                spec = next;
            }
            if (spec != d && !kind(spec.getParent()).empty())
                definitions[spec.getOffset()].push_back(d);
            return;
        }
        if (d.getTag() == DW_TAG_enumeration_type && d.getParent().getTag() == DW_TAG_namespace &&
            !d.find(DW_AT_declaration)) {
            enums.emplace(qualified(d.getParent()) + "::" + component(d), d);
            return;
        }
        if (d.getTag() == DW_TAG_namespace || !kind(d).empty()) {
            if (d.getParent().getTag() == DW_TAG_compile_unit &&
                !namespaces.contains(nameOf(d))) return;
            if (!kind(d).empty())
                records[qualified(d)].push_back(d);
        } else if (d.getTag() != DW_TAG_compile_unit) return;
        for (auto child : d.children()) visit(child);
    }

    Object method(const Member &m, Object out) const;
    void emit(const string &name, const vector<Die> &units, raw_ostream &stream) const;
};

vector<string> argumentNames(Die d) {
    vector<string> names;
    for (auto p : d.children()) {
        if (p.getTag() == DW_TAG_formal_parameter && !p.findRecursively({DW_AT_artificial}))
            names.push_back(nameOf(p));
    }
    return names;
}

Object ClassIndex::method(const Member &m, Object out) const {
    auto d = m.declaration;
    auto name = nameOf(d);
    out["kind"] = "method";
    std::set<string> links;
    std::set<uint64_t> addresses;
    Array definitionsOut;
    auto names = argumentNames(d);
    if (auto link = linkage(d); !link.empty()) links.insert(link);
    for (auto def : m.definitions) {
        Object evidence{{"file", source(def)}, {"line", def.getDeclLine()}};
        if (auto link = linkage(def); !link.empty()) {
            links.insert(link);
            evidence["linkage"] = link;
        }
        if (auto pc = toAddress(def.find(DW_AT_low_pc)); pc && *pc) {
            addresses.insert(*pc);
            evidence["rva"] = *pc;
        }
        auto args = argumentNames(def);
        if (names.size() == args.size()) {
            for (size_t i = 0; i < args.size(); ++i)
                if (names[i].empty()) names[i] = args[i];
        }
        definitionsOut.push_back(std::move(evidence));
    }
    if (!definitionsOut.empty()) out["definitions"] = std::move(definitionsOut);
    for (auto &link : links) {
        auto it = symbols.find(link);
        if (it != symbols.end()) addresses.insert(it->second.begin(), it->second.end());
    }
    if (!links.empty()) {
        string primary = *links.begin();
        // Deleting and complete destructors may have different addresses.
        // Keep the primary linkage consistent with the first reported RVA.
        if (!addresses.empty()) {
            for (const auto &link : links) {
                auto it = symbols.find(link);
                if (it != symbols.end() && it->second.contains(*addresses.begin())) {
                    primary = link;
                    break;
                }
            }
        }
        out["linkage"] = primary;
        out["linkages"] = Array(links);
    }
    if (!addresses.empty()) {
        out["rva"] = *addresses.begin();
        out["rvas"] = Array(addresses);
    }

    bool isStatic = true, isConst = false, isVolatile = false;
    Array params;
    string args;
    for (auto p : d.children()) {
        if (p.getTag() == DW_TAG_unspecified_parameters) {
            args += args.empty() ? "..." : ", ...";
            out["variadic"] = true;
        }
        if (p.getTag() != DW_TAG_formal_parameter) continue;
        auto type = typeOf(p);
        if (p.find(DW_AT_artificial)) {
            if (type && type.getTag() == DW_TAG_pointer_type) {
                isStatic = false;
                auto object = typeOf(type);
                while (object) {
                    if (object.getTag() == DW_TAG_const_type) isConst = true;
                    else if (object.getTag() == DW_TAG_volatile_type) isVolatile = true;
                    else break;
                    object = typeOf(object);
                }
            }
            continue;
        }
        auto &arg = names[params.size()];
        if (!args.empty()) args += ", ";
        args += render(type, arg);
        params.push_back(Object{{"name", arg}, {"type", render(type)}});
    }
    out["params"] = std::move(params);
    out["static"] = isStatic;
    out["const"] = isConst;
    out["volatile"] = isVolatile;
    auto virt = toUnsigned(d.find(DW_AT_virtuality)).value_or(0);
    out["virtual"] = virt != 0;
    if (auto location = d.find(DW_AT_vtable_elem_location)) {
        auto block = location->getAsBlock();
        if (block && block->size() > 1 && block->front() == DW_OP_constu) {
            unsigned count;
            const char *error = nullptr;
            auto slot = decodeULEB128(block->data() + 1, &count, block->end(), &error);
            if (!error && count + 1 == block->size()) out["slot"] = slot;
        }
        if (!out.get("slot")) out["slot_gap"] = "unsupported vtable expression";
    }
    string signature = name + "(" + args + ")";
    if (isConst) signature += " const";
    if (isVolatile) signature += " volatile";
    if (d.find(DW_AT_reference)) signature += " &";
    if (d.find(DW_AT_rvalue_reference)) signature += " &&";
    auto owner = nameOf(d.getParent());
    auto base = owner.substr(0, owner.find('<'));
    bool special = name == base || name == "~" + base || name == owner || name == "~" + owner;
    bool conversion = name.starts_with("operator ") && !name.starts_with("operator new") &&
                      !name.starts_with("operator delete");
    out["type"] = special ? "" : render(typeOf(d));
    if (!special && !conversion) signature = render(typeOf(d), signature);
    if (isStatic) signature = "static " + signature;
    if (virt) signature = "virtual " + signature;
    if (virt == DW_VIRTUALITY_pure_virtual) signature += " = 0";
    out["decl"] = signature + ";";
    return out;
}

// The same class may acquire additional nested types and instantiated
// methods in different CUs. Union their children, retaining overloads even
// when the producer omits linkage names (notably ctors and dtors).
string childKey(Die d) {
    string key = std::to_string(d.getTag()) + ":" + nameOf(d);
    if (d.getTag() == DW_TAG_subprogram) {
        if (auto link = linkage(d); !link.empty()) return link;
        for (auto p : d.children())
            if (p.getTag() == DW_TAG_formal_parameter) key += "|" + render(typeOf(p));
    } else if (d.getTag() == DW_TAG_inheritance) key += render(typeOf(d));
    else if (!d.getShortName()) key += ":" + std::to_string(d.getDeclLine());
    return key;
}

void ClassIndex::emit(const string &name, const vector<Die> &units, raw_ostream &stream) const {
    auto record = units.front();
    auto ns = record.getParent();
    while (!kind(ns).empty()) ns = ns.getParent();
    std::set<uint64_t> sizes;
    std::unordered_map<string, size_t> seen;
    vector<Member> children;
    for (auto unit : units) {
        if (auto size = toUnsigned(unit.find(DW_AT_byte_size))) sizes.insert(*size);
        for (auto d : unit.children()) {
            auto [it, inserted] = seen.emplace(childKey(d), children.size());
            if (inserted) children.push_back({d, {}});
            auto &child = children[it->second];
            if (!inserted && child.declaration.find(DW_AT_declaration) && !d.find(DW_AT_declaration))
                child.declaration = d;
            if (d.getTag() == DW_TAG_subprogram) {
                auto defs = definitions.find(d.getOffset());
                if (defs != definitions.end())
                    child.definitions.insert(child.definitions.end(), defs->second.begin(), defs->second.end());
            }
        }
    }
    std::stable_sort(children.begin(), children.end(), [](auto &a, auto &b) {
        return a.declaration.getDeclLine() < b.declaration.getDeclLine();
    });
    Array bases, members;
    for (auto &child : children) {
        auto d = child.declaration;
        string id = nameOf(d);
        Object out{{"name", id}, {"file", source(d)}, {"line", d.getDeclLine()}, {"access", access(d)}};
        if (d.find(DW_AT_artificial)) out["artificial"] = true;
        switch (d.getTag()) {
        case DW_TAG_inheritance: {
            auto base = render(typeOf(d));
            out["name"] = base;
            out["decl"] = access(d) + (d.find(DW_AT_virtuality) ? " virtual " : " ") + base;
            offset(d, out);
            bases.push_back(std::move(out));
            continue;
        }
        case DW_TAG_member:
        case DW_TAG_variable: {
            out["kind"] = "field";
            offset(d, out);
            bool isStatic = d.find(DW_AT_external).has_value() || d.getTag() == DW_TAG_variable;
            out["static"] = isStatic;
            out["type"] = render(typeOf(d));
            string decl = (isStatic ? "static " : "") + render(typeOf(d), id);
            if (auto width = toUnsigned(d.find(DW_AT_bit_size))) {
                out["bit_size"] = *width;
                decl += " : " + std::to_string(*width);
            }
            if (auto bit = toUnsigned(d.find(DW_AT_bit_offset))) out["bit_offset"] = *bit;
            if (auto bit = toUnsigned(d.find(DW_AT_data_bit_offset))) out["data_bit_offset"] = *bit;
            if (auto value = constant(d); !value.empty()) decl += " = " + value;
            if (id.empty()) decl += " /* anonymous */";
            out["decl"] = decl + ";";
            break;
        }
        case DW_TAG_subprogram:
            out = method(child, std::move(out));
            break;
        case DW_TAG_typedef:
            out["kind"] = "typedef";
            out["type"] = render(typeOf(d));
            out["decl"] = "using " + id + " = " + render(typeOf(d)) + ";";
            break;
        case DW_TAG_enumeration_type:
            out["kind"] = "enum";
            out["decl"] = enumDecl(d);
            break;
        case DW_TAG_class_type:
        case DW_TAG_structure_type:
        case DW_TAG_union_type:
            out["kind"] = "nested";
            out["qualified"] = qualified(d);
            out["decl"] = kind(d) + " " + component(d) + ";";
            break;
        case DW_TAG_template_type_parameter:
        case DW_TAG_template_value_parameter:
            out["kind"] = "template";
            out["type"] = render(typeOf(d));
            out["decl"] = "/* template argument " + id + " = " +
                           (d.find(DW_AT_const_value) ? constant(d) : render(typeOf(d))) + " */";
            break;
        default:
            out["kind"] = "unsupported";
            out["decl"] = "/* unsupported " + TagString(d.getTag()).str() + " " + id + " */";
        }
        members.push_back(std::move(out));
    }
    Object out{{"name", name}, {"short_name", component(record)}, {"kind", kind(record)},
               {"namespace", qualified(ns)}, {"file", source(record)}, {"line", record.getDeclLine()},
               {"copies", units.size()}};
    if (auto size = toUnsigned(record.find(DW_AT_byte_size))) out["size"] = *size;
    else out["incomplete"] = true;
    if (sizes.size() > 1) out["conflicting_sizes"] = Array(sizes);
    if (!record.getShortName()) out["anonymous"] = true;
    out["bases"] = std::move(bases);
    out["members"] = std::move(members);
    stream << json::Value(std::move(out)) << '\n';
}
} // namespace

int main(int argc, char **argv) {
    ClassIndex index;
    string enumPath, incompletePath;
    for (int i = 2; i < argc; i += 2) {
        auto option = StringRef(argv[i]);
        if (i + 1 == argc) return 1;
        if (option == "--namespace") index.namespaces.insert(argv[i + 1]);
        else if (option == "--incomplete") incompletePath = argv[i + 1];
        else if (option == "--enums") enumPath = argv[i + 1];
        else return 1;
    }
    if (argc < 2) {
        errs() << "usage: class_types libGameCore_XP2.so [--namespace NAME] [--enums PATH] [--incomplete PATH]\n";
        return 1;
    }
    ExitOnError check;
    auto file = check(object::ObjectFile::createObjectFile(argv[1]));
    auto context = DWARFContext::create(*file.getBinary());
    for (auto sym : file.getBinary()->symbols()) {
        if (check(sym.getType()) != object::SymbolRef::ST_Function) continue;
        if (auto pc = check(sym.getAddress())) index.symbols[check(sym.getName()).str()].insert(pc);
    }
    for (auto &unit : context->compile_units()) index.visit(unit->getUnitDIE(false));
    std::unique_ptr<raw_fd_ostream> incomplete;
    if (!incompletePath.empty()) {
        std::error_code error;
        incomplete = std::make_unique<raw_fd_ostream>(incompletePath, error);
        if (error) {
            errs() << incompletePath << ": " << error.message() << '\n';
            return 1;
        }
    }
    for (auto &[name, units] : index.records) {
        // Even a forward declaration can have method children whose
        // definitions refer back to that exact copy of the class.
        auto firstForward = std::stable_partition(units.begin(), units.end(),
            [](Die d) { return d.find(DW_AT_byte_size).has_value(); });
        if (firstForward != units.begin()) index.emit(name, units, outs());
        else if (incomplete) index.emit(name, units, *incomplete);
    }
    if (!enumPath.empty()) {
        std::error_code error;
        raw_fd_ostream stream(enumPath, error);
        if (error) {
            errs() << enumPath << ": " << error.message() << '\n';
            return 1;
        }
        for (auto &[name, d] : index.enums) {
            Object out{{"name", name}, {"short_name", component(d)}, {"kind", "enum"},
                       {"namespace", qualified(d.getParent())}, {"decl", enumDecl(d)},
                       {"file", source(d)}, {"line", d.getDeclLine()}};
            if (auto size = toUnsigned(d.find(DW_AT_byte_size))) out["size"] = *size;
            if (!d.getShortName()) out["anonymous"] = true;
            stream << json::Value(std::move(out)) << '\n';
        }
    }
    return index.records.empty();
}
