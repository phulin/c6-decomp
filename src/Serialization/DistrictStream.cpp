#include "GameCore/District/AppealYieldChange.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/DistrictYields.hpp"
#include "GameCore/City/Founding.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/DistrictStream.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "Serialization/MessageStream.hpp"
#include "Serialization/PropertyStream.hpp"

#include "Serialization/RecycledStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/StringStream.hpp"

#include <algorithm>
#include <memory>
#include <set>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using MessageStream::Read;
using MessageStream::Write;
using Hashes = DistrictStream::Hashes;
using In = std::istream;
using Out = std::ostream;
constexpr Id instance_version = 15;
constexpr Hash slot_count = 1u << 16, container_version = 0x10001;

template<class T = Id>
T take(In& in) {
    T result;
    Read(in, result);
    return result;
}

Id index(Hashes keys, Hash key) {
    if (key < keys.size()) return Id(key);
    const auto it = std::ranges::find(keys, key);
    return it == keys.end() ? -1 : Id(it - keys.begin());
}

Hash hash(Hashes keys, Id value) {
    if (Hash(value) < keys.size()) return keys[value];
    return index(keys, Hash(value)) < 0 ? none : Hash(value);
}

void write_array(Out& out, Hashes keys, const auto& values) {
    if (keys.size() != values.size()) throw std::invalid_argument("district array size mismatch");
    Write(out, Hash(keys.size()));
    for (std::size_t i = 0; i < keys.size(); ++i) {
        Write(out, keys[i]);
        Write(out, values[i]);
    }
}

void read_array(In& in, Hashes keys, auto& values) {
    values.resize(keys.size());
    for (auto n = take<Hash>(in); n; --n) {
        const auto i = index(keys, take<Hash>(in));
        const auto value = take(in);
        if (i >= 0) values[i] = value;
    }
}

template<class Rows, class Writer>
void write_list(Out& out, const Rows& rows, Writer write) {
    if (rows.size() > UINT32_MAX) throw std::length_error("district sequence too large");
    Write(out, Hash(rows.size()));
    for (const auto& row : rows) write(row);
}

template<class Rows, class Reader>
void read_list(In& in, Rows& rows, Reader read) {
    rows.clear();
    for (auto n = take<Hash>(in); n; --n) read(rows.emplace_back());
}

void check_slot(std::vector<bool>& used, Hash slot) {
    if (slot >= used.size() || used[slot])
        throw std::invalid_argument("invalid or duplicate district slot");
    used[slot] = true;
}
} // namespace

// Linux XP2 RVA 0x291cc10
Out& DistrictStream::WriteMirror(Out& out, const GameCore::District::AdjacencyBonusMirror& row) const {
    Write(out, instance_version);
    Write(out, hash(yields, int(row.m_eYieldToMirror)));
    Write(out, hash(yields, int(row.m_eYieldToGrant)));
    return Write(out, row.m_iMirrorCount);
}

// Linux XP2 RVA 0x291cc70
In& DistrictStream::ReadMirror(In& in, GameCore::District::AdjacencyBonusMirror& row) const {
    take(in);
    row.m_eYieldToMirror = GameCore::YieldTypes(index(yields, take<Hash>(in)));
    row.m_eYieldToGrant = GameCore::YieldTypes(index(yields, take<Hash>(in)));
    return Read(in, row.m_iMirrorCount);
}

// Linux XP2 RVA 0x291cd20
In& DistrictStream::ReadAppeal(In& in, DistrictAppeal& row) const {
    take(in);
    row.yield = index(yields, take<Hash>(in));
    Read(in, row.minimum);
    return Read(in, row.amount);
}

// Appeal changes and the transient deletion flag are absent from this operator.
// Linux XP2 RVA 0x291cd70
Out& DistrictStream::WriteInstance(Out& out, const DistrictConstruction::Placed& site) const {
    const auto& d = site.work;
    Write(out, instance_version);
    Write(out, d.id);
    Write(out, d.GetLocation(world.terrain.builder.yields.map));
    Write(out, d.city_id);
    Serialization::WriteIndexToHash(out, d.GetType(), districts);
    Write(out, site.damage.garrison_damage);
    Write(out, site.damage.outer_damage);
    Write(out, site.damage.last_turn_damaged);
    Write(out, site.defenses.attacks_remaining);
    Write(out, d.cost);
    Write(out, d.IsComplete());
    MessageStream::WriteProperties(out, d.GetDynamicProperties(), MessageStream::PropertyKeys::empty_names);
    write_array(out, yields, site.instance.StreamValue(site.instance.m_aYieldChanges).values);
    write_array(out, yields, site.instance.StreamValue(site.instance.m_aBaseYieldChanges).values);
    write_array(out, yields, site.instance.StreamValue(site.instance.m_aYieldAdjacencyModifiers).values);
    Write(out, site.instance.GetExtraRegionalRange());
    Write(out, site.instance.GetExtraRegionalEntertainment());
    Write(out, site.instance.GetExtraEntertainment());
    write_array(out, yields, site.instance.StreamValue(site.instance.m_aExtraRegionalYields).values);
    write_array(out, yields, site.instance.StreamValue(site.instance.m_aTourismAdjacencyYieldModifier).values);
    Write(out, site.instance.GetTourismChange());
    write_list(out, site.instance.AdjacencyMirrors(), [&](const auto& row) { WriteMirror(out, row); });
    const auto& points = site.instance.PointChanges();
    if (person_classes.size() != points.size()) throw std::invalid_argument("district class count mismatch");
    Write(out, Hash(points.size()));
    for (unsigned i = 0; i < points.size(); ++i) {
        Write(out, person_classes[i]);
        Write(out, points[i].GetRaw());
    }
    Write(out, site.instance.GetGreatPersonPointMultiplier());
    Write(out, site.instance.GetGreatPersonPointAdjuster());
    Write(out, site.instance.GetAirSlotsModifier());
    Write(out, site.instance.GetWithinOneHexEspionageDefenseBonus());
    Write(out, site.damage.besieged);
    return Write(out, d.IsPillaged());
}

namespace {
void set_position(DistrictWork& d, const GameCore::Map::Improvement::Yields& rules, DistrictStream::Position pos) {
    d.id = d.combat->id = pos.id;
    d.SetLocation(rules.map, pos.location.x, pos.location.y);
    d.native->GetAutoArchive().SetID(d.GetComponentID(rules).GetBits());
    auto* y = d.yields;
    if (y->plot.index == pos.plot) return;
    // DistrictYields borrows a plot by reference. Rebind that reference at
    // the same address, preserving all arrays and the unsaved appeal list.
    DistrictYields moved{rules, d.state, *rules.map.GetPlot(pos.plot),
                         std::move(y->changes), std::move(y->base_changes),
                         std::move(y->adjacency_percent), std::move(y->appeal), std::move(y->mirrors)};
    std::destroy_at(y);
    std::construct_at(y, std::move(moved));
}
} // namespace

// Linux XP2 RVA 0x291cf60
DistrictWork& DistrictStream::ReadInstance(In& in, Storage& storage, DistrictWork* occupied,
                                           Position* pending) const {
    const auto version = take(in);
    const auto id = take<Hash>(in);
    const auto location = take<PlotCoord>(in);
    const auto& rules = world.terrain.builder.yields;
    const auto* plot = rules.map.GetPlot(location);
    if (!plot) throw std::invalid_argument("missing district plot");
    if (occupied && ((occupied->id & 0xffff) != (id & 0xffff) ||
                     (!pending && occupied->plot != plot->index)))
        throw std::invalid_argument("district outside occupied slot");
    auto it = storage.find(occupied ? occupied->plot : plot->index);
    if (occupied) {
        if (it == storage.end() || &it->second.work != occupied)
            throw std::invalid_argument("mismatched district placement storage");
    } else {
        if (it != storage.end()) throw std::invalid_argument("duplicate district plot");
        it = storage.try_emplace(plot->index, rules, *plot, person_classes.size(), &world).first;
    }
    auto& site = it->second;
    auto& d = site.work;
    if (site.instance.YieldCount() != yields.size())
        throw std::invalid_argument("district yield catalog size mismatch");
    const Position pos{id, location, plot->index};
    if (pending) *pending = pos;
    else set_position(d, rules, pos);
    Read(in, d.city_id);
    d.SetType(Serialization::ReadHashToIndex(in, districts));
    Read(in, site.damage.garrison_damage);
    Read(in, site.damage.outer_damage);
    Read(in, site.damage.last_turn_damaged);
    Read(in, site.defenses.attacks_remaining);
    Read(in, d.cost);
    Read(in, d.state.complete);
    MessageStream::ReadProperties(in, d.EditDynamicProperties());
    read_array(in, yields, site.instance.StreamValue(site.instance.m_aYieldChanges).values);
    if (version >= 9) read_array(in, yields, site.instance.StreamValue(site.instance.m_aBaseYieldChanges).values);
    read_array(in, yields, site.instance.StreamValue(site.instance.m_aYieldAdjacencyModifiers).values);
    if (version >= 2) Read(in, site.instance.StreamValue(site.instance.m_iExtraRegionalRange));
    if (version >= 2) Read(in, site.instance.StreamValue(site.instance.m_iExtraRegionalEntertainment));
    if (version >= 10) Read(in, site.instance.StreamValue(site.instance.m_iExtraEntertainment));
    if (version >= 2) read_array(in, yields, site.instance.StreamValue(site.instance.m_aExtraRegionalYields).values);
    if (version >= 14) read_array(in, yields, site.instance.StreamValue(site.instance.m_aTourismAdjacencyYieldModifier).values);
    if (version >= 3) Read(in, site.instance.StreamValue(site.instance.m_iTourismChange));
    if (version >= 4) read_list(in, site.instance.StreamValue(site.instance.m_aYieldAdjacencyMirrors),
                                [&](auto& row) { ReadMirror(in, row); });
    if (version >= 5) {
        for (auto n = take<Hash>(in); n; --n) {
            const auto type = index(person_classes, take<Hash>(in));
            site.instance.SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(type),
                                                    GameCore::FixedPoint::FromRaw(take(in)));
        }
    }
    if (version >= 11) Read(in, site.instance.StreamValue(site.instance.m_iGreatPersonPointMultiplier));
    if (version >= 12) Read(in, site.instance.StreamValue(site.instance.m_iGreatPersonPointAdder));
    if (version >= 6) Read(in, site.instance.StreamValue(site.instance.m_iAirSlotsModifier));
    if (version >= 15) Read(in, site.instance.StreamValue(site.instance.m_iWithinOneHexEspionageDefenseBonus));
    if (version >= 7) Read(in, site.damage.besieged);
    if (version >= 13) d.SetPillaged(take<bool>(in));
    return d;
}

