#include "GameEffects/Requirements/TeamDominationVictory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9040
const char * TeamDominationVictory::GetTypeName() { return "REQUIREMENT_TEAM_DOMINATION_VICTORY"; }

// Linux XP2 RVA 0x23c9050
void TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9500
// Linux XP2 RVA 0x23c95d0
TeamDominationVictory::~TeamDominationVictory() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
    m_OnCityRazedEventHandle.Unsubscribe();
    m_OnPlayerRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c9820
void TeamDominationVictory::OnCityBuiltOrDestroyed(GameCore::City::Instance *) {
    Invalidate();
}

// Linux XP2 RVA 0x23c9260
bool TeamDominationVictory::OnInitialize(const RequirementParameters& parameters) {
    m_Team = GameCore::TeamTypes::NO_TEAM;
    const auto& subject = GetSubject();
    if (subject) {
        if (const auto* view = subject->QueryInterface<ITeamInterface>()) m_Team = view->GetTeam();
    }
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2419100
        [this](GameCore::City::Instance* city, bool) {
            OnCityBuiltOrDestroyed(city);
        });
    m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x24191e0
        [this](GameCore::City::Instance* city) {
            OnCityBuiltOrDestroyed(city);
        });
    m_OnCityRazedEventHandle = signals.OnCityRazed.Subscribe(
        // Linux XP2 RVA 0x24192c0
        [this](GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance* city) {
            OnCityRazed(ePrevOwner, city);
        });
    m_OnPlayerRemovedEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x24193a0
        [this](GameCore::Player::Instance* player) {
            OnPlayerRemoved(player);
        });
    return true;
}

} // namespace GameEffects::Requirements
