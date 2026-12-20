#include "GameEffects/Requirements/SpecificLeaderEliminated.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23917c0
void SpecificLeaderEliminated::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23918e0
// Linux XP2 RVA 0x2391940
SpecificLeaderEliminated::~SpecificLeaderEliminated() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23917b0
const char* SpecificLeaderEliminated::GetTypeName() {
    return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED";
}

// Linux XP2 RVA 0x2391a50
void SpecificLeaderEliminated::OnPlayerTurnStart(const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements
