#include "Serialization/NpcStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/PropertyStream.hpp"
#include "Serialization/StringStream.hpp"

namespace Serialization {
namespace {
namespace camps = GameCore::Barbarian;
namespace cities = GameCore::FreeCities;
namespace defs = GameCore::Definitions;
namespace wire = Simulation::MessageStream;
using wire::Read;
using wire::Write;
using Globals = GameCore::Context::Globals;
using Component = GameCore::Player::ComponentID;

void requireDefinitions() {
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing NPC definitions");
}

void version(std::istream& in, int expected) {
    int saved;
    Read(in, saved);
    if (saved != expected) throw std::invalid_argument("unsupported NPC record version");
}

void writeList(std::ostream& out, const auto& list, auto write) {
    if (list.size() > UINT32_MAX) throw std::length_error("NPC list exceeds wire count");
    Write(out, std::uint32_t(list.size()));
    for (const auto& item : list) write(item);
}

void readList(std::istream& in, auto& list, auto read) {
    std::uint32_t count;
    Read(in, count);
    if (count > INT32_MAX) throw std::invalid_argument("invalid NPC list count");
    list.clear();
    // Never reserve an unchecked wire size. A truncated record stops at its first missing field.
    for (std::uint32_t i = 0; i < count; ++i) read(list.emplace_back());
}

Simulation::NpcPlayer* readPlayer(std::istream& in, Simulation::NpcPlayer* bound,
                                  const Simulation::NpcGame* game) {
    int id;
    Read(in, id);
    if (id == -1) return nullptr;
    auto* player = game && game->resolve_player ? game->resolve_player(id) : bound;
    if (!player || player->id != id) throw std::invalid_argument("unresolved NPC player");
    // The game loads both managers after the player roster. The simulator
    // adapters borrow the same units and trees as the restored AI control.
    if (game && player->live) {
        auto& actor = *player->live;
        if (actor.GetID() != id) throw std::invalid_argument("wrong live NPC player");
        if (actor.behavior_trees) player->BindTrees(actor.GetBehaviorTreeManager());
        if (auto* roster = actor.EditUnits(); roster && actor.ai_control) {
            player->units.clear();
            for (auto& unit : roster->units.Native())
                player->units.push_back(&actor.GetAiControlManager().trackUpgrade(unit));
        }
    }
    return player;
}

void writeCities(std::ostream& out, const std::vector<Simulation::TribeCity>& list) {
    writeList(out, list, [&](const auto& city) {
        Write(out, Component(GameCore::PlayerTypes(city.owner), city.id, Component::CITY));
    });
}

void readCities(std::istream& in, std::vector<Simulation::TribeCity>& list) {
    readList(in, list, [&](auto& city) {
        Component id;
        Read(in, id);
        if (id.GetType() != Component::CITY) throw std::invalid_argument("invalid tribe city component");
        city = {int(id.GetOwner()), id.GetID()};
    });
}

using Properties = Simulation::ClanProperties;
constexpr std::pair<std::uint32_t, std::optional<int> Properties::*> clanKeys[] = {
    {0x2e7b14d7, &Properties::last_raid}, {0x0e6087ac, &Properties::last_bribe},
    {0x5e92bc93, &Properties::last_hire}, {0x7aecdbb9, &Properties::last_incite},
    {0x7597d9a4, &Properties::inciter}, {0x0b1365e2, &Properties::incited_against}
};

void writeProperties(std::ostream& out, const Properties& properties) {
    auto map = properties.other;
    for (const auto& [key, member] : clanKeys)
        if (auto value = properties.*member) map.SetVariant(key, *value);
    wire::WriteProperties(out, map, wire::PropertyKeys::empty_names);
}

void readProperties(std::istream& in, Properties& properties) {
    auto& map = properties.other;
    wire::ReadProperties(in, map);
    for (const auto& [key, member] : clanKeys) {
        auto& field = properties.*member;
        field.reset();
        if (const auto* value = map.FindVariant(key)) {
            if (value->type != 2 || value->flags || value->modifiers)
                throw std::invalid_argument("invalid clan action property");
            field = value->AsInt();
            map.erase(key);
        }
    }
}

void writeMask(std::ostream& out, const std::vector<bool>& mask, const auto& rows) {
    const auto count = rows.GetCount();
    if (mask.size() != count) throw std::invalid_argument("NPC mask and definition count disagree");
    Write(out, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        Write(out, rows.At(i)->GetTypeHash());
        Write(out, mask[i]);
    }
}

void readMask(std::istream& in, std::vector<bool>& mask, const auto& rows) {
    mask.assign(rows.GetCount(), false);
    std::uint32_t count;
    Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto index = ReadHashToIndex(in, rows);
        bool enabled;
        Read(in, enabled);
        if (index >= 0) mask.at(index) = enabled;
    }
}
} // namespace

// Linux XP2 RVA 0x282d290
OStream& operator<<(OStream& stream, const camps::CampLocation& camp) {
    Write(stream.bytes, 1);
    Write(stream.bytes, camp.GetPlotIndex());
    return stream;
}

// Linux XP2 RVA 0x282d2d0
IStream& operator>>(IStream& stream, camps::CampLocation& camp) {
    version(stream.bytes, 1);
    int plot;
    Read(stream.bytes, plot);
    camp.SetPlotIndex(plot);
    return stream;
}

// Linux XP2 RVA 0x2636d80
OStream& operator<<(OStream& stream, const camps::UniqueUnitClaimData& claim) {
    Write(stream.bytes, 3);
    requireDefinitions();
    WriteIndexToHash(stream.bytes, unsigned(claim.m_eUnitType), defs::GetUnitDefinitions());
    Write(stream.bytes, claim.m_iTribeIndex);
    Write(stream.bytes, claim.m_iTurnClaimed);
    return stream;
}

// Linux XP2 RVA 0x2636dd0
IStream& operator>>(IStream& stream, camps::UniqueUnitClaimData& claim) {
    version(stream.bytes, 3);
    requireDefinitions();
    claim.m_eUnitType = GameCore::UnitTypes(ReadHashToIndex(stream.bytes, defs::GetUnitDefinitions()));
    Read(stream.bytes, claim.m_iTribeIndex);
    Read(stream.bytes, claim.m_iTurnClaimed);
    return stream;
}

// Linux XP2 RVA 0x2636cb0
OStream& operator<<(OStream& stream, const camps::ClansManager& clans) {
    Write(stream.bytes, 3);
    writeList(stream.bytes, clans.unique_claims, [&](const auto& claim) { stream << claim; });
    Write(stream.bytes, clans.m_iUniqueUnitClaimCounter);
    return stream;
}

// Linux XP2 RVA 0x2636d00
IStream& operator>>(IStream& stream, camps::ClansManager& clans) {
    version(stream.bytes, 3);
    readList(stream.bytes, clans.unique_claims, [&](auto& claim) { stream >> claim; });
    Read(stream.bytes, clans.m_iUniqueUnitClaimCounter);
    return stream;
}

// Linux XP2 RVA 0x2825230
OStream& operator<<(OStream& stream, const camps::Instance::ClanPlayerStats& stats) {
    auto& out = stream.bytes;
    Write(out, 15);
    for (int count : stats.counts) Write(out, count);
    writeList(out, stats.hired, [&](auto unit) {
        requireDefinitions();
        WriteIndexToHash(out, unsigned(unit), defs::GetUnitDefinitions());
    });
    for (int turn : stats.last_turns) Write(out, turn);
    return stream;
}

// Linux XP2 RVA 0x28252e0
IStream& operator>>(IStream& stream, camps::Instance::ClanPlayerStats& stats) {
    auto& in = stream.bytes;
    version(in, 15);
    for (auto& count : stats.counts) Read(in, count);
    readList(in, stats.hired, [&](auto& unit) {
        requireDefinitions();
        unit = GameCore::UnitTypes(ReadHashToIndex(in, defs::GetUnitDefinitions()));
    });
    for (auto& turn : stats.last_turns) Read(in, turn);
    return stream;
}