// Linux XP2 RVA 0x2ae3000
Out& DistrictStream::WriteContainer(Out& out) const {
    const auto capacity = manager.slot_capacity;
    const auto& free = manager.free_slots;
    if (capacity > slot_count || capacity % 8 || manager.districts.size() + free.size() != capacity)
        throw std::invalid_argument("invalid district capacity");
    Write(out, container_version);
    Write(out, Hash{16});
    Write(out, capacity);
    Write(out, manager.GetCount());
    std::vector<bool> used(capacity);
    for (const auto& [id, work] : manager.districts) {
        const Hash slot = id & 0xffff;
        check_slot(used, slot);
        if (!work || work->id != id) throw std::invalid_argument("district ID differs from roster");
        const auto it = world.placed.find(work->plot);
        if (it == world.placed.end() || &it->second.work != work)
            throw std::invalid_argument("district outside placement storage");
        Write(out, slot);
        WriteInstance(out, it->second);
    }
    Write(out, manager.district_serial);
    Write(out, Hash(free.size()));
    Write(out, free.empty() ? none : Hash(free.front()));
    Write(out, free.empty() ? none : Hash(free.back()));
    for (Hash slot : free) {
        check_slot(used, slot);
        Write(out, slot);
    }
    return out;
}

// Placement owns the objects. Destroy releases the player index and its slots.
// Linux XP2 RVA 0x2ae4b70
void DistrictStream::DestroyContainer(GameCore::Player::Districts& roster) {
    roster.Clear();
    roster.free_slots.clear();
    roster.slot_capacity = 0;
}

namespace {
void link_roster(DistrictConstruction::World&, GameCore::Player::Districts&, GameCore::Player::Districts&, DistrictStream::Storage&);

void unlink_plot(DistrictConstruction::World& world, const DistrictWork& work) {
    auto& builder = world.terrain.builder;
    auto& plot = builder.yields.plots.at(work.plot);
    if (plot.district == &work.state) plot.district = nullptr;
    auto& tile = builder.game.plots.at(work.plot);
    if (tile.district_id == work.id) {
        tile.SetDistrict(none);
        tile.district = -1;
    }
}

// The placement map is shared between players. Only this manager's indexed
// nodes die with its blocks. Drop local borrowed views without gameplay removal.
void release_placements(DistrictConstruction::World& world, GameCore::Player::Districts& manager) {
    const auto owner = manager.GetPlayer().GetID();
    auto& builder = world.terrain.builder;
    auto& rules = builder.yields;
    if (auto cities = builder.game.players.find(owner); cities != builder.game.players.end()) {
        for (auto& city : cities->second.cities.Native()) {
            if (auto* production = city.queue.effects.districts; production && &production->Roster() == &manager)
                production->districts.clear();
            city.plot_state.districts.clear();
            if (city.yields) {
                for (auto& slot : city.yields->buildings) {
                    const auto* state = slot.prerequisite;
                    if (state && state->instance && manager.districts.contains(state->instance->id) &&
                        manager.districts.at(state->instance->id) == state->instance)
                        slot.prerequisite = nullptr;
                }
            }
        }
    }
    for (auto& view : rules.cities)
        if (view.key.owner == owner) view.districts.clear();
    for (const auto& [id, work] : manager.districts) {
        unlink_plot(world, *work);
        if (world.unregister_district) world.unregister_district(owner, *work);
    }
}
} // namespace

