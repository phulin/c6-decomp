// Extract pointer/reference return types and register location witnesses.
// LLVM 18, offline only. See docs/graph.md.
#include <llvm/DebugInfo/DWARF/DWARFContext.h>
#include <llvm/DebugInfo/DWARF/DWARFDie.h>
#include <llvm/Object/ObjectFile.h>
#include <llvm/Support/Error.h>
#include <llvm/Support/raw_ostream.h>

using namespace llvm;
using namespace llvm::dwarf;

static std::string pointee(DWARFDie die) {
    bool pointer = false;
    while (auto type = die.findRecursively({DW_AT_type})) {
        die = die.getAttributeValueAsReferencedDie(*type);
        if (!die) return {};
        switch (die.getTag()) {
        case DW_TAG_pointer_type:
        case DW_TAG_reference_type:
        case DW_TAG_rvalue_reference_type:
            if (pointer) return {};
            pointer = true;
            break;
        case DW_TAG_const_type:
        case DW_TAG_volatile_type:
        case DW_TAG_typedef:
            break;
        case DW_TAG_structure_type:
        case DW_TAG_class_type: {
            if (!pointer) return {};
            std::string name;
            for (; die && die.getTag() != DW_TAG_compile_unit; die = die.getParent()) {
                auto part = die.getShortName();
                if (!part || StringRef(part).contains('<')) return {};
                name = part + (name.empty() ? name : "::" + name);
            }
            return name;
        }
        default:
            return {};
        }
    }
    return {};
}

static void visit(DWARFDie die, uint64_t function = 0) {
    switch (die.getTag()) {
    case DW_TAG_subprogram: {
        uint64_t end, section;
        if (!die.getLowAndHighPC(function, end, section) || !function) return;
        auto type = pointee(die);
        if (!type.empty()) outs() << function << "\t0\t0\treturn\t" << type << "\n";
        break;
    }
    case DW_TAG_formal_parameter:
    case DW_TAG_variable: {
        if (!function || !die.find(DW_AT_location)) return;
        auto type = pointee(die);
        if (type.empty()) return;
        auto locations = die.getLocations(DW_AT_location);
        if (!locations) {
            consumeError(locations.takeError());
            return;
        }
        for (auto &loc : *locations) {
            if (!loc.Range || loc.Expr.size() != 1 || loc.Expr[0] < DW_OP_reg0 ||
                loc.Expr[0] > DW_OP_reg15) continue;
            outs() << function << "\t" << loc.Range->LowPC << "\t" << loc.Range->HighPC
                   << "\t" << loc.Expr[0] - DW_OP_reg0 << "\t" << type << "\n";
        }
        return;
    }
    default: break;
    }
    for (auto child : die.children()) visit(child, function);
}

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    ExitOnError check;
    auto file = check(object::ObjectFile::createObjectFile(argv[1]));
    auto context = DWARFContext::create(*file.getBinary());
    outs() << "function\tstart\tend\tlocation\ttype\n";
    for (auto &unit : context->compile_units()) visit(unit->getUnitDIE(false));
}
