#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23922b0
void TeamHasAncientRivalsVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23932a0
void TeamHasAncientRivalsVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2392d40
// Linux XP2 RVA 0x2392da0
TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23922a0
const char* TeamHasAncientRivalsVictory::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY";
}

// Linux XP2 RVA 0x2392c90
bool TeamHasAncientRivalsVictory::OnInitialize(const RequirementParameters& parameters) {
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2408240
        [this](unsigned int) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x23928b0
int TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance* p) {
    return p->EditVisibility().GetNumRevealedHexes();
}

// Linux XP2 RVA 0x23928c0
int TeamHasAncientRivalsVictory::GetNumTilesPillaged(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumtTilesPillaged();
}

// Linux XP2 RVA 0x23928d0
int TeamHasAncientRivalsVictory::GetNumCivicsCompleted(const GameCore::Player::Instance* p) {
    return p->GetCulture().GetNumCivicsCompleted(false);
}

// Linux XP2 RVA 0x23928f0
int TeamHasAncientRivalsVictory::GetNumWonders(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumWonders();
}

// Linux XP2 RVA 0x2393200
int TeamHasAncientRivalsVictory::GetScore(const GameCore::Player::Instance* p) {
    return p->GetScore();
}

// Linux XP2 RVA 0x2393290
int TeamHasAncientRivalsVictory::GetPlayerID(const GameCore::Player::Instance* p) {
    return static_cast<int>(p->GetID());
}

} // namespace GameEffects::Requirements