// Linux XP2 RVA 0x2ae3240
In& DistrictStream::ReadContainer(In& in, GameCore::Player::Districts& roster, Storage& storage) const {
    const bool live = &roster == &manager;
    if (live != (&storage == &world.placed))
        throw std::invalid_argument("district manager and placement storage differ");
    for (const auto& [id, work] : roster.districts) {
        if (!work || work->id != id || !storage.contains(work->plot) || &storage.at(work->plot).work != work ||
            work->yields != &storage.at(work->plot).yields || work->combat != &storage.at(work->plot).damage ||
            &work->yields->rules != &world.terrain.builder.yields ||
            (live && std::size_t(work->plot) >= world.terrain.builder.game.plots.size()))
            throw std::invalid_argument("district outside placement storage");
    }
    const auto tag = take<Hash>(in);
    if (tag > container_version || (tag >= slot_count && take<Hash>(in) != 16))
        throw std::invalid_argument("unknown district container format");
    const auto capacity = tag == container_version ? take<Hash>(in) : slot_count;
    if (capacity > slot_count || capacity % 8)
        throw std::invalid_argument("invalid district capacity");
    if (tag == container_version && roster.slot_capacity != capacity) {
        if (live) release_placements(world, manager);
        for (const auto& [id, work] : roster.districts) storage.erase(work->plot);
        DestroyContainer(roster);
        roster.Reserve(capacity);
    }
    const auto count = tag < slot_count ? tag : take<Hash>(in);
    if (count > capacity || (tag == container_version && count < roster.districts.size()))
        throw std::invalid_argument("invalid district count");
    // The native instances belong to slots. The local placement map also
    // indexes them by plot. Defer that index until every destination is known
    // so two live slots can exchange plots in either stream order.
    Storage additions;
    std::vector<DistrictWork*> fresh;
    std::vector<std::pair<DistrictWork*, Position>> retained;
    std::set<Id> destinations, previous;
    std::vector<bool> used(capacity);
    for (Hash i = 0; i < count; ++i) {
        const auto slot = take<Hash>(in);
        check_slot(used, slot);
        auto current = roster.districts.lower_bound(slot);
        auto* existing = current != roster.districts.end() && (current->first & 0xffff) == slot
            ? current->second : nullptr;
        Position pos{};
        if (existing) {
            if (roster.AddAt(slot, *existing) != existing)
                throw std::invalid_argument("district slot binding mismatch");
            ReadInstance(in, storage, existing, &pos);
            retained.emplace_back(existing, pos);
            previous.insert(existing->plot);
        } else {
            auto& work = ReadInstance(in, additions);
            pos = {work.id, *work.location, work.plot};
            fresh.push_back(&work);
        }
        if ((pos.id & 0xffff) != slot || !destinations.insert(pos.plot).second)
            throw std::invalid_argument("inconsistent district slot or duplicate plot");
        if (live && world.terrain.builder.yields.plots.at(pos.plot).owner != manager.GetPlayer().GetID())
            throw std::invalid_argument("district plot belongs to another owner");
    }
    for (Id plot : destinations)
        if (storage.contains(plot) && !previous.contains(plot))
            throw std::invalid_argument("district plot already occupied");
    if (tag >= slot_count) roster.district_serial = RecycledStream::generation(in);
    std::vector<std::uint16_t> links;
    if (tag == container_version)
        links = RecycledStream::links(in, used, count, roster.districts.size() + additions.size());

    auto& builder = world.terrain.builder;
    for (const auto& [work, pos] : retained) {
        if (work->plot != pos.plot) {
            if (live) unlink_plot(world, *work);
            auto node = storage.extract(work->plot);
            node.key() = pos.plot;
            additions.insert(std::move(node));
        }
        if (work->id != pos.id) {
            auto node = roster.districts.extract(work->id);
            node.key() = pos.id;
            roster.districts.insert(std::move(node));
        }
        set_position(*work, builder.yields, pos);
    }
    storage.merge(additions);
    for (auto* work : fresh)
        if (roster.AddAt(work->id, *work) != work)
            throw std::invalid_argument("occupied district slot");
    if (tag == container_version) roster.free_slots.assign(links.begin(), links.end());
    if (live) link_roster(world, manager, manager, storage);
    return in;
}

// Linux XP2 RVA 0x2adfc90
Out& DistrictStream::WriteYield(Out& out, const GameCore::Player::DistrictCreateYield& row) const {
    Write(out, Id{1});
    Serialization::WriteIndexToHash(out, int(row.m_eDistrict), districts);
    Write(out, hash(yields, int(row.m_eYield)));
    Write(out, row.m_iAmount);
    Write(out, row.m_bYieldBasedOnAppeal);
    Write(out, row.m_bMustReplaceImprovement);
    return Write(out, hash(improvements, int(row.m_eImprovement)));
}

