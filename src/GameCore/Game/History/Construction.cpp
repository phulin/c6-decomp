#include "GameCore/Game/History/Construction.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::History {
namespace {
constexpr Hash resource_type = 0x3bda8bb9, district_type = 0xb68a2b28, improvement_type = 0x52ab403e;

bool owns_trait(const GameCore::Game::History::Manager& manager, Id owner, Id trait) {
    if (trait == -1 || Hash(owner) >= manager.traits.size()) return false;
    const auto& traits = manager.traits[owner];
    const auto contains = [&](auto rows) { return std::ranges::find(rows, trait) != rows.end(); };
    return traits.civilization && traits.leader &&
           (contains(*traits.civilization) || contains(*traits.leader));
}

Id definition_index(const auto& rows, const char* name) {
    const Hash hash = GameCore::Utilities::MakeHash(name);
    const auto row = std::ranges::find_if(rows, [hash](const auto& def) { return def.hash == hash; });
    return row == rows.end() ? -1 : Id(row - rows.begin());
}

// World-first and subsequent player-first records are mutually exclusive.
std::optional<Hash> first_for_player(const GameCore::Game::History::IHistoricMomentDispatcher& dispatcher, Id owner, Hash world, Hash player) {
    if (!dispatcher.HasMoment(world, -1)) return world;
    if (dispatcher.HasMoment(world, owner) || dispatcher.HasMoment(player, owner)) return {};
    return player;
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3890
bool ResourceMonopolyGained::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().resource_monopoly_gained.Subscribe(
            [dispatcher = *this](Simulation::History::Id player, Simulation::History::Id resource) { dispatcher.OnSignal(player, resource); }));
    return true;
}

// Linux XP2 RVA 0x29e3900
void ResourceMonopolyGained::OnSignal(Simulation::History::Id player, Simulation::History::Id resource) const {
    if (player == -1 || resource == -1) return;
    const auto type = Simulation::History::first_for_player(*this, player, 0x7c499bd1, 0x0f4a6687);
    if (!type) return;
    Moment moment(*type, player, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::resource_type, resource);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6890
bool NationalParkCreatedDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().park_constructed.Subscribe(
            [dispatcher = *this](Simulation::History::Id player, Simulation::PlotCoord plot) { dispatcher.OnSignal(player, plot); }));
    return true;
}

