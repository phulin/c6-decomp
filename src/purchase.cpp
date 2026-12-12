#include "c6/purchase.hpp"

#include "c6/city_commands.hpp"
#include "c6/found_city.hpp"
#include "c6/governors.hpp"
#include "c6/plot_yield.hpp"
#include "c6/training.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using Int = std::int32_t;
using Wide = std::int64_t;
using Yield = PurchaseYield;
using Kind = ProductionKind;

Int Add(Int a, Int b) { return Int(Wide{a} + b); }
Int Subtract(Int a, Int b) { return Int(Wide{a} - b); }
Int Whole(Int a) { return Int(Wide{a} * 256); }
Int Discount(Int cost, Int percent) {
    const auto product = Int(Wide{cost} * Subtract(100, percent));
    return std::max(1, product / 100);
}
Int RoundQuote(Int value) {
    // PURCHASE_DIVISOR. Signed remainder rounds toward zero.
    return value - value % 5;
}

template<class Rows>
bool Valid(const Rows& rows, Int index) {
    return static_cast<std::size_t>(index) < rows.size();
}

found_city::Record* PlotCity(const CityPurchase& purchase) {
    auto* world = purchase.territory;
    if (!world || !world->grants.game.map) return nullptr;
    const auto owner = world->players.find(purchase.owner.id);
    if (owner == world->players.end()) return nullptr;
    auto& cities = owner->second.cities;
    const auto city = cities.find(purchase.city);
    return city == cities.end() ? nullptr : &city->second;
}

bool Supported(const PurchaseRequest& request) {
    return request.parameters && (request.yield == Yield::gold || request.yield == Yield::faith);
}

const BuildingCompletion* Completion(const CityBuildQueue& queue, Int index) {
    const auto* buildings = queue.effects.buildings;
    if (!buildings || !Valid(buildings->definitions, index)) return nullptr;
    return buildings->definitions[index].completion;
}

Int Quote(const CityPurchase& purchase, Yield yield, ProductionItem item, Int formation) {
    switch (item.kind) {
    case Kind::unit: return purchase.GetUnitPurchaseCost(yield, item.index, formation);
    case Kind::building: return purchase.GetBuildingPurchaseCost(yield, item.index);
    case Kind::district: return purchase.GetDistrictPurchaseCost(yield, item.index);
    default: throw std::invalid_argument("unsupported purchase item");
    }
}

// Use the player religion's existing city lookup and Q8 affordability
// comparison. Its cost query must see the same live city as Start.
struct CityFaithQuote final : religion::FaithEffects {
    const CityPurchase& purchase;
    explicit CityFaithQuote(const CityPurchase& p) : purchase(p) {}
    Int PurchaseCost(std::uint32_t city, religion::FaithItem kind, Int type, Int formation) override {
        if (city != purchase.city) throw std::logic_error("wrong city for purchase quote");
        switch (kind) {
        case religion::FaithItem::unit: return purchase.GetUnitPurchaseCost(Yield::faith, type, formation);
        case religion::FaithItem::building: return purchase.GetBuildingPurchaseCost(Yield::faith, type);
        case religion::FaithItem::district: return purchase.GetDistrictPurchaseCost(Yield::faith, type);
        }
        throw std::invalid_argument("unsupported faith item");
    }
    bool CanTrain(std::uint32_t city, Int unit) override {
        return purchase.faith_effects.CanTrain(city, unit);
    }
    bool CanConstruct(std::uint32_t city, Int building) override {
        return purchase.faith_effects.CanConstruct(city, building);
    }
    void NotifyPurchase(Int player, religion::FaithItem kind, Int type) override {
        purchase.faith_effects.NotifyPurchase(player, kind, type);
    }
    void Notify(Int player, religion::FaithNotice notice) override {
        purchase.faith_effects.Notify(player, notice);
    }
    void PurchaseSignal(Int player, Int projected, Int current) override {
        purchase.faith_effects.PurchaseSignal(player, projected, current);
    }
    void BalanceSignal(Int player, Int balance) override {
        purchase.faith_effects.BalanceSignal(player, balance);
    }
    void Report(Int player, religion::FaithReport report) override {
        purchase.faith_effects.Report(player, report);
    }
};

bool Affordable(const CityPurchase& p, const PurchaseRequest& request) {
    const auto& [item, formation, plot] = *request.parameters;
    if (request.yield == Yield::gold)
        return p.treasury.CanAfford(Quote(p, request.yield, item, formation));
    CityFaithQuote quote{p};
    switch (item.kind) {
    case Kind::unit: return p.owner.CanAffordUnit(p.city, item.index, formation, p.faith, quote);
    case Kind::building: return p.owner.CanAffordBuilding(p.city, item.index, p.faith, quote);
    case Kind::district: return p.owner.CanAffordDistrict(p.city, item.index, p.faith, quote);
    default: return false;
    }
}

void Charge(const CityPurchase& p, Yield yield, const BuildQueueNode& node) {
    const auto delta = Whole(Subtract(0, Quote(p, yield, node.item, node.formation)));
    if (yield == Yield::gold) p.treasury.ChangeGoldBalance(delta);
    else p.owner.ChangeFaithBalance(delta, p.faith.world, p.faith_effects);
}

bool PurchaseDistrict(const CityPurchase& p, const BuildQueueNode& node, Yield yield) {
    const auto* work = p.queue.effects.districts;
    if (!work) return false;
    auto plot = node.plot;
    const auto index = node.item.index;
    if (plot < 0 && p.queue.HasDistrictBeenPlaced(index)) plot = p.queue.GetZoningPlot(index);
    if (plot < 0 || !Valid(work->player.definitions, index) || !work->world.map.GetPlot(plot)) return false;
    Charge(p, yield, node);
    const bool created = p.queue.CreateDistrict(index, plot, 100);
    if (p.report) p.report(node.item);
    if (p.base_start) p.base_start();
    return created;
}
} // namespace

// Linux XP2 RVA 0x281d6e0
void PurchaseRequest::SetPlot(PlotCoord location) {
    parameters.reset();
    plot = location;
}

// Linux XP2 RVA 0x281d9f0
bool CityCommandManager::MakePlot(PlotCoord location, PurchaseRequest& request) const {
    if (!purchase) return false;
    request = {};
    request.SetPlot(location);
    return true;
}

// Linux XP2 RVA 0x281d620
void PurchaseRequest::SetBuilding(Int index, Int plot, Yield currency) {
    const auto formation = parameters ? parameters->formation : 0;
    this->plot.reset();
    parameters = BuildQueueNode{{Kind::building, index}, formation, plot};
    yield = currency;
}

// Linux XP2 RVA 0x281d690
void PurchaseRequest::SetUnit(Int index, Int formation, Int plot, Yield currency) {
    this->plot.reset();
    parameters = BuildQueueNode{{Kind::unit, index}, formation, plot};
    yield = currency;
}

// Linux XP2 RVA 0x281d7c0
bool CityCommandManager::MakeBuilding(Int index, Int plot, Yield yield, PurchaseRequest& request) const {
    if (!purchase) return false;
    request = {};
    request.SetBuilding(index, plot, yield);
    return true;
}

// Linux XP2 RVA 0x281d930
bool CityCommandManager::MakeUnit(Int index, Int formation, Int plot, Yield yield, PurchaseRequest& request) const {
    if (!purchase) return false;
    request = {};
    request.SetUnit(index, formation, plot, yield);
    return true;
}

// Linux XP2 RVA 0x2be3740
Int CityPurchase::CalculatePurchaseCostFromProductionCost(Int cost, Yield yield) noexcept {
    // GOLD_PURCHASE_MULTIPLIER and GOLD_EQUIVALENT_OTHER_YIELDS are both 2.
    const auto base = Add(cost, cost);
    return yield == Yield::gold ? Add(base, base) : base;
}

// Linux XP2 RVA 0x2889710
Int CityPurchase::GetUnitCostModifier(Int index) const {
    return unit_discount.empty() ? 0 : unit_discount.at(index);
}

// Linux XP2 RVA 0x2889740
Int CityPurchase::GetBuildingCostModifier(Int index) const {
    return building_discount.empty() ? 0 : building_discount.at(index);
}

// Linux XP2 RVA 0x2889770
Int CityPurchase::GetDistrictCostModifier(Int index) const {
    return district_discount.empty() ? 0 : district_discount.at(index);
}

// Linux XP2 RVA 0x2887bc0
Int CityPurchase::GetUnitPurchaseCost(Yield yield, Int index, Int formation) const {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, index)) return 0;
    auto cost = CalculatePurchaseCostFromProductionCost(queue.GetUnitProductionCost(index, formation), yield);
    const auto percent = Add(GetUnitCostModifier(index), yield == Yield::gold ? gold_bonus : faith_bonus);
    if (percent != 0) cost = Discount(cost, percent);
    if (units->definitions[index].formation_class != 2) {
        const auto favored = units->player.GetFavoredProductionYield();
        const auto discount = units->player.GetFavoredProductionYieldModifier();
        if (favored == yield) {
            const auto amount = Int((Wide{discount} * Whole(cost)) >> 8);
            cost = Subtract(cost, amount >> 8);
        } else if (favored == Yield::production) {
            if (discount >= 256) {
                cost = CalculatePurchaseCostFromProductionCost(units->player.GetCost(index), yield);
            } else {
                cost = Int((Wide{Whole(cost)} * 256) / Subtract(256, discount)) >> 8;
            }
        }
    }
    return RoundQuote(cost);
}

// Linux XP2 RVA 0x2887e30
Int CityPurchase::GetBuildingPurchaseCost(Yield yield, Int index) const {
    const auto* building = Completion(queue, index);
    if (!building) return 0;
    auto cost = CalculatePurchaseCostFromProductionCost(building->definition_cost, yield);
    cost = AdjustWholeForGameSpeed(building->economic, cost);
    auto percent = Add(GetBuildingCostModifier(index), yield == Yield::gold ? gold_bonus : faith_bonus);
    if (majority_religion > 0 && enabled_by_religion && enabled_by_religion(majority_religion, index) &&
        founder_discount) percent = Add(percent, founder_discount(majority_religion));
    if (percent > 0) cost = Discount(cost, percent);
    return RoundQuote(cost);
}

// Linux XP2 RVA 0x2887ff0
Int CityPurchase::GetDistrictPurchaseCost(Yield yield, Int index) const {
    const auto* work = queue.effects.districts;
    if (!work || !Valid(work->player.definitions, index)) return 0;
    auto cost = CalculatePurchaseCostFromProductionCost(work->player.GetCost(index), yield);
    const auto percent = Add(GetDistrictCostModifier(index), yield == Yield::gold ? gold_bonus : faith_bonus);
    if (percent > 0) cost = Discount(cost, percent);
    return RoundQuote(cost);
}

// Linux XP2 RVA 0x2422180
void CityPurchase::ChangePlotCostModifier(Int delta) noexcept {
    plot_cost_modifier = Add(plot_cost_modifier, delta);
}

// Linux XP2 RVA 0x242cad0
void CityPurchase::ChangePlotCostTerrainModifier(Int terrain, Int delta) {
    auto& entry = terrain_modifiers.at(terrain);
    entry = Add(entry, delta);
}

// Linux XP2 RVA 0x28897c0
Int CityPurchase::GetPlotCostModifier() const noexcept {
    return plot_cost_modifier;
}

// Linux XP2 RVA 0x28897d0
Int CityPurchase::GetPlotCostTerrainModifier(Int terrain) const {
    return terrain_modifiers.empty() ? 0 : terrain_modifiers.at(terrain);
}

// Linux XP2 RVA 0x28884b0
Int CityPurchase::GetPlotPurchaseCost(PlotCoord location, bool ignore_adjacency) const {
    const auto* record = PlotCity(*this);
    if (!record || !record->identity.location.IsValid()) return -1;
    const auto& grants = territory->grants;
    const auto& map = *grants.game.map;
    const auto* tile = map.GetPlot(location);
    if (!tile || !tile->location.IsValid()) return -1;
    const auto origin = map.GetPlotIndex(record->identity.location);
    const auto& state = territory->plots.at(tile->index);
    if (map.GetPlotDistance(tile->index, origin) > 3 || state.owner != -1) return -1;

    bool adjacent = false;
    for (Int direction = 0; direction < 6; ++direction) {
        const auto* neighbor = map.GetAdjacentPlot(tile->location, direction);
        if (neighbor && neighbor->location.IsValid() && territory->plots.at(neighbor->index).owner == owner.id) {
            adjacent = true;
            break;
        }
    }
    if (!adjacent && !ignore_adjacency) return -1;

    // Stock distance factor 100/2 and base 50. The pricing distance uses
    // the city first, reversing the arguments of the range check.
    const Int distance = map.GetPlotDistance(origin, tile->index);
    const Int influence = Int(Wide{distance} * 100) / 2;
    const Int base = Int(Wide{influence} * 50) / 100;
    const auto& player = grants.players.at(owner.id);
    const auto progress = std::max(player.techs.GetPercentCompleteAllTechs(grants.techs),
        player.culture.GetPercentCompleteAllCivics(grants.civics));
    const ProductionCosts scaling{grants.economic};
    const auto escalated = scaling.ComputeCostEscalation(1, base, 500, progress);
    Int cost = RoundQuote(AdjustWholeForGameSpeed(scaling.economic, escalated));
    const auto apply = [&](Int modifier) {
        if (modifier != 0) cost = Int(Wide{cost} * Add(100, modifier)) / 100;
    };
    apply(GetPlotCostModifier());
    if (state.terrain != -1) apply(GetPlotCostTerrainModifier(state.terrain));
    return cost;
}

