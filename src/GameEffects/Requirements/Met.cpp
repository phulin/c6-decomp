#include "GameEffects/Requirements/Met.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aa20
const char* Met::GetTypeName() { return "REQUIREMENT_MET"; }

// Linux XP2 RVA 0x233aa30
void Met::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Met");
    info.Description("This requirement is always going to be marked as 'met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x233aa50
bool Met::OnInitialize(const Simulation::Requirements::Parameters&) {
    SetState(GameEffects::RequirementState::Met);
    return true;
}

// Linux XP2 RVA 0x2430bc0
Met::~Met() = default;

// Linux XP2 RVA 0x24544c0
Met::Met() = default;

} // namespace GameEffects::Requirements