// Linux XP2 RVA 0x2adfd00
In& DistrictStream::ReadYield(In& in, GameCore::Player::DistrictCreateYield& row) const {
    take(in);
    row.m_eDistrict = GameCore::DistrictTypes(Serialization::ReadHashToIndex(in, districts));
    row.m_eYield = GameCore::YieldTypes(index(yields, take<Hash>(in)));
    Read(in, row.m_iAmount);
    Read(in, row.m_bYieldBasedOnAppeal);
    Read(in, row.m_bMustReplaceImprovement);
    row.m_eImprovement = GameCore::ImprovementTypes(index(improvements, take<Hash>(in)));
    return in;
}

// Linux XP2 RVA 0x2adfd70
Out& DistrictStream::WriteUnit(Out& out, const GameCore::Player::DistrictCreateUnit& row) const {
    Write(out, Id{1});
    Serialization::WriteIndexToHash(out, int(row.m_eDistrict), districts);
    return Write(out, row.m_eUnitTypeHash);
}

// Linux XP2 RVA 0x2adfdb0
In& DistrictStream::ReadUnit(In& in, GameCore::Player::DistrictCreateUnit& row) const {
    take(in);
    row.m_eDistrict = GameCore::DistrictTypes(Serialization::ReadHashToIndex(in, districts));
    return Read(in, row.m_eUnitTypeHash);
}

// Linux XP2 RVA 0x2adfdf0
Out& DistrictStream::WriteAbility(Out& out,
    const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass& row) const {
    Write(out, Id{1});
    Write(out, hash(abilities, int(row.m_eAbility)));
    Serialization::WriteIndexToHash(out, int(row.m_eDistrict), districts);
    return Write(out, hash(promotion_classes, int(row.m_ePromotionClass)));
}

// Linux XP2 RVA 0x2adfe40
In& DistrictStream::ReadAbility(In& in,
    GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass& row) const {
    take(in);
    row.m_eAbility = GameCore::UnitAbilityTypes(index(abilities, take<Hash>(in)));
    row.m_eDistrict = GameCore::DistrictTypes(Serialization::ReadHashToIndex(in, districts));
    row.m_ePromotionClass = GameCore::UnitPromotionClassTypes(index(promotion_classes, take<Hash>(in)));
    return in;
}

// Linux XP2 RVA 0x2adfe90
Out& DistrictStream::WriteTech(Out& out, const GameCore::Player::DistrictUnlockTech& row) const {
    Write(out, Id{1});
    Serialization::WriteIndexToHash(out, int(row.m_eDistrict), districts);
    return Write(out, hash(techs, int(row.m_eTechnology)));
}

// Linux XP2 RVA 0x2adfed0
In& DistrictStream::ReadTech(In& in, GameCore::Player::DistrictUnlockTech& row) const {
    take(in);
    row.m_eDistrict = GameCore::DistrictTypes(Serialization::ReadHashToIndex(in, districts));
    row.m_eTechnology = GameCore::TechTypes(index(techs, take<Hash>(in)));
    return in;
}

// Linux XP2 RVA 0x2adff10
Out& DistrictStream::WriteCivic(Out& out, const GameCore::Player::DistrictUnlockCivic& row) const {
    Write(out, Id{1});
    Serialization::WriteIndexToHash(out, int(row.m_eDistrict), districts);
    return Write(out, hash(civics, int(row.m_eCivic)));
}

// Linux XP2 RVA 0x2adff50
In& DistrictStream::ReadCivic(In& in, GameCore::Player::DistrictUnlockCivic& row) const {
    take(in);
    row.m_eDistrict = GameCore::DistrictTypes(Serialization::ReadHashToIndex(in, districts));
    row.m_eCivic = GameCore::CivicTypes(index(civics, take<Hash>(in)));
    return in;
}

// Linux XP2 RVA 0x2adff90
Out& DistrictStream::WriteDistricts(Out& out) const {
    Write(out, Id{8});
    WriteContainer(out);
    Write(out, manager.free_buildings);
    Write(out, manager.non_specialty_envoys);
    write_array(out, districts.rows, manager.costs);
    write_array(out, districts.rows, manager.free_building_exceptions);
    write_array(out, districts.rows, manager.district_envoys);
    write_array(out, districts.rows, manager.no_adjacent_city);
    write_array(out, features, manager.required_features);
    write_list(out, manager.CreationYields(), [&](const auto& row) { WriteYield(out, row); });
    write_list(out, manager.CreationUnits(), [&](const auto& row) { WriteUnit(out, row); });
    write_list(out, manager.AbilityGrants(), [&](const auto& row) { WriteAbility(out, row); });
    write_list(out, manager.UnlockTechs(), [&](const auto& row) { WriteTech(out, row); });
    write_list(out, manager.UnlockCivics(), [&](const auto& row) { WriteCivic(out, row); });
    return out;
}

