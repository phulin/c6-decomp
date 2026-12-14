#include "GameCore/Definition/resolution_effect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215020
void ResolutionEffect::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x2215040
void ResolutionEffect::SetResolutionType(const char* resolutionType) {
    m_ResolutionType = resolutionType ? resolutionType : "";
}

// Linux XP2 RVA 0x226b470
ResolutionEffect::ResolutionEffect() = default;

// Linux XP2 RVA 0x227fad0
// Linux XP2 RVA 0x227fb00
ResolutionEffect::~ResolutionEffect() = default;

// Linux XP2 RVA 0x231dd50
void ResolutionEffect::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
