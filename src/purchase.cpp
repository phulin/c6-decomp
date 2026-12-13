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

bool HasCity(const CityPurchase& purchase, Int player, std::uint32_t id) {
    if (purchase.owner.id != player || purchase.city != id) return false;
    if (!purchase.territory) return true; // Single resolved city.
    const auto& roster = purchase.territory->players;
    const auto it = roster.find(player);
    return it != roster.end() && it->second.cities.contains(id);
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
    const auto& item = request.parameters->item;
    const auto formation = request.parameters->formation;
    if (request.yield == Yield::gold) {
        switch (item.kind) {
        case Kind::unit: return p.treasury.CanAffordUnit(p.city, item.index, formation, p);
        case Kind::building: return p.treasury.CanAffordBuilding(p.city, item.index, p);
        case Kind::district: return p.treasury.CanAffordDistrict(p.city, item.index, p);
        default: return false;
        }
    }
    // Only units test both explicit currencies. A different yield skips
    // their affordability probe. Buildings use faith for every non-gold value.
    if (item.kind == Kind::unit && request.yield != Yield::faith) return true;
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

void CompleteCommand(const CityPurchase& p, const CityCommandContext* context) {
    if (p.base_start) p.base_start();
    else if (context) context->BaseStart(CityCommand::purchase);
}

bool PurchaseDistrict(const CityPurchase& p, const BuildQueueNode& node, Yield yield,
    const CityCommandContext* context) {
    const auto* work = p.queue.effects.districts;
    if (!work) return false;
    auto plot = node.plot;
    const auto index = node.item.index;
    if (plot < 0 && p.queue.HasDistrictBeenPlaced(index)) plot = p.queue.GetZoningPlot(index);
    if (plot < 0 || !Valid(work->player.definitions, index) || !work->world.map.GetPlot(plot)) return false;
    Charge(p, yield, node);
    const bool created = p.queue.CreateDistrict(index, plot, 100);
    if (p.report) p.report(node.item);
    CompleteCommand(p, context);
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
    if (!purchase || !handlers.GetHandlerFromHash(CityCommand::purchase)) return false;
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
    if (!purchase || !handlers.GetHandlerFromHash(CityCommand::purchase)) return false;
    request = {};
    request.SetBuilding(index, plot, yield);
    return true;
}

// Linux XP2 RVA 0x281d930
bool CityCommandManager::MakeUnit(Int index, Int formation, Int plot, Yield yield, PurchaseRequest& request) const {
    if (!purchase || !handlers.GetHandlerFromHash(CityCommand::purchase)) return false;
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

// Local binding for the command and modifier views of the same city.
CityGold* CityPurchase::QueueGold(CityBuildQueue& queue) noexcept {
    return queue.parent ? &queue.parent->EditGold() : nullptr;
}

// XP2 constructs the null parent and six vectors. The simulator also gives
// scalars safe defaults before Initialize supplies their native values.
// Linux XP2 RVA 0x2887930
CityGold CityGold::Construct() noexcept { return {}; }

// The vectors release storage in reverse declaration order. The parent is borrowed.
// Linux XP2 RVA 0x2887a00
CityGold::~CityGold() = default;

// Copy the native state only. Treasury and yield inputs belong to the receiver.
// Linux XP2 RVA 0x28acf60
CityGold& CityGold::operator=(const CityGold& other) {
    record = other.record;
    unit_discount = other.unit_discount;
    building_discount = other.building_discount;
    unit_faith = other.unit_faith;
    building_faith = other.building_faith;
    district_discount = other.district_discount;
    terrain_modifiers = other.terrain_modifiers;
    plot_cost_modifier = other.plot_cost_modifier;
    siphoned_gold = other.siphoned_gold;
    purchase_districts = other.purchase_districts;
    gold_per_citizen = other.gold_per_citizen;
    return *this;
}

// Partial. FAutoVariable<Gold>::reset assigns a temporary whose native
// constructor leaves the scalar tail unwritten. We use zero until Initialize.
// Linux XP2 RVA 0x28acce0
void CityGold::Reset() { *this = Construct(); }

// Linux XP2 RVA 0x2887a50
void CityGold::Initialize(const found_city::Record& city, GoldDefinitions count) {
    record = &city;
    gold_per_citizen = 0;
    purchase_districts = false;
    plot_cost_modifier = siphoned_gold = 0;
    unit_discount.assign(count.units, 0);
    building_discount.assign(count.buildings, 0);
    district_discount.assign(count.districts, 0);
    terrain_modifiers.assign(count.terrains, 0);
    building_faith.assign(count.buildings, 0);
    unit_faith.assign(count.units, 0);
}

// Linux XP2 RVA 0x2887bb0
void CityGold::DoFoundCity() {}

// Linux XP2 RVA 0x2889700
const found_city::Record& CityGold::GetCity() const {
    if (!record) throw std::logic_error("City gold requires a parent city");
    return *record;
}

// Linux XP2 RVA 0x2423020
void CityGold::ChangeUnitCostModifier(Int index, Int delta) {
    auto& value = unit_discount.at(index);
    value = Add(value, delta);
}

// Linux XP2 RVA 0x241feb0
void CityGold::ChangeBuildingCostModifier(Int index, Int delta) {
    auto& value = building_discount.at(index);
    value = Add(value, delta);
}

// Linux XP2 RVA 0x242ae40
void CityGold::ChangeDistrictCostModifier(Int index, Int delta) {
    auto& value = district_discount.at(index);
    value = Add(value, delta);
}

// Linux XP2 RVA 0x2428540
void CityGold::ChangeGoldFromCitizens(Int delta) {
    gold_per_citizen = Add(gold_per_citizen, delta);
}

// Linux XP2 RVA 0x2888100
void CityGold::SetUnitFaithPurchaseByTag(const std::string& tag, bool enable,
    std::span<const TrainingDefinition> definitions, const TagRepository& tags, bool heroes_active) {
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& unit = definitions[i];
        if (heroes_active && unit.hero_class != -1) continue;
        if (!tags.HasTag(unit.hash, tag)) continue;
        auto& grants = unit_faith.at(i);
        grants = Add(grants, enable ? 1 : -1);
    }
}

// Linux XP2 RVA 0x2887fa0
void CityGold::SetUnitFaithPurchaseEnabled(Int index, bool enable) {
    if (index == -1) return;
    auto& grants = unit_faith.at(index);
    grants = Add(grants, enable ? 1 : -1);
}

// Linux XP2 RVA 0x28881d0
void CityGold::SetBuildingFaithPurchaseEnabled(Int index, bool enable) {
    if (index == -1) return;
    auto& grants = building_faith.at(index);
    grants = Add(grants, enable ? 1 : -1);
}

// Linux XP2 RVA 0x2888220
void CityGold::SetBuildingFaithPurchaseByDistrict(Int district, bool enable,
    std::span<const BuildingDefinition> definitions) {
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto prerequisite = definitions[i].rules.prerequisite_district;
        if (prerequisite == -1 || prerequisite != district) continue;
        auto& grants = building_faith.at(i);
        grants = Add(grants, enable ? 1 : -1);
    }
}

