#include "Simulation/Religion/Statistics.hpp"
#include "GameEffects/Requirements/ScenarioVictory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerDominationVictory.hpp"
#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"
#include "GameEffects/Requirements/PlayerHasGoldenHordeVictory.hpp"
#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"
#include "GameCore/Game/TeamVictory.hpp"

#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/EraIs.hpp"
#include "GameEffects/Requirements/PlayerEnvironment.hpp"
#include "GameEffects/Requirements/PlayerExploitation.hpp"
#include "GameEffects/Requirements/PlayerHasMostPromotionClass.hpp"
#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"
#include "GameEffects/Requirements/PlayerStandingArmyLead.hpp"
#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"
#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"

namespace Simulation::Requirements {

ScenarioRequirement::ScenarioRequirement(ScenarioBindings& data) : data_(data) {}

namespace ev = Modifiers::Events;

bool ScenarioBindings::Register(GameEffects::RequirementSystem& system, std::uint32_t type,
                                std::string_view name) {
    auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [this] { return std::make_shared<T>(*this); };
        return true;
    };
    return bind.operator()<GameEffects::Requirements::PlayerDominationVictory>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasCompStompVictory>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasGoldenHordeVictory>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasHighestScore>() ||
           bind.operator()<GameEffects::Requirements::TeamHasAncientRivalsVictory>() ||
           bind.operator()<GameEffects::Requirements::EraIs>() ||
           bind.operator()<GameEffects::Requirements::PlayerEnvironment>() ||
           bind.operator()<GameEffects::Requirements::PlayerExploitation>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasMostPromotionClass>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasMostReligionFollowers>() ||
           bind.operator()<GameEffects::Requirements::PlayerStandingArmyLead>() ||
           bind.operator()<GameEffects::Requirements::TeamHasMostPromotionClass>() ||
           bind.operator()<GameEffects::Requirements::TeamHasMostReligionFollowers>() ||
           bind.operator()<GameEffects::Requirements::TeamHasMostTerritory>();
}

namespace {
GameEffects::IModifierObject* ResolveObject(ev::Objects& objects, const Object& ref) {
    if (!ref) return nullptr;
    const auto pooled = objects.pool.FindObject(ref->GetInstanceId());
    return pooled.get() == ref.get() ? pooled.get() : nullptr;
}
}

GameEffects::ArgumentProcessor ScenarioBindings::Arguments(const Parameters& parameters) const {
    GameEffects::ArgumentProcessor args(parameters, [this](const Object& ref) -> Modifiers::Object {
        if (!ref) return {};
        auto pooled = objects.pool.FindObject(ref->GetInstanceId());
        return pooled.get() == ref.get() ? pooled : nullptr;
    });
    args.functions = functions;
    return args;
}

int ScenarioBindings::Followers(int player) const {
    auto& cities = objects.world;
    return Simulation::Religion::ReligionStats{cities.grants.State(player).religion, cities.religions}
        .GetNumFollowers(true, false);
}

const char* ScenarioBindings::PromotionClass(const GameCore::Unit::Instance* unit) const {
    const auto* definition = unit ? unit->GetDefinition(objects.world.grants) : nullptr;
    return definition ? DeployOperations::GetPromotionClass(*definition) : nullptr;
}

// Linux XP2 RVA 0x2ba5720
int ScenarioBindings::GetNumUnitsOfPromotionClass(int player, const std::string& promotion) const {
    unsigned count = 0;
    for (const auto& [id, unit] : objects.world.grants.State(player).GetList()) {
        const auto* name = PromotionClass(&unit);
        if (!name || unit.operations.IsDelayedDeath() || name != promotion) continue;
        count += unit.military_formation == 1 ? 2 : unit.military_formation == 2 ? 3 : 1;
    }
    return static_cast<int>(count);
}

std::optional<int> ScenarioBindings::Player(const Object& ref) const {
    auto* object = ResolveObject(objects, ref);
    if (auto* player = object ? object->QueryInterface<GameEffects::IPlayerInterface>() : nullptr)
        return int(player->GetPlayerId());
    return {};
}

std::optional<int> ScenarioBindings::Team(const Object& ref) const {
    auto* object = ResolveObject(objects, ref);
    if (auto* team = object ? object->QueryInterface<GameEffects::ITeamInterface>() : nullptr)
        return int(team->GetTeam());
    return {};
}

const GameCore::Player::List* ScenarioBindings::TeamPlayers(const Object& ref) const {
    auto* object = ResolveObject(objects, ref);
    auto* team = object ? object->QueryInterface<GameEffects::ITeamInterface>() : nullptr;
    return team ? team->GetTeamPlayers() : nullptr;
}

bool ScenarioBindings::IsGame(const Object& ref) const {
    auto* context = ResolveObject(objects, ref);
    const auto* interface = context ? context->QueryInterface<GameEffects::IGameInterface>() : nullptr;
    const auto* game = dynamic_cast<const ev::GameContext*>(interface);
    return game && game->GetInitializer() == &world.game;
}

const GameCore::Player::Stats& ScenarioBindings::Stats(int player) const {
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
        const int original = CityTransfer::GetOriginalOwner(city);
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

} // namespace Simulation::Requirements