// Linux XP2 RVA 0x2889330
void CityPurchase::CheckOwningCity(const Map::Plot* tile, bool& found) const {
    if (tile && territory->plots.at(tile->index).purchased == WorkerCityID{owner.id, city}) found = true;
}

// Linux XP2 RVA 0x2888930
std::vector<std::uint32_t> CityPurchase::GetPurchasablePlots() const {
    using found_city::CityHexspace;
    std::vector<std::uint32_t> indices;
    const auto* record = PlotCity(*this);
    if (!record) return indices;
    const auto& map = *territory->grants.game.map;
    for (std::uint32_t index = 1; index < CityHexspace::GetNumPlots(); ++index) {
        const auto* tile = CityHexspace::GetPlotFromCityIndex(map, *record, index);
        if (!tile) continue;
        bool found = false;
        map.IterateRing(tile->location.x, tile->location.y, 1,
            [&](const Map::Plot* neighbor) { CheckOwningCity(neighbor, found); });
        if (found && GetPlotPurchaseCost(tile->location, false) > 0) indices.push_back(tile->index);
    }
    return indices;
}

// Linux XP2 RVA 0x2888a90
bool CityPurchase::CanPurchasePlots(std::vector<std::uint32_t>* results) const {
    if (!PlotCity(*this)) return false;
    const auto level = territory->grants.game.config.slots.at(owner.id).level;
    if (!territory->annex_with_gold.contains(level)) return false;
    auto plots = GetPurchasablePlots();
    if (plots.empty()) return false;
    if (results) *results = std::move(plots);
    return true;
}

// Linux XP2 RVA 0x2b9b2f0
bool Treasury::CanAffordPlot(std::uint32_t id, PlotCoord location, const CityPurchase& purchase) const {
    if (purchase.owner.id != player_id_ || purchase.city != id || !PlotCity(purchase)) return false;
    // Affordability alone accepts even the invalid-plot quote of -1.
    return CanAfford(purchase.GetPlotPurchaseCost(location, false));
}

// Linux XP2 RVA 0x2428500
void CityPurchase::SetCanPurchaseDistricts(bool value) noexcept {
    purchase_districts = value;
}

// Linux XP2 RVA 0x2705c40
bool CityPurchase::CanPurchaseDistricts() const noexcept {
    return purchase_districts;
}

// Linux XP2 RVA 0x2705c60
bool CityPurchase::GetCanFaithPurchaseDistricts(const governors::Instance& governor) const {
    return faith_district_grants && faith_district_grants(governor) > 0;
}

// Linux XP2 RVA 0x2888e90
bool CityPurchase::CanPlaceAtLocation(Int unit, Int plot) const {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, unit) || plot < 0) return false;
    if (const auto* live = units->creation) {
        const auto* tile = live->grants.game.map->GetPlot(plot);
        if (!tile || (units->definitions[unit].domain == 0 &&
            tile->location == live->center &&
            !live->CanBuildUnitsOfDomain(queue.effects.districts, 0, center_allows_domain_zero))) return false;
        return !live->Blocked(unit, tile->location, true);
    }
    if (!units_at) return false;
    const auto residents = units_at(plot, unit);
    if (units->definitions[unit].domain == 0 && plot == center && !center_allows_domain_zero) return false;
    for (const auto resident : residents) {
        if (!blocks_placement || blocks_placement(unit, resident)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2888bb0
bool CityPurchase::CanPlaceUnit(Int unit) const {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, unit)) return false;
    const auto& def = units->definitions[unit];
    if (def.stackable) return true;
    const auto& hero = units->creation ? units->creation->hero_at_holy_site : hero_at_holy_site;
    const bool holy = def.tracks_religion || (hero && hero(unit));
    const auto* work = queue.effects.districts;
    if (work && (holy || def.combat > 0)) {
        Int holy_site = -1;
        for (const auto* district : work->districts) {
            if (!district || !district->state.complete || district->state.pillaged) continue;
            const auto type = district->state.type;
            if (work->district_occupied && work->district_occupied(type)) continue;
            if (holy) {
                // The religious branch keeps the last eligible location.
                if (work->player.definitions[type].allows_holy_city) holy_site = district->plot;
            } else if (district->GetMilitaryDomain(&work->player.definitions[type]) == def.domain &&
                       CanPlaceAtLocation(unit, district->plot)) {
                return true;
            }
        }
        if (holy_site >= 0 && CanPlaceAtLocation(unit, holy_site)) return true;
    }
    return CanPlaceAtLocation(unit, units->creation
        ? units->creation->grants.game.map->GetPlotIndex(units->creation->center) : center);
}