// Linux XP2 RVA 0x29e6900
void NationalParkCreatedDispatcher::OnSignal(Simulation::History::Id player, Simulation::PlotCoord plot) const {
    if (player == -1 || !plot.IsValid()) return;
    Moment moment(HasMoment(0x41fc35d4, -1) ? 0x9b99cf7d : 0x41fc35d4, player, plot);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e69a0
bool ProjectCompletedMomentDispatcher::Initialize() {
    constexpr const char* names[] = {"PROJECT_MANHATTAN_PROJECT", "PROJECT_OPERATION_IVY",
                                    "PROJECT_LAUNCH_EARTH_SATELLITE", "PROJECT_LAUNCH_MOON_LANDING",
                                    "PROJECT_LAUNCH_MARS_BASE", "PROJECT_LAUNCH_EXOPLANET_EXPEDITION"};
    const Simulation::ProjectDefinitions definitions(manager.eras.people.projects);
    for (std::size_t i = 0; i < projects.size(); ++i) projects[i] = definitions.FindIndex(names[i]);
    auto& game = manager.eras.game;
    if (game.game_attached && std::ranges::any_of(projects, [](Simulation::History::Id id) { return id != -1; }))
        manager.dispatcher_listeners.push_back(game.GetSignals().project_completed.Subscribe(
            [dispatcher = *this](const GameCore::City::Instance* city, Simulation::History::Id project) {
                dispatcher.OnProjectCompleted(city, project);
            }));
    return true;
}

// Linux XP2 RVA 0x29ead00
void ProjectCompletedMomentDispatcher::OnProjectCompleted(const GameCore::City::Instance* city, Simulation::History::Id project) const {
    const auto it = std::ranges::find(projects, project);
    if (!city || project == -1 || it == projects.end()) return;
    const Simulation::History::Id owner = city->GetOwner();
    const auto& game = manager.eras.game;
    bool first_for_owner = false, first_in_world = true;
    for (Simulation::History::Id id : game.GetWasEverAlive()) {
        const auto* player = game.GetPlayer(id);
        const auto* stats = player ? player->GetStats() : nullptr;
        if (!stats) throw std::logic_error("project moment requires player statistics");
        const Simulation::History::Id count = stats->projects.GetNumProjectsAdvanced(project);
        if (player->GetID() == owner) first_for_owner = count == 1;
        else if (count > 0) first_in_world = false;
    }
    if (!first_for_owner) return;
    constexpr Simulation::History::Hash world[] = {0x29ef36a2, 0x8df27a48, 0xa1c27ccd, 0xd539c8d1};
    constexpr Simulation::History::Hash personal[] = {0x92c7dd38, 0x7bd92320, 0x1f577b4e, 0x5a3fd253, 0x8787dc28, 0x709d62a2};
    const auto index = it - projects.begin();
    Moment moment(first_in_world && index >= 2 ? world[index - 2] : personal[index], owner, Simulation::PlotCoord::Default());
    moment.SetExtraData(0x6305dd79, project);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e59a0
bool DistrictConstructedMomentDispatcher::Initialize() {
    constexpr const char* names[] = {"DISTRICT_CAMPUS", "DISTRICT_COMMERCIAL_HUB", "DISTRICT_HARBOR",
        "DISTRICT_HOLY_SITE", "DISTRICT_INDUSTRIAL_ZONE", "DISTRICT_THEATER",
        "DISTRICT_NEIGHBORHOOD", "DISTRICT_CANAL"};
    const auto& rows = manager.cities.terrain.builder.yields.defs.districts;
    for (std::size_t i = 0; i < districts.size(); ++i) districts[i] = Simulation::History::definition_index(rows, names[i]);
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().district_constructed.Subscribe(
            [dispatcher = *this](const Simulation::DistrictWork* district, bool built) {
                dispatcher.OnDistrictConstructed(district, built);
            }));
    return true;
}

// Linux XP2 RVA 0x29e9c00
void DistrictConstructedMomentDispatcher::OnDistrictConstructed(const Simulation::DistrictWork* district, bool built) const {
    if (!district || !built) return;
    const auto& rules = manager.cities.terrain.builder.yields;
    const auto& signals = manager.eras.game.GetSignals();
    const Simulation::History::Id type = district->GetType();
    if (Simulation::History::Hash(type) >= rules.defs.districts.size() ||
        (!signals.districts.empty() && !district->GetDefinition(signals.districts))) return;
    const Simulation::History::Id owner = district->GetOwner(rules);
    const auto record = [&](Simulation::History::Hash hash) {
        Moment moment(hash, owner, district->GetLocation(rules.map));
        moment.SetExtraData(Simulation::History::district_type, type);
        if (const auto* city = manager.cities.GetCity(district->GetOwner(rules), district->GetCityID()))
            moment.SetCityName(city->name);
        HandleMoment(moment);
    };
    if (Simulation::History::Hash(type) < signals.district_traits.size() &&
        Simulation::History::owns_trait(manager, owner, signals.district_traits[type].trait) &&
        !HasMomentWithData(0x0ee0af24, Simulation::History::district_type, type, owner))
        record(0x0ee0af24);

    const auto& yields = rules.defs.types;
    const Simulation::History::Id yield[] = {yields.science, yields.gold, yields.gold, yields.faith, yields.production, yields.culture};
    constexpr Simulation::History::Id minimum[] = {3, 4, 4, 3, 4, 3};
    constexpr Simulation::History::Hash moments[] = {0x675dbc7a, 0x7369db2b, 0xdd68b623, 0xfff1742e, 0x6a0af64d, 0xd286dae5};
    for (std::size_t i = 0; i < std::size(moments); ++i) {
        if (type != districts[i] || !district->yields ||
            district->yields->GetAdjacencyYield(yield[i], false) < minimum[i]) continue;
        if (!HasMoment(moments[i], owner)) record(moments[i]);
        return;
    }
    if (type == districts[6]) {
        if (const auto hash = Simulation::History::first_for_player(*this, owner, 0x9e852eed, 0x21bc8721)) record(*hash);
    } else if (type == districts[7] && !HasMoment(0x47cb51a0, owner)) {
        record(0x47cb51a0);
    }
}

// Linux XP2 RVA 0x29e6550
bool ImprovementConstructedMomentDispatcher::Initialize() {
    constexpr const char* names[] = {"IMPROVEMENT_BEACH_RESORT", "IMPROVEMENT_MOUNTAIN_TUNNEL",
        "IMPROVEMENT_GEOTHERMAL_PLANT", "IMPROVEMENT_SOLAR_FARM", "IMPROVEMENT_WIND_FARM",
        "IMPROVEMENT_OFFSHORE_WIND_FARM", "IMPROVEMENT_INDUSTRY", "IMPROVEMENT_CORPORATION"};
    const auto& rows = manager.cities.terrain.builder.yields.defs.improvements;
    for (std::size_t i = 0; i < improvements.size(); ++i) improvements[i] = Simulation::History::definition_index(rows, names[i]);
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().improvement_constructed.Subscribe(
            [dispatcher = *this](const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& params) {
                dispatcher.OnImprovementConstructed(plot, params);
            }));
    return true;
}

