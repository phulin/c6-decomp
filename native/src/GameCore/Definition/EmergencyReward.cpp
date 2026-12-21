#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyReward.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2231ca0
void GameCore::Definition::EmergencyReward::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2231cb0
void GameCore::Definition::EmergencyReward::SetIsBottomTier(bool bottomTier) {
    this->m_BottomTier = bottomTier;
}

// Linux XP2 RVA 0x2231cc0
void GameCore::Definition::EmergencyReward::SetIsFirstPlace(bool firstPlace) {
    this->m_FirstPlace = firstPlace;
}

// Linux XP2 RVA 0x2231cd0
void GameCore::Definition::EmergencyReward::SetIsOnSuccess(bool onSuccess) {
    this->m_OnSuccess = onSuccess;
}

// Linux XP2 RVA 0x2231ce0
void GameCore::Definition::EmergencyReward::SetIsTopTier(bool topTier) {
    this->m_TopTier = topTier;
}

// Linux XP2 RVA 0x2290210
int32 GameCore::Definition::EmergencyReward::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c7110
void GameCore::Definition::EmergencyReward::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x272e9b0
bool GameCore::Definition::EmergencyReward::IsOnSuccess() const {
    return m_OnSuccess;
}

// Linux XP2 RVA 0x272e9c0
bool GameCore::Definition::EmergencyReward::IsFirstPlace() const {
    return m_FirstPlace;
}

// Linux XP2 RVA 0x272e9d0
bool GameCore::Definition::EmergencyReward::IsBottomTier() const {
    return m_BottomTier;
}

// Linux XP2 RVA 0x272e9e0
bool GameCore::Definition::EmergencyReward::IsTopTier() const {
    return m_TopTier;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f6ca0
void EmergencyReward::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) {
        m_EmergencyType = emergencyType;
        m_EmergencyTypeHash = GameCore::Utilities::MakeHash(emergencyType);
    } else {
        m_EmergencyType.Empty();
        m_EmergencyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f6ce0
void EmergencyReward::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
        m_ModifierIDHash = GameCore::Utilities::MakeHash(modifierID);
    } else {
        m_ModifierID.Empty();
        m_ModifierIDHash = 0;
    }
}

// Linux XP2 RVA 0x231bcb0
void EmergencyReward::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x272e980
const char * EmergencyReward::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2939120
const char * EmergencyReward::GetModifierID() const { return m_ModifierID.c_str(); }

// Linux XP2 RVA 0x2231c20
EmergencyReward::EmergencyReward() = default;

// Linux XP2 RVA 0x227b610
// Linux XP2 RVA 0x227b650
EmergencyReward::~EmergencyReward() = default;

} // namespace GameCore::Definition
