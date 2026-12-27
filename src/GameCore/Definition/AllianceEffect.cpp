#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AllianceEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
