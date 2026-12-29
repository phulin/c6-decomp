#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.parts/CivilizationTrait.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.parts/CivilizationTraitCollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f01b0
GameCore::Definition::CivilizationTrait * CivilizationTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a7f0
    auto* row = new CivilizationTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