namespace {
// Rebuild the local cached views from the already-loaded city ID lists. The
// native code can resolve these through its player container on each query.
void link_roster(DistrictConstruction::World& world, GameCore::Player::Districts& manager,
                 GameCore::Player::Districts& next, DistrictStream::Storage& storage) {
    auto& builder = world.terrain.builder;
    auto& rules = builder.yields;
    const auto owner = manager.GetPlayer().GetID();
    const auto attached = world.players.find(owner);
    if (attached != world.players.end() && attached->second != &manager)
        throw std::invalid_argument("district manager differs from placement roster");
    for (auto& [id, entry] : next.districts) {
        auto& work = *entry;
        const auto plot = work.plot;
        auto& site = storage.at(plot);
        if ((&storage != &world.placed && world.placed.contains(plot)) || work.GetOwner(rules) != owner ||
            std::size_t(plot) >= builder.game.plots.size())
            throw std::invalid_argument("district placement conflicts with map");
        const auto* def = work.GetDefinition(manager.definitions);
        const auto* city = work.GetCity(world);
        site.defenses.hit_points = def ? def->hit_points : std::nullopt;
        site.damage.city_center = false;
        site.damage.outer_max = 0;
        site.defenses.has_city = city != nullptr;
        site.damage.garrison_max = site.defenses.GetMaxDamage(Defense::garrison, 0);
        if (city) {
            site.damage.city_center = work.IsCityCenter(world);
            const auto defense = world.city_defenses ? world.city_defenses(*city) : CityDefenses{};
            const auto hp = city->GetCombat().GetOuterDefenseHitPoints(defense, city->buildings);
            site.damage.outer_max = site.defenses.GetMaxDamage(Defense::outer, hp);
        }
        site.state.defensible = DistrictConstruction::IsDefensible(work);
    }
    auto cities = builder.game.players.find(owner);
    if (cities != builder.game.players.end()) {
        for (auto& city : cities->second.cities.Native()) {
            const auto* production = city.queue.effects.districts;
            if (production && &production->Roster() != &manager)
                throw std::invalid_argument("city uses another district roster");
        }
    }

    // Restored districts and newly placed ones use the same two-way lookup.
    manager.sites = &world;
    world.players[owner] = &manager;
    for (auto& [id, work] : next.districts) {
        rules.plots.at(work->plot).district = &work->state;
        auto& tile = builder.game.plots.at(work->plot);
        tile.SetDistrict(id);
        tile.district = work->state.type;
    }
    if (&manager != &next) {
        world.placed.merge(storage);
        manager.districts = std::move(next.districts);
        manager.slot_capacity = next.slot_capacity;
        manager.peak_slot = next.peak_slot;
        manager.district_serial = next.district_serial;
        manager.free_slots = std::move(next.free_slots);
    }
    if (cities == builder.game.players.end()) return;
    for (auto& city : cities->second.cities.Native()) {
        auto* production = city.queue.effects.districts;
        if (production) production->districts.clear();
        auto& states = city.plot_state.districts;
        states.clear();
        for (const auto key : city.districts.ids) {
            auto* work = world.EditDistrict(owner, key);
            if (!work) continue;
            if (production) production->districts.push_back(work);
            states.push_back(&work->state);
        }
        for (auto& view : rules.cities)
            if (view.key == city.key) view.districts = states;
    }
}
} // namespace