// Linux XP2 RVA 0x2888410
bool CityGold::IsUnitFaithPurchaseEnabled(Int index) const {
    return index != -1 && unit_faith.at(index) > 0;
}

// Linux XP2 RVA 0x2888460
bool CityGold::IsBuildingFaithPurchaseEnabled(Int index) const {
    return index != -1 && building_faith.at(index) > 0;
}

// Linux XP2 RVA 0x2889710
Int CityPurchase::GetUnitCostModifier(Int index) const {
    const auto& list = gold ? gold->unit_discount : unit_discount;
    return list.empty() ? 0 : list.at(index);
}

// Linux XP2 RVA 0x2889740
Int CityPurchase::GetBuildingCostModifier(Int index) const {
    const auto& list = gold ? gold->building_discount : building_discount;
    return list.empty() ? 0 : list.at(index);
}

// Linux XP2 RVA 0x2889770
Int CityPurchase::GetDistrictCostModifier(Int index) const {
    const auto& list = gold ? gold->district_discount : district_discount;
    return list.empty() ? 0 : list.at(index);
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
    auto& value = gold ? gold->plot_cost_modifier : plot_cost_modifier;
    value = Add(value, delta);
}

// Linux XP2 RVA 0x242cad0
void CityPurchase::ChangePlotCostTerrainModifier(Int terrain, Int delta) {
    auto& entry = (gold ? gold->terrain_modifiers : terrain_modifiers).at(terrain);
    entry = Add(entry, delta);
}

