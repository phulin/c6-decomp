#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/EmergencyText.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyText.cpp.h"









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



// Linux XP2 RVA 0x231bd90
const char * EmergencyText::GetTypeName() const {
    return m_Type.c_str();
}













} // namespace GameCore::Definition