// Civ6 VA 0x3c45a9a reads the inner archive header before the registered
// variables. The simulator needs the first two fields to bind a fresh
// placement because district yields borrow a specific plot by reference.
FAutoArchive* DistrictStream::LoadArchive(GameCore::Player::Districts& roster, GameCore::Player::ComponentID key,
                                          Serialization::IStream& data) {
    auto& sites = *roster.sites;
    auto& rules = sites.terrain.builder.yields;
    auto* previous = sites.EditDistrict(key);
    if (previous && roster.CreateAt(key.GetID(), *previous) != previous) return nullptr;

    auto& in = data.bytes;
    const auto encoded = take<GameCore::Player::ComponentID>(in);
    const auto priority = take<std::uint8_t>(in);
    std::string type;
    MessageStream::ReadString(in, type);
    const auto id = take<Hash>(in);
    const auto location = take<PlotCoord>(in);
    const auto* plot = rules.map.GetPlot(location);
    if (type != "District::Instance" || (id & 0xffff) != (key.GetID() & 0xffff) || !plot ||
        rules.plots.at(plot->index).owner != int(key.GetPlayer()) || roster.GetPlayer().GetID() != int(key.GetPlayer()))
        throw std::invalid_argument("district archive differs from requested owner, slot or plot");

    // AddAt reuses an occupied low-16-bit slot, even across generations.
    // Re-key the host indexes without invalidating live district pointers.
    auto& storage = sites.placed;
    if (previous) {
        if (!storage.contains(previous->plot) || &storage.at(previous->plot).work != previous ||
            !roster.districts.contains(previous->id) || roster.districts.at(previous->id) != previous)
            throw std::invalid_argument("district outside archive storage");
        if (previous->plot != plot->index) {
            if (storage.contains(plot->index)) return nullptr;
            unlink_plot(sites, *previous);
            auto node = storage.extract(previous->plot);
            node.key() = plot->index;
            storage.insert(std::move(node));
        }
        if (previous->id != id) {
            auto node = roster.districts.extract(previous->id);
            node.key() = id;
            roster.districts.insert(std::move(node));
        }
    } else {
        auto [it, inserted] = storage.try_emplace(plot->index, rules, *plot, sites.person_unit_hashes.size(), &sites);
        if (!inserted) return nullptr;
        if (roster.CreateAt(id, it->second.work) != &it->second.work) {
            storage.erase(it);
            return nullptr;
        }
    }
    auto& site = storage.at(plot->index);
    auto& d = site.work;
    set_position(d, rules, {id, location, plot->index});
    auto& header = site.instance.GetAutoArchive().getHeader();
    header.m_id = encoded.GetBits();
    header.m_priority = priority;
    std::vector<Hash> types;
    for (const auto& def : roster.definitions) types.push_back(def.hash);
    const DistrictStream stream{roster, sites, {types}, data.yields, sites.person_unit_hashes, {}};
    // Constructor 0x291d4b0 registers these in a different order from
    // the versioned district save. Point values form a raw Q8 vector.
    auto& instance = site.instance;
    Read(in, d.city_id);
    d.SetType(Serialization::ReadHashToIndex(in, stream.districts));
    instance.ResetYieldLists(stream.yields.size());
    auto array = [&](auto& field) { read_array(in, stream.yields, instance.StreamValue(field).values); };
    array(instance.m_aYieldChanges);
    array(instance.m_aBaseYieldChanges);
    array(instance.m_aYieldAdjacencyModifiers);
    read_list(in, instance.StreamValue(instance.m_aYieldAdjacencyMirrors),
              [&](auto& row) { stream.ReadMirror(in, row); });
    read_list(in, site.yields.appeal, [&](auto& row) { stream.ReadAppeal(in, row); });
    read_list(in, instance.StreamValue(instance.m_aGreatPersonPointChanges),
              [&](auto& value) { value = GameCore::FixedPoint::FromRaw(take(in)); });
    Read(in, instance.StreamValue(instance.m_iGreatPersonPointMultiplier));
    Read(in, instance.StreamValue(instance.m_iGreatPersonPointAdder));
    Read(in, instance.StreamValue(instance.m_iTourismChange));
    Read(in, instance.StreamValue(instance.m_iExtraRegionalRange));
    Read(in, instance.StreamValue(instance.m_iExtraRegionalEntertainment));
    Read(in, instance.StreamValue(instance.m_iExtraEntertainment));
    array(instance.m_aExtraRegionalYields);
    array(instance.m_aTourismAdjacencyYieldModifier);
    Read(in, site.damage.garrison_damage);
    Read(in, site.damage.outer_damage);
    Read(in, site.damage.last_turn_damaged);
    Read(in, site.defenses.attacks_remaining);
    MessageStream::ReadProperties(in, instance.StreamValue(instance.m_kProperties));
    Read(in, d.cost);
    Read(in, d.state.complete);
    Read(in, instance.StreamValue(instance.m_iAirSlotsModifier));
    Read(in, instance.StreamValue(instance.m_iWithinOneHexEspionageDefenseBonus));
    Read(in, site.damage.besieged);
    d.SetPillaged(take<bool>(in));
    link_roster(sites, roster, roster, sites.placed);
    return &instance.GetAutoArchive();
}

// Archive destruction releases the player slot and its borrowed views.
// City ID lists have their own archive. No construction or razing events.
void DistrictStream::DestroyArchive(GameCore::Player::Districts& roster, DistrictWork& work) {
    auto& sites = *roster.sites;
    const auto it = sites.placed.find(work.plot);
    if (it == sites.placed.end() || &it->second.work != &work)
        throw std::invalid_argument("district outside archive storage");
    auto& builder = sites.terrain.builder;
    const auto owner = roster.GetPlayer().GetID();
    if (auto cities = builder.game.players.find(owner); cities != builder.game.players.end()) {
        for (auto& city : cities->second.cities.Native()) {
            if (auto* production = city.queue.effects.districts) std::erase(production->districts, &work);
            std::erase(city.plot_state.districts, &work.state);
            if (city.yields)
                for (auto& slot : city.yields->buildings)
                    if (slot.prerequisite == &work.state) slot.prerequisite = nullptr;
        }
    }
    for (auto& view : builder.yields.cities) std::erase(view.districts, &work.state);
    unlink_plot(sites, work);
    if (sites.unregister_district) sites.unregister_district(owner, work);
    // Remove calls the destructor at 0x2ae41e4 before clearing the slot.
    // Close its archive while the placement and roster are both still live.
    it->second.instance.GetAutoArchive().Close();
    roster.Destroy(&work);
    sites.placed.erase(it);
}

