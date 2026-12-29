#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "au/GameCore/Definition/HeroClassUnitCommandCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fef10
HeroClassUnitCommand * HeroClassUnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239e10
    auto* row = new HeroClassUnitCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHeroClassType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsPassive(Optional<bool>(nullptr));
    } else {
        row->SetIsPassive(Optional<bool>(query->GetBool(2)));
    }
    row->SetUnitCommandType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
