#include "c6/plot_yield.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace c6::plot_yield {
namespace {

const PropertyMap empty_properties{};

const Property* find_property(const PropertyMap& map, Hash key) {
    const auto found = map.find(key);
    return found == map.end() ? nullptr : &found->second;
}

bool integral_scalar(const Property& value) {
    if (value.flags & 0x20000000u) return false;
    switch (value.type) {
        case 1: case 5: case 3: case 2: case 21: case 20: return true;
        default: return false;
    }
}

Index add(Index a, Index b) {
    return static_cast<Index>(static_cast<std::uint32_t>(a) + b);
}

Index multiply(Index a, Index b) {
    return static_cast<Index>(static_cast<std::uint32_t>(a) * b);
}

Index q8(Index value) {
    return multiply(value, 256);
}

Index multiply_q8(Index a, Index b) {
    return static_cast<Index>((std::int64_t{a} * b) >> 8);
}

template<class T>
const T& required(const T* value) {
    if (!value) {
        throw std::invalid_argument("missing plot yield input");
    }
    return *value;
}

template<class T>
bool in_range(const std::vector<T>& rows, Index index) {
    return static_cast<Hash>(index) < rows.size();
}

Index lookup(const std::vector<Index>& rows, Index index) {
    return in_range(rows, index) ? rows[index] : 0;
}

// Native Find prioritizes direct indices, then the latest equal hash.
template<class T>
Index find_type(const std::vector<T>& types, Hash key) {
    if (key < types.size()) {
        return static_cast<Index>(key);
    }
    for (auto i = types.size(); i > 0; --i) {
        if (types[i - 1].hash == key) {
            return static_cast<Index>(i - 1);
        }
    }
    return -1;
}

template<class T>
bool contains(const std::vector<T>& values, T target) {
    return std::find(values.begin(), values.end(), target) != values.end();
}

bool matches(const Change& change, Index yield) {
    return change.yield != -1 && change.yield == yield;
}

} // namespace

Rules::Rules(const Map& map, const Definitions& defs)
    : map(map), defs(defs), plots(map.GetPlotCount()) {}

// Linux XP2 RVA 0x2a5cc90
const CityState* Rules::FindCity(Index player, Hash id) const {
    if (id == 0xffffffffu) return nullptr;
    // The owner's occupied slots are represented by cities. The native
    // container indexes the slot without comparing generation bits.
    for (const auto& city : cities) {
        if (city.key.owner == player && (city.key.id & 0xffffu) == (id & 0xffffu)) return &city;
    }
    return nullptr;
}

const CityState* Rules::owning_city(const Plot& plot) const {
    return FindCity(plot.owner, plot.city_id);
}

const Player& Rules::player_at(Index player) const {
    return required(players.slots.at(player).player);
}

bool Rules::has_tech(const Player& player, Index tech) const {
    return required(player.techs).HasTech(required(techs), tech);
}

bool Rules::has_civic(const Player& player, Index civic) const {
    return required(player.culture).HasCivic(required(culture), civic);
}

// Linux XP2 RVA 0x21f1070
Index YieldTypes::NameToYieldType(Hash name) const {
    switch (name) {
        case plot_yield::food: return food;
        case plot_yield::production: return production;
        case plot_yield::gold: return gold;
        case plot_yield::science: return science;
        case plot_yield::culture: return culture;
        case plot_yield::faith: return faith;
        default: return -1;
    }
}

// Linux XP2 RVA 0x21c4950
Index Definitions::NormalizeYields(Index value_q8, Index yield,
    std::optional<Index> strategic_bonus_q8) const {
    if (yield == -1) {
        return 0;
    }
    const float weight = yields.at(yield).default_value;
    const float whole = std::floor(weight);
    if (!(whole >= -0x1p31f && whole < 0x1p31f)) {
        throw std::invalid_argument("invalid default yield value");
    }
    const auto fraction = static_cast<Index>((weight - whole) * 256.0f) & 255;
    value_q8 = multiply_q8(value_q8, q8(static_cast<Index>(whole)) | fraction);
    if (strategic_bonus_q8) {
        value_q8 = multiply_q8(value_q8, add(std::min(q8(9), *strategic_bonus_q8), q8(1)));
    }
    return value_q8;
}

// Linux XP2 RVA 0x2005000
bool Players::IsValidRange(Index id) const {
    return static_cast<Hash>(id) < slots.size();
}

// Linux XP2 RVA 0x2004fc0
bool Players::IsValid(Index id) const {
    return IsValidRange(id) && slots[id].mapping != -1;
}

// Linux XP2 RVA 0x2003940
const Player* Players::GetValidPlayer(Index id) const {
    return IsValid(id) ? slots[id].player : nullptr;
}

// Linux XP2 RVA 0x2bc1990
Index Player::GetRevealedResourceType(Index plot) const {
    if (!revealed) {
        return -1;
    }
    return in_range(*revealed, plot) ? static_cast<std::int16_t>((*revealed)[plot]) : 0;
}

Index Rules::ReadRevealedResource(Index player, Index plot) const {
    if (visibility) return visibility->GetRevealedResourceType(player, plot);
    const auto* viewer = players.GetValidPlayer(player);
    return viewer ? viewer->GetRevealedResourceType(plot) : -1;
}

// Linux XP2 RVA 0x2870f70
bool Player::GetTerrainWorkImpassable(Index terrain) const {
    return (terrain_work_source ? *terrain_work_source : terrain_work).at(terrain) > 0;
}

// Linux XP2 RVA 0x2b6c6c0
bool Rules::IsResourceVisible(const Player& player, Index resource) const {
    if (resource == -1) {
        return false;
    }
    const auto index = find_type(defs.resources, resource);
    if (index == -1) {
        return false;
    }
    if (player.unlocked.at(index)) {
        return true;
    }
    if (player.suzerain != -1 && IsResourceVisible(player_at(player.suzerain), resource)) {
        return true;
    }
    const auto& type = defs.resources[index];
    for (const auto& row : defs.conditions) {
        if (row && row->resource == type.hash && row->unlocks_from_effect) {
            return false;
        }
    }
    return (type.tech == -1 || has_tech(player, type.tech))
        && (type.civic == -1 || has_civic(player, type.civic));
}

// Linux XP2 RVA 0x2b6c8b0
Index Rules::GetPlayerVisibleResource(const Player& player, Index resource) const {
    return IsResourceVisible(player, resource) ? resource : -1;
}

// Linux XP2 RVA 0x2bcba50
Index Rules::GetVisibleResource(const Player& player, Index resource) const {
    return GetPlayerVisibleResource(player, resource);
}

// Linux XP2 RVA 0x2bcba20
Index Rules::GetVisibleResource(Index player, Index resource) const {
    return player == -1 || player == 1000 ? resource : GetVisibleResource(player_at(player), resource);
}

// Linux XP2 RVA 0x206f0d0
Index Property::AsInt() const {
    return integral_scalar(*this) ? static_cast<Index>(bits) : 0;
}

// Linux XP2 RVA 0x206f270
Hash Property::AsUnsigned() const {
    return integral_scalar(*this) ? static_cast<Hash>(bits) : 0;
}

// Linux XP2 RVA 0x28e3e40
const PropertyMap* Property::AsMap() const {
    return type == 10 ? entries.get() : nullptr;
}

