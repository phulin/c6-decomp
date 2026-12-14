#include "GameEffects/Requirements/NotMet.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aaa0
const char* NotMet::GetTypeName() { return "REQUIREMENT_NOT_MET"; }

// Linux XP2 RVA 0x233aab0
void NotMet::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Not Met");
    info.Description("This requirement is always going to be marked as 'not met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x233aad0
bool NotMet::OnInitialize(const Simulation::Requirements::Parameters&) {
    SetState(GameEffects::RequirementState::NotMet);
    return true;
}

// Linux XP2 RVA 0x2430c00
NotMet::~NotMet() = default;

// Linux XP2 RVA 0x24554a0
NotMet::NotMet() = default;

} // namespace GameEffects::Requirements
