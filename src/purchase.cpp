#include "c6/city_command_requests.hpp"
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

// Linux XP2 RVA 0x28acce0
void CityGold::Reset(GoldResetScalars tail) {
    auto temporary = Construct();
    // XP2 copies all 16 bytes even though Gold() only constructs the parent
    // and vectors. Model the four values without reading uninitialized memory.
    temporary.plot_cost_modifier = tail.plot_cost_modifier;
    temporary.siphoned_gold = tail.siphoned_gold;
    temporary.purchase_districts = tail.purchase_districts;
    temporary.gold_per_citizen = tail.gold_per_citizen;
    *this = temporary;
}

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

namespace c6 {

// Linux XP2 RVA 0x281d600
void CityPurchase::SetBuildingParameters(std::int32_t index, city_command_requests::Parameters* parameters) {
    auto* out = EditParameters(parameters);
    out->index = index;
    out->kind = 1;
}

// Linux XP2 RVA 0x281d660
void CityPurchase::SetUnitParameters(std::int32_t index, std::int32_t formation, city_command_requests::Parameters* parameters) {
    auto* out = EditParameters(parameters);
    out->kind = 0;
    out->index = index;
    out->formation = formation;
}

// Linux XP2 RVA 0x28212b0
void CityPurchase::SetDistrictParameters(std::int32_t index, city_command_requests::Parameters* parameters) {
    auto* out = EditParameters(parameters);
    out->kind = 2;
    out->index = index;
}

// Linux XP2 RVA 0x28212d0
void CityPurchase::SetDistrictParameters(std::int32_t index, const PlotCoord& location, city_command_requests::Parameters* parameters) {
    auto* out = EditParameters(parameters);
    out->kind = 2;
    out->index = index;
    out->location = location;
}

// Linux XP2 RVA 0x2705d50
city_command_requests::Purchase* CityPurchase::EditParameters(city_command_requests::Parameters* parameters) {
    return static_cast<city_command_requests::Purchase*>(parameters);
}

// Linux XP2 RVA 0x2705d60
const city_command_requests::Purchase* CityPurchase::GetParameters(const city_command_requests::Parameters* parameters) {
    return static_cast<const city_command_requests::Purchase*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase
// XP2 pending 0x281dc80
GameCore::City::Commands::Purchase::~Purchase() {
    /* XP2 assembly
    0x281dc80: push   rbx
    0x281dc81: mov    rbx,rdi
    0x281dc84: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281dc89: mov    rdi,rbx
    0x281dc8c: pop    rbx
    0x281dc8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281dc80";
}
// XP2 pending 0x281c900
void GameCore::City::Commands::Purchase::Register() {
    /* XP2 assembly
    0x281c900: push   r14
    0x281c902: push   rbx
    0x281c903: push   rax
    0x281c904: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x281c909: mov    rbx,rax
    0x281c90c: mov    rax,QWORD PTR [rbx]
    0x281c90f: mov    r14,QWORD PTR [rax+0xb0]
    0x281c916: call   1f71160 <GameCore::City::Commands::Purchase::Create()@plt>
    0x281c91b: mov    rdi,rbx
    0x281c91e: mov    rsi,rax
    0x281c921: mov    rax,r14
    0x281c924: add    rsp,0x8
    0x281c928: pop    rbx
    0x281c929: pop    r14
    0x281c92b: jmp    rax
    */
    throw "TODO: reconstruct 0x281c900";
}
// XP2 pending 0x281c930
GameCore::City::Commands::Purchase * GameCore::City::Commands::Purchase::Create() {
    /* XP2 assembly
    0x281c930: push   rbx
    0x281c931: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281c936: lea    rdx,[rip+0x6fb673]        # 2f17fb0 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x60>
    0x281c93d: mov    edi,0x10
    0x281c942: mov    ecx,0x27
    0x281c947: mov    r8d,0x33
    0x281c94d: xor    r9d,r9d
    0x281c950: mov    esi,eax
    0x281c952: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281c957: mov    rbx,rax
    0x281c95a: mov    rdi,rbx
    0x281c95d: call   1e10340 <GameCore::City::Commands::Purchase::Purchase()@plt>
    0x281c962: mov    rax,rbx
    0x281c965: pop    rbx
    0x281c966: ret
    */
    throw "TODO: reconstruct 0x281c930";
}
// XP2 pending 0x281c970
GameCore::City::Commands::Purchase::Purchase() {
    /* XP2 assembly
    0x281c970: push   rbx
    0x281c971: mov    rbx,rdi
    0x281c974: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281c979: mov    rax,QWORD PTR [rip+0x12f6a60]        # 3b133e0 <vtable for GameCore::City::Commands::Purchase+0x596f0>
    0x281c980: add    rax,0x10
    0x281c984: mov    QWORD PTR [rbx],rax
    0x281c987: mov    DWORD PTR [rbx+0xc],0x58dbb288
    0x281c98e: pop    rbx
    0x281c98f: ret
    */
    throw "TODO: reconstruct 0x281c970";
}
// XP2 pending 0x281d580
GameCore::SharedParameters::InstanceRef GameCore::City::Commands::Purchase::MakeParameters() const {
    /* XP2 assembly
    0x281d580: push   rbp
    0x281d581: push   r14
    0x281d583: push   rbx
    0x281d584: mov    rbx,rdi
    0x281d587: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281d58c: mov    r14d,eax
    0x281d58f: lea    rdx,[rip+0x6faa1a]        # 2f17fb0 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x60>
    0x281d596: mov    edi,0x28
    0x281d59b: mov    ecx,0x19b
    0x281d5a0: mov    r8d,0x33
    0x281d5a6: xor    r9d,r9d
    0x281d5a9: mov    esi,r14d
    0x281d5ac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281d5b1: mov    rbp,rax
    0x281d5b4: mov    rdi,rbp
    0x281d5b7: call   1e0fe30 <GameCore::City::Commands::Purchase::ClassParameters::ClassParameters()@plt>
    0x281d5bc: xor    edx,edx
    0x281d5be: mov    rdi,rbx
    0x281d5c1: mov    rsi,rbp
    0x281d5c4: call   1dfee40 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::City::Commands::Purchase::ClassParameters>(GameCore::City::Commands::Purchase::ClassParameters*, std::__1::enable_if<is_convertible<GameCore::City::Commands::Purchase::ClassParameters*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x281d5c9: mov    rax,rbx
    0x281d5cc: pop    rbx
    0x281d5cd: pop    r14
    0x281d5cf: pop    rbp
    0x281d5d0: ret
    0x281d5d1: mov    rbx,rax
    0x281d5d4: lea    rdx,[rip+0x6fa9d5]        # 2f17fb0 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x60>
    0x281d5db: mov    ecx,0x19b
    0x281d5e0: mov    r8d,0x33
    0x281d5e6: xor    r9d,r9d
    0x281d5e9: mov    rdi,rbp
    0x281d5ec: mov    esi,r14d
    0x281d5ef: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281d5f4: mov    rdi,rbx
    0x281d5f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281d580";
}
// XP2 pending 0x281dca0
GameCore::City::Commands::Purchase::ClassParameters * GameCore::City::Commands::Purchase::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281dca0: mov    rax,rsi
    0x281dca3: ret
    */
    throw "TODO: reconstruct 0x281dca0";
}
// XP2 pending 0x281dcb0
const GameCore::City::Commands::Purchase::ClassParameters * GameCore::City::Commands::Purchase::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x281dcb0: mov    rax,rsi
    0x281dcb3: ret
    */
    throw "TODO: reconstruct 0x281dcb0";
}
// XP2 pending 0x281d710
bool GameCore::City::Commands::Purchase::MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x281d710: push   rbp
    0x281d711: push   r15
    0x281d713: push   r14
    0x281d715: push   rbx
    0x281d716: sub    rsp,0x28
    0x281d71a: mov    rbx,rsi
    0x281d71d: mov    r14d,edi
    0x281d720: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x281d725: mov    rcx,QWORD PTR [rax]
    0x281d728: mov    esi,0x58dbb288
    0x281d72d: mov    rdi,rax
    0x281d730: call   QWORD PTR [rcx+0x78]
    0x281d733: mov    rbp,rax
    0x281d736: test   rbp,rbp
    0x281d739: je     281d7a6
    0x281d73b: mov    rdi,rbp
    0x281d73e: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x281d743: mov    DWORD PTR [rbx],eax
    0x281d745: mov    rax,QWORD PTR [rbp+0x0]
    0x281d749: mov    r15,rsp
    0x281d74c: mov    rdi,r15
    0x281d74f: mov    rsi,rbp
    0x281d752: call   QWORD PTR [rax+0x30]
    0x281d755: mov    rax,QWORD PTR [rsp]
    0x281d759: mov    rcx,QWORD PTR [rsp+0x8]
    0x281d75e: xorps  xmm0,xmm0
    0x281d761: movaps XMMWORD PTR [rsp],xmm0
    0x281d765: mov    rdx,QWORD PTR [rbx+0x8]
    0x281d769: mov    QWORD PTR [rsp+0x18],rdx
    0x281d76e: mov    QWORD PTR [rbx+0x8],rax
    0x281d772: mov    rax,QWORD PTR [rbx+0x10]
    0x281d776: mov    QWORD PTR [rsp+0x20],rax
    0x281d77b: mov    QWORD PTR [rbx+0x10],rcx
    0x281d77f: lea    rdi,[rsp+0x18]
    0x281d784: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d789: mov    rdi,r15
    0x281d78c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d791: mov    rax,QWORD PTR [rbp+0x0]
    0x281d795: mov    rdx,QWORD PTR [rbx+0x8]
    0x281d799: mov    rdi,rbp
    0x281d79c: mov    esi,r14d
    0x281d79f: call   QWORD PTR [rax+0x58]
    0x281d7a2: mov    al,0x1
    0x281d7a4: jmp    281d7a8
    0x281d7a6: xor    eax,eax
    0x281d7a8: add    rsp,0x28
    0x281d7ac: pop    rbx
    0x281d7ad: pop    r14
    0x281d7af: pop    r15
    0x281d7b1: pop    rbp
    0x281d7b2: ret
    */
    throw "TODO: reconstruct 0x281d710";
}
// XP2 pending 0x281d880
bool GameCore::City::Commands::Purchase::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x281d880: push   rbp
    0x281d881: push   r15
    0x281d883: push   r14
    0x281d885: push   r12
    0x281d887: push   rbx
    0x281d888: sub    rsp,0x20
    0x281d88c: mov    rbx,rdx
    0x281d88f: mov    r14d,esi
    0x281d892: mov    r15d,edi
    0x281d895: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x281d89a: mov    rcx,QWORD PTR [rax]
    0x281d89d: mov    esi,0x58dbb288
    0x281d8a2: mov    rdi,rax
    0x281d8a5: call   QWORD PTR [rcx+0x78]
    0x281d8a8: mov    rbp,rax
    0x281d8ab: test   rbp,rbp
    0x281d8ae: je     281d91e
    0x281d8b0: mov    rdi,rbp
    0x281d8b3: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x281d8b8: mov    DWORD PTR [rbx],eax
    0x281d8ba: mov    rax,QWORD PTR [rbp+0x0]
    0x281d8be: mov    r12,rsp
    0x281d8c1: mov    rdi,r12
    0x281d8c4: mov    rsi,rbp
    0x281d8c7: call   QWORD PTR [rax+0x30]
    0x281d8ca: mov    rax,QWORD PTR [rsp]
    0x281d8ce: mov    rcx,QWORD PTR [rsp+0x8]
    0x281d8d3: xorps  xmm0,xmm0
    0x281d8d6: movaps XMMWORD PTR [rsp],xmm0
    0x281d8da: mov    rdx,QWORD PTR [rbx+0x8]
    0x281d8de: mov    QWORD PTR [rsp+0x10],rdx
    0x281d8e3: mov    QWORD PTR [rbx+0x8],rax
    0x281d8e7: mov    rax,QWORD PTR [rbx+0x10]
    0x281d8eb: mov    QWORD PTR [rsp+0x18],rax
    0x281d8f0: mov    QWORD PTR [rbx+0x10],rcx
    0x281d8f4: lea    rdi,[rsp+0x10]
    0x281d8f9: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d8fe: mov    rdi,r12
    0x281d901: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x281d906: mov    rax,QWORD PTR [rbp+0x0]
    0x281d90a: mov    rcx,QWORD PTR [rbx+0x8]
    0x281d90e: mov    rdi,rbp
    0x281d911: mov    esi,r15d
    0x281d914: mov    edx,r14d
    0x281d917: call   QWORD PTR [rax+0x68]
    0x281d91a: mov    al,0x1
    0x281d91c: jmp    281d920
    0x281d91e: xor    eax,eax
    0x281d920: add    rsp,0x20
    0x281d924: pop    rbx
    0x281d925: pop    r12
    0x281d927: pop    r14
    0x281d929: pop    r15
    0x281d92b: pop    rbp
    0x281d92c: ret
    */
    throw "TODO: reconstruct 0x281d880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Purchase
