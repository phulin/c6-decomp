#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Requirements/PlayerDominationVictory.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Transfer.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25bed80
PlayerDominationVictory::PlayerDominationVictory(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x23ba690
void PlayerDominationVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ba6a0
bool PlayerDominationVictory::GetProgress(int& current, int& total) const {
    if (m_PlayerId == -1) return false;
    const auto& majors = data_.world.GetWasEverAliveMajorIDs();
    const auto& alive = data_.world.game.GetAlive();
    if (alive.empty()) return false;
    current = total = 0;
    for (int player : alive) {
        if (data_.world.game.IsMajor(player) && !data_.world.HasEverBuiltACity(player)) ++total;
        const auto& roster = data_.world.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!data_.world.CountsForDomination(city)) continue;
            const auto owner = Simulation::CityTransfer::GetOriginalOwner(city);
            if (!std::ranges::any_of(majors,
                // Linux XP2 RVA 0x2412d40
                [owner](int major) { return major == owner; })) continue;
            if (player == m_PlayerId) ++current;
            ++total;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23ba8a0
bool PlayerDominationVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    m_PlayerId = data_.Player(GetSubject()).value_or(-1);
    if (m_PlayerId == -1) return true;
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x2412e20
        [this](const GameCore::City::Instance* city, bool) { OnCityBuiltOrDestroyed(city); });
    handles_[1] = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x2412f00
        [this](const GameCore::City::Instance* city) { OnCityBuiltOrDestroyed(city); });
    handles_[2] = signals.city_razed.Subscribe(
        // Linux XP2 RVA 0x2412fe0
        [this](int player, const GameCore::City::Instance* city) { OnCityRazed(player, city); });
    handles_[3] = signals.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x24130c0
        [this](int player) { OnPlayerRemoved(player); });
    return true;
}

// Linux XP2 RVA 0x23bab40
// Linux XP2 RVA 0x23bac10
PlayerDominationVictory::~PlayerDominationVictory() { Disconnect(handles_); }

// Linux XP2 RVA 0x23bac30
GameEffects::RequirementState PlayerDominationVictory::Test() {
    if (m_PlayerId == -1) return GameEffects::RequirementState::NeverMet;
    const auto& majors = data_.world.GetWasEverAliveMajorIDs();
    const auto& game = data_.world.game;
    const auto& alive = game.GetAlive();
    if (alive.empty()) return GameEffects::RequirementState::NeverMet;
    if (std::ranges::all_of(alive,
        // Linux XP2 RVA 0x24130d0
        [&](int p) { return !game.turn_state(p).IsAlive() || p == m_PlayerId; }))
        return GameEffects::RequirementState::AlwaysMet;
    for (int player : alive) {
        if (game.IsMajor(player) && !data_.world.HasEverBuiltACity(player)) return GameEffects::RequirementState::NotMet;
        const auto& roster = data_.world.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!data_.world.CountsForDomination(city)) continue;
            const auto owner = Simulation::CityTransfer::GetOriginalOwner(city);
            if (std::ranges::any_of(majors,
                // Linux XP2 RVA 0x2413110
                [owner](int major) { return major == owner; }) && player != m_PlayerId)
                return GameEffects::RequirementState::NotMet;
        }
    }
    return GameEffects::RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x23bae60
void PlayerDominationVictory::OnCityBuiltOrDestroyed(const GameCore::City::Instance* city) {
    if (city && (city->key.owner == m_PlayerId || Simulation::CityTransfer::IsOriginalCapital(*city))) Invalidate();
}

// Linux XP2 RVA 0x23baeb0
void PlayerDominationVictory::OnCityRazed(int, const GameCore::City::Instance* city) {
    if (city && Simulation::CityTransfer::IsOriginalCapital(*city)) Invalidate();
}

// Linux XP2 RVA 0x23baed0
void PlayerDominationVictory::OnPlayerRemoved(int player) {
    if (player != m_PlayerId) Invalidate();
}

} // namespace GameEffects::Requirements
