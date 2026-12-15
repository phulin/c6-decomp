#include "GameCore/Definition/EmergencyReward.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6ca0
void EmergencyReward::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6ce0
void EmergencyReward::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
    m_ModifierIDHash = modifierID ? GameCore::Utilities::MakeHash(modifierID) : 0;
}

// Linux XP2 RVA 0x2231c20
EmergencyReward::EmergencyReward() = default;

// Linux XP2 RVA 0x227b610
// Linux XP2 RVA 0x227b650
EmergencyReward::~EmergencyReward() = default;

// Linux XP2 RVA 0x231bcb0
void EmergencyReward::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x272e980
const char* EmergencyReward::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2290210
    [[nodiscard]] std::int32_t EmergencyReward::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2231ca0
    void EmergencyReward::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c7110
    void EmergencyReward::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x272e9d0
    [[nodiscard]] bool EmergencyReward::IsBottomTier() const { return m_BottomTier; }

    // Linux XP2 RVA 0x2231cb0
    void EmergencyReward::SetIsBottomTier(bool bottomTier) { m_BottomTier = bottomTier; }

    // Linux XP2 RVA 0x272e9c0
    [[nodiscard]] bool EmergencyReward::IsFirstPlace() const { return m_FirstPlace; }

    // Linux XP2 RVA 0x2231cc0
    void EmergencyReward::SetIsFirstPlace(bool firstPlace) { m_FirstPlace = firstPlace; }

    // Linux XP2 RVA 0x2231cd0
    void EmergencyReward::SetIsOnSuccess(bool onSuccess) { m_OnSuccess = onSuccess; }

    // Linux XP2 RVA 0x272e9e0
    [[nodiscard]] bool EmergencyReward::IsTopTier() const { return m_TopTier; }

    // Linux XP2 RVA 0x2231ce0
    void EmergencyReward::SetIsTopTier(bool topTier) { m_TopTier = topTier; }

    // Linux XP2 RVA 0x2939120
    [[nodiscard]] const char* EmergencyReward::GetModifierID() const { return m_ModifierID.c_str(); }

    // Linux XP2 RVA 0x272e9b0
    [[nodiscard]] bool EmergencyReward::IsOnSuccess() const { return m_OnSuccess; }

}
