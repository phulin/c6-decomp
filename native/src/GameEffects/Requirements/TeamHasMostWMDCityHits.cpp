#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"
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

// Linux XP2 RVA 0x2395250
const char * TeamHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x2395260
void TeamHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2395b70
void TeamHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2395b80
void TeamHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *) {
    Invalidate();
}

// Linux XP2 RVA 0x2395780
// Linux XP2 RVA 0x2395800
TeamHasMostWMDCityHits::~TeamHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
