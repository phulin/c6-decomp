// Offline DWARF witnesses for tools/accessors.py. A method's CU often has
// only a forward declaration, so emit complete layouts separately.
#include <llvm/DebugInfo/DWARF/DWARFContext.h>
#include <llvm/DebugInfo/DWARF/DWARFDie.h>
#include <llvm/Demangle/Demangle.h>
#include <llvm/Object/ObjectFile.h>
#include <llvm/Support/Error.h>
#include <llvm/Support/raw_ostream.h>

using namespace llvm;
using namespace llvm::dwarf;

static DWARFDie typeOf(DWARFDie d) {
    return d.getAttributeValueAsReferencedDie(DW_AT_type);
}

static StringRef scalar(DWARFDie type) {
    while (type && type.getTag() == DW_TAG_typedef) type = typeOf(type);
    if (!type || type.getTag() != DW_TAG_base_type || !type.getShortName()) return "?";
    StringRef name = type.getShortName();
    auto size = toUnsigned(type.find(DW_AT_byte_size));
    auto encoding = toUnsigned(type.find(DW_AT_encoding));
    if (size == 4 && encoding == DW_ATE_signed && name == "int") return "i32";
    if (size == 4 && encoding == DW_ATE_unsigned && name == "unsigned int") return "u32";
    if (size == 1 && encoding == DW_ATE_boolean && name == "bool") return "bool";
    return "?";
}

static bool record(DWARFDie d) {
    return d.getTag() == DW_TAG_class_type || d.getTag() == DW_TAG_structure_type;
}

static std::string qualified(DWARFDie d) {
    std::string name;
    for (; d && d.getTag() != DW_TAG_compile_unit; d = d.getParent()) {
        if (!record(d) && d.getTag() != DW_TAG_namespace) return {};
        auto part = d.getShortName();
        if (!part || StringRef(part).contains('<')) return {};
        name = part + (name.empty() ? name : "::" + name);
    }
    return name;
}

static void method(DWARFDie d) {
    uint64_t start, end, section;
    if (!d.getLowAndHighPC(start, end, section) || !start || end - start > 8) return;
    auto spec = d.getAttributeValueAsReferencedDie(DW_AT_specification);
    if (!spec || !spec.getLinkageName() || !record(spec.getParent())) return;
    auto owner = spec.getParent();
    auto name = qualified(owner);
    if (name.empty()) return;
    unsigned count = 0;
    bool isConst = false;
    StringRef arg = "void";
    for (auto p : spec.children()) {
        if (p.getTag() != DW_TAG_formal_parameter || count >= 2) return;
        auto type = typeOf(p);
        if (!count++) {
            if (!p.find(DW_AT_artificial) || !type || type.getTag() != DW_TAG_pointer_type) return;
            auto object = typeOf(type);
            isConst = object && object.getTag() == DW_TAG_const_type;
            if (isConst) object = typeOf(object);
            if (object != owner) return;
        } else {
            if (p.find(DW_AT_artificial)) return;
            arg = scalar(type);
        }
    }
    if (!count) return;
    StringRef result = spec.find(DW_AT_type) ? scalar(typeOf(spec)) : "void";
    outs() << "method\t" << start << "\t" << end - start << "\t" << name << "\t"
           << demangle(spec.getLinkageName()) << "\t" << isConst << "\t" << result << "\t" << arg << "\n";
}

static void visit(DWARFDie d) {
    if (d.getTag() == DW_TAG_subprogram) return method(d);
    if (record(d) && d.find(DW_AT_byte_size)) {
        auto name = qualified(d);
        if (name.empty()) return;
        for (auto m : d.children()) {
            if (m.getTag() != DW_TAG_member) continue;
            auto offset = toUnsigned(m.find(DW_AT_data_member_location));
            if (!offset) continue;
            auto type = m.find(DW_AT_bit_size) ? StringRef("?") : scalar(typeOf(m));
            outs() << "field\t" << name << "\t" << *offset << "\t"
                   << (m.getShortName() ? m.getShortName() : "?") << "\t" << type << "\n";
        }
    }
    for (auto child : d.children()) visit(child);
}

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    ExitOnError check;
    auto file = check(object::ObjectFile::createObjectFile(argv[1]));
    auto context = DWARFContext::create(*file.getBinary());
    for (auto &unit : context->compile_units()) visit(unit->getUnitDIE(false));
}
