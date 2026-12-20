#include "GameEffects/Requirements/PlayerHasDesiredLuxury.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23811b0
const char * PlayerHasDesiredLuxury::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DESIRED_LUXURY"; }

// Linux XP2 RVA 0x23811c0
void PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2381640
// Linux XP2 RVA 0x23817b0
PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    m_OnImprovementConstructedHandle.Unsubscribe();
    m_OnImprovementDestroyedHandle.Unsubscribe();
    m_OnImprovementPillagedHandle.Unsubscribe();
    m_OnImprovementRepairedHandle.Unsubscribe();
    m_OnCityConqueredHandle.Unsubscribe();
    m_OnTradeDealEnacted.Unsubscribe();
    m_OnTradeDealExpired.Unsubscribe();
    m_OnTradeDealReneged.Unsubscribe();
}

} // namespace GameEffects::Requirements
