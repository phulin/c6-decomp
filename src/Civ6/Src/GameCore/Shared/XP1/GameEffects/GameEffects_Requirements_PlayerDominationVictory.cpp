#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDominationVictory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/PlayerDominationVictory.cpp.h"

#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23ba690
void PlayerDominationVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ba6a0
bool PlayerDominationVictory::GetProgress(int& current, int& total) const {
    if (m_PlayerId == GameCore::PlayerTypes(-1)) return false;

    const auto& manager = GameCore::Context::Globals::GetPlayerManager();
    const auto& majors = manager.GetWasEverAliveMajorIDs();
    const auto& alive = manager.GetAlive();
    if (alive.size() == 0) return false;

    current = 0;
    total = 0;
    auto player = alive.begin();
    const auto playerEnd = alive.end();
    for (; player != playerEnd; ++player) {
        const auto& cities = (*player)->GetCities();
        if ((*player)->IsMajor() && !cities.HasEverBuiltACity()) ++total;

        auto city = cities.begin();
        const auto cityEnd = cities.end();
        for (; city != cityEnd; ++city) {
            const auto& instance = *city;
            if (instance.IsDelayedDeath() && !instance.IsTransferring()) continue;
            if (!instance.IsOriginalCapital()) continue;

            const auto owner = instance.GetOriginalOwner();
            if (!std::any_of(majors.begin(), majors.end(),
                // Linux XP2 RVA 0x2412d40
                [owner](GameCore::PlayerTypes majorPlayer) {
                    return majorPlayer == owner;
                }))
                continue;

            if ((*player)->GetID() == m_PlayerId) ++current;
            ++total;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23ba8a0
bool PlayerDominationVictory::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto& subject = GetSubject();
    if (subject) {
        auto* player = subject->QueryInterface<GameEffects::IPlayerInterface>();
        if (player) m_PlayerId = player->GetPlayerId();
    }

    if (m_PlayerId != GameCore::PlayerTypes(-1)) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(
            // Linux XP2 RVA 0x2412e20
            [this](GameCore::City::Instance* city, bool) { OnCityBuiltOrDestroyed(city); });
        m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
            // Linux XP2 RVA 0x2412f00
            [this](GameCore::City::Instance* city) { OnCityBuiltOrDestroyed(city); });
        m_OnCityRazedEventHandle = signals.OnCityRazed.Subscribe(
            // Linux XP2 RVA 0x2412fe0
            [this](GameCore::PlayerTypes owner, GameCore::City::Instance* city) { OnCityRazed(owner, city); });
        m_OnPlayerRemovedEventHandle = signals.OnPlayerDestroyed.Subscribe(
            // Linux XP2 RVA 0x24130c0
            [this](GameCore::Player::Instance* player) { OnPlayerRemoved(player); });
    }
    return true;
}

// Linux XP2 RVA 0x23bab40
// Linux XP2 RVA 0x23bac10
PlayerDominationVictory::~PlayerDominationVictory() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
    m_OnCityRazedEventHandle.Unsubscribe();
    m_OnPlayerRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23ba680
const char* PlayerDominationVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_DOMINATION_VICTORY";
}

// Linux XP2 RVA 0x23bac30
GameEffects::RequirementState PlayerDominationVictory::Test() {
    if (m_PlayerId == GameCore::PlayerTypes(-1)) return GameEffects::RequirementState::NeverMet;

    const auto& manager = GameCore::Context::Globals::GetPlayerManager();
    const auto& majors = manager.GetWasEverAliveMajorIDs();
    const auto& alive = manager.GetAlive();
    if (alive.size() == 0) return GameEffects::RequirementState::NeverMet;

    if (std::all_of(alive.begin(), alive.end(),
        // Linux XP2 RVA 0x24130d0
        [this](GameCore::Player::Instance* player) {
            return !player->IsAlive() || player->GetID() == m_PlayerId;
        }))
        return GameEffects::RequirementState::AlwaysMet;

    auto player = alive.begin();
    const auto playerEnd = alive.end();
    for (; player != playerEnd; ++player) {
        const auto& cities = (*player)->GetCities();
        if ((*player)->IsMajor() && !cities.HasEverBuiltACity())
            return GameEffects::RequirementState::NotMet;

        auto city = cities.begin();
        const auto cityEnd = cities.end();
        for (; city != cityEnd; ++city) {
            const auto& instance = *city;
            if (instance.IsDelayedDeath() && !instance.IsTransferring()) continue;
            if (!instance.IsOriginalCapital()) continue;

            const auto owner = instance.GetOriginalOwner();
            if (std::any_of(majors.begin(), majors.end(),
                // Linux XP2 RVA 0x2413110
                [owner](GameCore::PlayerTypes majorPlayer) {
                    return majorPlayer == owner;
                }) &&
                (*player)->GetID() != m_PlayerId)
                return GameEffects::RequirementState::NotMet;
        }
    }
    return GameEffects::RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x23bae60
void PlayerDominationVictory::OnCityBuiltOrDestroyed(GameCore::City::Instance* city) {
    if (city && (city->GetOwner() == m_PlayerId || city->IsOriginalCapital())) Invalidate();
}

// Linux XP2 RVA 0x23baeb0
void PlayerDominationVictory::OnCityRazed(GameCore::PlayerTypes, GameCore::City::Instance* city) {
    if (city && city->IsOriginalCapital()) Invalidate();
}

// Linux XP2 RVA 0x23baed0
void PlayerDominationVictory::OnPlayerRemoved(GameCore::Player::Instance* player) {
    if (player->GetID() != m_PlayerId) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDominationVictory>> autoregPlayerDominationVictory;
}