// Linux XP2 RVA 0x28897c0
Int CityPurchase::GetPlotCostModifier() const noexcept {
    return gold ? gold->plot_cost_modifier : plot_cost_modifier;
}

// Linux XP2 RVA 0x28897d0
Int CityPurchase::GetPlotCostTerrainModifier(Int terrain) const {
    const auto& list = gold ? gold->terrain_modifiers : terrain_modifiers;
    return list.empty() ? 0 : list.at(terrain);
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

// Linux XP2 RVA 0x2b9b1f0
bool Treasury::CanAffordUnit(std::uint32_t id, Int unit, Int formation, const CityPurchase& purchase) const {
    return HasCity(purchase, player_id_, id) && CanAfford(purchase.GetUnitPurchaseCost(Yield::gold, unit, formation));
}

// Linux XP2 RVA 0x2b9b270
bool Treasury::CanAffordBuilding(std::uint32_t id, Int building, const CityPurchase& purchase) const {
    return HasCity(purchase, player_id_, id) && CanAfford(purchase.GetBuildingPurchaseCost(Yield::gold, building));
}

// Linux XP2 RVA 0x2b9b380
bool Treasury::CanAffordDistrict(std::uint32_t id, Int district, const CityPurchase& purchase) const {
    return HasCity(purchase, player_id_, id) && CanAfford(purchase.GetDistrictPurchaseCost(Yield::gold, district));
}

// Linux XP2 RVA 0x2b9b2f0
bool Treasury::CanAffordPlot(std::uint32_t id, PlotCoord location, const CityPurchase& purchase) const {
    if (purchase.owner.id != player_id_ || purchase.city != id || !PlotCity(purchase)) return false;
    // Affordability alone accepts even the invalid-plot quote of -1.
    return CanAfford(purchase.GetPlotPurchaseCost(location, false));
}

// Linux XP2 RVA 0x2428500
void CityPurchase::SetCanPurchaseDistricts(bool value) noexcept {
    (gold ? gold->purchase_districts : purchase_districts) = value;
}

// Linux XP2 RVA 0x2705c40
bool CityPurchase::CanPurchaseDistricts() const noexcept {
    return gold ? gold->purchase_districts : purchase_districts;
}

// A caller with an external governor effects manager can supply its own count.
bool CityPurchase::GetCanFaithPurchaseDistricts(const governors::Instance& governor) const {
    return faith_district_grants ? faith_district_grants(governor) > 0 : governor.GetCanFaithPurchaseDistricts();
}

namespace governors {

// Linux XP2 RVA 0x23a2bc0
bool AdjustCityCanPurchaseDistricts::Initialize(std::optional<bool> can_purchase) {
    enabled = can_purchase.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a2c20
bool AdjustCityCanPurchaseDistricts::Apply(Governors&, Site& site) const {
    if (!site.purchase) throw std::logic_error("district purchase effect needs city purchase binding");
    site.purchase->SetCanPurchaseDistricts(enabled);
    return true;
}

// Linux XP2 RVA 0x23a2c40
bool AdjustCityCanPurchaseDistricts::Remove(Governors&, Site& site) const {
    if (!site.purchase) throw std::logic_error("district purchase effect needs city purchase binding");
    site.purchase->SetCanPurchaseDistricts(!enabled);
    return true;
}

// Linux XP2 RVA 0x242b230
void Instance::ChangeFaithPurchaseDistricts(Int delta) {
    faith_purchase_districts = Add(faith_purchase_districts, delta);
}

// Linux XP2 RVA 0x2705c60
bool Instance::GetCanFaithPurchaseDistricts() const {
    return faith_purchase_districts > 0;
}

// Linux XP2 RVA 0x23ce460
bool AdjustCanFaithPurchaseDistricts::Initialize(std::optional<bool> can_purchase) {
    enabled = can_purchase.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23ce4c0
bool AdjustCanFaithPurchaseDistricts::Apply(Governors&, Instance& governor) const {
    governor.ChangeFaithPurchaseDistricts(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23ce4f0
bool AdjustCanFaithPurchaseDistricts::Remove(Governors&, Instance& governor) const {
    governor.ChangeFaithPurchaseDistricts(enabled ? -1 : 1);
    return true;
}

} // namespace governors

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

// Linux XP2 RVA 0x2421670
void PlayerResources::SetFullAccessOneStrategic(bool value) noexcept {
    full_access_one_strategic_ = value;
}

// Linux XP2 RVA 0x2bcd3c0
bool PlayerResources::IsFullAccessOneStrategic() const noexcept {
    return full_access_one_strategic_;
}

// Linux XP2 RVA 0x2ae2a60
Int PlayerDistrictProduction::GetMilitaryDomainDistrict(Int domain) const {
    for (Int index = 0; Valid(definitions, index); ++index) {
        if (!CanEverZone(index)) continue;
        const auto& name = definitions[index].military_domain;
        if (NameToDomainType(initialization::MakeHash(name.c_str())) == domain) return index;
    }
    return -1;
}

// Linux XP2 RVA 0x2bcc450
bool CityPurchase::CanAccessResourceForUnitPurchase(Int domain, Int resource,
    ProductionDiagnostics* diagnostics) const {
    if (level_ignores_strategic) return true;
    const auto* training = queue.effects.units;
    if (!training || !training->resources) return false;
    auto& stock = *training->resources;
    const auto amount = Add(stock.GetResourceAmount(resource, ResourceOwnership::Owned, true),
                            stock.GetResourceAmount(resource, ResourceOwnership::Imported, true));
    if (amount >= minimum_anywhere || (amount > 0 && stock.IsFullAccessOneStrategic())) return true;
    const auto* districts = queue.effects.districts;
    if (amount >= minimum_with_district && districts && districts->HasDistrictOfMilitaryDomain(domain))
        return true;
    if (diagnostics && districts && Valid(stock.Stock(), resource)) {
        const auto type = districts->player.GetMilitaryDomainDistrict(domain);
        if (type != -1) diagnostics->AddString(ProductionDiagnostics::failure,
            {"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS", {resource, minimum_anywhere, minimum_with_district, type}});
    }
    return false;
}

namespace {
bool BuildingAllowed(const CityPurchase& p, const PurchaseRequest& request, bool preview,
    ProductionDiagnostics* diagnostics) {
    const auto& node = *request.parameters;
    const auto index = node.item.index;
    if (!p.queue.CanConstruct(index, node.plot, preview, {}, false, diagnostics)) return false;
    const auto* building = Completion(p.queue, index);
    if (!building || building->buildings.IsPillaged(index)) return false;
    return preview || Affordable(p, request);
}

bool GoldDistrictAllowed(const CityPurchase& p, const BuildQueueNode& node, bool preview,
    ProductionDiagnostics* diagnostics) {
    const auto index = node.item.index;
    if (!p.CanPurchaseDistricts() || !p.queue.CanZone(index, node.plot, preview, diagnostics)) return false;
    const auto* districts = p.queue.effects.districts;
    const auto* district = districts->GetDistrict(index);
    if (district && districts->IsPillaged(district)) return false;
    return preview || p.treasury.CanAffordDistrict(p.city, index, p);
}

bool PlacementAllowed(const CityPurchase& p, Int index, ProductionDiagnostics* diagnostics) {
    if (p.CanPlaceUnit(index)) return true;
    if (diagnostics) diagnostics->AddString(ProductionDiagnostics::failure, {"LOC_CITY_UNIT_STACK_ILLEGAL"});
    return false;
}
} // namespace

// Linux XP2 RVA 0x281cd00
bool CityPurchase::CanStartBase(const PurchaseRequest& request, bool preview,
    std::vector<std::uint32_t>* plot_results, ProductionDiagnostics* diagnostics) const {
    if (request.plot) return plot_purchase_enabled && CanPurchasePlots(plot_results);
    if (!request.parameters) return false;
    const auto& node = *request.parameters;
    if (node.item.kind == Kind::building) return BuildingAllowed(*this, request, preview, diagnostics);
    if (node.item.kind != Kind::unit) return false;
    const auto index = node.item.index;
    if (!queue.CanTrain(index, node.formation, false, true, preview, false, diagnostics)) return false;
    if (preview) return true;
    bool allowed = PlacementAllowed(*this, index, diagnostics);
    const auto& def = queue.effects.units->definitions[index];
    if (def.strategic_resource >= 0 &&
        !CanAccessResourceForUnitPurchase(def.domain, def.strategic_resource, diagnostics)) allowed = false;
    // Placement and access failures still reach the currency check.
    return Affordable(*this, request) && allowed;
}

// Linux XP2 RVA 0x2820a60
bool CityPurchase::CanStartXP1(const PurchaseRequest& request, bool preview,
    std::vector<std::uint32_t>* plot_results, ProductionDiagnostics* diagnostics) const {
    if (request.plot || !request.parameters || request.parameters->item.kind != Kind::district)
        return CanStartBase(request, preview, plot_results, diagnostics);
    return GoldDistrictAllowed(*this, *request.parameters, preview, diagnostics);
}

// Linux XP2 RVA 0x2704ff0
bool CityPurchase::CanStart(const PurchaseRequest& request, bool preview,
    std::vector<std::uint32_t>* plot_results, ProductionDiagnostics* diagnostics) const {
    if (request.plot) return plot_purchase_enabled && CanPurchasePlots(plot_results);
    if (!request.parameters) return false;
    const auto& node = *request.parameters;
    const auto index = node.item.index;
    switch (node.item.kind) {
    case Kind::unit: {
        // CanTrain's final native flag suppresses its ordinary stock check.
        if (!queue.CanTrain(index, node.formation, false, true, preview, false, diagnostics)) return false;
        if (preview) return true;
        bool allowed = PlacementAllowed(*this, index, diagnostics);
        const auto& training = *queue.effects.units;
        const auto& def = training.definitions[index];
        if (training.major && !queue.CanIgnoreStrategicResourceRequirements() &&
            def.strategic_resource >= 0 && def.resource_cost) {
            if (!training.resources) return false;
            const auto owned = training.resources->GetResourceAmount(
                def.strategic_resource, ResourceOwnership::Owned, true);
            const auto required = queue.GetUnitResourceCost(index, node.formation);
            if (required > owned) {
                if (diagnostics) diagnostics->AddString(ProductionDiagnostics::failure,
                    {owned > 0 ? "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL"
                               : "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT",
                     {owned > 0 ? Subtract(required, owned) : required, def.strategic_resource}});
                return false;
            }
        }
        if (def.formation_class != 2 && (request.yield == Yield::gold || request.yield == Yield::faith) &&
            training.player.GetBannedProductionYield() == request.yield) {
            if (diagnostics) diagnostics->AddString(ProductionDiagnostics::failure,
                {request.yield == Yield::gold ? "LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_GOLD"
                                              : "LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_FAITH"});
            allowed = false;
        }
        return Affordable(*this, request) && allowed;
    }
    case Kind::building:
        return BuildingAllowed(*this, request, preview, diagnostics);
    case Kind::district: {
        if (request.yield == Yield::gold) return GoldDistrictAllowed(*this, node, preview, diagnostics);
        if (request.yield != Yield::faith) return false;
        const auto* assigned = governors ? governors->GetAssignedGovernor(WorkerCityID{owner.id, city}) : nullptr;
        if (!assigned || !assigned->established || !GetCanFaithPurchaseDistricts(*assigned) ||
            !queue.CanZone(index, node.plot, preview, diagnostics)) return false;
        return preview || Affordable(*this, request);
    }
    default: return false;
    }
}

namespace {
bool PurchasePlot(const CityPurchase& p, PlotCoord location, const CityCommandContext* context) {
    const auto cost = location.IsValid() ? p.GetPlotPurchaseCost(location, false) : -1;
    const bool bought = cost > 0 && p.treasury.CanAffordPlot(p.city, location, p);
    if (bought) {
        auto& record = *PlotCity(p);
        p.treasury.ChangeGoldBalance(Whole(-cost));
        p.territory->AnnexPlot(record, location);
        if (p.plot_report) p.plot_report(location);
        if (p.plot_signal) p.plot_signal(*p.territory->grants.game.map->GetPlot(location));
    }
    CompleteCommand(p, context);
    return bought;
}

bool PurchaseUnit(const CityPurchase& p, const BuildQueueNode& node, Yield yield,
    bool check_settler_flag, const CityCommandContext* context) {
    const auto index = node.item.index;
    const auto* training = p.queue.effects.units;
    if (!training || !Valid(training->definitions, index)) return false;
    const auto& def = training->definitions[index];
    Charge(p, yield, node);
    if (training->city && def.population_cost && (!check_settler_flag || training->SettlerConsumesPopulation())) {
        const auto count = std::min(*def.population_cost, Subtract(training->city->GetPopulation(), 1));
        training->city->ChangePopulation(Subtract(0, count), training->population_effects);
    }
    const auto id = training->CreateAtCity(index, node.formation, p.queue.effects.districts);
    if (id) {
        if (!def.move_after_purchase) {
            if (auto* live = training->creation) {
                live->grants.State(live->owner).movement.FinishUnitMoves(*id, live->grants.reports);
            } else if (p.finish_moves) p.finish_moves(*id);
        }
        if (p.report) p.report(node.item);
    }
    CompleteCommand(p, context);
    return id.has_value();
}

bool PurchaseBuilding(const CityPurchase& p, const BuildQueueNode& node, Yield yield,
    bool recheck_front, const CityCommandContext* context) {
    auto& queue = p.queue;
    const auto index = node.item.index;
    const auto* building = Completion(queue, index);
    if (!building || !building->work) return false;
    const auto& work = *building->work;
    const auto district = queue.effects.buildings->definitions[index].rules.prerequisite_district;
    auto plot = work.center;
    if (district != -1) {
        if (queue.effects.districts) plot = queue.effects.districts->GetPrereqDistrictPlotID(district);
        else plot = work.district_plots.empty() ? -1 : work.district_plots.front();
    }
    Charge(p, yield, node);
    const bool created = queue.CreateBuilding(index, plot, 100, false, false);
    if (recheck_front) {
        // The base handler checks again even when CreateBuilding failed.
        const auto front = queue.GetCurrentProductionBuilding();
        ConstructionResults result;
        if (front != -1 && !queue.CanConstruct(front, result)) {
            queue.PopFront();
            queue.CheckProduction();
        }
    }
    if (p.report) p.report(node.item);
    CompleteCommand(p, context);
    return created;
}
} // namespace

// Linux XP2 RVA 0x281d010
bool CityPurchase::StartBase(const PurchaseRequest& request, const CityCommandContext* context) const {
    if (request.plot) return PurchasePlot(*this, *request.plot, context);
    if (!request.parameters) return false;
    const auto& node = *request.parameters;
    switch (node.item.kind) {
    case Kind::unit: return PurchaseUnit(*this, node, request.yield, false, context);
    case Kind::building: return PurchaseBuilding(*this, node, request.yield, true, context);
    default: return false;
    }
}

// Linux XP2 RVA 0x2820bd0
bool CityPurchase::StartXP1(const PurchaseRequest& request, const CityCommandContext* context) const {
    if (request.plot) return PurchasePlot(*this, *request.plot, context);
    if (!request.parameters) return false;
    const auto& node = *request.parameters;
    switch (node.item.kind) {
    case Kind::unit: return PurchaseUnit(*this, node, request.yield, true, context);
    case Kind::building: return PurchaseBuilding(*this, node, request.yield, false, context);
    case Kind::district: return PurchaseDistrict(*this, node, Yield::gold, context);
    default: return false;
    }
}

// Linux XP2 RVA 0x27057e0
bool CityPurchase::Start(const PurchaseRequest& request, const CityCommandContext* context) const {
    if (request.plot) return StartXP1(request, context);
    if (!request.parameters) return false;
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
        return PurchaseDistrict(*this, node, Yield::faith, context);
    }
    return StartXP1(request, context);
}

// Linux XP2 RVA 0x2705d40
bool CityPurchase::UpdatesEndTurnBlockingState() const noexcept {
    return false;
}

// Adapters for callers using decoded purchase parameters directly.
bool CityCommandManager::CanStart(const PurchaseRequest& request, bool preview,
    std::vector<std::uint32_t>* plot_results) const {
    CityCommandResults result;
    const auto accepted = CanStart({handlers.GetHandlerIDFromHash(CityCommand::purchase), request},
        preview, plot_results ? &result : nullptr);
    if (accepted && plot_results && !result.plots.empty()) *plot_results = std::move(result.plots);
    return accepted;
}

bool CityCommandManager::Start(const PurchaseRequest& request) const {
    return Start({handlers.GetHandlerIDFromHash(CityCommand::purchase), request});
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase
// XP2 pending 0x281dc80
GameCore::City::Commands::Purchase::~Purchase() {
    throw "TODO: reconstruct 0x281dc80";
}
// XP2 pending 0x281c900
void GameCore::City::Commands::Purchase::Register() {
    throw "TODO: reconstruct 0x281c900";
}
// XP2 pending 0x281c930
GameCore::City::Commands::Purchase * GameCore::City::Commands::Purchase::Create() {
    throw "TODO: reconstruct 0x281c930";
}
// XP2 pending 0x281c970
GameCore::City::Commands::Purchase::Purchase() {
    throw "TODO: reconstruct 0x281c970";
}
// XP2 pending 0x281d580
GameCore::SharedParameters::InstanceRef GameCore::City::Commands::Purchase::MakeParameters() const {
    throw "TODO: reconstruct 0x281d580";
}
// XP2 pending 0x281dca0
GameCore::City::Commands::Purchase::ClassParameters * GameCore::City::Commands::Purchase::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x281dca0";
}
// XP2 pending 0x281dcb0
const GameCore::City::Commands::Purchase::ClassParameters * GameCore::City::Commands::Purchase::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x281dcb0";
}
// XP2 pending 0x281d600
void GameCore::City::Commands::Purchase::SetParameters(GameCore::BuildingTypes eBuildingType, GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x281d600";
}
// XP2 pending 0x281d660
void GameCore::City::Commands::Purchase::SetParameters(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x281d660";
}
// XP2 pending 0x281d710
bool GameCore::City::Commands::Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Commands::Request * pkRequest) {
    throw "TODO: reconstruct 0x281d710";
}
// XP2 pending 0x281d880
bool GameCore::City::Commands::Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::City::Commands::Request * pkRequest) {
    throw "TODO: reconstruct 0x281d880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Purchase
// XP2 pending 0x2821540
GameCore::City::Commands::XP1::Purchase::~Purchase() {
    throw "TODO: reconstruct 0x2821540";
}
// XP2 pending 0x2820660
void GameCore::City::Commands::XP1::Purchase::Register() {
    throw "TODO: reconstruct 0x2820660";
}
// XP2 pending 0x2820690
GameCore::City::Commands::XP1::Purchase * GameCore::City::Commands::XP1::Purchase::Create() {
    throw "TODO: reconstruct 0x2820690";
}
// XP2 pending 0x2820700
GameCore::City::Commands::XP1::Purchase::Purchase() {
    throw "TODO: reconstruct 0x2820700";
}
// XP2 pending 0x28212b0
void GameCore::City::Commands::XP1::Purchase::SetParameters(GameCore::DistrictTypes eDistrictType, GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x28212b0";
}
// XP2 pending 0x28212d0
void GameCore::City::Commands::XP1::Purchase::SetParameters(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x28212d0";
}
// XP2 pending 0x2821300
bool GameCore::City::Commands::XP1::Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request * pkRequest) {
    throw "TODO: reconstruct 0x2821300";
}
// XP2 pending 0x28213b0
bool GameCore::City::Commands::XP1::Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest) {
    throw "TODO: reconstruct 0x28213b0";
}
// XP2 pending 0x2705d50
GameCore::City::Commands::XP1::Purchase::ClassParameters * GameCore::City::Commands::XP1::Purchase::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2705d50";
}
// XP2 pending 0x2705d60
const GameCore::City::Commands::XP1::Purchase::ClassParameters * GameCore::City::Commands::XP1::Purchase::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2705d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP2::Purchase
// XP2 pending 0x2705d10
GameCore::City::Commands::XP2::Purchase::~Purchase() {
    throw "TODO: reconstruct 0x2705d10";
}
// XP2 pending 0x2704f60
GameCore::City::Commands::XP2::Purchase * GameCore::City::Commands::XP2::Purchase::Create() {
    throw "TODO: reconstruct 0x2704f60";
}
// XP2 pending 0x2704fd0
GameCore::City::Commands::XP2::Purchase::Purchase() {
    throw "TODO: reconstruct 0x2704fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Gold
// XP2 pending 0x28887b0
int GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    throw "TODO: reconstruct 0x28887b0";
}
// XP2 pending 0x2888360
bool GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    throw "TODO: reconstruct 0x2888360";
}
// XP2 pending 0x28882b0
bool GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    throw "TODO: reconstruct 0x28882b0";
}
// XP2 pending 0x2888fc0
bool GameCore::City::Gold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    throw "TODO: reconstruct 0x2888fc0";
}
// XP2 pending 0x28890c0
AutoVariableString GameCore::City::Gold::toString() const {
    throw "TODO: reconstruct 0x28890c0";
}
#endif // XP2 scaffold
