#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