// Linux XP2 RVA 0x2ae00e0
In& DistrictStream::ReadDistricts(In& in) const {
    if (manager.owner.IsNULL() || manager.definitions.size() != districts.rows.size())
        throw std::invalid_argument("district load requires an initialized roster");
    const auto version = take(in);
    Storage storage;
    DistrictManager next;
    const bool reuse = !manager.districts.empty();
    if (reuse) ReadContainer(in, manager, world.placed);
    else {
        next.slot_capacity = manager.slot_capacity;
        next.free_slots = manager.free_slots;
        next.peak_slot = manager.peak_slot;
        next.district_serial = manager.district_serial;
        ReadContainer(in, next, storage);
    }
    if (version >= 6) {
        Read(in, next.free_buildings);
        Read(in, next.non_specialty_envoys);
    }
    // Keyed arrays retain initialized values for definitions absent in the save.
    next.costs = manager.costs;
    if (version <= 1) {
        read_list(in, next.costs, [&](Id& value) { Read(in, value); });
        for (auto i = next.costs.size(); i < manager.definitions.size(); ++i)
            next.costs.push_back(manager.definitions[i].cost);
    } else read_array(in, districts.rows, next.costs);
    next.free_building_exceptions = manager.free_building_exceptions;
    next.district_envoys = manager.district_envoys;
    next.no_adjacent_city = manager.no_adjacent_city;
    next.required_features = manager.required_features;
    if (version >= 6) {
        read_array(in, districts.rows, next.free_building_exceptions);
        read_array(in, districts.rows, next.district_envoys);
    }
    if (version >= 7) read_array(in, districts.rows, next.no_adjacent_city);
    if (version >= 8) read_array(in, features, next.required_features);
    read_list(in, next.StreamValue(next.m_aCreationYields), [&](auto& row) { ReadYield(in, row); });
    if (version >= 3) read_list(in, next.StreamValue(next.m_aCreationUnits), [&](auto& row) { ReadUnit(in, row); });
    if (version >= 5)
        read_list(in, next.StreamValue(next.m_aDistrictAndBuildingsCreationUnits),
                  [&](auto& row) { ReadAbility(in, row); });
    if (version >= 4) {
        read_list(in, next.StreamValue(next.m_aUnlockTechs), [&](auto& row) { ReadTech(in, row); });
        read_list(in, next.StreamValue(next.m_aUnlockCivics), [&](auto& row) { ReadCivic(in, row); });
    }
    if (!reuse) link_roster(world, manager, next, storage);
    manager.free_buildings = next.free_buildings;
    manager.non_specialty_envoys = next.non_specialty_envoys;
    manager.costs = std::move(next.costs);
    manager.free_building_exceptions = std::move(next.free_building_exceptions);
    manager.district_envoys = std::move(next.district_envoys);
    manager.no_adjacent_city = std::move(next.no_adjacent_city);
    manager.required_features = std::move(next.required_features);
    manager.StreamValue(manager.m_aCreationYields) = std::move(next.StreamValue(next.m_aCreationYields));
    if (version >= 3) manager.StreamValue(manager.m_aCreationUnits) = std::move(next.StreamValue(next.m_aCreationUnits));
    if (version >= 5)
        manager.StreamValue(manager.m_aDistrictAndBuildingsCreationUnits) =
            std::move(next.StreamValue(next.m_aDistrictAndBuildingsCreationUnits));
    if (version >= 4) {
        manager.StreamValue(manager.m_aUnlockTechs) = std::move(next.StreamValue(next.m_aUnlockTechs));
        manager.StreamValue(manager.m_aUnlockCivics) = std::move(next.StreamValue(next.m_aUnlockCivics));
    }
    return in;
}
} // namespace Simulation::Initialization

namespace Serialization {

// Linux XP2 RVA 0x291ccd0
OStream& operator<<(OStream& out, const GameCore::District::AppealYieldChange& row) {
    out << 15;
    out << IndexToHash(unsigned(row.m_eYield), GameCore::Definitions::GetYieldDefinitions());
    return out << row.m_iRequiredAppeal << row.m_iYieldChange;
}

} // namespace Serialization
