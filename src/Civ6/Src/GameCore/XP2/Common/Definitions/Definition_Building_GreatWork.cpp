#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Building_GreatWork.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char * themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Building_GreatWorkCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edef0
GameCore::Definition::Building_GreatWork * Building_GreatWorkCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227330
    auto* row = new Building_GreatWork();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetGreatWorkSlotType(query->GetText(2));
    row->SetNonUniquePersonTourism(query->GetInt(3));
    row->SetNonUniquePersonYield(query->GetInt(4));
    row->SetNumSlots(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetThemingBonusDescription(nullptr);
    } else {
        row->SetThemingBonusDescription(query->GetText(6));
    }
    row->SetIsThemingSameEras(query->GetBool(7));
    row->SetIsThemingSameObjectType(query->GetBool(8));
    row->SetThemingTourismMultiplier(query->GetInt(9));
    row->SetIsThemingUniqueCivs(query->GetBool(10));
    row->SetIsThemingUniquePerson(query->GetBool(11));
    row->SetThemingYieldMultiplier(query->GetInt(12));
    return row;
}

} // namespace GameCore::Definition