// Partial. Decoded purchases with only the plot list diagnostic.
// Linux XP2 RVA 0x2704ff0
bool CityPurchase::CanStart(const PurchaseRequest& request, bool preview,
    std::vector<std::uint32_t>* plot_results) const {
    if (request.plot) return plot_purchase_enabled && CanPurchasePlots(plot_results);
    if (!Supported(request)) return false;
    const auto& node = *request.parameters;
    const auto index = node.item.index;
    switch (node.item.kind) {
    case Kind::unit: {
        if (preview) return queue.effects.preview && queue.effects.preview(node);
        // CanTrain's final argument suppresses its normal stock test. The
        // purchase-specific test below applies even with saved progress.
        if (!queue.CanTrain(index, node.formation, false, true)) return false;
        bool allowed = CanPlaceUnit(index);
        const auto& training = *queue.effects.units;
        const auto& def = training.definitions[index];
        if (training.major && !queue.CanIgnoreStrategicResourceRequirements() &&
            def.strategic_resource >= 0 && def.resource_cost) {
            if (!training.resources) return false;
            const auto owned = training.resources->GetResourceAmount(
                def.strategic_resource, ResourceOwnership::Owned, true);
            if (Subtract(queue.GetUnitResourceCost(index, node.formation), owned) > 0) return false;
        }
        if (def.formation_class != 2 && training.player.GetBannedProductionYield() == request.yield)
            allowed = false;
        return Affordable(*this, request) && allowed;
    }
    case Kind::building:
        if (!queue.CanConstruct(index, node.plot, preview) ||
            Completion(queue, index)->buildings.IsPillaged(index)) return false;
        break;
    case Kind::district:
        if (request.yield == Yield::gold) {
            if (!CanPurchaseDistricts() || !queue.CanZone(index, node.plot, preview)) return false;
            const auto* district = queue.effects.districts->GetDistrict(index);
            if (queue.effects.districts->IsPillaged(district)) return false;
        } else {
            const auto* assigned = governors ? governors->GetAssignedGovernor(WorkerCityID{owner.id, city}) : nullptr;
            if (!assigned || !assigned->established || !GetCanFaithPurchaseDistricts(*assigned) ||
                !queue.CanZone(index, node.plot, preview)) return false;
        }
        break;
    default: return false;
    }
    return preview || Affordable(*this, request);
}

