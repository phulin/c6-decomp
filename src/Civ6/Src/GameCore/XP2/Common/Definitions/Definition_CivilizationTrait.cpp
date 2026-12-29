#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.parts/CivilizationTrait.auto.inl"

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

// Linux XP2 RVA 0x21f0130
void CivilizationTrait::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0170
void CivilizationTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
        m_TraitTypeHash = GameCore::Utilities::MakeHash(traitType);
    } else {
        m_TraitType.Empty();
        m_TraitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0250
const char * CivilizationTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationTraits";
}

// Linux XP2 RVA 0x21f0260
const char * CivilizationTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TraitType FROM CivilizationTraits ORDER BY rowid";
}

} // namespace GameCore::Definition
