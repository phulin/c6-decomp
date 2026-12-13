#include "c6/training.hpp"

#include "c6/found_city.hpp"
#include "c6/player_events.hpp"
#include "c6/heroes.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/plot_yield.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using Id = CityTraining::Id;
using Hash = CityTraining::Hash;
using Unit = CityTraining::Unit;

stats::Unit View(const initialization::GrantPlayer& player, const Unit& unit) {
    const auto& moving = player.movement.units.at(unit.id);
    return {unit.health, unit.type, moving.domain, moving.ranged_combat, moving.bombard_combat,
            unit.hero_ranged_modifier, 0, unit.levied, unit.military_formation == -1};
}

bool BlockedOnLayer(initialization::StartingGrants& grants, Id type, PlotCoord location, Id layer,
                    bool stop_at_first) {
    bool conflict = false;
    for (const auto& key : grants.occupants.GetUnits(location, layer)) {
        const auto* resident = grants.players.at(key.owner).FindByID(key.id);
        if (!resident) throw std::logic_error("missing district occupant");
        if (grants.AreTheSameType(type, resident->GetType())) {
            if (stop_at_first) return true;
            conflict = true;
        }
    }
    return conflict;
}
} // namespace

// Linux XP2 RVA 0x2a41710
NotificationTarget TrainingDistricts::GetDistrict(Hash index) const {
    const auto* plot = map.GetPlot(static_cast<Id>(index));
    return plot ? plots[plot->index] : ObjectPairing::invalid;
}

// Linux XP2 RVA 0x2c8a8b0
NotificationTarget TrainingDistricts::GetDistrictXY(Id x, Id y) const {
    return GetDistrict(PlotCoord::FromXY(x, y));
}

// Linux XP2 RVA 0x286e1d0
const CaptureDistrict* TrainingDistricts::GetDistrictAt(Hash index) const {
    const auto key = GetDistrict(index);
    return key.IsValid() ? GetDistrict(key.owner, key.id) : nullptr;
}

// Linux XP2 RVA 0x2a41770
NotificationTarget TrainingDistricts::GetDistrict(PlotCoord location) const {
    const auto* plot = map.GetPlot(location);
    return plot ? plots[plot->index] : ObjectPairing::invalid;
}

// Linux XP2 RVA 0x286e110
const CaptureDistrict* TrainingDistricts::GetDistrict(Id owner, Hash id) const {
    const auto player = players.find(owner);
    if (player == players.end()) return nullptr;
    for (const auto& district : player->second) {
        if (district.key.id == id) return &district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x286e150
const CaptureDistrict* TrainingDistricts::GetDistrictAt(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto key = GetDistrict(location);
    return key.owner == -1 || key.id == UINT32_MAX ? nullptr : GetDistrict(key.owner, key.id);
}

// Linux XP2 RVA 0x21f12d0
Id NameToDomainType(Hash hash) noexcept {
    switch (hash) {
    case 0x643eada3: return 0;
    case 0x5397d46f: return 1;
    case 0xb6e1baac: return 2;
    case 0xc03bbd2f: return 3;
    case 0x44c22cdb: return 4;
    default: return -1;
    }
}

// Linux XP2 RVA 0x291f5e0
Id DistrictWork::GetMilitaryDomain(const ZoningDefinition* definition) const {
    if (!definition) return -1;
    const auto& name = definition->military_domain;
    if (name.empty()) return military_domain;
    if (name == "DOMAIN_LAND") return 2;
    if (name == "DOMAIN_SEA") return 0;
    if (name == "DOMAIN_AIR") return 1;
    return -1;
}

// Linux XP2 RVA 0x28861f0
bool DistrictProduction::HasDistrictOfMilitaryDomain(Id domain) const {
    for (const auto* district : districts) {
        if (!district || !district->state.complete) continue;
        const auto& name = player.definitions[district->state.type].military_domain;
        const auto resolved = name.empty() ? district->military_domain
            : NameToDomainType(initialization::MakeHash(name.c_str()));
        if (resolved == domain) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2894ac0
bool CityTraining::CanBuildUnitsOfDomain(const DistrictProduction* districts, Id domain,
                                        bool sea_domain_valid) const {
    if (districts && districts->HasDistrictOfMilitaryDomain(domain)) return true;
    if (domain == 2) return true;
    if (domain != 0) return false;
    if (!territory) return sea_domain_valid;
    const auto& tile = territory->plots.at(grants.game.map->GetPlotIndex(center));
    movement::Plot view{};
    view.city_domains = tile.valid_domains;
    return tile.city && view.IsDomainMaskValid(1);
}

// Local adapter shared by purchases, queue completion and district grants.
std::optional<Hash> UnitTraining::CreateAtCity(Id type, Id formation,
    const DistrictProduction* districts, bool use_replacement) const {
    if (!creation) return create_unit ? create_unit(type, formation) : std::nullopt;
    if (const auto* unit = creation->CreateUnit(this, districts, type, creation->center,
                                                formation, use_replacement)) return unit->id;
    return std::nullopt;
}

// Linux XP2 RVA 0x28bcd50
void CityTraining::ChangeStoredPromotions(Unit& unit, Id delta) noexcept {
    unit.stored_promotions = static_cast<Id>(static_cast<Hash>(unit.stored_promotions) + delta);
}

// Linux XP2 RVA 0x2c27440
void CityTraining::SetMilitaryFormation(Unit& unit, Id formation) const {
    if (unit.military_formation == formation) return;
    unit.military_formation = formation;
    unit.health.formation = formation == 1 ? combat::MilitaryFormation::corps
        : formation == 2 ? combat::MilitaryFormation::army : combat::MilitaryFormation::standard;
    grants.players.at(unit.owner).RefreshFormationStrength(unit);
    if (formation != 1 && formation != 2) return;
    if (formation_report) formation_report(formation == 1 ? 0x577efb25 : 0x1c3f4eb5, unit);
    auto& signals = grants.game.GetSignals();
    (formation == 1 ? signals.unit_corps_formed : signals.unit_army_formed).Emit(&unit);
    if (formation_signal) formation_signal(unit);
}

// Linux XP2 RVA 0x28bcd60
void CityTraining::SetHomeCityID(Unit& unit, Hash id) noexcept {
    unit.archaeology.home_city = id;
}

// Linux XP2 RVA 0x2c11f70
void CityTraining::SetHomeCityCallback(Unit& unit) const {
    if (!home_subscription) return;
    home_subscription(unit, false);
    home_subscription(unit, true);
    unit.archaeology.unsubscribe_home = [callback = home_subscription, &unit] { callback(unit, false); };
}

// Linux XP2 RVA 0x28bcd70
void CityTraining::SetHomeBuilding(Unit& unit, Id building) const {
    unit.archaeology.home_building = building;
    SetHomeCityCallback(unit);
}

// Linux XP2 RVA 0x2ba5980
Id CityTraining::RecomputeCost(const UnitTraining& training, Id type) const {
    if (static_cast<std::size_t>(type) >= training.definitions.size()) {
        throw std::out_of_range("unit cost definition");
    }
    const auto& def = training.definitions[type];
    auto cost = def.cost;
    if (def.model == 0 || def.model == 1 || def.model == 2 || def.model == 6) {
        const auto& player = grants.State(owner);
        ProductionCosts scaling{training.economic};
        if (def.model == 1 || def.model == 2) {
            scaling.tech_percent = player.techs.GetPercentCompleteAllTechs(grants.techs);
            scaling.civic_percent = player.culture.GetPercentCompleteAllCivics(grants.civics);
            scaling.game_escalation = game_escalation;
        }
        Id count;
        if (def.model == 6) {
            // Include the new unit even if the turn's borrowed stats view predates it.
            std::vector<stats::Unit> units;
            units.reserve(player.units.size());
            for (const auto& [id, unit] : player.units) units.push_back(View(player, unit));
            const stats::Stats live{stats.treasury, stats.congress, units};
            count = live.GetNumUnitsOfType(type, 0, false, false);
        } else if (def.model == 1) {
            count = std::max(scaling.tech_percent, scaling.civic_percent);
        } else {
            count = stats.GetNumUnitsConstructed(type);
        }
        cost = scaling.ComputeCostEscalation(def.model, cost, def.parameter, count);
    }
    return training.player.entries.at(type).cost = AdjustWholeForGameSpeed(training.economic, cost);
}

bool CityTraining::Blocked(Id type, PlotCoord location, bool stop_at_first) const {
    return BlockedOnLayer(grants, type, location, grants.types.at(type).layer, stop_at_first);
}

// Linux XP2 RVA 0x28b9740
CityTraining::Unit* CityTraining::CreateUnit(const UnitTraining* source, const DistrictProduction* districts,
    Id type, PlotCoord requested, Id formation, bool use_replacement) const {
    if (!source || !source->city || static_cast<Hash>(owner) > initialization::Initializer::scratch_id)
        return nullptr;
    auto& player = grants.State(owner);
    if (use_replacement) {
        if (static_cast<Hash>(type) >= player.build_units.size()) return nullptr;
        type = player.GetBuildUnit(type);
    }
    if (static_cast<Hash>(type) >= source->definitions.size() ||
        static_cast<Hash>(type) >= grants.types.size()) return nullptr;
    const auto& def = source->definitions[type];
    const auto& unit_type = grants.types[type];
    PlotCoord location = requested;
    const auto layer = unit_type.layer;
    const auto domain = def.domain;
    // Each qualifying district replaces the last candidate. The military pass
    // scans all residents of both sites. The holy pass stops at its first blocker.
    auto select = [&](bool holy) {
        if (!districts) return;
        for (const auto* district : districts->districts) {
            if (!district || !district->IsComplete()) continue;
            const auto index = district->GetType();
            if (districts->IsOccupiedByEnemy(index)) continue;
            const auto& zone = districts->player.definitions[index];
            if (!holy && (district->GetMilitaryDomain(&zone) != domain ||
                          districts->IsOccupiedByEnemy(index))) continue;
            if (districts->IsContaminated(index) || districts->AreAllPillaged(index)) continue;
            if (holy && !zone.allows_holy_city) continue;
            location = district->GetLocation(districts->world.map);
            if (def.stackable || !BlockedOnLayer(grants, type, location, layer, holy)) continue;
            if (holy) {
                location = requested;
                continue;
            }
            const bool on_coast = territory
                ? territory->IsCoastalLand(*grants.game.map->GetPlot(center), -1) : coastal;
            if ((domain != 0 || on_coast) && !BlockedOnLayer(grants, type, requested, layer, false))
                location = requested;
        }
    };
    if (def.combat > 0) select(false);
    const auto* game_faith = religions;
    if (!game_faith && territory) game_faith = &territory->religions;
    Id religion = -1;
    const bool tracks = def.tracks_religion;
    const auto* local = source->city_religion ? source->city_religion : city_religion;
    if (tracks) {
        if (!local && territory) {
            const auto p = territory->players.find(owner);
            if (p != territory->players.end()) {
                const auto site = p->second.cities.find(city);
                if (site != p->second.cities.end()) local = &site->second.faith;
            }
        }
        if (local) religion = local->GetMajorityReligion();
        if (religion == -1 && game_faith) religion = player.religion.GetReligionTypeCreated(*game_faith);
        if (religion == -1 && game_faith) religion = player.religion.GetReligionInMajorityOfCities(*game_faith);
        if (religion == -1) return nullptr;
    }
    // HeroesManager at 0x2658c00 returns false in the pinned build.
    const bool hero = hero_at_holy_site && hero_at_holy_site(type);
    if (tracks || hero) select(true);
    if (!location.IsValid()) return nullptr;
    if (grants.game.manager_initialized && !grants.game.GetPlayer(owner)) return nullptr;
    const auto hash = def.hash ? def.hash : unit_type.hash;
    auto* unit = grants.InitUnit(owner, initialization::invalid, hash, city);
    if (!unit) return nullptr;
    SetMilitaryFormation(*unit, formation);
    const auto* district = district_map ? district_map->GetDistrictAt(location) : nullptr;
    auto& moving = player.movement.units.at(unit->id);
    if (district && district->complete && moving.GetDomain() == 1 && district->GetAirSlots() > 0 && pairing) {
        pairing->AddChild(district->key, unit_lifetime::GetComponentID(*unit));
    }
    // The definition is read again after the initialization and pairing signals.
    if (def.tracks_religion) {
        if (religion == -1) return nullptr;
        const auto hashes = religion_hashes.empty() && game_faith ? game_faith->religion_hashes : religion_hashes;
        if (hashes.empty()) moving.religion = religion;
        else unit->religion.SetReligionType(moving, religion, hashes);
        if (local && local->GetNumExtraPromotions() > 0)
            ChangeStoredPromotions(*unit, local->GetNumExtraPromotions());
    }
    if (unit_type.archaeologist) {
        SetHomeCityID(*unit, city);
        for (const auto building : def.prerequisite_buildings) {
            if (building == -1) continue;
            SetHomeBuilding(*unit, building);
            break;
        }
    }
    // Placement failure does not undo allocation or suppress the following effects.
    grants.Set(*unit, location, 1, 0);
    if (owner != -1 && owner <= 63) {
        auto* heroes = grants.hero_manager;
        const auto* cities = territory && territory->players.contains(owner)
            ? &territory->players.at(owner) : grants.game.players.at(owner).GetCities();
        const found_city::Record* origin = cities ? teleport_operations::FindCity(*cities, city) : nullptr;
        if (heroes && heroes->IsActive()) {
            auto* home = heroes->FindCity(owner, city);
            heroes->OnUnitInitialized(unit, home);
            origin = home;
        }
        grants.game.GetSignals().unit_initialized.Emit(unit, origin);
        if (created) created(*unit, city);
    }
    stats.UnitConstructed(View(player, *unit));
    RecomputeCost(*source, type);
    return unit;
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Map::CityContainer
// XP2 pending 0x2a415f0
GameCore::Map::CityContainer::CityContainer(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2a415f0";
}
// XP2 pending 0x2a41600
GameCore::Map::CityContainer::~CityContainer() {
    throw "TODO: reconstruct 0x2a41600";
}
// XP2 pending 0x2a41610
void GameCore::Map::CityContainer::Initialize(uint uiWidth, uint uiHeight) {
    throw "TODO: reconstruct 0x2a41610";
}
// XP2 pending 0x2a41620
void GameCore::Map::CityContainer::Uninitialize() {
    throw "TODO: reconstruct 0x2a41620";
}
// XP2 pending 0x2a41820
void GameCore::Map::CityContainer::Clear() {
    throw "TODO: reconstruct 0x2a41820";
}
// XP2 pending 0x2c8a870
GameCore::Player::ComponentID GameCore::Map::CityContainer::GetCity(int iX, int iY) const {
    throw "TODO: reconstruct 0x2c8a870";
}
// XP2 pending 0x2a41800
void GameCore::Map::CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2a41800";
}
// XP2 pending 0x2a41810
void GameCore::Map::CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2a41810";
}
#endif // XP2 scaffold
