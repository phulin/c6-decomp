#include "GameCore/Definition/EmergencyText.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7570
void EmergencyText::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f75d0
void EmergencyText::SetDescriptionShorter(const char* descriptionShorter) {
    if (descriptionShorter) m_DescriptionShorter = descriptionShorter;
    else m_DescriptionShorter.reset();
}

// Linux XP2 RVA 0x21f7630
void EmergencyText::SetExtraEffects(const char* extraEffects) {
    if (extraEffects) m_ExtraEffects = extraEffects;
    else m_ExtraEffects.reset();
}

// Linux XP2 RVA 0x21f7690
void EmergencyText::SetExtraFailureRewards(const char* extraFailureRewards) {
    if (extraFailureRewards) m_ExtraFailureRewards = extraFailureRewards;
    else m_ExtraFailureRewards.reset();
}

// Linux XP2 RVA 0x21f76f0
void EmergencyText::SetExtraRewards(const char* extraRewards) {
    if (extraRewards) m_ExtraRewards = extraRewards;
    else m_ExtraRewards.reset();
}

// Linux XP2 RVA 0x21f7750
void EmergencyText::SetFlavor(const char* flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.reset();
}

// Linux XP2 RVA 0x21f77b0
void EmergencyText::SetType(const char* type) {
    m_Type = type ? type : "";
    m_TypeHash = type ? GameCore::Utilities::MakeHash(type) : 0;
}

// Linux XP2 RVA 0x2231fb0
EmergencyText::EmergencyText() = default;

// Linux XP2 RVA 0x227b6f0
// Linux XP2 RVA 0x227b750
EmergencyText::~EmergencyText() = default;

// Linux XP2 RVA 0x231bd60
void EmergencyText::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bd90
const char* EmergencyText::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x272ea40
const char* EmergencyText::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ea70
const char* EmergencyText::GetDescriptionShorter() const {
    return m_DescriptionShorter ? m_DescriptionShorter->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ebd0
const char* EmergencyText::GetFlavor() const {
    return m_Flavor ? m_Flavor->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec00
const char* EmergencyText::GetExtraEffects() const {
    return m_ExtraEffects ? m_ExtraEffects->c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec30
const char* EmergencyText::GetExtraRewards() const {
    return m_ExtraRewards ? m_ExtraRewards->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22900c0
    [[nodiscard]] std::int32_t EmergencyText::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22320b0
    void EmergencyText::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c7c60
    void EmergencyText::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22c8190
    [[nodiscard]] std::uint32_t EmergencyText::GetTypeHash() const { return m_TypeHash; }

}