// Linux XP2 RVA 0x29ea460
void ImprovementConstructedMomentDispatcher::OnImprovementConstructed(
    const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& params) const {
    const auto& world = manager.cities.terrain.builder;
    const Simulation::History::Id type = params.type;
    if (!plot || Simulation::History::Hash(type) >= world.definitions.size()) return;
    const Simulation::History::Id owner = world.game.plots.at(plot->index).GetImprovementOwner();
    if (owner == -1 || params.flag) return;
    const auto& rules = world.yields;
    const auto owning_city = [&] {
        const auto key = Simulation::TeleportOperations::GetOwningCity(rules.plots.at(plot->index));
        return manager.cities.GetCity(key.owner, key.id);
    };
    const auto record = [&](Simulation::History::Hash hash, const GameCore::City::Instance* city, bool business = false) {
        Moment moment(hash, owner, plot->GetLocation());
        if (business) {
            const Simulation::History::Id resource = Simulation::GrowthPlots::GetResourceType(rules.plots.at(plot->index));
            if (resource != -1) moment.SetExtraData(Simulation::History::resource_type, resource);
        } else {
            moment.SetExtraData(Simulation::History::improvement_type, type);
        }
        if (city) moment.SetCityName(city->name);
        HandleMoment(moment);
    };
    if (Simulation::History::owns_trait(manager, owner, world.definitions[type].trait) &&
        !HasMomentWithData(0x72f5bd20, Simulation::History::improvement_type, type, owner))
        record(0x72f5bd20, nullptr);

    for (std::size_t i = 0; i < rules.defs.yields.size(); ++i) {
        if (rules.features.GetPlotYield(plot->index, Simulation::History::Id(i)) <= 0) continue;
        if (!HasMoment(0xd2b63f0d, owner)) {
            if (const auto* city = owning_city()) record(0xd2b63f0d, city);
        }
        break;
    }

    const auto pos = std::ranges::find(improvements, type);
    if (pos == improvements.end()) return;
    // All four renewable power improvements share one pair of awards.
    struct Awards { Simulation::History::Hash world, personal; };
    constexpr Awards awards[] = {{0xd9ebdae2, 0x8e32c7f4}, {0xe43edfed, 0xeb9d972e},
        {0xa23b6cb2, 0x5a4512e7}, {0xc0690881, 0x9463a5fd}, {0x8cfaa979, 0x1a433746}};
    constexpr int group[] = {0, 1, 2, 2, 2, 2, 3, 4};
    const int index = group[pos - improvements.begin()];
    const auto [first, subsequent] = awards[index];
    if (const auto hash = Simulation::History::first_for_player(*this, owner, first, subsequent))
        record(*hash, index == 1 ? nullptr : owning_city(), index >= 3);
}

// XP2 pending 0x29ed710
void DistrictConstructedMomentDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed710: push   rbx
    0x29ed711: mov    rbx,rdi
    0x29ed714: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed719: mov    rdi,rbx
    0x29ed71c: pop    rbx
    0x29ed71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed710);
}

// XP2 pending 0x29f1780
void DistrictConstructedMomentDispatcher::Construct() {
    /* XP2 assembly
    0x29f1780: push   rbx
    0x29f1781: mov    rbx,rdi
    0x29f1784: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1789: mov    rax,QWORD PTR [rip+0x1126d90]        # 3b18520 <vtable for GameCore::Game::History::DistrictConstructedMomentDispatcher+0x47cb8>
    0x29f1790: add    rax,0x10
    0x29f1794: mov    QWORD PTR [rbx],rax
    0x29f1797: pop    rbx
    0x29f1798: ret
    */
    ::xp2::unimplemented(0x29f1780);
}

