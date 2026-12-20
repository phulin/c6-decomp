#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23844e0
const char * PlayerHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x23844f0
void PlayerHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2384c60
void PlayerHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2384c70
void PlayerHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *) {
    Invalidate();
}

// Linux XP2 RVA 0x23849e0
// Linux XP2 RVA 0x2384a60
PlayerHasMostWMDCityHits::~PlayerHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
