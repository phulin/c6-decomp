#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/SettlementPreference.cpp.h"

// Linux XP2 RVA 0x210a4a0
int32 GameCore::Definition::SettlementPreference::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ac0
void SettlementPreference::SetPreferenceType(const char * preferenceType) {
    if (preferenceType) {
        m_PreferenceType = preferenceType;
        m_PreferenceTypeHash = GameCore::Utilities::MakeHash(preferenceType);
    } else {
        m_PreferenceType.Clear();
        m_PreferenceTypeHash = 0;
    }
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/SettlementPreferenceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217b40
GameCore::Definition::SettlementPreference * SettlementPreferenceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e4c0
    auto* row = new SettlementPreference();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPreferenceType(nullptr);
    } else {
        row->SetPreferenceType(query->GetText(1));
    }
    return row;
}

} // namespace GameCore::Definition
