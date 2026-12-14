#include "c6/requirements/requirements_player_domination_victory.hpp"

#include "c6/initialization/player_events.hpp"
#include "c6/victory/team_victory.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/city_transfer/city_transfer.hpp"

namespace c6::requirements {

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
            const auto owner = city_transfer::GetOriginalOwner(city);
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
bool PlayerDominationVictory::OnInitialize(const Parameters&) {
    Disconnect(handles_);
    m_PlayerId = data_.Player(GetSubject()).value_or(-1);
    if (m_PlayerId == -1) return true;
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x2412e20
        [this](const found_city::Record* city, bool) { OnCityBuiltOrDestroyed(city); });
    handles_[1] = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x2412f00
        [this](const found_city::Record* city) { OnCityBuiltOrDestroyed(city); });
    handles_[2] = signals.city_razed.Subscribe(
        // Linux XP2 RVA 0x2412fe0
        [this](int player, const found_city::Record* city) { OnCityRazed(player, city); });
    handles_[3] = signals.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x24130c0
        [this](int player) { OnPlayerRemoved(player); });
    return true;
}

// Linux XP2 RVA 0x23bab40
// Linux XP2 RVA 0x23bac10
PlayerDominationVictory::~PlayerDominationVictory() { Disconnect(handles_); }

// Linux XP2 RVA 0x23bac30
State PlayerDominationVictory::Test() {
    if (m_PlayerId == -1) return NeverMet;
    const auto& majors = data_.world.GetWasEverAliveMajorIDs();
    const auto& game = data_.world.game;
    const auto& alive = game.GetAlive();
    if (alive.empty()) return NeverMet;
    if (std::ranges::all_of(alive,
        // Linux XP2 RVA 0x24130d0
        [&](int p) { return !game.turn_state(p).IsAlive() || p == m_PlayerId; }))
        return AlwaysMet;
    for (int player : alive) {
        if (game.IsMajor(player) && !data_.world.HasEverBuiltACity(player)) return NotMet;
        const auto& roster = data_.world.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!data_.world.CountsForDomination(city)) continue;
            const auto owner = city_transfer::GetOriginalOwner(city);
            if (std::ranges::any_of(majors,
                // Linux XP2 RVA 0x2413110
                [owner](int major) { return major == owner; }) && player != m_PlayerId)
                return NotMet;
        }
    }
    return AlwaysMet;
}

// Linux XP2 RVA 0x23bae60
void PlayerDominationVictory::OnCityBuiltOrDestroyed(const found_city::Record* city) {
    if (city && (city->key.owner == m_PlayerId || city_transfer::IsOriginalCapital(*city))) Invalidate();
}

// Linux XP2 RVA 0x23baeb0
void PlayerDominationVictory::OnCityRazed(int, const found_city::Record* city) {
    if (city && city_transfer::IsOriginalCapital(*city)) Invalidate();
}

// Linux XP2 RVA 0x23baed0
void PlayerDominationVictory::OnPlayerRemoved(int player) {
    if (player != m_PlayerId) Invalidate();
}

} // namespace c6::requirements
