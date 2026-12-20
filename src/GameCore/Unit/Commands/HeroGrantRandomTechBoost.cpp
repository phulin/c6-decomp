#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "HeroCommandState.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <array>

namespace GameCore::Unit::Commands {

namespace {
constexpr std::uint32_t no_target = 0x2dd33302;
constexpr std::uint32_t city_target = 0xda37b136, used_city = 0x35aacf1c;
constexpr std::uint32_t camp_target = 0x4e5bd999, used_camp = 0x70e2896f;
}

// Linux XP2 RVA 0x2d86ce0
void HeroGrantRandomTechBoost::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d86d60
std::unique_ptr<HeroGrantRandomTechBoost> HeroGrantRandomTechBoost::Create(HeroCommands& state) {
    return std::make_unique<HeroGrantRandomTechBoost>(state);
}

// Linux XP2 RVA 0x2d86dd0
HeroGrantRandomTechBoost::HeroGrantRandomTechBoost(HeroCommands& state)
    : HeroBaseHandler(state, 0xa3acd12f) {
    Initialize();
}

// Linux XP2 RVA 0x2d86e20
bool HeroGrantRandomTechBoost::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto at = actor.unit.GetLocation();
    const auto* map = units().game.map;
    if (!at.IsValid() || !map) return false;

    // A later valid target suppresses all the reasons collected during this scan.
    std::array<std::string_view, 6> reasons;
    int count = 0;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = map->GetAdjacentPlot(at, dir);
        if (!plot) continue;
        switch (AnalyzePlotTarget(actor, *plot)) {
        case city_target:
        case camp_target: return true;
        case used_city: reasons[count++] = "LOC_UNITCOMMAND_FAILURE_HERO_USED_CITY"; break;
        case used_camp: reasons[count++] = "LOC_UNITCOMMAND_FAILURE_HERO_USED_FEATURE"; break;
        }
    }
    if (!count) failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
    for (int i = 0; i < count; ++i) failure(results, reasons[i]);
    return preview;
}

// Linux XP2 RVA 0x2d870e0
std::uint32_t HeroGrantRandomTechBoost::AnalyzePlotTarget(const Actor& actor, const HeroPlot& plot) const {
    const auto& cities = state.manager.world->cities;
    const auto& tile = cities.plots.at(plot.index);
    if (tile.city && tile.owner != actor.unit.owner) {
        const auto* record = city(plot);
        if (!record) return no_target;
        const auto* used = record->GetDynamicProperties().FindVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
        return used && *used ? used_city : city_target;
    }
    const auto* rules = cities.yield_rules;
    if (!rules) return no_target;
    const auto& live = rules->plots.at(plot.index);
    const auto type = live.GetImprovementType();
    if (type < 0 || type >= std::ssize(rules->defs.improvements) ||
        rules->defs.improvements[type].hash != GameCore::Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP"))
        return no_target;
    const auto* used = live.GetDynamicProperties().FindVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
    return used && *used ? used_camp : camp_target;
}

// Linux XP2 RVA 0x2d871e0
void HeroGrantRandomTechBoost::Start(Actor& actor, const Command& command) {
    auto& grants = units();
    const auto at = actor.unit.GetLocation();
    const auto* map = grants.game.map;
    if (!at.IsValid() || !map) return;
    int count = 0;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = map->GetAdjacentPlot(at, dir);
        if (!plot) continue;
        switch (AnalyzePlotTarget(actor, *plot)) {
        case city_target:
            city(*plot)->EditDynamicProperties()[UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH].Set(true);
            ++count;
            break;
        case camp_target: {
            auto& live = state.manager.world->cities.yield_rules->plots.at(plot->index);
            live.EditDynamicProperties()[UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH].Set(true);
            ++count;
            break;
        }
        }
    }
    const auto owner = actor.unit.owner;
    auto& player = grants.game.players.at(owner);
    const int era = player.GetEra();
    const auto* upkeep = player.active_upkeep();
    const auto& rules = upkeep ? upkeep->tech_rules : grants.techs;
    const int next = Simulation::GreatPeople::GetNextEra(rules.eras, era);
    const auto& effects = upkeep ? upkeep->research_effects : grants.players.at(owner).research_effects;
    auto* techs = player.EditTechs();
    if (!techs) techs = &grants.players.at(owner).techs;
    techs->GrantRandomBoostsByEra(rules, count, era, next, grants.game.gameplay, effects);
    HeroBaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d873b0
Request HeroGrantRandomTechBoost::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& registry) {
    Request request;
    request.runtime_id = registry.GetHandlerIDFromHash(0xa3acd12f);
    return request;
}

// Linux XP2 RVA 0x2d87400
HeroGrantRandomTechBoost::~HeroGrantRandomTechBoost() = default;

} // namespace GameCore::Unit::Commands
