#include "c6/requirements/scenario_victory.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/requirements/requirement_system.hpp"
#include "c6/requirements/requirements_player_domination_victory.hpp"
#include "c6/requirements/requirements_player_has_comp_stomp_victory.hpp"
#include "c6/requirements/requirements_player_has_golden_horde_victory.hpp"
#include "c6/requirements/requirements_player_has_highest_score.hpp"
#include "c6/requirements/requirements_team_has_ancient_rivals_victory.hpp"
#include "c6/requirements/requirements_team_has_most_territory.hpp"
#include "c6/victory/team_victory.hpp"

namespace c6::requirements {
namespace ev = modifiers::events;

bool ScenarioBindings::Register(modifiers::RequirementSystem& system, std::uint32_t type,
                                std::string_view name) {
    auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [this] { return std::make_shared<T>(*this); };
        return true;
    };
    return bind.operator()<PlayerDominationVictory>() ||
           bind.operator()<PlayerHasCompStompVictory>() ||
           bind.operator()<PlayerHasGoldenHordeVictory>() ||
           bind.operator()<PlayerHasHighestScore>() ||
           bind.operator()<TeamHasAncientRivalsVictory>() ||
           bind.operator()<TeamHasMostTerritory>();
}

namespace {
template<class I>
const I* ResolveInterface(ev::Objects& objects, const Object& ref) {
    if (!ref) return nullptr;
    const auto pooled = objects.pool.FindObject(ref->instance_id);
    return pooled.get() == ref.get() ? dynamic_cast<const I*>(pooled.get()) : nullptr;
}
}

std::optional<int> ScenarioBindings::Player(const Object& ref) const {
    if (auto* player = ResolveInterface<ev::PlayerInterface>(objects, ref)) return player->GetPlayerId();
    return {};
}

std::optional<int> ScenarioBindings::Team(const Object& ref) const {
    if (auto* team = ResolveInterface<ev::TeamInterface>(objects, ref)) return team->GetTeam();
    return {};
}

const std::vector<int>* ScenarioBindings::TeamPlayers(const Object& ref) const {
    auto* team = ResolveInterface<ev::TeamInterface>(objects, ref);
    return team ? team->GetTeamPlayers() : nullptr;
}

bool ScenarioBindings::IsGame(const Object& ref) const {
    auto* game = ResolveInterface<ev::GameInterface>(objects, ref);
    return game && game->GetGame() == &world.game;
}

const stats::Stats& ScenarioBindings::Stats(int player) const {
    const auto* stats = world.game.players.at(player).GetStats();
    if (!stats) throw std::logic_error("missing player statistics");
    return *stats;
}

// Linux XP2 RVA 0x2a59fd0
unsigned ScenarioBindings::GetAICitiesCaptured(int player, bool never_human) const {
    const auto& players = world.transfers.cities.players;
    const auto it = players.find(player);
    if (it == players.end()) return 0;
    unsigned count = 0;
    for (const auto& [id, city] : it->second.cities) {
        if (city.queue.effects.delayed_death) continue;
        const int original = city_transfer::GetOriginalOwner(city);
        if (original == -1 || original == player) continue;
        const auto& game = world.game;
        if (!game.players.at(original).IsAI(game.config) || !game.IsMajor(original)) continue;
        if (never_human && !game.config.GetPlayerConfiguration(original).GetNickName().empty()) continue;
        ++count;
    }
    return count;
}

void ScenarioRequirement::Disconnect(std::span<Unsubscribe> handles) {
    for (auto& remove : handles) if (remove) std::exchange(remove, {})();
}

PlayerStandings ScenarioRequirement::Measure(const ScenarioBindings& data,
    std::span<const int> players, PlayerMetric metric) {
    PlayerStandings result;
    result.reserve(players.size());
    for (int player : players) result.push_back({player, metric(data, player)});
    return result;
}

void ScenarioRequirement::Accumulate(PlayerStandings& points, const PlayerStandings& scores) {
    for (auto row : scores) {
        const auto it = std::ranges::find(points, row.player, &PlayerPoints::player);
        if (it == points.end()) points.push_back(row);
        else it->points = static_cast<int>(static_cast<unsigned>(it->points) + row.points);
    }
}

void ScenarioRequirement::KeepLeaders(PlayerStandings& scores) {
    auto best = std::ranges::max_element(scores, {}, &PlayerPoints::points);
    if (best != scores.end())
        std::erase_if(scores, [high = best->points](auto row) { return row.points != high; });
}

bool ScenarioRequirement::Includes(const PlayerStandings& scores, int player) {
    return std::ranges::find(scores, player, &PlayerPoints::player) != scores.end();
}

int ScenarioRequirement::LowestId(const PlayerStandings& scores) {
    return std::ranges::min_element(scores, {}, &PlayerPoints::player)->player;
}

} // namespace c6::requirements
