#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyText.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22320b0
void GameCore::Definition::EmergencyText::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22900c0
int32 GameCore::Definition::EmergencyText::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c7c60
void GameCore::Definition::EmergencyText::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c8190
uint32 GameCore::Definition::EmergencyText::GetTypeHash() const {
    return m_TypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7570
void EmergencyText::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f75d0
void EmergencyText::SetDescriptionShorter(const char * descriptionShorter) {
    if (descriptionShorter) m_DescriptionShorter = descriptionShorter;
    else m_DescriptionShorter.Clear();
}

// Linux XP2 RVA 0x21f7630
void EmergencyText::SetExtraEffects(const char * extraEffects) {
    if (extraEffects) m_ExtraEffects = extraEffects;
    else m_ExtraEffects.Clear();
}

// Linux XP2 RVA 0x21f7690
void EmergencyText::SetExtraFailureRewards(const char * extraFailureRewards) {
    if (extraFailureRewards) m_ExtraFailureRewards = extraFailureRewards;
    else m_ExtraFailureRewards.Clear();
}

// Linux XP2 RVA 0x21f76f0
void EmergencyText::SetExtraRewards(const char * extraRewards) {
    if (extraRewards) m_ExtraRewards = extraRewards;
    else m_ExtraRewards.Clear();
}

// Linux XP2 RVA 0x21f7750
void EmergencyText::SetFlavor(const char * flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.Clear();
}

// Linux XP2 RVA 0x21f77b0
void EmergencyText::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bd60
void EmergencyText::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bd90
const char * EmergencyText::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x272ea40
const char * EmergencyText::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272ea70
const char * EmergencyText::GetDescriptionShorter() const {
    return m_DescriptionShorter.IsValid() ? m_DescriptionShorter.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272ebd0
const char * EmergencyText::GetFlavor() const {
    return m_Flavor.IsValid() ? m_Flavor.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec00
const char * EmergencyText::GetExtraEffects() const {
    return m_ExtraEffects.IsValid() ? m_ExtraEffects.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x272ec30
const char * EmergencyText::GetExtraRewards() const {
    return m_ExtraRewards.IsValid() ? m_ExtraRewards.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2231fb0
EmergencyText::EmergencyText() = default;

// Linux XP2 RVA 0x227b6f0
// Linux XP2 RVA 0x227b750
EmergencyText::~EmergencyText() = default;

} // namespace GameCore::Definition