// Linux XP2 RVA 0x206fd60
void Property::Set(Index value) {
    type = 2;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x24295b0
void Property::Clear() {
    type = modifiers = 0;
    ClearValue();
}

// Linux XP2 RVA 0x2bc8d80
bool Plot::IsFinalKindOf(Hash type) {
    return type == 0;
}

// Linux XP2 RVA 0x27f7e80
bool CachedPlot::IsFinalKindOf(Hash type) {
    return type == 0x49ec56a8;
}

// Linux XP2 RVA 0x2bca7f0
const PropertyMap& Plot::GetDynamicProperties() const {
    return properties ? *properties : empty_properties;
}

// Linux XP2 RVA 0x2bca810
const PropertyMap& Plot::GetDynamicProperties(Hash key) const {
    const auto& root = GetDynamicProperties();
    if (key == root_properties) return root;
    // The host keyed-container conversion (Civ6 0x39673c0) also accepts tag 22.
    const auto* value = find_property(root, key);
    if (value && (value->type == 10 || value->type == 22) && value->entries) {
        return *value->entries;
    }
    return empty_properties;
}

// Linux XP2 RVA 0x2bca6d0
ImprovementInstance Plot::GetImprovement() const {
    return ImprovementInstance(this);
}

// Linux XP2 RVA 0x2bcaa30
ImprovementInstance Plot::EditImprovement() {
    ImprovementInstance result(this);
    result.editable = this;
    return result;
}

// Linux XP2 RVA 0x2bca850
PropertyMap& Plot::EditDynamicProperties() {
    if (!properties) properties = std::make_shared<PropertyMap>();
    return *properties;
}

// Linux XP2 RVA 0x2bca8d0
PropertyMap* Plot::EditDynamicProperties(Hash key) {
    auto [it, inserted] = EditDynamicProperties().try_emplace(key);
    auto& value = it->second;
    if (inserted) {
        value.type = 10;
        value.entries = std::make_shared<PropertyMap>();
    }
    return value.type == 10 || value.type == 22 ? value.entries.get() : nullptr;
}

// Linux XP2 RVA 0x2bcae70
ImprovementInstance::ImprovementInstance(const Plot* owner) : plot(owner) {}

// Linux XP2 RVA 0x2421440
bool ImprovementInstance::IsValid() const {
    return plot != nullptr;
}

// Linux XP2 RVA 0x2a3e750
Index ImprovementInstance::GetType() const {
    return required(plot).GetImprovementType();
}

// Linux XP2 RVA 0x2a3e790
bool ImprovementInstance::IsPillaged() const {
    return required(plot).IsImprovementPillaged();
}

// Linux XP2 RVA 0x2a3e7d0
const PropertyMap& ImprovementInstance::GetProperties() const {
    return required(plot).GetDynamicProperties(improvement_properties);
}

// Linux XP2 RVA 0x2a3e8c0
PropertyMap* ImprovementInstance::EditProperties() {
    if (!editable) throw std::invalid_argument("improvement is read-only");
    return editable->EditDynamicProperties(improvement_properties);
}

// Linux XP2 RVA 0x2a3e7f0
Hash ImprovementInstance::GetDirections() const {
    const auto* value = find_property(GetProperties(), directions);
    return value ? value->AsUnsigned() : 0;
}

// Linux XP2 RVA 0x2a3e7a0
bool ImprovementInstance::HasDirection(Index direction) const {
    const auto* value = find_property(GetProperties(), directions);
    return value && (value->AsUnsigned() & (1u << (direction & 31)));
}

// Linux XP2 RVA 0x2bc81b0
Index Plot::GetDistrictType() const {
    return district ? district->type : -1;
}

// Linux XP2 RVA 0x2bc8200
bool Plot::IsDistrictComplete() const {
    return district && district->complete;
}

// Linux XP2 RVA 0x2bc8250
bool Plot::IsDistrictPillaged() const {
    return district && district->pillaged;
}

// Linux XP2 RVA 0x2bc8170
bool Plot::IsCity(const Definitions& defs) const {
    const auto type = GetDistrictType();
    return type != -1 && defs.districts.at(type).hash == city_center;
}

// Linux XP2 RVA 0x2bc97d0
bool Plot::IsWater(const Definitions& defs) const {
    return terrain == 15 || terrain == 16
        || (in_range(defs.terrains, terrain) && defs.terrains[terrain].water);
}

// Linux XP2 RVA 0x2bca640
bool Plot::IsNaturalWonder(const Definitions& defs) const {
    return in_range(defs.features, feature) && defs.features[feature].natural_wonder;
}

// Linux XP2 RVA 0x2bc8100
bool Rules::IsWonderComplete(const Plot& plot) const {
    if (plot.GetWonderType() == -1) {
        return false;
    }
    const auto* city = owning_city(plot);
    return city && required(city->buildings).HasBuilding(plot.GetWonderType());
}

// Linux XP2 RVA 0x2bc96c0
Index Rules::GetAppeal(const Map::Plot& plot) const {
    const auto& data = plots.at(plot.index);
    if (data.IsOwned()) {
        return data.GetCachedAppeal();
    }
    if (!unowned_appeal) {
        throw std::invalid_argument("missing unowned appeal calculation");
    }
    return unowned_appeal(plot);
}

// Linux XP2 RVA 0x23f1cb0
Index PlotYieldData::GetPlotYield(Index yield) const {
    for (const auto& row : changes) {
        if (row.yield == yield) {
            return row.amount;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2dd39b0
Index FeatureManager::GetPlotYield(Index plot, Index yield) const {
    const auto found = changes.find(plot);
    return lookup(found != changes.end() && plot >= 0 ? found->second : fallback, yield);
}

// Linux XP2 RVA 0x2de4080
Index River::GetFloods(Index severity) const {
    return static_cast<Index>(std::ranges::count_if(floods,
        [severity](const Flood& flood) { return severity < 0 || flood.severity == severity; }));
}

// Linux XP2 RVA 0x2969e40
Index Climate::GetActiveDroughtTypeAtPlot(Index plot) const {
    for (const auto& row : droughts) {
        if (row && row->active && contains(row->plots, plot)) {
            return row->type;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x26ad560
bool Definitions::AreSameOrReplacement(Index first, Index second) const {
    const auto replaced = [&](Index type, Index replacement) {
        return in_range(districts, type) && replacement != -1
            && contains(districts[type].replaced_by, replacement);
    };
    return first == second || replaced(first, second) || replaced(second, first);
}

// Linux XP2 RVA 0x2885790
bool CityState::HasDistrict(const Definitions& defs, Index type, bool complete,
    bool replacements) const {
    if (!in_range(defs.districts, type) && static_cast<Hash>(type) <= 0x7ff) {
        return false;
    }
    type = find_type(defs.districts, type);
    if (type == -1) {
        return false;
    }
    for (const auto* district : districts) {
        if (!district) {
            return false;
        }
        if ((district->type == type || (replacements && defs.AreSameOrReplacement(district->type, type)))
            && (!complete || district->complete)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x288b060
bool Rules::HasDroughtPrevention(const CityState& city) const {
    for (const auto& row : defs.district_xp2) {
        if (row.prevents) {
            const auto type = find_type(defs.districts, row.type);
            if (type != -1 && city.HasDistrict(defs, type, true, true)) {
                return true;
            }
        }
    }
    for (const auto& row : defs.improvement_xp2) {
        if (!row.prevents) {
            continue;
        }
        const auto type = find_type(defs.improvements, row.type);
        if (type == -1) {
            continue;
        }
        for (auto index : city.plots) {
            if (!map.GetPlot(index)) {
                continue;
            }
            const auto& plot = plots.at(index);
            const auto* owner = owning_city(plot);
            // XP2 compares city IDs alone after resolving the owning city.
            if (owner && owner->key.id == city.key.id && plot.improvement == type && !plot.pillaged) {
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x28645d0
Index Rules::GetBuildingsAtLocation(const CityBuildings& buildings,
    Index plot, std::vector<Index>& result) const {
    result.clear();
    for (Index i = 0; in_range(defs.buildings, i); ++i) {
        if (buildings.GetBuildingLocation(i) == plot) {
            result.push_back(i);
        }
    }
    return static_cast<Index>(result.size());
}

// Linux XP2 RVA 0x2bf6b70
Index CityState::GetYieldPerFlood(Index yield) const {
    return in_range(per_flood, yield) ? per_flood[yield] : per_flood_fallback;
}

// Linux XP2 RVA 0x2898170
bool CityState::HasCityTerrainAdjacentImprovementModifier(Index terrain, Index yield) const {
    for (const auto& row : terrain_modifiers) {
        if (row.terrain == terrain && row.change.yield == yield) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28980d0
Index CityState::GetCityTerrainAdjacentImprovementModifier(
    Index terrain, Index improvement, Index yield) const {
    Index total = 0;
    for (const auto& row : terrain_modifiers) {
        if (row.terrain == terrain && row.improvement == improvement && row.change.yield == yield) {
            total = add(total, q8(row.change.amount));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2898490
Index CityState::GetYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement) const {
    Index total = 0;
    for (const auto& row : class_modifiers) {
        if (row.change.yield == yield && row.improvement == improvement) {
            total = add(total, row.change.amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b80470
Index Rules::GetNumDifferentTerrainTypesForCities(Index player) const {
    std::vector<bool> present(defs.terrain_class_count);
    for (const auto& city : cities) {
        if (city.key.owner != player || !map.GetPlot(city.center)) {
            continue;
        }
        const auto type = find_type(defs.terrains, plots.at(city.center).terrain);
        if (type != -1) {
            for (auto index : defs.terrains[type].classes) {
                present.at(index) = true;
            }
        }
    }
    return static_cast<Index>(std::ranges::count(present, true));
}

// Linux XP2 RVA 0x29cec50
Index GreatPeople::CountPeopleReceivedByPlayer(Index person_class, Index player) const {
    Index count = 0;
    for (const auto& entry : timeline) {
        if ((person_class == -1 || entry.person_class == person_class) && entry.player == player) {
            count = add(count, 1);
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b13060
Index Player::GetYieldChangePerEarnedGreatPersonClassOnResource(
    Index yield, Index person_class, Index resource) const {
    Index total = 0;
    for (const auto& row : resource_modifiers) {
        if (row.yield == yield && row.person_class == person_class && row.resource == resource) {
            total = add(total, row.amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b130e0
Index Rules::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    Index player, Index yield, Index resource) const {
    Index total = 0;
    if (great_people) {
        for (auto type : defs.great_person_classes) {
            const auto amount = player_at(player).GetYieldChangePerEarnedGreatPersonClassOnResource(
                yield, type, resource);
            if (amount > 0) {
                total = add(total, multiply(amount, great_people->CountPeopleReceivedByPlayer(type, player)));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3ff50
bool Rules::IsBonusValid(Index player, const Adjacency* row) const {
    if (!row) {
        return false;
    }
    const auto& owner = player_at(player);
    if (row->change.amount == 0
        || (row->civic != -1 && !has_civic(owner, row->civic))
        || (row->obsolete_civic != -1 && has_civic(owner, row->obsolete_civic))
        || (row->tech != -1 && !has_tech(owner, row->tech))
        || (row->obsolete_tech != -1 && has_tech(owner, row->obsolete_tech))) {
        return false;
    }
    for (const auto& exclusion : defs.excluded) {
        if (exclusion.id == row->id
            && (!owner.civilization_traits || contains(*owner.civilization_traits, exclusion.trait)
                || !owner.leader_traits || contains(*owner.leader_traits, exclusion.trait))) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a41070
bool MapChange::MatchesOtherDistrictPlot(const Map::Plot& target) const {
    return plot == target.index;
}

// Linux XP2 RVA 0x2a41090
bool MapChange::MatchesSpecificDistrictPlot(const Map::Plot& target) const {
    return plot == target.index;
}

// Linux XP2 RVA 0x2a3f150
Index Rules::GetPlayerYieldFrom(Index player, const Adjacency* row, Index yield,
    const Map::Plot* plot, std::span<const MapChange> changes, std::vector<Index>* tiles) const {
    if (!row || !plot || !IsBonusValid(player, row)
        || (yield != -1 && row->change.yield != yield)) {
        return 0;
    }
    const auto amount = q8(row->change.amount);
    Index total = row->self ? amount : 0;
    if (row->river && plots.at(plot->index).river) {
        total = add(total, amount);
        if (tiles) {
            tiles->push_back(plot->index);
        }
    }
    for (Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot->location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        bool include = false;
        const auto contribute = [&] {
            total = add(total, amount);
            include = true;
        };
        const auto resource = ReadRevealedResource(player, neighbor->index);
        if (row->sea_resource && other.IsWater(defs) && resource != -1
            && defs.resources.at(resource).class_hash != artifact_class) {
            contribute();
        }
        if (resource != -1) {
            const auto& type = defs.resources.at(resource);
            if (row->resource && type.class_hash != artifact_class) {
                contribute();
            }
            if (type.class_name == row->resource_class) {
                contribute();
            }
        }
        if (row->wonder && IsWonderComplete(other)) {
            contribute();
        }
        const auto district = other.GetDistrictType();
        if (row->other_district && other.owner == player && district != -1) {
            const auto found = std::ranges::find_if(changes, [&](const MapChange& change) {
                return change.MatchesOtherDistrictPlot(*neighbor);
            });
            if (found != changes.end() && found->district == district) {
                contribute();
            }
            if (!other.IsInternalOnlyDistrict(defs) && other.IsDistrictComplete()
                && !other.IsDistrictPillaged()) {
                contribute();
            }
        }
        if (row->natural_wonder && other.IsNaturalWonder(defs)) {
            contribute();
        }
        if (row->feature != -1 && row->feature == other.feature) {
            contribute();
        }
        if (row->improvement != -1 && row->improvement == other.improvement) {
            // A pillaged match is still present in the optional tile output.
            include = true;
            if (!other.pillaged) {
                contribute();
            }
        }
        if (row->terrain != -1 && row->terrain == other.terrain) {
            contribute();
        }
        if (row->district != -1) {
            if (!changes.empty()) {
                const auto found = std::ranges::find_if(changes, [&](const MapChange& change) {
                    return change.MatchesSpecificDistrictPlot(*neighbor);
                });
                if (found != changes.end() && found->district == row->district) {
                    contribute();
                }
            } else if (row->district == district && other.IsDistrictComplete()
                && !other.IsDistrictPillaged()) {
                contribute();
            }
        }
        if (tiles && include) {
            tiles->push_back(neighbor->index);
        }
    }
    if (row->tiles_required > 1) {
        const auto divisor = q8(row->tiles_required);
        if (divisor == 0) {
            throw std::domain_error("zero adjacency divisor in Q8");
        }
        total = static_cast<Index>((std::int64_t{total} * 256) / divisor);
    }
    if (yield == -1) {
        total = defs.NormalizeYields(total, yield);
    }
    return total >> 8;
}

// Linux XP2 RVA 0x2a3fd30
Index Rules::GetPlayerBonusTechYieldFrom(Index player, Index improvement, Index yield) const {
    if (!players.IsValid(player)) {
        return 0;
    }
    const auto& owner = player_at(player);
    const auto index = find_type(defs.improvements, improvement);
    Index total = 0;
    if (index != -1) {
        for (const auto& row : defs.improvements[index].bonuses) {
            if (row && matches(row->change, yield) && row->tech != -1 && has_tech(owner, row->tech)) {
                total = add(total, q8(row->change.amount));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fe40
Index Rules::GetPlayerBonusCivicYieldFrom(Index player, Index improvement, Index yield) const {
    if (!players.IsValid(player)) {
        return 0;
    }
    const auto& owner = player_at(player);
    const auto index = find_type(defs.improvements, improvement);
    Index total = 0;
    if (index != -1) {
        for (const auto& row : defs.improvements[index].bonuses) {
            if (row && matches(row->change, yield) && row->civic != -1 && has_civic(owner, row->civic)) {
                total = add(total, q8(row->change.amount));
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fc60
Index Rules::GetPlayerBonusYieldFromModifiers(Index improvement, const Map::Plot& plot, Index yield) const {
    if (!effects) {
        return 0;
    }
    const auto handle = effects->add(plot, owning_city(plots.at(plot.index)), improvement);
    const auto result = q8(effects->get(handle).GetPlotYield(yield));
    effects->remove(handle);
    return result;
}

// Linux XP2 RVA 0x2a3ee50
Index Rules::GetPlayerYieldFrom(Index player, Index improvement, Index yield,
    const Map::Plot* plot, std::vector<Contribution>* contributions) const {
    if (!in_range(defs.improvements, improvement)) {
        return 0;
    }
    const auto& type = defs.improvements[improvement];
    Index total = 0;
    for (const auto& row : type.changes) {
        if (row.yield == -1) {
            throw std::invalid_argument("missing improvement yield reference");
        }
        if (yield == -1) {
            total = add(total, defs.NormalizeYields(q8(row.amount), row.yield));
        } else if (row.yield == yield) {
            total = add(total, q8(row.amount));
            break;
        }
    }
    for (const auto& ref : type.adjacency) {
        std::vector<Index> tiles;
        const auto* row = ref.row == -1 ? nullptr : &defs.adjacency.at(ref.row);
        const auto amount = GetPlayerYieldFrom(player, row, yield, plot, {},
            contributions ? &tiles : nullptr);
        total = add(total, q8(amount));
        if (contributions && !tiles.empty()) {
            contributions->push_back({ref.id_hash, std::move(tiles)});
        }
    }
    if (contributions) {
        total = add(total, GetPlayerBonusYieldFromModifiers(improvement, required(plot), yield));
    }
    total = add(total, GetPlayerBonusTechYieldFrom(player, improvement, yield));
    total = add(total, GetPlayerBonusCivicYieldFrom(player, improvement, yield));
    return total >> 8;
}

// Linux XP2 RVA 0x2a3ed90
Index Rules::GetYieldFrom(Index improvement, Index yield, const Map::Plot* plot,
    std::vector<Contribution>* contributions) const {
    if (improvement == -1 || !plot) {
        return 0;
    }
    const auto owner = plots.at(plot->index).owner;
    return owner == -1 ? 0 : GetPlayerYieldFrom(owner, improvement, yield, plot, contributions);
}

// Linux XP2 RVA 0x2bf5ad0
Index Rules::GetYield(PlotInput input, Index yield, Index player, bool natural_only) const {
    const auto& plot = input.is_final_kind_of(0) ? input.plot
        : required(map.GetPlot(input.plot.GetLocation()));
    const auto& data = plots.at(plot.index);
    if (data.owner != -1) {
        player = data.owner;
    }
    if (data.wonder != -1 || (data.impassable && (data.owner == -1
        || !player_at(data.owner).GetTerrainWorkImpassable(data.terrain)))) {
        return 0;
    }

    const auto& names = defs.types;
    Index total = 0;
    if (!data.IsCity(defs) && data.GetDistrictType() != -1) {
        if (natural_only || !data.IsDistrictComplete()) {
            return 0;
        }
        const auto citizens = [&](const CitizenChanges& rows) {
            for (const auto& row : rows) {
                if (row && names.NameToYieldType(row->yield) == yield) {
                    total = add(total, row->amount);
                }
            }
        };
        citizens(defs.districts.at(data.GetDistrictType()).citizens);
        if (const auto* city = owning_city(data)) {
            std::vector<Index> buildings;
            (void)GetBuildingsAtLocation(required(city->buildings), plot.index, buildings);
            for (auto type : buildings) {
                citizens(defs.buildings.at(type).citizens);
            }
        }
        return total;
    }

    if (data.terrain != -1) {
        const auto type = defs.terrains.at(data.terrain).hash;
        for (const auto& row : defs.terrain_changes) {
            if (row.type != type || names.NameToYieldType(row.change.yield) != yield) {
                continue;
            }
            Index multiplier = 1;
            for (Index dir = 0; dir < 6; ++dir) {
                const auto* adjacent = map.GetAdjacentPlot(plot.location.x, plot.location.y, dir);
                if (adjacent) {
                    const auto feature = plots.at(adjacent->index).feature;
                    if (feature != -1 && defs.features.at(feature).double_adjacent_terrain) {
                        multiplier = 2;
                    }
                }
            }
            total = multiply(row.change.amount, multiplier);
            break;
        }
    }
    if (data.feature != -1) {
        const auto& feature = defs.features.at(data.feature);
        if (feature.natural_wonder) {
            total = 0;
        }
        for (const auto& row : defs.feature_changes) {
            if (row.type == feature.hash && names.NameToYieldType(row.change.yield) == yield) {
                total = add(total, row.change.amount);
                break;
            }
        }
    }
    total = add(total, features.GetPlotYield(plot.index, yield));
    const auto visible = GetVisibleResource(player, data.resource);
    if (visible != -1) {
        for (const auto& row : defs.resources.at(visible).changes) {
            if (row && matches(*row, yield)) {
                total = add(total, row->amount);
                break;
            }
        }
    }
    if (!natural_only) {
        if (data.improvement != -1 && !data.pillaged) {
            const auto& type = defs.improvements.at(data.improvement);
            for (const auto& row : type.changes) {
                if (matches(row, yield)) {
                    total = add(total, GetYieldFrom(data.improvement, yield, &plot));
                    break;
                }
            }
            if (names.NameToYieldType(type.appeal_yield) == yield) {
                const auto value = multiply(GetAppeal(plot), type.appeal_percent) / 100;
                total = add(total, q8(value) >> 8);
            }
            const auto instance = data.GetImprovement();
            if (instance.IsValid() && in_range(defs.yields, yield)) {
                const auto* changes = find_property(instance.GetProperties(), yield_changes);
                if (const auto* values = changes ? changes->AsMap() : nullptr) {
                    if (const auto* property = find_property(*values, defs.yields[yield].hash)) {
                        total = add(total, property->AsInt());
                    }
                }
            }
        }
        if (data.IsCity(defs)) {
            if (yield == names.food) {
                total = std::max(total, defs.city_food);
            } else if (yield == names.production) {
                total = std::max(total, defs.city_production);
            }
        }
        if (data.effects) {
            total = add(total, data.effects->GetPlotYield(yield));
        }
    }
    for (Index dir = 0; dir < 6; ++dir) {
        const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
        if (!neighbor) {
            continue;
        }
        const auto& other = plots.at(neighbor->index);
        if (other.feature != -1) {
            for (const auto& row : defs.features.at(other.feature).adjacent) {
                if (matches(row, yield)) {
                    total = add(total, row.amount);
                }
            }
        }
        const auto district = find_type(defs.districts, other.GetDistrictType());
        if (district == -1 || natural_only) {
            continue;
        }
        const auto* city = owning_city(other);
        if (!city || city->key.owner != data.owner) {
            continue;
        }
        for (const auto& row : defs.districts[district].adjacent) {
            if (!matches(row.change, yield) || (data.improvement != -1 && row.unimproved)) {
                continue;
            }
            const auto building = find_type(defs.buildings, row.building);
            if (building != -1) {
                const auto& buildings = required(city->buildings);
                if (buildings.GetBuildingLocation(building) != neighbor->index
                    || buildings.IsPillaged(building)) {
                    continue;
                }
            }
            const auto appeal = GetAppeal(plot);
            if (appeal >= row.minimum && appeal <= row.maximum) {
                total = add(total, row.change.amount);
            }
        }
    }
    if (!natural_only) {
        if (players.IsValid(player) && data.resource != -1 && players.GetValidPlayer(player)) {
            total = add(total,
                CalculateYieldChangePerEarnedGreatPersonClassOnResource(player, yield, data.resource));
        }
        if (const auto* city = owning_city(data)) {
            if (city->GetYieldPerFlood(yield) > 0 && data.floodplain_river) {
                const auto floods = data.floodplain_river->GetFloods(-1);
                total = add(total, multiply(floods, city->GetYieldPerFlood(yield)));
            }
            if (city->HasCityTerrainAdjacentImprovementModifier(data.terrain, yield)) {
                for (Index dir = 0; dir < 6; ++dir) {
                    const auto* neighbor = map.GetAdjacentPlot(plot.location, dir);
                    if (!neighbor) {
                        continue;
                    }
                    const auto& other = plots.at(neighbor->index);
                    if (other.owner == data.owner && other.improvement != -1) {
                        total = add(total, city->GetCityTerrainAdjacentImprovementModifier(
                            data.terrain, other.improvement, yield) >> 8);
                    }
                }
            }
            if (data.owner != -1 && city->GetYieldPerTerrainClassCitiesImprovement(
                yield, data.improvement) > 0) {
                const auto amount = city->GetYieldPerTerrainClassCitiesImprovement(yield, data.improvement);
                total = add(total, multiply(amount, GetNumDifferentTerrainTypesForCities(data.owner)));
            }
        }
    }
    if (yield == names.food && climate.GetActiveDroughtTypeAtPlot(plot.index) != -1) {
        const auto* city = data.owner == -1 ? nullptr : owning_city(data);
        if (!city || !HasDroughtPrevention(*city)) {
            total = std::max(0, static_cast<Index>(static_cast<Hash>(total) - defs.drought_loss));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2bc9650
Index Rules::GetPlotYield(const Map::Plot& plot, Index yield, Index player, bool natural_only) const {
    return GetYield(plot, yield, player, natural_only);
}

// Linux XP2 RVA 0x2bc9690
Index Rules::GetPlotYield(const Map::Plot& plot, Index yield) const {
    return GetPlotYield(plot, yield, local_observer, false);
}

Index WorkerQuery::operator()(Index plot, Index yield, Index player) const {
    if (static_cast<Hash>(plot) >= plots.size() || !plots[plot].present) {
        return 0;
    }
    const auto* actual = rules.map.GetPlot(plots[plot].location);
    return actual ? rules.GetPlotYield(*actual, yield, player, false) : 0;
}

} // namespace c6::plot_yield

#if 0 // XP2 scaffold
// GameCore::AI::ValueManager
// XP2 pending 0x21c2ee0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21c2ee0";
}
// XP2 pending 0x21c31b0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot, GameCore::AI::AiMapChanges & changes) {
    throw "TODO: reconstruct 0x21c31b0";
}
// XP2 pending 0x21c7290
GameCore::FixedPoint c6::plot_yield::Definitions::NetValue(GameCore::BuildingTypes building, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const GameCore::PlotCoord & plot) {
    throw "TODO: reconstruct 0x21c7290";
}
// XP2 pending 0x21c9530
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::CivicTypes civic, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1, 0> > & policies, const Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1, 0> > & govts, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & policyMods, const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & govtMods, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21c9530";
}
// XP2 pending 0x21ca190
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::CommemorationTypes commemoration, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21ca190";
}
// XP2 pending 0x21ca260
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    throw "TODO: reconstruct 0x21ca260";
}
// XP2 pending 0x21ccc80
GameCore::FixedPoint c6::plot_yield::Definitions::NetValue(GameCore::DistrictTypes district, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    throw "TODO: reconstruct 0x21ccc80";
}
// XP2 pending 0x21cd4b0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & owner, GameCore::PlayerTypes target, bool & ignoreFavored) {
    throw "TODO: reconstruct 0x21cd4b0";
}
// XP2 pending 0x21cf6a0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21cf6a0";
}
// XP2 pending 0x21cfab0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance * city, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21cfab0";
}
// XP2 pending 0x21d0010
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21d0010";
}
// XP2 pending 0x21c7f90
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    throw "TODO: reconstruct 0x21c7f90";
}
// XP2 pending 0x21d0270
GameCore::FixedPoint c6::plot_yield::Definitions::NetValue(GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    throw "TODO: reconstruct 0x21d0270";
}
// XP2 pending 0x21d0b10
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21d0b10";
}
// XP2 pending 0x21cbfd0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::ProjectTypes project, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21cbfd0";
}
// XP2 pending 0x21d0d00
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x21d0d00";
}
// XP2 pending 0x21d0ec0
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::TechTypes tech, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21d0ec0";
}
// XP2 pending 0x21d2130
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Unit::Instance & unit, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21d2130";
}
// XP2 pending 0x21c5840
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::UnitTypes unit, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    throw "TODO: reconstruct 0x21c5840";
}
// XP2 pending 0x21cf190
GameCore::FixedPoint c6::plot_yield::Definitions::Value(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts) {
    throw "TODO: reconstruct 0x21cf190";
}
// XP2 pending 0x21ce800
GameCore::FixedPoint c6::plot_yield::Definitions::CityCaptureValue(const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate, const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint) {
    throw "TODO: reconstruct 0x21ce800";
}
// XP2 pending 0x21d35e0
GameCore::FixedPoint c6::plot_yield::Definitions::InfluenceValue(int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21d35e0";
}
// XP2 pending 0x21c4a50
GameCore::FixedPoint c6::plot_yield::Definitions::NormalizePseudoYields(GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield, const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x21c4a50";
}
// XP2 pending 0x21cd260
GameCore::FixedPoint c6::plot_yield::Definitions::DiscountFixedAmount(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time) {
    throw "TODO: reconstruct 0x21cd260";
}
// XP2 pending 0x21c4bf0
GameCore::FixedPoint c6::plot_yield::Definitions::DiscountIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time) {
    throw "TODO: reconstruct 0x21c4bf0";
}
// XP2 pending 0x21ca0b0
GameCore::FixedPoint c6::plot_yield::Definitions::DiscountTimedIncomeStream(GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime) {
    throw "TODO: reconstruct 0x21ca0b0";
}
// XP2 pending 0x21c8a90
GameCore::FixedPoint c6::plot_yield::Definitions::GainResourceValue(const GameCore::Player::Instance & player, GameCore::ResourceTypes resource, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    throw "TODO: reconstruct 0x21c8a90";
}
// XP2 pending 0x21c6b00
GameCore::FixedPoint c6::plot_yield::Definitions::HousingModifierValue(const GameCore::AI::CityBuild & cityAi, const GameCore::City::Growth & cityGrowth, GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease, int startTurn, int endTurn) {
    throw "TODO: reconstruct 0x21c6b00";
}
// XP2 pending 0x21c4f40
GameCore::FixedPoint c6::plot_yield::Definitions::AmenityValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    throw "TODO: reconstruct 0x21c4f40";
}
// XP2 pending 0x21c53f0
GameCore::FixedPoint c6::plot_yield::Definitions::PowerValue(const GameCore::Player::Instance & player, const GameCore::City::Instance & city, int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    throw "TODO: reconstruct 0x21c53f0";
}
// XP2 pending 0x21cf260
GameCore::FixedPoint c6::plot_yield::Definitions::CityValue(const GameCore::AI::CityKnowledge & cityKnowledge, const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21cf260";
}
// XP2 pending 0x21c7040
GameCore::FixedPoint c6::plot_yield::Definitions::CultureBombValue(GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    throw "TODO: reconstruct 0x21c7040";
}
// XP2 pending 0x21d3750
GameCore::FixedPoint c6::plot_yield::Definitions::GetBestTradeRouteValue(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21d3750";
}
// XP2 pending 0x21d2470
GameCore::FixedPoint c6::plot_yield::Definitions::TradeRouteValue(const GameCore::Player::Instance * player, GameCore::FixedPoint discount, int startTurn, int endTurn, const int extraRoutes) {
    throw "TODO: reconstruct 0x21d2470";
}
// XP2 pending 0x21d3790
GameCore::FixedPoint c6::plot_yield::Definitions::LevyValue(const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    throw "TODO: reconstruct 0x21d3790";
}
// XP2 pending 0x21d2640
GameCore::FixedPoint c6::plot_yield::Definitions::AllianceValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x21d2640";
}
// XP2 pending 0x21d2860
GameCore::FixedPoint c6::plot_yield::Definitions::AllianceBenefits(GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const c6::plot_yield::Definitions::ModList * mods) {
    throw "TODO: reconstruct 0x21d2860";
}
// XP2 pending 0x21d2950
GameCore::FixedPoint c6::plot_yield::Definitions::WarValue(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x21d2950";
}
// XP2 pending 0x21d3220
GameCore::FixedPoint c6::plot_yield::Definitions::WarCost(GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x21d3220";
}
// XP2 pending 0x21d3430
GameCore::FixedPoint c6::plot_yield::Definitions::WarmongerCost(GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn, const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x21d3430";
}
// XP2 pending 0x21c77d0
GameCore::FixedPoint c6::plot_yield::Definitions::HarvestFeatureValue(GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate, const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x21c77d0";
}
// XP2 pending 0x21c7c50
GameCore::FixedPoint c6::plot_yield::Definitions::HarvestResourceValue(GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x21c7c50";
}
// XP2 pending 0x21c3030
GameCore::FixedPoint c6::plot_yield::Definitions::ModifierValue(GameCore::AI::GameModifierAnalysis & modInfo, const c6::plot_yield::Definitions::ModList & mods, GameCore::AI::AiMapChanges & changes) {
    throw "TODO: reconstruct 0x21c3030";
}
// XP2 pending 0x21d3720
GameCore::UnitTypes c6::plot_yield::Definitions::GetBuilderType() {
    throw "TODO: reconstruct 0x21d3720";
}
// XP2 pending 0x21d0a00
GameCore::UnitTypes c6::plot_yield::Definitions::GetCheapestBuilderForImprovement(GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x21d0a00";
}
// XP2 pending 0x21c71b0
GameCore::FixedPoint c6::plot_yield::Definitions::AdjacenciesWithChanges(const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes, GameCore::FixedPoint discountRate, int startTurn, int endTurn, const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    throw "TODO: reconstruct 0x21c71b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Plot::Instance
// XP2 pending 0x27f7df0
c6::plot_yield::CachedPlot::CachedPlot() {
    throw "TODO: reconstruct 0x27f7df0";
}
// XP2 pending 0x27f7e20
c6::plot_yield::CachedPlot::~CachedPlot() {
    throw "TODO: reconstruct 0x27f7e20";
}
// XP2 pending 0x27f7e50
c6::plot_yield::CachedPlot::~CachedPlot() {
    throw "TODO: reconstruct 0x27f7e50";
}
// XP2 pending 0x27f7e70
bool c6::plot_yield::CachedPlot::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x27f7e70";
}
// XP2 pending 0x27f8c90
int c6::plot_yield::CachedPlot::GetMovementCost() const {
    throw "TODO: reconstruct 0x27f8c90";
}
// XP2 pending 0x27f8ca0
int c6::plot_yield::CachedPlot::GetDefenseModifier() const {
    throw "TODO: reconstruct 0x27f8ca0";
}
// XP2 pending 0x27f8cb0
int c6::plot_yield::CachedPlot::GetAppeal() const {
    throw "TODO: reconstruct 0x27f8cb0";
}
// XP2 pending 0x27f8b30
const GameCore::Cache::Map::Plot::CityAttributes & c6::plot_yield::CachedPlot::GetCityAttributes() const {
    throw "TODO: reconstruct 0x27f8b30";
}
// XP2 pending 0x27f8b40
GameCore::Cache::Map::Plot::CityAttributes & c6::plot_yield::CachedPlot::EditCityAttributes() {
    throw "TODO: reconstruct 0x27f8b40";
}
// XP2 pending 0x27f8b90
const GameCore::Map::Plot::Instance::PropertyMap & c6::plot_yield::CachedPlot::GetDynamicProperties() const {
    throw "TODO: reconstruct 0x27f8b90";
}
// XP2 pending 0x27f8bd0
const GameCore::Map::IInstance & c6::plot_yield::CachedPlot::GetMap() const {
    throw "TODO: reconstruct 0x27f8bd0";
}
// XP2 pending 0x27f8be0
GameCore::Map::IInstance & c6::plot_yield::CachedPlot::EditMap() {
    throw "TODO: reconstruct 0x27f8be0";
}
// XP2 pending 0x27f7e90
void c6::plot_yield::CachedPlot::Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects) {
    throw "TODO: reconstruct 0x27f7e90";
}
// XP2 pending 0x27f81c0
void c6::plot_yield::CachedPlot::Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27f81c0";
}
// XP2 pending 0x27f8250
void c6::plot_yield::CachedPlot::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27f8250";
}
// XP2 pending 0x27f82e0
void c6::plot_yield::CachedPlot::Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27f82e0";
}
// XP2 pending 0x27f8460
void c6::plot_yield::CachedPlot::Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27f8460";
}
// XP2 pending 0x2cc9c40
bool c6::plot_yield::CachedPlot::IsChokepoint() const {
    throw "TODO: reconstruct 0x2cc9c40";
}
// XP2 pending 0x27f8c60
int c6::plot_yield::CachedPlot::GetWorkerCount() const {
    throw "TODO: reconstruct 0x27f8c60";
}
// XP2 pending 0x27993a0
bool c6::plot_yield::CachedPlot::IsValidFoundLocation() const {
    throw "TODO: reconstruct 0x27993a0";
}
// XP2 pending 0x27f8c70
bool c6::plot_yield::CachedPlot::IsForcedWorkedState() const {
    throw "TODO: reconstruct 0x27f8c70";
}
// XP2 pending 0x27f8bf0
const GameCore::Map::Plot::Instance::PropertyMap & c6::plot_yield::CachedPlot::GetCachedProperties() const {
    throw "TODO: reconstruct 0x27f8bf0";
}
// XP2 pending 0x27f8c10
const GameCore::Map::Plot::Instance::PropertyMap & c6::plot_yield::CachedPlot::GetCachedProperties(uint hKey) const {
    throw "TODO: reconstruct 0x27f8c10";
}
// XP2 pending 0x27f8300
void c6::plot_yield::CachedPlot::SetCachedProperties(uint hKey, const Data::VariantContainer & kContainer) {
    throw "TODO: reconstruct 0x27f8300";
}
// XP2 pending 0x27f8440
void c6::plot_yield::CachedPlot::ClearCachedProperties(uint hKey) {
    throw "TODO: reconstruct 0x27f8440";
}
// XP2 pending 0x27f8670
void c6::plot_yield::CachedPlot::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) {
    throw "TODO: reconstruct 0x27f8670";
}
// XP2 pending 0x27f7f40
void c6::plot_yield::CachedPlot::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData) {
    throw "TODO: reconstruct 0x27f7f40";
}
// XP2 pending 0x27f8040
void c6::plot_yield::CachedPlot::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    throw "TODO: reconstruct 0x27f8040";
}
// XP2 pending 0x27f8470
void c6::plot_yield::CachedPlot::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) {
    throw "TODO: reconstruct 0x27f8470";
}
// XP2 pending 0x27f80f0
void c6::plot_yield::CachedPlot::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) {
    throw "TODO: reconstruct 0x27f80f0";
}
// XP2 pending 0x27f8a40
void c6::plot_yield::CachedPlot::Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const {
    throw "TODO: reconstruct 0x27f8a40";
}
// XP2 pending 0x27f8890
void c6::plot_yield::CachedPlot::Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const {
    throw "TODO: reconstruct 0x27f8890";
}
// XP2 pending 0x27f8990
void c6::plot_yield::CachedPlot::Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    throw "TODO: reconstruct 0x27f8990";
}
// XP2 pending 0x27f8690
void c6::plot_yield::CachedPlot::Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const {
    throw "TODO: reconstruct 0x27f8690";
}
// XP2 pending 0x27f8a60
void c6::plot_yield::CachedPlot::Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const {
    throw "TODO: reconstruct 0x27f8a60";
}
// XP2 pending 0x27f8b60
void c6::plot_yield::CachedPlot::ClearCityAttributes() {
    throw "TODO: reconstruct 0x27f8b60";
}
// XP2 pending 0x27f8b80
void c6::plot_yield::CachedPlot::InitializeCityAttributes() {
    throw "TODO: reconstruct 0x27f8b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature
// XP2 pending 0x2233700
c6::plot_yield::Feature::Feature() {
    throw "TODO: reconstruct 0x2233700";
}
// XP2 pending 0x227bce0
c6::plot_yield::Feature::~Feature() {
    throw "TODO: reconstruct 0x227bce0";
}
// XP2 pending 0x227bdd0
c6::plot_yield::Feature::~Feature() {
    throw "TODO: reconstruct 0x227bdd0";
}
// XP2 pending 0x2281fe0
int32 c6::plot_yield::Feature::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2281fe0";
}
// XP2 pending 0x22338a0
void c6::plot_yield::Feature::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x22338a0";
}
// XP2 pending 0x1fe8250
uint32 c6::plot_yield::Feature::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fe8250";
}
// XP2 pending 0x22cac00
void c6::plot_yield::Feature::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22cac00";
}
// XP2 pending 0x1fe7fb0
uint32 c6::plot_yield::Feature::GetTypeHash() const {
    throw "TODO: reconstruct 0x1fe7fb0";
}
// XP2 pending 0x20e32b0
const char * c6::plot_yield::Feature::GetTypeName() const {
    throw "TODO: reconstruct 0x20e32b0";
}
// XP2 pending 0x21f8940
void c6::plot_yield::Feature::SetAddCivic(const char * addCivic) {
    throw "TODO: reconstruct 0x21f8940";
}
// XP2 pending 0x22338b0
void c6::plot_yield::Feature::SetIsAddsFreshWater(bool addsFreshWater) {
    throw "TODO: reconstruct 0x22338b0";
}
// XP2 pending 0x22338d0
void c6::plot_yield::Feature::SetIsAdjacent(bool adjacent) {
    throw "TODO: reconstruct 0x22338d0";
}
// XP2 pending 0x2961080
int32 c6::plot_yield::Feature::GetAntiquityPriority() const {
    throw "TODO: reconstruct 0x2961080";
}
// XP2 pending 0x22338f0
void c6::plot_yield::Feature::SetAntiquityPriority(int32 antiquityPriority) {
    throw "TODO: reconstruct 0x22338f0";
}
// XP2 pending 0x2233900
void c6::plot_yield::Feature::SetAppeal(int32 appeal) {
    throw "TODO: reconstruct 0x2233900";
}
// XP2 pending 0x2d19be0
bool c6::plot_yield::Feature::IsCoast() const {
    throw "TODO: reconstruct 0x2d19be0";
}
// XP2 pending 0x2233910
void c6::plot_yield::Feature::SetIsCoast(bool coast) {
    throw "TODO: reconstruct 0x2233910";
}
// XP2 pending 0x2d19cf0
const char * c6::plot_yield::Feature::GetCustomPlacement() const {
    throw "TODO: reconstruct 0x2d19cf0";
}
// XP2 pending 0x21f89c0
void c6::plot_yield::Feature::SetCustomPlacement(const char * customPlacement) {
    throw "TODO: reconstruct 0x21f89c0";
}
// XP2 pending 0x2143420
int32 c6::plot_yield::Feature::GetDangerValue() const {
    throw "TODO: reconstruct 0x2143420";
}
// XP2 pending 0x2233930
void c6::plot_yield::Feature::SetDangerValue(int32 dangerValue) {
    throw "TODO: reconstruct 0x2233930";
}
// XP2 pending 0x2bcada0
int32 c6::plot_yield::Feature::GetDefenseModifier() const {
    throw "TODO: reconstruct 0x2bcada0";
}
// XP2 pending 0x2233940
void c6::plot_yield::Feature::SetDefenseModifier(int32 defenseModifier) {
    throw "TODO: reconstruct 0x2233940";
}
// XP2 pending 0x21f8a20
void c6::plot_yield::Feature::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x21f8a20";
}
// XP2 pending 0x2bf6a00
bool c6::plot_yield::Feature::IsDoubleAdjacentTerrainYield() const {
    throw "TODO: reconstruct 0x2bf6a00";
}
// XP2 pending 0x2233950
void c6::plot_yield::Feature::SetIsDoubleAdjacentTerrainYield(bool doubleAdjacentTerrainYield) {
    throw "TODO: reconstruct 0x2233950";
}
// XP2 pending 0x20a11a0
uint32 c6::plot_yield::Feature::GetFeatureTypeHash() const {
    throw "TODO: reconstruct 0x20a11a0";
}
// XP2 pending 0x21f8a80
void c6::plot_yield::Feature::SetFeatureType(const char * featureType) {
    throw "TODO: reconstruct 0x21f8a80";
}
// XP2 pending 0x2d19bc0
bool c6::plot_yield::Feature::IsFollowRulesInWB() const {
    throw "TODO: reconstruct 0x2d19bc0";
}
// XP2 pending 0x2233970
void c6::plot_yield::Feature::SetIsFollowRulesInWB(bool followRulesInWB) {
    throw "TODO: reconstruct 0x2233970";
}
// XP2 pending 0x2233990
void c6::plot_yield::Feature::SetIsForest(bool forest) {
    throw "TODO: reconstruct 0x2233990";
}
// XP2 pending 0x2d19d60
bool c6::plot_yield::Feature::IsImpassable() const {
    throw "TODO: reconstruct 0x2d19d60";
}
// XP2 pending 0x22339b0
void c6::plot_yield::Feature::SetIsImpassable(bool impassable) {
    throw "TODO: reconstruct 0x22339b0";
}
// XP2 pending 0x2d19920
bool c6::plot_yield::Feature::IsLake() const {
    throw "TODO: reconstruct 0x2d19920";
}
// XP2 pending 0x22339d0
void c6::plot_yield::Feature::SetIsLake(bool lake) {
    throw "TODO: reconstruct 0x22339d0";
}
// XP2 pending 0x2d19c20
int32 c6::plot_yield::Feature::GetMaxDistanceLand() const {
    throw "TODO: reconstruct 0x2d19c20";
}
// XP2 pending 0x22339f0
void c6::plot_yield::Feature::SetMaxDistanceLand(int32 maxDistanceLand) {
    throw "TODO: reconstruct 0x22339f0";
}
// XP2 pending 0x2d19c30
int32 c6::plot_yield::Feature::GetMinDistanceLand() const {
    throw "TODO: reconstruct 0x2d19c30";
}
// XP2 pending 0x2233a00
void c6::plot_yield::Feature::SetMinDistanceLand(int32 minDistanceLand) {
    throw "TODO: reconstruct 0x2233a00";
}
// XP2 pending 0x2d19cc0
int32 c6::plot_yield::Feature::GetMinDistanceNW() const {
    throw "TODO: reconstruct 0x2d19cc0";
}
// XP2 pending 0x2233a10
void c6::plot_yield::Feature::SetMinDistanceNW(int32 minDistanceNW) {
    throw "TODO: reconstruct 0x2233a10";
}
// XP2 pending 0x2bcad70
int32 c6::plot_yield::Feature::GetMovementChange() const {
    throw "TODO: reconstruct 0x2bcad70";
}
// XP2 pending 0x2233a20
void c6::plot_yield::Feature::SetMovementChange(int32 movementChange) {
    throw "TODO: reconstruct 0x2233a20";
}
// XP2 pending 0x285fc90
const char * c6::plot_yield::Feature::GetName() const {
    throw "TODO: reconstruct 0x285fc90";
}
// XP2 pending 0x21f8ac0
void c6::plot_yield::Feature::SetName(const char * name) {
    throw "TODO: reconstruct 0x21f8ac0";
}
// XP2 pending 0x2194af0
bool c6::plot_yield::Feature::IsNaturalWonder() const {
    throw "TODO: reconstruct 0x2194af0";
}
// XP2 pending 0x2233a30
void c6::plot_yield::Feature::SetIsNaturalWonder(bool naturalWonder) {
    throw "TODO: reconstruct 0x2233a30";
}
// XP2 pending 0x2d19c10
bool c6::plot_yield::Feature::IsNoAdjacentFeatures() const {
    throw "TODO: reconstruct 0x2d19c10";
}
// XP2 pending 0x2233a50
void c6::plot_yield::Feature::SetIsNoAdjacentFeatures(bool noAdjacentFeatures) {
    throw "TODO: reconstruct 0x2233a50";
}
// XP2 pending 0x2d19bd0
bool c6::plot_yield::Feature::IsNoCoast() const {
    throw "TODO: reconstruct 0x2d19bd0";
}
// XP2 pending 0x2233a70
void c6::plot_yield::Feature::SetIsNoCoast(bool noCoast) {
    throw "TODO: reconstruct 0x2233a70";
}
// XP2 pending 0x2233a90
void c6::plot_yield::Feature::SetIsNoResource(bool noResource) {
    throw "TODO: reconstruct 0x2233a90";
}
// XP2 pending 0x2d19bf0
bool c6::plot_yield::Feature::IsNoRiver() const {
    throw "TODO: reconstruct 0x2d19bf0";
}
// XP2 pending 0x2233ab0
void c6::plot_yield::Feature::SetIsNoRiver(bool noRiver) {
    throw "TODO: reconstruct 0x2233ab0";
}
// XP2 pending 0x2233ad0
void c6::plot_yield::Feature::SetIsNotCliff(bool notCliff) {
    throw "TODO: reconstruct 0x2233ad0";
}
// XP2 pending 0x2233af0
void c6::plot_yield::Feature::SetIsNotNearFeature(bool notNearFeature) {
    throw "TODO: reconstruct 0x2233af0";
}
// XP2 pending 0x21f8ae0
void c6::plot_yield::Feature::SetQuote(const char * quote) {
    throw "TODO: reconstruct 0x21f8ae0";
}
// XP2 pending 0x21f8b50
void c6::plot_yield::Feature::SetQuoteAudio(const char * quoteAudio) {
    throw "TODO: reconstruct 0x21f8b50";
}
// XP2 pending 0x1fe25e0
bool c6::plot_yield::Feature::IsRemovable() const {
    throw "TODO: reconstruct 0x1fe25e0";
}
// XP2 pending 0x2233b10
void c6::plot_yield::Feature::SetIsRemovable(bool removable) {
    throw "TODO: reconstruct 0x2233b10";
}
// XP2 pending 0x21f8bc0
void c6::plot_yield::Feature::SetRemoveTech(const char * removeTech) {
    throw "TODO: reconstruct 0x21f8bc0";
}
// XP2 pending 0x2d19c00
bool c6::plot_yield::Feature::IsRequiresRiver() const {
    throw "TODO: reconstruct 0x2d19c00";
}
// XP2 pending 0x2233b30
void c6::plot_yield::Feature::SetIsRequiresRiver(bool requiresRiver) {
    throw "TODO: reconstruct 0x2233b30";
}
// XP2 pending 0x28bdf10
bool c6::plot_yield::Feature::IsSettlement() const {
    throw "TODO: reconstruct 0x28bdf10";
}
// XP2 pending 0x2233b50
void c6::plot_yield::Feature::SetIsSettlement(bool settlement) {
    throw "TODO: reconstruct 0x2233b50";
}
// XP2 pending 0x2233b70
void c6::plot_yield::Feature::SetSightThroughModifier(int32 sightThroughModifier) {
    throw "TODO: reconstruct 0x2233b70";
}
// XP2 pending 0x2d19910
int32 c6::plot_yield::Feature::GetTiles() const {
    throw "TODO: reconstruct 0x2d19910";
}
// XP2 pending 0x2233b80
void c6::plot_yield::Feature::SetTiles(int32 tiles) {
    throw "TODO: reconstruct 0x2233b80";
}
// XP2 pending 0x22929d0
void c6::plot_yield::Feature::SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference) {
    throw "TODO: reconstruct 0x22929d0";
}
// XP2 pending 0x2d19c70
const GameCore::Definition::FeatureReferenceCollection & c6::plot_yield::Feature::GetAdjacentFeatures() const {
    throw "TODO: reconstruct 0x2d19c70";
}
// XP2 pending 0x2292a00
void c6::plot_yield::Feature::SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures) {
    throw "TODO: reconstruct 0x2292a00";
}
// XP2 pending 0x2d19c40
const GameCore::Definition::TerrainReferenceCollection & c6::plot_yield::Feature::GetAdjacentTerrains() const {
    throw "TODO: reconstruct 0x2d19c40";
}
// XP2 pending 0x2292a30
void c6::plot_yield::Feature::SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains) {
    throw "TODO: reconstruct 0x2292a30";
}
// XP2 pending 0x2bf6a90
const GameCore::Definition::Feature_AdjacentYieldReferenceCollection & c6::plot_yield::Feature::GetAdjacentYields() const {
    throw "TODO: reconstruct 0x2bf6a90";
}
// XP2 pending 0x2292d20
void c6::plot_yield::Feature::SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    throw "TODO: reconstruct 0x2292d20";
}
// XP2 pending 0x21d6780
const GameCore::Definition::Feature_RemoveReferenceCollection & c6::plot_yield::Feature::GetFeatureRemoveCollection() const {
    throw "TODO: reconstruct 0x21d6780";
}
// XP2 pending 0x22930a0
void c6::plot_yield::Feature::SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection) {
    throw "TODO: reconstruct 0x22930a0";
}
// XP2 pending 0x2d19c80
const GameCore::Definition::TerrainReferenceCollection & c6::plot_yield::Feature::GetNotAdjacentTerrains() const {
    throw "TODO: reconstruct 0x2d19c80";
}
// XP2 pending 0x2293160
void c6::plot_yield::Feature::SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains) {
    throw "TODO: reconstruct 0x2293160";
}
// XP2 pending 0x2d19ca0
const GameCore::Definition::FeatureReferenceCollection & c6::plot_yield::Feature::GetNotNearFeatures() const {
    throw "TODO: reconstruct 0x2d19ca0";
}
// XP2 pending 0x2293190
void c6::plot_yield::Feature::SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures) {
    throw "TODO: reconstruct 0x2293190";
}
// XP2 pending 0x26d1570
const GameCore::Definition::Technology * c6::plot_yield::Feature::GetRemoveTechReference() const {
    throw "TODO: reconstruct 0x26d1570";
}
// XP2 pending 0x22931c0
void c6::plot_yield::Feature::SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference) {
    throw "TODO: reconstruct 0x22931c0";
}
// XP2 pending 0x22931f0
void c6::plot_yield::Feature::SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    throw "TODO: reconstruct 0x22931f0";
}
// XP2 pending 0x22934e0
void c6::plot_yield::Feature::SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements) {
    throw "TODO: reconstruct 0x22934e0";
}
// XP2 pending 0x2d19cb0
const GameCore::Definition::TerrainReferenceCollection & c6::plot_yield::Feature::GetValidTerrains() const {
    throw "TODO: reconstruct 0x2d19cb0";
}
// XP2 pending 0x22935a0
void c6::plot_yield::Feature::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    throw "TODO: reconstruct 0x22935a0";
}
// XP2 pending 0x21d6720
const GameCore::Definition::Feature_YieldChangeReferenceCollection & c6::plot_yield::Feature::GetYieldChanges() const {
    throw "TODO: reconstruct 0x21d6720";
}
// XP2 pending 0x2293890
void c6::plot_yield::Feature::SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges) {
    throw "TODO: reconstruct 0x2293890";
}
// XP2 pending 0x231bf00
void c6::plot_yield::Feature::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231bf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource
// XP2 pending 0x226b500
c6::plot_yield::Resource::Resource() {
    throw "TODO: reconstruct 0x226b500";
}
// XP2 pending 0x227fb50
c6::plot_yield::Resource::~Resource() {
    throw "TODO: reconstruct 0x227fb50";
}
// XP2 pending 0x227fc10
c6::plot_yield::Resource::~Resource() {
    throw "TODO: reconstruct 0x227fc10";
}
// XP2 pending 0x2283780
int32 c6::plot_yield::Resource::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2283780";
}
// XP2 pending 0x226b640
void c6::plot_yield::Resource::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226b640";
}
// XP2 pending 0x1fcd1c0
uint32 c6::plot_yield::Resource::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fcd1c0";
}
// XP2 pending 0x22fccb0
void c6::plot_yield::Resource::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22fccb0";
}
// XP2 pending 0x1fe7d70
uint32 c6::plot_yield::Resource::GetTypeHash() const {
    throw "TODO: reconstruct 0x1fe7d70";
}
// XP2 pending 0x20e33f0
const char * c6::plot_yield::Resource::GetTypeName() const {
    throw "TODO: reconstruct 0x20e33f0";
}
// XP2 pending 0x226b650
void c6::plot_yield::Resource::SetIsAdjacentToLand(bool adjacentToLand) {
    throw "TODO: reconstruct 0x226b650";
}
// XP2 pending 0x226b660
void c6::plot_yield::Resource::SetIsClumped(bool clumped) {
    throw "TODO: reconstruct 0x226b660";
}
// XP2 pending 0x2d85380
int32 c6::plot_yield::Resource::GetFrequency() const {
    throw "TODO: reconstruct 0x2d85380";
}
// XP2 pending 0x226b670
void c6::plot_yield::Resource::SetFrequency(int32 frequency) {
    throw "TODO: reconstruct 0x226b670";
}
// XP2 pending 0x2be57c0
int32 c6::plot_yield::Resource::GetHappiness() const {
    throw "TODO: reconstruct 0x2be57c0";
}
// XP2 pending 0x226b680
void c6::plot_yield::Resource::SetHappiness(int32 happiness) {
    throw "TODO: reconstruct 0x226b680";
}
// XP2 pending 0x226b690
void c6::plot_yield::Resource::SetIsLakeEligible(bool lakeEligible) {
    throw "TODO: reconstruct 0x226b690";
}
// XP2 pending 0x264cae0
const char * c6::plot_yield::Resource::GetName() const {
    throw "TODO: reconstruct 0x264cae0";
}
// XP2 pending 0x2215160
void c6::plot_yield::Resource::SetName(const char * name) {
    throw "TODO: reconstruct 0x2215160";
}
// XP2 pending 0x226b6a0
void c6::plot_yield::Resource::SetIsNoRiver(bool noRiver) {
    throw "TODO: reconstruct 0x226b6a0";
}
// XP2 pending 0x2be57d0
const char * c6::plot_yield::Resource::GetPeakEra() const {
    throw "TODO: reconstruct 0x2be57d0";
}
// XP2 pending 0x2215180
void c6::plot_yield::Resource::SetPeakEra(const char * peakEra) {
    throw "TODO: reconstruct 0x2215180";
}
// XP2 pending 0x2b74d70
const char * c6::plot_yield::Resource::GetPrereqCivic() const {
    throw "TODO: reconstruct 0x2b74d70";
}
// XP2 pending 0x22151a0
void c6::plot_yield::Resource::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x22151a0";
}
// XP2 pending 0x242bf60
const char * c6::plot_yield::Resource::GetPrereqTech() const {
    throw "TODO: reconstruct 0x242bf60";
}
// XP2 pending 0x2215200
void c6::plot_yield::Resource::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x2215200";
}
// XP2 pending 0x226b6b0
void c6::plot_yield::Resource::SetIsRequiresRiver(bool requiresRiver) {
    throw "TODO: reconstruct 0x226b6b0";
}
// XP2 pending 0x20f3600
const char * c6::plot_yield::Resource::GetResourceClassType() const {
    throw "TODO: reconstruct 0x20f3600";
}
// XP2 pending 0x2215260
void c6::plot_yield::Resource::SetResourceClassType(const char * resourceClassType) {
    throw "TODO: reconstruct 0x2215260";
}
// XP2 pending 0x1fe6ad0
const char * c6::plot_yield::Resource::GetResourceType() const {
    throw "TODO: reconstruct 0x1fe6ad0";
}
// XP2 pending 0x20dfa00
uint32 c6::plot_yield::Resource::GetResourceTypeHash() const {
    throw "TODO: reconstruct 0x20dfa00";
}
// XP2 pending 0x22152a0
void c6::plot_yield::Resource::SetResourceType(const char * resourceType) {
    throw "TODO: reconstruct 0x22152a0";
}
// XP2 pending 0x226b6c0
void c6::plot_yield::Resource::SetRevealedEra(int32 revealedEra) {
    throw "TODO: reconstruct 0x226b6c0";
}
// XP2 pending 0x2d85390
int32 c6::plot_yield::Resource::GetSeaFrequency() const {
    throw "TODO: reconstruct 0x2d85390";
}
// XP2 pending 0x226b6d0
void c6::plot_yield::Resource::SetSeaFrequency(int32 seaFrequency) {
    throw "TODO: reconstruct 0x226b6d0";
}
// XP2 pending 0x21d5560
const GameCore::Definition::Resource_HarvestReferenceCollection & c6::plot_yield::Resource::GetHarvests() const {
    throw "TODO: reconstruct 0x21d5560";
}
// XP2 pending 0x231fb50
void c6::plot_yield::Resource::SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests) {
    throw "TODO: reconstruct 0x231fb50";
}
// XP2 pending 0x231fc10
void c6::plot_yield::Resource::SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    throw "TODO: reconstruct 0x231fc10";
}
// XP2 pending 0x2194c70
const GameCore::Definition::Improvement_ValidResourceReferenceCollection & c6::plot_yield::Resource::GetImprovementCollection() const {
    throw "TODO: reconstruct 0x2194c70";
}
// XP2 pending 0x231fc40
void c6::plot_yield::Resource::SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection) {
    throw "TODO: reconstruct 0x231fc40";
}
// XP2 pending 0x2b74860
const GameCore::Definition::Civic * c6::plot_yield::Resource::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x2b74860";
}
// XP2 pending 0x231fc70
void c6::plot_yield::Resource::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x231fc70";
}
// XP2 pending 0x242bf90
const GameCore::Definition::Technology * c6::plot_yield::Resource::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x242bf90";
}
// XP2 pending 0x231fca0
void c6::plot_yield::Resource::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x231fca0";
}
// XP2 pending 0x21d68a0
const GameCore::Definition::ProjectReferenceCollection & c6::plot_yield::Resource::GetResourceProjectCollection() const {
    throw "TODO: reconstruct 0x21d68a0";
}
// XP2 pending 0x231fcd0
void c6::plot_yield::Resource::SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection) {
    throw "TODO: reconstruct 0x231fcd0";
}
// XP2 pending 0x231fd00
void c6::plot_yield::Resource::SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    throw "TODO: reconstruct 0x231fd00";
}
// XP2 pending 0x20dff10
const GameCore::Definition::UnitReferenceCollection & c6::plot_yield::Resource::GetStrategicUnitCollection() const {
    throw "TODO: reconstruct 0x20dff10";
}
// XP2 pending 0x231fd30
void c6::plot_yield::Resource::SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection) {
    throw "TODO: reconstruct 0x231fd30";
}
// XP2 pending 0x2320020
void c6::plot_yield::Resource::SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    throw "TODO: reconstruct 0x2320020";
}
// XP2 pending 0x2d0cc80
const GameCore::Definition::TerrainReferenceCollection & c6::plot_yield::Resource::GetValidTerrains() const {
    throw "TODO: reconstruct 0x2d0cc80";
}
// XP2 pending 0x23200e0
void c6::plot_yield::Resource::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    throw "TODO: reconstruct 0x23200e0";
}
// XP2 pending 0x21d6820
const GameCore::Definition::Resource_YieldChangeReferenceCollection & c6::plot_yield::Resource::GetYieldChangeCollection() const {
    throw "TODO: reconstruct 0x21d6820";
}
// XP2 pending 0x23203d0
void c6::plot_yield::Resource::SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    throw "TODO: reconstruct 0x23203d0";
}
// XP2 pending 0x231dd80
void c6::plot_yield::Resource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231dd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ValidFeature
// XP2 pending 0x226cf20
c6::plot_yield::ResourceFeature::ResourceFeature() {
    throw "TODO: reconstruct 0x226cf20";
}
// XP2 pending 0x227ff30
c6::plot_yield::ResourceFeature::~ResourceFeature() {
    throw "TODO: reconstruct 0x227ff30";
}
// XP2 pending 0x227ff60
c6::plot_yield::ResourceFeature::~ResourceFeature() {
    throw "TODO: reconstruct 0x227ff60";
}
// XP2 pending 0x226cf80
void c6::plot_yield::ResourceFeature::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226cf80";
}
// XP2 pending 0x22ff3f0
void c6::plot_yield::ResourceFeature::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22ff3f0";
}
// XP2 pending 0x2216620
void c6::plot_yield::ResourceFeature::SetFeatureType(const char * featureType) {
    throw "TODO: reconstruct 0x2216620";
}
// XP2 pending 0x2216640
void c6::plot_yield::ResourceFeature::SetResourceType(const char * resourceType) {
    throw "TODO: reconstruct 0x2216640";
}
// XP2 pending 0x231df80
void c6::plot_yield::ResourceFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    throw "TODO: reconstruct 0x231df80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain
// XP2 pending 0x2271ee0
c6::plot_yield::Terrain::Terrain() {
    throw "TODO: reconstruct 0x2271ee0";
}
// XP2 pending 0x2280d00
c6::plot_yield::Terrain::~Terrain() {
    throw "TODO: reconstruct 0x2280d00";
}
// XP2 pending 0x2280d70
c6::plot_yield::Terrain::~Terrain() {
    throw "TODO: reconstruct 0x2280d70";
}
// XP2 pending 0x22821c0
int32 c6::plot_yield::Terrain::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x22821c0";
}
// XP2 pending 0x2271f70
void c6::plot_yield::Terrain::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2271f70";
}
// XP2 pending 0x20e3240
uint32 c6::plot_yield::Terrain::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x20e3240";
}
// XP2 pending 0x230b4b0
void c6::plot_yield::Terrain::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x230b4b0";
}
// XP2 pending 0x20f4080
uint32 c6::plot_yield::Terrain::GetTypeHash() const {
    throw "TODO: reconstruct 0x20f4080";
}
// XP2 pending 0x20e3230
const char * c6::plot_yield::Terrain::GetTypeName() const {
    throw "TODO: reconstruct 0x20e3230";
}
// XP2 pending 0x2961070
int32 c6::plot_yield::Terrain::GetAntiquityPriority() const {
    throw "TODO: reconstruct 0x2961070";
}
// XP2 pending 0x2271f80
void c6::plot_yield::Terrain::SetAntiquityPriority(int32 antiquityPriority) {
    throw "TODO: reconstruct 0x2271f80";
}
// XP2 pending 0x2271f90
void c6::plot_yield::Terrain::SetAppeal(int32 appeal) {
    throw "TODO: reconstruct 0x2271f90";
}
// XP2 pending 0x2bcad90
int32 c6::plot_yield::Terrain::GetDefenseModifier() const {
    throw "TODO: reconstruct 0x2bcad90";
}
// XP2 pending 0x2271fa0
void c6::plot_yield::Terrain::SetDefenseModifier(int32 defenseModifier) {
    throw "TODO: reconstruct 0x2271fa0";
}
// XP2 pending 0x2271fb0
void c6::plot_yield::Terrain::SetIsHills(bool hills) {
    throw "TODO: reconstruct 0x2271fb0";
}
// XP2 pending 0x2d19d50
bool c6::plot_yield::Terrain::IsImpassable() const {
    throw "TODO: reconstruct 0x2d19d50";
}
// XP2 pending 0x2271fc0
void c6::plot_yield::Terrain::SetIsImpassable(bool impassable) {
    throw "TODO: reconstruct 0x2271fc0";
}
// XP2 pending 0x2271fd0
void c6::plot_yield::Terrain::SetInfluenceCost(int32 influenceCost) {
    throw "TODO: reconstruct 0x2271fd0";
}
// XP2 pending 0x2d61540
bool c6::plot_yield::Terrain::IsMountain() const {
    throw "TODO: reconstruct 0x2d61540";
}
// XP2 pending 0x2271fe0
void c6::plot_yield::Terrain::SetIsMountain(bool mountain) {
    throw "TODO: reconstruct 0x2271fe0";
}
// XP2 pending 0x2271ff0
void c6::plot_yield::Terrain::SetMovementCost(int32 movementCost) {
    throw "TODO: reconstruct 0x2271ff0";
}
// XP2 pending 0x295ba70
const char * c6::plot_yield::Terrain::GetName() const {
    throw "TODO: reconstruct 0x295ba70";
}
// XP2 pending 0x2219be0
void c6::plot_yield::Terrain::SetName(const char * name) {
    throw "TODO: reconstruct 0x2219be0";
}
// XP2 pending 0x2bcadd0
bool c6::plot_yield::Terrain::IsShallowWater() const {
    throw "TODO: reconstruct 0x2bcadd0";
}
// XP2 pending 0x2272000
void c6::plot_yield::Terrain::SetIsShallowWater(bool shallowWater) {
    throw "TODO: reconstruct 0x2272000";
}
// XP2 pending 0x2272010
void c6::plot_yield::Terrain::SetSightModifier(int32 sightModifier) {
    throw "TODO: reconstruct 0x2272010";
}
// XP2 pending 0x2272020
void c6::plot_yield::Terrain::SetSightThroughModifier(int32 sightThroughModifier) {
    throw "TODO: reconstruct 0x2272020";
}
// XP2 pending 0x2bf69d0
uint32 c6::plot_yield::Terrain::GetTerrainTypeHash() const {
    throw "TODO: reconstruct 0x2bf69d0";
}
// XP2 pending 0x2219c00
void c6::plot_yield::Terrain::SetTerrainType(const char * terrainType) {
    throw "TODO: reconstruct 0x2219c00";
}
// XP2 pending 0x2bcadc0
bool c6::plot_yield::Terrain::IsWater() const {
    throw "TODO: reconstruct 0x2bcadc0";
}
// XP2 pending 0x2272030
void c6::plot_yield::Terrain::SetIsWater(bool water) {
    throw "TODO: reconstruct 0x2272030";
}
// XP2 pending 0x2322840
void c6::plot_yield::Terrain::SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    throw "TODO: reconstruct 0x2322840";
}
// XP2 pending 0x2194cd0
const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & c6::plot_yield::Terrain::GetImprovementCollection() const {
    throw "TODO: reconstruct 0x2194cd0";
}
// XP2 pending 0x2322b20
void c6::plot_yield::Terrain::SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    throw "TODO: reconstruct 0x2322b20";
}
// XP2 pending 0x2322be0
void c6::plot_yield::Terrain::SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    throw "TODO: reconstruct 0x2322be0";
}
// XP2 pending 0x2427270
const GameCore::Definition::TerrainClassReferenceCollection & c6::plot_yield::Terrain::GetTerrainClasses() const {
    throw "TODO: reconstruct 0x2427270";
}
// XP2 pending 0x2322ed0
void c6::plot_yield::Terrain::SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses) {
    throw "TODO: reconstruct 0x2322ed0";
}
// XP2 pending 0x23231f0
void c6::plot_yield::Terrain::SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources) {
    throw "TODO: reconstruct 0x23231f0";
}
// XP2 pending 0x231e980
void c6::plot_yield::Terrain::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231e980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Instance
// XP2 pending 0x2a3e760
GameCore::PlayerTypes c6::plot_yield::ImprovementInstance::GetOwner() const {
    throw "TODO: reconstruct 0x2a3e760";
}
// XP2 pending 0x2a3e770
GameCore::Map::Improvement::IDType c6::plot_yield::ImprovementInstance::GetID() const {
    throw "TODO: reconstruct 0x2a3e770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Improvement::Yields
// XP2 pending 0x2a3e910
int c6::plot_yield::Rules::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const {
    throw "TODO: reconstruct 0x2a3e910";
}
// XP2 pending 0x2a3ed30
int c6::plot_yield::Rules::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const {
    throw "TODO: reconstruct 0x2a3ed30";
}
// XP2 pending 0x2a3edf0
int c6::plot_yield::Rules::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const {
    throw "TODO: reconstruct 0x2a3edf0";
}
// XP2 pending 0x2a40190
GameCore::AdjacencyBonusTypes c6::plot_yield::Rules::GetAdjacencyBonusType(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes eDirection, int & iSubType) const {
    throw "TODO: reconstruct 0x2a40190";
}
// XP2 pending 0x2a409a0
String::Basic c6::plot_yield::Rules::GetAdjacencyBonusTooltip(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes eYield) const {
    throw "TODO: reconstruct 0x2a409a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::PlotYieldData
// XP2 pending 0x23f1c80
c6::plot_yield::PlotYieldData::PlotYieldData(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride) {
    throw "TODO: reconstruct 0x23f1c80";
}
// XP2 pending 0x243d770
c6::plot_yield::PlotYieldData::~PlotYieldData() {
    throw "TODO: reconstruct 0x243d770";
}
// XP2 pending 0x23f1ca0
const GameCore::City::Instance * c6::plot_yield::PlotYieldData::GetCity() const {
    throw "TODO: reconstruct 0x23f1ca0";
}
// XP2 pending 0x23ee2e0
const GameCore::Map::Plot::Instance * c6::plot_yield::PlotYieldData::GetPlot() const {
    throw "TODO: reconstruct 0x23ee2e0";
}
// XP2 pending 0x2342580
GameEffects::PlotIndex c6::plot_yield::PlotYieldData::GetPlotIndex() const {
    throw "TODO: reconstruct 0x2342580";
}
// XP2 pending 0x23ee420
GameCore::PlotCoord c6::plot_yield::PlotYieldData::GetPlotLocation() const {
    throw "TODO: reconstruct 0x23ee420";
}
// XP2 pending 0x23f1ce0
std::__1::vector<std::__1::tuple<GameCore::YieldTypes, int>, std::__1::allocator<std::__1::tuple<GameCore::YieldTypes, int> > > c6::plot_yield::PlotYieldData::GetPlotYields() const {
    throw "TODO: reconstruct 0x23f1ce0";
}
#endif // XP2 scaffold
