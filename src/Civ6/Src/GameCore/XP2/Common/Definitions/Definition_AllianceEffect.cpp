#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllianceEffect.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AllianceEffect.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8fb0
void AllianceEffect::SetAllianceType(const char * allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.Clear();
}

// Linux XP2 RVA 0x21e9010
void AllianceEffect::SetModifierID(const char * modifierID) {
    if (modifierID) m_ModifierID = modifierID;
    else m_ModifierID.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AllianceEffectCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9070
GameCore::Definition::AllianceEffect * AllianceEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221a30
    auto* row = new AllianceEffect();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllianceType(nullptr);
    } else {
        row->SetAllianceType(query->GetText(1));
    }
    row->SetLevelRequirement(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetModifierID(nullptr);
    } else {
        row->SetModifierID(query->GetText(3));
    }
    return row;
}

} // namespace GameCore::Definition