// XP2 pending 0x2821540
GameCore::City::Commands::XP1::Purchase::~Purchase() {
    /* XP2 assembly
    0x2821540: push   rbx
    0x2821541: mov    rbx,rdi
    0x2821544: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x2821549: mov    rdi,rbx
    0x282154c: pop    rbx
    0x282154d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2821540";
}
// XP2 pending 0x2820660
void GameCore::City::Commands::XP1::Purchase::Register() {
    /* XP2 assembly
    0x2820660: push   r14
    0x2820662: push   rbx
    0x2820663: push   rax
    0x2820664: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x2820669: mov    rbx,rax
    0x282066c: mov    rax,QWORD PTR [rbx]
    0x282066f: mov    r14,QWORD PTR [rax+0xb0]
    0x2820676: call   1e39cc0 <GameCore::City::Commands::XP1::Purchase::Create()@plt>
    0x282067b: mov    rdi,rbx
    0x282067e: mov    rsi,rax
    0x2820681: mov    rax,r14
    0x2820684: add    rsp,0x8
    0x2820688: pop    rbx
    0x2820689: pop    r14
    0x282068b: jmp    rax
    */
    throw "TODO: reconstruct 0x2820660";
}
// XP2 pending 0x2820690
GameCore::City::Commands::XP1::Purchase * GameCore::City::Commands::XP1::Purchase::Create() {
    /* XP2 assembly
    0x2820690: push   rbp
    0x2820691: push   r14
    0x2820693: push   rbx
    0x2820694: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2820699: mov    ebp,eax
    0x282069b: lea    rdx,[rip+0x6f8536]        # 2f18bd8 <typeinfo name for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x38>
    0x28206a2: mov    edi,0x10
    0x28206a7: mov    ecx,0x26
    0x28206ac: mov    r8d,0x33
    0x28206b2: xor    r9d,r9d
    0x28206b5: mov    esi,ebp
    0x28206b7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28206bc: mov    rbx,rax
    0x28206bf: mov    rdi,rbx
    0x28206c2: call   1f07e10 <GameCore::City::Commands::XP1::Purchase::Purchase()@plt>
    0x28206c7: mov    rax,rbx
    0x28206ca: pop    rbx
    0x28206cb: pop    r14
    0x28206cd: pop    rbp
    0x28206ce: ret
    0x28206cf: mov    r14,rax
    0x28206d2: lea    rdx,[rip+0x6f84ff]        # 2f18bd8 <typeinfo name for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x38>
    0x28206d9: mov    ecx,0x26
    0x28206de: mov    r8d,0x33
    0x28206e4: xor    r9d,r9d
    0x28206e7: mov    rdi,rbx
    0x28206ea: mov    esi,ebp
    0x28206ec: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x28206f1: mov    rdi,r14
    0x28206f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2820690";
}
// XP2 pending 0x2820700
GameCore::City::Commands::XP1::Purchase::Purchase() {
    /* XP2 assembly
    0x2820700: push   rbx
    0x2820701: mov    rbx,rdi
    0x2820704: call   1e10340 <GameCore::City::Commands::Purchase::Purchase()@plt>
    0x2820709: mov    rax,QWORD PTR [rip+0x12f7ed0]        # 3b185e0 <vtable for GameCore::City::Commands::XP1::Purchase+0x5e1e0>
    0x2820710: add    rax,0x10
    0x2820714: mov    QWORD PTR [rbx],rax
    0x2820717: pop    rbx
    0x2820718: ret
    */
    throw "TODO: reconstruct 0x2820700";
}
// XP2 pending 0x2821300
bool GameCore::City::Commands::XP1::Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x2821300: push   rbp
    0x2821301: push   r15
    0x2821303: push   r14
    0x2821305: push   rbx
    0x2821306: sub    rsp,0x28
    0x282130a: mov    rbx,rsi
    0x282130d: mov    r14d,edi
    0x2821310: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x2821315: mov    rcx,QWORD PTR [rax]
    0x2821318: mov    esi,0x58dbb288
    0x282131d: mov    rdi,rax
    0x2821320: call   QWORD PTR [rcx+0x78]
    0x2821323: mov    rbp,rax
    0x2821326: test   rbp,rbp
    0x2821329: je     2821399
    0x282132b: mov    rdi,rbp
    0x282132e: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x2821333: mov    DWORD PTR [rbx],eax
    0x2821335: mov    rax,QWORD PTR [rbp+0x0]
    0x2821339: mov    r15,rsp
    0x282133c: mov    rdi,r15
    0x282133f: mov    rsi,rbp
    0x2821342: call   QWORD PTR [rax+0x30]
    0x2821345: mov    rax,QWORD PTR [rsp]
    0x2821349: mov    rcx,QWORD PTR [rsp+0x8]
    0x282134e: xorps  xmm0,xmm0
    0x2821351: movaps XMMWORD PTR [rsp],xmm0
    0x2821355: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821359: mov    QWORD PTR [rsp+0x18],rdx
    0x282135e: mov    QWORD PTR [rbx+0x8],rax
    0x2821362: mov    rax,QWORD PTR [rbx+0x10]
    0x2821366: mov    QWORD PTR [rsp+0x20],rax
    0x282136b: mov    QWORD PTR [rbx+0x10],rcx
    0x282136f: lea    rdi,[rsp+0x18]
    0x2821374: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821379: mov    rdi,r15
    0x282137c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821381: mov    rax,QWORD PTR [rbp+0x0]
    0x2821385: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821389: mov    rdi,rbp
    0x282138c: mov    esi,r14d
    0x282138f: call   QWORD PTR [rax+0x80]
    0x2821395: mov    al,0x1
    0x2821397: jmp    282139b
    0x2821399: xor    eax,eax
    0x282139b: add    rsp,0x28
    0x282139f: pop    rbx
    0x28213a0: pop    r14
    0x28213a2: pop    r15
    0x28213a4: pop    rbp
    0x28213a5: ret
    */
    throw "TODO: reconstruct 0x2821300";
}
// XP2 pending 0x28213b0
bool GameCore::City::Commands::XP1::Purchase::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Commands::Request * pkRequest) {
    /* XP2 assembly
    0x28213b0: push   rbp
    0x28213b1: push   r15
    0x28213b3: push   r14
    0x28213b5: push   rbx
    0x28213b6: sub    rsp,0x28
    0x28213ba: mov    rbx,rdx
    0x28213bd: mov    r14d,edi
    0x28213c0: call   1f5aa90 <GameCore::City::Commands::Manager::Get()@plt>
    0x28213c5: mov    rcx,QWORD PTR [rax]
    0x28213c8: mov    esi,0x58dbb288
    0x28213cd: mov    rdi,rax
    0x28213d0: call   QWORD PTR [rcx+0x78]
    0x28213d3: mov    rbp,rax
    0x28213d6: test   rbp,rbp
    0x28213d9: je     2821449
    0x28213db: mov    rdi,rbp
    0x28213de: call   1e59aa0 <GameCore::City::Commands::BaseHandler::GetType() const@plt>
    0x28213e3: mov    DWORD PTR [rbx],eax
    0x28213e5: mov    rax,QWORD PTR [rbp+0x0]
    0x28213e9: mov    r15,rsp
    0x28213ec: mov    rdi,r15
    0x28213ef: mov    rsi,rbp
    0x28213f2: call   QWORD PTR [rax+0x30]
    0x28213f5: mov    rax,QWORD PTR [rsp]
    0x28213f9: mov    rcx,QWORD PTR [rsp+0x8]
    0x28213fe: xorps  xmm0,xmm0
    0x2821401: movaps XMMWORD PTR [rsp],xmm0
    0x2821405: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821409: mov    QWORD PTR [rsp+0x18],rdx
    0x282140e: mov    QWORD PTR [rbx+0x8],rax
    0x2821412: mov    rax,QWORD PTR [rbx+0x10]
    0x2821416: mov    QWORD PTR [rsp+0x20],rax
    0x282141b: mov    QWORD PTR [rbx+0x10],rcx
    0x282141f: lea    rdi,[rsp+0x18]
    0x2821424: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821429: mov    rdi,r15
    0x282142c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2821431: mov    rax,QWORD PTR [rbp+0x0]
    0x2821435: mov    rdx,QWORD PTR [rbx+0x8]
    0x2821439: mov    rdi,rbp
    0x282143c: mov    esi,r14d
    0x282143f: call   QWORD PTR [rax+0x80]
    0x2821445: mov    al,0x1
    0x2821447: jmp    282144b
    0x2821449: xor    eax,eax
    0x282144b: add    rsp,0x28
    0x282144f: pop    rbx
    0x2821450: pop    r14
    0x2821452: pop    r15
    0x2821454: pop    rbp
    0x2821455: ret
    */
    throw "TODO: reconstruct 0x28213b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP2::Purchase
// XP2 pending 0x2705d10
GameCore::City::Commands::XP2::Purchase::~Purchase() {
    /* XP2 assembly
    0x2705d10: push   rbx
    0x2705d11: mov    rbx,rdi
    0x2705d14: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x2705d19: mov    rdi,rbx
    0x2705d1c: pop    rbx
    0x2705d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2705d10";
}
// XP2 pending 0x2704f60
GameCore::City::Commands::XP2::Purchase * GameCore::City::Commands::XP2::Purchase::Create() {
    /* XP2 assembly
    0x2704f60: push   rbp
    0x2704f61: push   r14
    0x2704f63: push   rbx
    0x2704f64: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2704f69: mov    ebp,eax
    0x2704f6b: lea    rdx,[rip+0x802755]        # 2f076c7 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x27>
    0x2704f72: mov    edi,0x10
    0x2704f77: mov    ecx,0x2f
    0x2704f7c: mov    r8d,0x33
    0x2704f82: xor    r9d,r9d
    0x2704f85: mov    esi,ebp
    0x2704f87: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2704f8c: mov    rbx,rax
    0x2704f8f: mov    rdi,rbx
    0x2704f92: call   1e864b0 <GameCore::City::Commands::XP2::Purchase::Purchase()@plt>
    0x2704f97: mov    rax,rbx
    0x2704f9a: pop    rbx
    0x2704f9b: pop    r14
    0x2704f9d: pop    rbp
    0x2704f9e: ret
    0x2704f9f: mov    r14,rax
    0x2704fa2: lea    rdx,[rip+0x80271e]        # 2f076c7 <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x27>
    0x2704fa9: mov    ecx,0x2f
    0x2704fae: mov    r8d,0x33
    0x2704fb4: xor    r9d,r9d
    0x2704fb7: mov    rdi,rbx
    0x2704fba: mov    esi,ebp
    0x2704fbc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2704fc1: mov    rdi,r14
    0x2704fc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2704f60";
}
// XP2 pending 0x2704fd0
GameCore::City::Commands::XP2::Purchase::Purchase() {
    /* XP2 assembly
    0x2704fd0: push   rbx
    0x2704fd1: mov    rbx,rdi
    0x2704fd4: call   1f07e10 <GameCore::City::Commands::XP1::Purchase::Purchase()@plt>
    0x2704fd9: mov    rax,QWORD PTR [rip+0x1418d38]        # 3b1dd18 <vtable for GameCore::City::Commands::XP2::Purchase+0x69558>
    0x2704fe0: add    rax,0x10
    0x2704fe4: mov    QWORD PTR [rbx],rax
    0x2704fe7: pop    rbx
    0x2704fe8: ret
    */
    throw "TODO: reconstruct 0x2704fd0";
}
#endif // XP2 scaffold