// XP2 pending 0x29ed7f0
void ImprovementConstructedMomentDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed7f0: push   rbx
    0x29ed7f1: mov    rbx,rdi
    0x29ed7f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed7f9: mov    rdi,rbx
    0x29ed7fc: pop    rbx
    0x29ed7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed7f0);
}

// XP2 pending 0x29f23e0
void ImprovementConstructedMomentDispatcher::Construct() {
    /* XP2 assembly
    0x29f23e0: push   rbx
    0x29f23e1: mov    rbx,rdi
    0x29f23e4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f23e9: mov    rax,QWORD PTR [rip+0x111fb40]        # 3b11f30 <vtable for GameCore::Game::History::ImprovementConstructedMomentDispatcher+0x414e8>
    0x29f23f0: add    rax,0x10
    0x29f23f4: mov    QWORD PTR [rbx],rax
    0x29f23f7: pop    rbx
    0x29f23f8: ret
    */
    ::xp2::unimplemented(0x29f23e0);
}

// XP2 pending 0x29ed830
void NationalParkCreatedDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed830: push   rbx
    0x29ed831: mov    rbx,rdi
    0x29ed834: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed839: mov    rdi,rbx
    0x29ed83c: pop    rbx
    0x29ed83d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed830);
}

// XP2 pending 0x29f27b0
void NationalParkCreatedDispatcher::Construct() {
    /* XP2 assembly
    0x29f27b0: push   rbx
    0x29f27b1: mov    rbx,rdi
    0x29f27b4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f27b9: mov    rax,QWORD PTR [rip+0x111f0f0]        # 3b118b0 <vtable for GameCore::Game::History::NationalParkCreatedDispatcher+0x40dc8>
    0x29f27c0: add    rax,0x10
    0x29f27c4: mov    QWORD PTR [rbx],rax
    0x29f27c7: pop    rbx
    0x29f27c8: ret
    */
    ::xp2::unimplemented(0x29f27b0);
}

// XP2 pending 0x29ed850
void ProjectCompletedMomentDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed850: push   rbx
    0x29ed851: mov    rbx,rdi
    0x29ed854: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed859: mov    rdi,rbx
    0x29ed85c: pop    rbx
    0x29ed85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed850);
}

// XP2 pending 0x29f2a80
void ProjectCompletedMomentDispatcher::Construct() {
    /* XP2 assembly
    0x29f2a80: push   rbx
    0x29f2a81: mov    rbx,rdi
    0x29f2a84: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2a89: mov    rax,QWORD PTR [rip+0x11240b0]        # 3b16b40 <vtable for GameCore::Game::History::ProjectCompletedMomentDispatcher+0x46008>
    0x29f2a90: add    rax,0x10
    0x29f2a94: mov    QWORD PTR [rbx],rax
    0x29f2a97: pop    rbx
    0x29f2a98: ret
    */
    ::xp2::unimplemented(0x29f2a80);
}

// XP2 pending 0x29ed550
void ResourceMonopolyGained::Destruct() {
    /* XP2 assembly
    0x29ed550: push   rbx
    0x29ed551: mov    rbx,rdi
    0x29ed554: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed559: mov    rdi,rbx
    0x29ed55c: pop    rbx
    0x29ed55d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed550);
}

// XP2 pending 0x29eeb70
void ResourceMonopolyGained::Construct() {
    /* XP2 assembly
    0x29eeb70: push   rbx
    0x29eeb71: mov    rbx,rdi
    0x29eeb74: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29eeb79: mov    rax,QWORD PTR [rip+0x1132130]        # 3b20cb0 <vtable for GameCore::Game::History::ResourceMonopolyGained+0x508a8>
    0x29eeb80: add    rax,0x10
    0x29eeb84: mov    QWORD PTR [rbx],rax
    0x29eeb87: pop    rbx
    0x29eeb88: ret
    */
    ::xp2::unimplemented(0x29eeb70);
}

} // namespace GameCore::Game::History