// Partial. Placement and event listeners are supplied. AnnexPlot has partial map effects.
// Linux XP2 RVA 0x2820bd0
bool CityPurchase::StartXP1(const PurchaseRequest& request) const {
    if (request.plot) {
        const auto location = *request.plot;
        const auto cost = location.IsValid() ? GetPlotPurchaseCost(location, false) : -1;
        const bool bought = cost > 0 && treasury.CanAffordPlot(city, location, *this);
        if (bought) {
            auto& record = *PlotCity(*this);
            treasury.ChangeGoldBalance(Whole(-cost));
            territory->AnnexPlot(record, location);
            if (plot_report) plot_report(location);
            if (plot_signal) plot_signal(*territory->grants.game.map->GetPlot(location));
        }
        if (base_start) base_start();
        return bought;
    }
    if (!Supported(request)) return false;
    const auto& node = *request.parameters;
    const auto index = node.item.index;
    bool created = false;
    switch (node.item.kind) {
    case Kind::unit: {
        const auto* training = queue.effects.units;
        if (!training || !Valid(training->definitions, index)) return false;
        const auto& def = training->definitions[index];
        Charge(*this, request.yield, node);
        if (training->city && def.population_cost && training->settler_consume_pop) {
            const auto count = std::min(*def.population_cost, Subtract(training->city->GetPopulation(), 1));
            training->city->ChangePopulation(Subtract(0, count), training->population_effects);
        }
        const auto id = training->CreateAtCity(index, node.formation, queue.effects.districts);
        if (id) {
            if (!def.move_after_purchase) {
                if (auto* live = training->creation) {
                    live->grants.State(live->owner).movement.FinishUnitMoves(*id, live->grants.reports);
                } else if (finish_moves) finish_moves(*id);
            }
            if (report) report(node.item);
            created = true;
        }
        break;
    }
    case Kind::building: {
        const auto* building = Completion(queue, index);
        if (!building || !building->work) return false;
        const auto& work = *building->work;
        const auto plot = work.district_plots.empty() ? work.center : work.district_plots.front();
        Charge(*this, request.yield, node);
        created = queue.CreateBuilding(index, plot, 100, false, false);
        if (report) report(node.item);
        break;
    }
    case Kind::district:
        return PurchaseDistrict(*this, node, Yield::gold);
    default: return false;
    }
    if (base_start) base_start();
    return created;
}

// Partial. Buildings and units debit strategic resources before XP1
// execution. Only the faith district path bypasses XP1 among these kinds.
// Linux XP2 RVA 0x27057e0
bool CityPurchase::Start(const PurchaseRequest& request) const {
    if (request.plot) return StartXP1(request);
    if (!Supported(request)) return false;
    const auto& node = *request.parameters;
    const auto index = node.item.index;
    if (node.item.kind == Kind::unit) {
        const auto* training = queue.effects.units;
        if (!training || !Valid(training->definitions, index)) return false;
        const auto resource = training->definitions[index].strategic_resource;
        if (resource >= 0) {
            if (!training->resources) throw std::invalid_argument("unit purchase needs a stockpile");
            const auto cost = queue.GetUnitResourceCost(index, node.formation);
            training->resources->ChangeResourceAmount(resource, ResourceOwnership::Owned,
                Subtract(0, cost), training->resource_effects);
            if (training->consume_for_unit) training->consume_for_unit(resource, cost);
        }
        if (auto* population = training->city) {
            const auto delta = training->GetPopulationUnitCreated(index);
            if (Add(population->GetPopulation(), delta) >= 2)
                population->ChangePopulation(delta, training->population_effects);
        }
    } else if (node.item.kind == Kind::building) {
        const auto* building = Completion(queue, index);
        if (!building || !building->work) return false;
        const auto& work = *building->work;
        for (const auto& row : work.costs) {
            if (row.building != index || row.resource < 0) continue;
            if (!work.resources) throw std::invalid_argument("building purchase needs a stockpile");
            const auto cost = AdjustWholeForGameSpeed(building->economic, row.amount);
            work.resources->ChangeResourceAmount(row.resource, ResourceOwnership::Owned,
                Subtract(0, cost), work.resource_effects);
            if (work.resource_effects.consume_for_building)
                work.resource_effects.consume_for_building(row.resource, cost);
        }
    } else if (node.item.kind == Kind::district && request.yield == Yield::faith) {
        return PurchaseDistrict(*this, node, Yield::faith);
    }
    return StartXP1(request);
}

// Linux XP2 RVA 0x2705d40
bool CityPurchase::UpdatesEndTurnBlockingState() const noexcept {
    return false;
}

// Partial. Bind the common command manager to this city's purchase handler.
// Linux XP2 RVA 0x281b230
bool CityCommandManager::CanStart(const PurchaseRequest& request, bool preview,
    std::vector<std::uint32_t>* plot_results) const {
    if (!purchase) return false;
    return CheckCityCommand(turns, purchase->owner.id, paused, preview,
        [&] { return purchase->CanStart(request, preview, plot_results); });
}

// Partial. Purchase never requests a blocker update.
// Linux XP2 RVA 0x281b1b0
bool CityCommandManager::Start(const PurchaseRequest& request) const {
    if (!purchase) return false;
    bool created = false;
    StartCityCommand([&] { created = purchase->Start(request); },
        [&] { return purchase->UpdatesEndTurnBlockingState(); }, [] {});
    return created;
}

} // namespace c6
