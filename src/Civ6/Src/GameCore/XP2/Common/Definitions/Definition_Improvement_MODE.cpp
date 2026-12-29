#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODECollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cae0
const char * Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}

GameCore::Definition::Improvement_MODE * Improvement_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c050
    auto* row = new Improvement_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCorporation(query->GetBool(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsIndustry(query->GetBool(3));
    return row;
}

} // namespace GameCore::Definition
