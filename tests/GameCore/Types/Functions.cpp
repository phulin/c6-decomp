// These private templates are instantiated here with test types.
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.cpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.cpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include <cassert>

namespace {
struct Row {
    uint hash;
    uint index;
    const char* type;
    const char* name;
    const char* description;
    uint GetTypeHash() const { return hash; }
    uint GetCollectionIndex() const { return index; }
    const char* GetTypeName() const { return type; }
    const char* GetName() const { return name; }
    const char* GetDescription() const { return description; }
};
}

int main() {
    namespace Internal = GameCore::Types;
    namespace Exports = GameCore::Exports;
    using GameCore::UnitTypes;
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> empty;
    assert(Internal::GetTypeHashT(empty, UnitTypes(2047)) == UINT32_MAX);
    assert(Exports::GetTypeHashT(empty, UnitTypes(2048)) == 2048);
    assert(Internal::GetTypeIndexT(empty, UnitTypes(2048)) == UnitTypes::NO_UNIT);
    assert(Exports::GetTypeIndexT(empty, UnitTypes(2048)) == UINT32_MAX);
    assert(*Internal::GetTypeNameT(empty, UnitTypes(0)) == 0);
    assert(*Exports::GetTypeDisplayNameT(empty, UnitTypes(2048)) == 0);

    GameCore::Definition::DefinitionCollectionWithTypeIndex<Row> rows;
    constexpr uint key = 0xf0000123u;
    const auto hash = static_cast<UnitTypes>(key);
    rows.push_back(new Row{key, 4, "ONE", "First", nullptr});
    rows.push_back(new Row{key, 5, "TWO", "Second", "Description"});
    assert(Exports::GetTypeHashT(rows, UnitTypes(1)) == key);
    assert(Internal::GetTypeHashT(rows, hash) == key);
    assert(Exports::GetTypeIndexT(rows, UnitTypes(1)) == 1);
    assert(Internal::GetTypeIndexT(rows, UnitTypes(1)) == UnitTypes(1));
    // The export scans insertion order. The internal lookup uses the hash index.
    assert(Exports::GetTypeIndexT(rows, hash) == 0);
    assert(Internal::GetTypeIndexT(rows, hash) == UnitTypes(5));
    assert(Exports::GetTypeNameT(rows, hash) == rows.At(1)->type);
    assert(Internal::GetTypeDisplayNameT(rows, hash) == rows.At(1)->name);
    assert(Exports::GetTypeDisplayDescriptionT(rows, hash) == rows.At(1)->description);
    assert(Exports::GetTypeDisplayDescriptionT(rows, UnitTypes(0)) == nullptr);
}
