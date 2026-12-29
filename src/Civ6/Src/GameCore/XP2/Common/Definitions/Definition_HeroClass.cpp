#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/HeroClassCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fea00
GameCore::Definition::HeroClass * HeroClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239920
    auto* row = new HeroClass();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetArtifactGreatWorkType(nullptr);
    } else {
        row->SetArtifactGreatWorkType(query->GetText(1));
    }
    row->SetCreationProjectType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDiscoveryMinEraType(nullptr);
    } else {
        row->SetDiscoveryMinEraType(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEpicGreatWorkType(nullptr);
    } else {
        row->SetEpicGreatWorkType(query->GetText(5));
    }
    row->SetHeroClassType(query->GetText(6));
    row->SetName(query->GetText(7));
    row->SetUnitType(query->GetText(8));
    return row;
}

} // namespace GameCore::Definition
