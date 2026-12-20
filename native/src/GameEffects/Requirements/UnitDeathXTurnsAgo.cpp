#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396530
void UnitDeathXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396770
// Linux XP2 RVA 0x23967d0
UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo() {
    m_OnTurnProgressed.Unsubscribe();
}

// Linux XP2 RVA 0x2396520
const char* UnitDeathXTurnsAgo::GetTypeName() {
    return "REQUIREMENT_UNITDEATH_X_TURNS_AGO";
}

} // namespace GameEffects::Requirements
