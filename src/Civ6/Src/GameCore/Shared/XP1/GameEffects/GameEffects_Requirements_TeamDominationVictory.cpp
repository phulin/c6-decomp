#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_TeamDominationVictory.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/TeamDominationVictory.cpp.h"

#include <algorithm>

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

// Linux XP2 RVA 0x23c9060
bool TeamDominationVictory::GetProgress(int& current, int& total) const {
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return false;

    const auto& manager = GameCore::Context::Globals::GetPlayerManager();
    const auto& majors = manager.GetWasEverAliveMajorIDs();
    const auto& alive = manager.GetAlive();
    if (alive.size() == 0) return false;

    current = 0;
    total = 0;
    for (auto player = alive.begin(), end = alive.end(); player != end; ++player) {
        const auto& cities = (*player)->GetCities();
        if ((*player)->IsMajor() && !cities.HasEverBuiltACity()) ++total;
        for (auto city = cities.begin(), end = cities.end(); city != end; ++city) {
            const auto& instance = *city;
            if (instance.IsDelayedDeath() && !instance.IsTransferring()) continue;
            if (!instance.IsOriginalCapital()) continue;
            const auto owner = instance.GetOriginalOwner();
            if (!std::any_of(majors.begin(), majors.end(),
                // Linux XP2 RVA 0x2419020
                [owner](GameCore::PlayerTypes major) { return major == owner; })) continue;
            if ((*player)->GetTeam() == m_Team) ++current;
            ++total;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23c95f0
GameEffects::RequirementState TeamDominationVictory::Test() {
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return GameEffects::RequirementState::NeverMet;

    const auto& manager = GameCore::Context::Globals::GetPlayerManager();
    const auto& majors = manager.GetWasEverAliveMajorIDs();
    const auto& alive = manager.GetAlive();
    if (alive.size() == 0) return GameEffects::RequirementState::NeverMet;
    if (std::all_of(alive.begin(), alive.end(),
        // Linux XP2 RVA 0x24193b0
        [this](GameCore::Player::Instance* player) {
            return !player->IsAlive() || player->GetTeam() == m_Team;
        })) return GameEffects::RequirementState::AlwaysMet;

    for (auto player = alive.begin(), end = alive.end(); player != end; ++player) {
        const auto& cities = (*player)->GetCities();
        if ((*player)->IsMajor() && !cities.HasEverBuiltACity()) return GameEffects::RequirementState::NotMet;
        for (auto city = cities.begin(), end = cities.end(); city != end; ++city) {
            const auto& instance = *city;
            if (instance.IsDelayedDeath() && !instance.IsTransferring()) continue;
            if (!instance.IsOriginalCapital()) continue;
            const auto owner = instance.GetOriginalOwner();
            if (std::any_of(majors.begin(), majors.end(),
                // Linux XP2 RVA 0x24193f0
                [owner](GameCore::PlayerTypes major) { return major == owner; }) &&
                (*player)->GetTeam() != m_Team) return GameEffects::RequirementState::NotMet;
        }
    }
    return GameEffects::RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x23c9830
void TeamDominationVictory::OnCityRazed(GameCore::PlayerTypes, GameCore::City::Instance* city) {
    if (city && city->IsOriginalCapital()) Invalidate();
}

// Linux XP2 RVA 0x23c9850
void TeamDominationVictory::OnPlayerRemoved(GameCore::Player::Instance* player) {
    if (player->GetTeam() != m_Team) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDominationVictory>> autoregTeamDominationVictory;
}
