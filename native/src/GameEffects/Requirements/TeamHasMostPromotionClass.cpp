#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2393b80
void TeamHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2394600
void TeamHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x23941c0
// Linux XP2 RVA 0x2394290
TeamHasMostPromotionClass::~TeamHasMostPromotionClass() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2393b70
const char* TeamHasMostPromotionClass::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS";
}

} // namespace GameEffects::Requirements