// Linux XP2 RVA 0x2824c40
OStream& operator<<(OStream& stream, const camps::Instance& tribe) {
    auto& out = stream.bytes;
    Write(out, 15);
    if (!tribe.player) throw std::invalid_argument("missing tribe player");
    Write(out, tribe.player->id);
    requireDefinitions();
    WriteIndexToHash(out, tribe.name, defs::GetBarbarianTribeNameDefinitions());
    Write(out, tribe.index);
    Write(out, tribe.camp);
    Write(out, tribe.alive);
    for (int field : {tribe.rampage_target, tribe.boldness, tribe.max_scouts, tribe.scouts,
                      tribe.turns_since_scout_death, tribe.max_military, tribe.military, tribe.turns_since_spawn,
                      tribe.percent_ranged, tribe.interval, tribe.melee, tribe.ranged, tribe.siege, tribe.support})
        Write(out, field);
    writeList(out, tribe.needed, [&](const auto& tag) { wire::WriteString(out, tag); });
    Write(out, tribe.scouting_tree);
    Write(out, tribe.raiding_tree);
    Write(out, tribe.attack_tree);
    writeCities(out, tribe.scouted);
    writeCities(out, tribe.raided);
    Write(out, tribe.raid_score);
    Write(out, tribe.turns_in_enemy_territory);
    writeProperties(out, tribe.GetDynamicProperties());
    writeList(out, tribe.clan_techs, [&](int tech) { WriteIndexToHash(out, tech, defs::GetTechnologyDefinitions()); });
    Write(out, tribe.steal_cooldown);
    Write(out, tribe.conversion);
    writeList(out, tribe.bribes, [&](int turns) { Write(out, turns); });
    writeList(out, tribe.stats, [&](const auto& stats) { stream << stats; });
    writeList(out, tribe.incite_targets, [&](const auto& target) {
        Write(out, target.first);
        Write(out, target.second);
    });
    return stream;
}

// Linux XP2 RVA 0x2824e50
IStream& operator>>(IStream& stream, camps::Instance& tribe) {
    auto& in = stream.bytes;
    version(in, 15);
    tribe.player = readPlayer(in, tribe.player, nullptr);
    if (!tribe.player) throw std::invalid_argument("missing tribe player");
    requireDefinitions();
    tribe.name = ReadHashToIndex(in, defs::GetBarbarianTribeNameDefinitions());
    Read(in, tribe.index);
    Read(in, tribe.camp);
    Read(in, tribe.alive);
    for (int* field : {&tribe.rampage_target, &tribe.boldness, &tribe.max_scouts, &tribe.scouts,
                       &tribe.turns_since_scout_death, &tribe.max_military, &tribe.military, &tribe.turns_since_spawn,
                       &tribe.percent_ranged, &tribe.interval, &tribe.melee, &tribe.ranged, &tribe.siege, &tribe.support})
        Read(in, *field);
    readList(in, tribe.needed, [&](auto& tag) { wire::ReadString(in, tag); });
    Read(in, tribe.scouting_tree);
    Read(in, tribe.raiding_tree);
    Read(in, tribe.attack_tree);
    readCities(in, tribe.scouted);
    readCities(in, tribe.raided);
    Read(in, tribe.raid_score);
    Read(in, tribe.turns_in_enemy_territory);
    readProperties(in, tribe.EditDynamicProperties());
    readList(in, tribe.clan_techs, [&](int& tech) { tech = ReadHashToIndex(in, defs::GetTechnologyDefinitions()); });
    Read(in, tribe.steal_cooldown);
    Read(in, tribe.conversion);
    readList(in, tribe.bribes, [&](int& turns) { Read(in, turns); });
    readList(in, tribe.stats, [&](auto& stats) { stream >> stats; });
    readList(in, tribe.incite_targets, [&](auto& target) {
        Read(in, target.first);
        Read(in, target.second);
    });
    return stream;
}

// Linux XP2 RVA 0x282d310
OStream& operator<<(OStream& stream, const camps::Manager& manager) {
    auto& out = stream.bytes;
    Write(out, 5);
    Write(out, manager.player ? manager.player->id : -1);
    Write(out, manager.desired_camps);
    Write(out, manager.num_camps);
    Write(out, manager.total_camps_placed);
    Write(out, manager.control_priority);
    requireDefinitions();
    WriteIndexToHash(out, manager.improvement, defs::GetImprovementDefinitions());
    Write(out, manager.ignore_improvement);
    writeList(out, manager.allowed_raid_turn, [&](int turn) { Write(out, turn); });
    writeList(out, manager.GetTribes(), [&](const auto& tribe) { stream << tribe; });
    writeList(out, manager.previous_camps, [&](const auto& camp) { stream << camp; });
    return stream << *manager.GetClansManager();
}

