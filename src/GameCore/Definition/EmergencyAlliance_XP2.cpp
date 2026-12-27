#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyAlliance_XP2.cpp.h"

















namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.Clear();
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char * uIBackgroundPrefix) {
    if (uIBackgroundPrefix) m_UIBackgroundPrefix = uIBackgroundPrefix;
    else m_UIBackgroundPrefix.Clear();
}

// Linux XP2 RVA 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char * uIType) {
    if (uIType) m_UIType = uIType;
    else m_UIType.Clear();
    m_UITypeHash = uIType ? GameCore::Utilities::MakeHash(uIType) : 0;
}





// Linux XP2 RVA 0x231bbf0
const char * EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x227b460
// Linux XP2 RVA 0x227b4b0
EmergencyAlliance_XP2::~EmergencyAlliance_XP2() = default;







} // namespace GameCore::Definition
