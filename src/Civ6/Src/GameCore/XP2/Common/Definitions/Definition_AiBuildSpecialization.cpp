#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/Definition/AiBuildSpecialization.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char * buildingYield) {
    if (buildingYield) m_BuildingYield = buildingYield;
    else m_BuildingYield.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AiBuildSpecializationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e85b0
GameCore::Definition::AiBuildSpecialization * AiBuildSpecializationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22211a0
    auto* row = new AiBuildSpecialization();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBuildingYield(nullptr);
    } else {
        row->SetBuildingYield(query->GetText(1));
    }
    row->SetIsIncludeDefense(query->GetBool(2));
    row->SetIsIncludeMilitaryUnits(query->GetBool(3));
    row->SetIsIncludePopulation(query->GetBool(4));
    row->SetIsIncludeTradeUnits(query->GetBool(5));
    row->SetPrioritizationYield(query->GetText(6));
    row->SetPriorityOffset(query->GetInt(7));
    row->SetSpecializationType(query->GetText(8));
    return row;
}

} // namespace GameCore::Definition