// Linux XP2 RVA 0x282d410
IStream& operator>>(IStream& stream, camps::Manager& manager) {
    auto& in = stream.bytes;
    version(in, 5);
    manager.player = readPlayer(in, manager.player, manager.game);
    Read(in, manager.desired_camps);
    Read(in, manager.num_camps);
    Read(in, manager.total_camps_placed);
    Read(in, manager.control_priority);
    requireDefinitions();
    manager.improvement = ReadHashToIndex(in, defs::GetImprovementDefinitions());
    Read(in, manager.ignore_improvement);
    readList(in, manager.allowed_raid_turn, [&](int& turn) { Read(in, turn); });
    readList(in, manager.EditTribes(), [&](auto& tribe) {
        tribe.player = manager.player;
        stream >> tribe;
    });
    readList(in, manager.previous_camps, [&](auto& camp) { stream >> camp; });
    stream >> *manager.EditClansManager();
    if (manager.player) {
        manager.InitializeSignals();
        std::vector<int> order;
        if (const auto* map = Globals::GetMap()) {
            // Region evaluators are derived state. Rebuild their plot and
            // area membership from the same map that supplied the roster.
            if (manager.player->live && manager.player->live->game == &map->game) {
                manager.plots.resize(map->grid.GetPlotCount());
                for (int i = 0; i < std::ssize(manager.plots); ++i) {
                    const auto* region = map->View(i).GetRegion();
                    const auto* area = region ? map->GetAreas().Get(region->GetArea()) : nullptr;
                    manager.plots[i].region = region ? region->GetID() : -1;
                    manager.plots[i].area_size = area ? area->GetPlotCount() : -1;
                }
            }
            for (const auto& region : map->GetRegions().instances.entries)
                if (region) order.push_back(region->GetID());
        }
        manager.InitializeCampEvaluators(order);
    }
    return stream;
}

// Linux XP2 RVA 0x294b990
OStream& operator<<(OStream& stream, const cities::Instance& city) {
    auto& out = stream.bytes;
    Write(out, 5);
    if (!city.parent) throw std::invalid_argument("missing free city player");
    Write(out, city.parent->id);
    Write(out, city.index);
    Write(out, city.location);
    Write(out, city.alive);
    Write(out, city.turns_since_unit);
    Write(out, city.urban_defenses);
    Write(out, city.retaliation_target);
    Write(out, city.retaliation_tree);
    requireDefinitions();
    writeMask(out, city.buildable_units, defs::GetUnitDefinitions());
    writeMask(out, city.buildable_walls, defs::GetBuildingDefinitions());
    return stream;
}

// Linux XP2 RVA 0x294ba50
IStream& operator>>(IStream& stream, cities::Instance& city) {
    auto& in = stream.bytes;
    version(in, 5);
    city.parent = readPlayer(in, city.parent, nullptr);
    if (!city.parent) throw std::invalid_argument("missing free city player");
    Read(in, city.index);
    Read(in, city.location);
    Read(in, city.alive);
    Read(in, city.turns_since_unit);
    Read(in, city.urban_defenses);
    Read(in, city.retaliation_target);
    Read(in, city.retaliation_tree);
    requireDefinitions();
    readMask(in, city.buildable_units, defs::GetUnitDefinitions());
    readMask(in, city.buildable_walls, defs::GetBuildingDefinitions());
    return stream;
}

// Linux XP2 RVA 0x294d890
OStream& operator<<(OStream& stream, const cities::Manager& manager) {
    auto& out = stream.bytes;
    Write(out, 3);
    Write(out, manager.player ? manager.player->id : -1);
    Write(out, manager.control_priority);
    writeList(out, manager.cities, [&](const auto& city) { stream << city; });
    return stream;
}

// Linux XP2 RVA 0x294d930
IStream& operator>>(IStream& stream, cities::Manager& manager) {
    auto& in = stream.bytes;
    version(in, 3);
    manager.player = readPlayer(in, manager.player, manager.game);
    Read(in, manager.control_priority);
    readList(in, manager.cities, [&](auto& city) {
        city.parent = manager.player;
        stream >> city;
    });
    manager.InitializeSignals();
    return stream;
}

} // namespace Serialization
