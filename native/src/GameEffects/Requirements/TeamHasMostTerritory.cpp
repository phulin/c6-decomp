#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2394bb0
void TeamHasMostTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2395240
void TeamHasMostTerritory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2394e00
// Linux XP2 RVA 0x2394e60
TeamHasMostTerritory::~TeamHasMostTerritory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2394ba0
const char* TeamHasMostTerritory::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_TERRITORY";
}

// Linux XP2 RVA 0x2394d50
bool TeamHasMostTerritory::OnInitialize(const RequirementParameters& parameters) {
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2409350
        [this](unsigned int) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x2394d40
int TeamHasMostTerritory::GetTerritorySize(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumOwnedTiles();
}

} // namespace GameEffects::Requirements
