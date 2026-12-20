#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Game/Religion.hpp"

#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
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

GameCore::City::Instance* PlotCity(const CityPurchase& purchase) {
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

const BuildingCompletion* Completion(const GameCore::City::BuildQueue& queue, Int index) {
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
struct CityFaithQuote final : Simulation::Religion::FaithEffects {
    const CityPurchase& purchase;
    explicit CityFaithQuote(const CityPurchase& p) : purchase(p) {}
    Int PurchaseCost(std::uint32_t city, Simulation::Religion::FaithItem kind, Int type, Int formation) override {
        if (city != purchase.city) throw std::logic_error("wrong city for purchase quote");
        switch (kind) {
        case Simulation::Religion::FaithItem::unit: return purchase.GetUnitPurchaseCost(Yield::faith, type, formation);
        case Simulation::Religion::FaithItem::building: return purchase.GetBuildingPurchaseCost(Yield::faith, type);
        case Simulation::Religion::FaithItem::district: return purchase.GetDistrictPurchaseCost(Yield::faith, type);
        }
        throw std::invalid_argument("unsupported faith item");
    }
    bool CanTrain(std::uint32_t city, Int unit) override {
        return purchase.faith_effects.CanTrain(city, unit);
    }
    bool CanConstruct(std::uint32_t city, Int building) override {
        return purchase.faith_effects.CanConstruct(city, building);
    }
    void NotifyPurchase(Int player, Simulation::Religion::FaithItem kind, Int type) override {
        purchase.faith_effects.NotifyPurchase(player, kind, type);
    }
    void Notify(Int player, Simulation::Religion::FaithNotice notice) override {
        purchase.faith_effects.Notify(player, notice);
    }
    void PurchaseSignal(Int player, Int projected, Int current) override {
        purchase.faith_effects.PurchaseSignal(player, projected, current);
    }
    void BalanceSignal(Int player, Int balance) override {
        purchase.faith_effects.BalanceSignal(player, balance);
    }
    void Report(Int player, Simulation::Religion::FaithReport report) override {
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

void Charge(const CityPurchase& p, Yield yield, const GameCore::City::BuildQueueNode& node) {
    const auto delta = Whole(Subtract(0, Quote(p, yield, node.item, node.formation)));
    if (yield == Yield::gold) p.treasury.ChangeGoldBalance(delta);
    else p.owner.ChangeFaithBalance(delta, p.faith.world, p.faith_effects);
}

void CompleteCommand(const CityPurchase& p, const CityCommandContext* context) {
    if (p.base_start) p.base_start();
    else if (context) context->BaseStart(CityCommand::purchase);
}

bool PurchaseDistrict(const CityPurchase& p, const GameCore::City::BuildQueueNode& node, Yield yield,
    const CityCommandContext* context) {
    const auto* work = p.queue.effects.districts;
    if (!work) return false;
    auto plot = node.plot;
    const auto index = node.item.index;
    if (plot < 0 && p.queue.HasDistrictBeenPlaced(index)) plot = p.queue.GetZoningPlot(index);
    if (plot < 0 || !Valid(work->Roster().definitions, index) || !work->Yields().map.GetPlot(plot)) return false;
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
    parameters = GameCore::City::BuildQueueNode{{Kind::building, index}, formation, plot};
    yield = currency;
}

// Linux XP2 RVA 0x281d690
void PurchaseRequest::SetUnit(Int index, Int formation, Int plot, Yield currency) {
    this->plot.reset();
    parameters = GameCore::City::BuildQueueNode{{Kind::unit, index}, formation, plot};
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
GameCore::City::Gold* CityPurchase::QueueGold(GameCore::City::BuildQueue& queue) noexcept {
    return queue.parent ? &queue.parent->EditGold() : nullptr;
}

}

namespace GameCore::City {

// XP2 constructs the null parent and six vectors. The simulator also gives
// scalars safe defaults before Initialize supplies their native values.
// Linux XP2 RVA 0x2887930
Gold Gold::Construct() noexcept { return {}; }

// The vectors release storage in reverse declaration order. The parent is borrowed.
// Linux XP2 RVA 0x2887a00
Gold::~Gold() = default;

// Copy the native state only. Treasury and yield inputs belong to the receiver.
// Linux XP2 RVA 0x28acf60
Gold& Gold::operator=(const Gold& other) {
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
void Gold::Reset(Simulation::GoldResetScalars tail) {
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
void Gold::Initialize(const Instance& city, Simulation::GoldDefinitions count) {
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
void Gold::DoFoundCity() {}

// Linux XP2 RVA 0x2889700
const Instance& Gold::GetCity() const {
    if (!record) throw std::logic_error("City gold requires a parent city");
    return *record;
}

// Linux XP2 RVA 0x2423020
void Gold::ChangeUnitCostModifier(Simulation::Int index, Simulation::Int delta) {
    auto& value = unit_discount.at(index);
    value = Simulation::Add(value, delta);
}

// Linux XP2 RVA 0x241feb0
void Gold::ChangeBuildingCostModifier(Simulation::Int index, Simulation::Int delta) {
    auto& value = building_discount.at(index);
    value = Simulation::Add(value, delta);
}

// Linux XP2 RVA 0x242ae40
void Gold::ChangeDistrictCostModifier(Simulation::Int index, Simulation::Int delta) {
    auto& value = district_discount.at(index);
    value = Simulation::Add(value, delta);
}

// Linux XP2 RVA 0x2428540
void Gold::ChangeGoldFromCitizens(Simulation::Int delta) {
    gold_per_citizen = Simulation::Add(gold_per_citizen, delta);
}

// Linux XP2 RVA 0x2888100
void Gold::SetUnitFaithPurchaseByTag(std::string& tag, bool enable) {
    const auto& units = Definitions::GetUnitDefinitions();
    const auto* grants = Context::Globals::GetContext()->GetStream().game.grants;
    const auto* heroes = Simulation::Heroes::ForTraining(grants);
    for (const auto& unit : units) {
        if (heroes && heroes->IsActive() && heroes->GetUnitHeroClassType(unit->GetCollectionIndex()) != -1)
            continue;
        const auto* tags = Context::Globals::GetTags();
        if (!tags) throw std::logic_error("missing unit tag repository");
        if (!tags->HasTag(unit->GetTypeHash(), tag)) continue;
        auto& count = unit_faith.at(unit->GetCollectionIndex());
        count = Simulation::Add(count, enable ? 1 : -1);
    }
}

// Linux XP2 RVA 0x2887fa0
void Gold::SetUnitFaithPurchaseEnabled(Simulation::Int index, bool enable) {
    if (index == -1) return;
    auto& grants = unit_faith.at(index);
    grants = Simulation::Add(grants, enable ? 1 : -1);
}

// Linux XP2 RVA 0x28881d0
void Gold::SetBuildingFaithPurchaseEnabled(Simulation::Int index, bool enable) {
    if (index == -1) return;
    auto& grants = building_faith.at(index);
    grants = Simulation::Add(grants, enable ? 1 : -1);
}

// Linux XP2 RVA 0x2888220
void Gold::SetBuildingFaithPurchaseByDistrict(DistrictTypes district, bool enable) {
    for (const auto& building : Definitions::GetBuildingDefinitions()) {
        const auto* prerequisite = building->GetPrereqDistrictReference();
        if (!prerequisite || prerequisite->GetCollectionIndex() != static_cast<unsigned>(district)) continue;
        auto& count = building_faith.at(building->GetCollectionIndex());
        count = Simulation::Add(count, enable ? 1 : -1);
    }
}

namespace {
bool HasPurchaseCatalog() {
    return Context::Globals::GetContext() && Context::Globals::GetDefinitions();
}

// Collection::Find accepts a numeric index and favors the latest duplicate.
// The hash overloads instead walk insertion order and return the first match.
template<class T, class Predicate>
const T* FirstMatch(const Definition::DefinitionCollectionWithTypeIndex<T>& rows, Predicate matches) {
    for (const auto& row : rows)
        if (row && matches(row.get())) return row.get();
    return nullptr;
}

// Standalone production queues may run without a definition repository.
int QueueBuildingIndex(const Instance* city, HashID hash) {
    const auto* buildings = city ? city->GetBuildQueue().effects.buildings : nullptr;
    if (buildings) {
        const auto rows = buildings->definitions;
        for (int i = 0; i < std::ssize(rows); ++i)
            if (rows[i].rules.type_hash == hash.ID) return i;
    }
    return -1;
}

int QueueUnitIndex(const Instance* city, HashID hash) {
    const auto* units = city ? city->GetBuildQueue().effects.units : nullptr;
    if (units) {
        const auto rows = units->definitions;
        for (int i = 0; i < std::ssize(rows); ++i) {
            auto key = rows[i].hash;
            if (!key && units->creation && Simulation::Valid(units->creation->grants.types, i))
                key = units->creation->grants.types[i].hash;
            if (key == hash.ID) return i;
        }
    }
    return -1;
}

int QueueDistrictIndex(const Instance& city, HashID hash) {
    const auto* districts = city.GetBuildQueue().effects.districts;
    if (districts) {
        const auto rows = districts->Roster().definitions;
        for (int i = 0; i < std::ssize(rows); ++i)
            if (rows[i].hash == hash.ID) return i;
    }
    return -1;
}
} // namespace

// Linux XP2 RVA 0x28882b0
bool Gold::IsBuildingFaithPurchaseEnabled(HashID itemHash) const {
    if (HasPurchaseCatalog()) {
        // Linux XP2 RVA 0x2889170
        const auto matches = [&itemHash](const Definition::Building* row) {
            return row->GetTypeHash() == itemHash;
        };
        const auto* row = FirstMatch(Definitions::GetBuildingDefinitions(), matches);
        if (!row) return false;
        const int index = row->GetCollectionIndex();
        return Simulation::Valid(building_faith, index) && building_faith[index] > 0;
    }
    const int index = QueueBuildingIndex(record, itemHash);
    return Simulation::Valid(building_faith, index) && building_faith[index] > 0;
}

// Linux XP2 RVA 0x2888360
bool Gold::IsUnitFaithPurchaseEnabled(HashID itemHash) const {
    if (HasPurchaseCatalog()) {
        // Linux XP2 RVA 0x28891a0
        const auto matches = [&itemHash](const Definition::Unit* row) {
            return row->GetTypeHash() == itemHash;
        };
        const auto* row = FirstMatch(Definitions::GetUnitDefinitions(), matches);
        if (!row) return false;
        const int index = row->GetCollectionIndex();
        return Simulation::Valid(unit_faith, index) && unit_faith[index] > 0;
    }
    const int index = QueueUnitIndex(record, itemHash);
    return Simulation::Valid(unit_faith, index) && unit_faith[index] > 0;
}

// Linux XP2 RVA 0x2888410
bool Gold::IsUnitFaithPurchaseEnabled(UnitTypes unit) const {
    const int index = static_cast<int>(unit);
    return Simulation::Valid(unit_faith, index) && unit_faith[index] > 0;
}

// Linux XP2 RVA 0x2888460
bool Gold::IsBuildingFaithPurchaseEnabled(BuildingTypes building) const {
    const int index = static_cast<int>(building);
    return Simulation::Valid(building_faith, index) && building_faith[index] > 0;
}

bool Gold::IsUnitFaithPurchaseEnabled(int index) const {
    return IsUnitFaithPurchaseEnabled(static_cast<UnitTypes>(index));
}

bool Gold::IsBuildingFaithPurchaseEnabled(int index) const {
    return IsBuildingFaithPurchaseEnabled(static_cast<BuildingTypes>(index));
}

// Linux XP2 RVA 0x28887b0
int Gold::GetPurchaseCostByHash(YieldTypes yield, HashID itemHash, MilitaryFormationTypes formation) const {
    if (!record) return 0;
    if (HasPurchaseCatalog()) {
        // Linux XP2 RVA 0x28891d0
        const auto matchesBuilding = [&itemHash](const Definition::Building* row) {
            return row->GetTypeHash() == itemHash;
        };
        if (const auto* row = FirstMatch(Definitions::GetBuildingDefinitions(), matchesBuilding))
            return GetBuildingPurchaseCost(yield, BuildingTypes(row->GetCollectionIndex()));
        // Linux XP2 RVA 0x2889200
        const auto matchesUnit = [&itemHash](const Definition::Unit* row) {
            return row->GetTypeHash() == itemHash;
        };
        if (const auto* row = FirstMatch(Definitions::GetUnitDefinitions(), matchesUnit))
            return GetUnitPurchaseCost(yield, UnitTypes(row->GetCollectionIndex()), formation);
        // Linux XP2 RVA 0x2889230
        const auto matchesDistrict = [&itemHash](const Definition::District* row) {
            return row->GetTypeHash() == itemHash;
        };
        if (const auto* row = FirstMatch(Definitions::GetDistrictDefinitions(), matchesDistrict))
            return GetDistrictPurchaseCost(yield, DistrictTypes(row->GetCollectionIndex()));
        return 0;
    }
    if (const int building = QueueBuildingIndex(record, itemHash); building != -1)
        return GetBuildingPurchaseCost(yield, static_cast<BuildingTypes>(building));
    if (const int unit = QueueUnitIndex(record, itemHash); unit != -1)
        return GetUnitPurchaseCost(yield, static_cast<UnitTypes>(unit), formation);
    if (const int district = QueueDistrictIndex(GetCity(), itemHash); district != -1)
        return GetDistrictPurchaseCost(yield, static_cast<DistrictTypes>(district));
    return 0;
}

// Linux XP2 RVA 0x2888fc0
bool Gold::CanPlaceUnitByHash(HashID hID) const {
    if (!record) return false;
    if (HasPurchaseCatalog()) {
        // Linux XP2 RVA 0x2889380
        const auto matches = [&hID](const Definition::Unit* row) {
            return row->GetTypeHash() == hID.ID;
        };
        const auto* row = FirstMatch(Definitions::GetUnitDefinitions(), matches);
        return row && CanPlaceUnit(UnitTypes(row->GetCollectionIndex()));
    }
    const int unit = QueueUnitIndex(record, hID);
    return unit != -1 && CanPlaceUnit(static_cast<UnitTypes>(unit));
}

} // namespace GameCore::City

namespace Simulation {

namespace {
Int PurchaseModifier(const std::vector<Int>& list, Int index) {
    return list.empty() ? 0 : list.at(index);
}

// A command can also operate on a standalone production queue. Keep that
// binding local to the query, never store a command on a long-lived city.
struct PurchaseView {
    const GameCore::City::BuildQueue& queue;
    const GameCore::City::Gold* gold;
    const CityPurchase* command;

    explicit PurchaseView(const GameCore::City::Gold& g)
        : queue(g.GetCity().GetBuildQueue()), gold(&g), command(nullptr) {}
    explicit PurchaseView(const CityPurchase& p)
        : queue(p.queue), gold(p.gold), command(&p) {}

    const GameCore::City::Placement* World() const {
        if (gold && gold->record && gold->record->GetDistricts().world)
            return gold->record->GetDistricts().world;
        return command ? command->territory : nullptr;
    }

    Int OwnerBonus(Yield yield) const {
        const auto* world = World();
        const auto* live = queue.effects.units ? queue.effects.units->creation : nullptr;
        const auto* grants = world ? &world->grants : live ? &live->grants : nullptr;
        const auto* components = grants ? grants->game.components : nullptr;
        const auto* manager = components ? components->ActiveManager() : nullptr;
        const auto owner = gold && gold->record ? gold->record->GetOwner() : command->owner.id;
        if (manager && Valid(manager->roster, owner)) {
            const auto* bonuses = GameCore::Player::Bonuses::Get(*manager, owner);
            if (bonuses && bonuses->m_pPlayer)
                return bonuses->GetTotalBonus(GameCore::GovernmentBonusTypes(yield == Yield::gold ? 0x7530bd65u : 0xc25143f9u));
        }
        return command ? (yield == Yield::gold ? command->gold_bonus : command->faith_bonus) : 0;
    }

    Int FounderDiscount(Int index) const {
        if (const auto* world = World(); world && gold && gold->record) {
            const auto majority = gold->GetCity().GetReligion().GetMajorityReligion();
            if (majority <= 0 || !world->religions.IsEnabledByThisReligion(majority, index)) return 0;
            const auto* row = world->religions.GetReligion(majority);
            if (!row || row->founder == -1) return 0;
            const auto& players = world->grants.players;
            const auto it = players.find(row->founder);
            return it == players.end() ? 0 : it->second.religion.GetReligionBuildingDiscount();
        }
        if (!command || command->majority_religion <= 0 || !command->enabled_by_religion ||
            !command->enabled_by_religion(command->majority_religion, index) || !command->founder_discount) return 0;
        return command->founder_discount(command->majority_religion);
    }

    Int UnitCost(Yield, Int, Int) const;
    Int BuildingCost(Yield, Int) const;
    Int DistrictCost(Yield, Int) const;
};

Int PurchaseView::UnitCost(Yield yield, Int index, Int formation) const {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, index)) return 0;
    auto cost = CityPurchase::CalculatePurchaseCostFromProductionCost(queue.GetUnitProductionCost(index, formation), yield);
    const auto modifier = gold ? gold->GetUnitCostModifier(static_cast<GameCore::UnitTypes>(index))
                               : command->GetUnitCostModifier(index);
    const auto percent = Add(modifier, OwnerBonus(yield));
    if (percent != 0) cost = Discount(cost, percent);
    const auto* definition = GameCore::City::HasPurchaseCatalog()
        ? GameCore::Definitions::GetUnitDefinitions().At(index) : nullptr;
    const auto formation_class = definition ? Harvest::NameToFormationClassType(definition->GetFormationClassHash())
                                            : units->definitions[index].formation_class.value_or(-1);
    if (formation_class != 2) {
        const auto favored = units->player.GetFavoredProductionYield();
        const auto discount = units->player.GetFavoredProductionYieldModifier();
        if (favored == yield) {
            const auto amount = Int((Wide{discount} * Whole(cost)) >> 8);
            cost = Subtract(cost, amount >> 8);
        } else if (favored == Yield::production) {
            if (discount >= 256) {
                cost = CityPurchase::CalculatePurchaseCostFromProductionCost(units->player.GetCost(index), yield);
            } else {
                cost = Int((Wide{Whole(cost)} * 256) / Subtract(256, discount)) >> 8;
            }
        }
    }
    return RoundQuote(cost);
}

Int PurchaseView::BuildingCost(Yield yield, Int index) const {
    const auto* building = Completion(queue, index);
    const auto* definition = GameCore::City::HasPurchaseCatalog()
        ? GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<std::uint32_t>(index)) : nullptr;
    if (!building && !definition) return 0;
    const auto base = definition ? definition->GetCost() : building->definition_cost;
    auto cost = CityPurchase::CalculatePurchaseCostFromProductionCost(base, yield);
    const auto* world = World();
    const auto speed = world ? world->grants.economic : building ? building->economic : Economic{100};
    cost = AdjustWholeForGameSpeed(speed, cost);
    const auto modifier = gold ? gold->GetBuildingCostModifier(static_cast<GameCore::BuildingTypes>(index))
                               : command->GetBuildingCostModifier(index);
    auto percent = Add(modifier, OwnerBonus(yield));
    percent = Add(percent, FounderDiscount(index));
    if (percent > 0) cost = Discount(cost, percent);
    return RoundQuote(cost);
}

Int PurchaseView::DistrictCost(Yield yield, Int index) const {
    const auto* work = queue.effects.districts;
    if (!work || !Valid(work->Roster().definitions, index)) return 0;
    auto cost = CityPurchase::CalculatePurchaseCostFromProductionCost(work->Roster().GetCost(index), yield);
    const auto modifier = gold ? gold->GetDistrictCostModifier(static_cast<GameCore::DistrictTypes>(index))
                               : command->GetDistrictCostModifier(index);
    const auto percent = Add(modifier, OwnerBonus(yield));
    if (percent > 0) cost = Discount(cost, percent);
    return RoundQuote(cost);
}

} // namespace

Int CityPurchase::GetDistrictCostModifier(Int index) const {
    return gold ? gold->GetDistrictCostModifier(static_cast<GameCore::DistrictTypes>(index))
                : PurchaseModifier(district_discount, index);
}

Int CityPurchase::GetBuildingCostModifier(Int index) const {
    return gold ? gold->GetBuildingCostModifier(static_cast<GameCore::BuildingTypes>(index))
                : PurchaseModifier(building_discount, index);
}

Int CityPurchase::GetUnitCostModifier(Int index) const {
    return gold ? gold->GetUnitCostModifier(static_cast<GameCore::UnitTypes>(index))
                : PurchaseModifier(unit_discount, index);
}

Int CityPurchase::GetUnitPurchaseCost(Yield yield, Int index, Int formation) const {
    return PurchaseView{*this}.UnitCost(yield, index, formation);
}

Int CityPurchase::GetBuildingPurchaseCost(Yield yield, Int index) const {
    return PurchaseView{*this}.BuildingCost(yield, index);
}

Int CityPurchase::GetDistrictPurchaseCost(Yield yield, Int index) const {
    return PurchaseView{*this}.DistrictCost(yield, index);
}

} // namespace Simulation

namespace GameCore::City {

// Linux XP2 RVA 0x2889710
int Gold::GetUnitCostModifier(UnitTypes unit) const {
    return Simulation::PurchaseModifier(unit_discount, static_cast<int>(unit));
}

// Linux XP2 RVA 0x2889740
int Gold::GetBuildingCostModifier(BuildingTypes building) const {
    return Simulation::PurchaseModifier(building_discount, static_cast<int>(building));
}

// Linux XP2 RVA 0x2889770
int Gold::GetDistrictCostModifier(DistrictTypes district) const {
    return Simulation::PurchaseModifier(district_discount, static_cast<int>(district));
}

// Linux XP2 RVA 0x2887bc0
int Gold::GetUnitPurchaseCost(YieldTypes yield, UnitTypes unit, MilitaryFormationTypes formation) const {
    return Simulation::PurchaseView{*this}.UnitCost(static_cast<Simulation::PurchaseYield>(yield),
        static_cast<int>(unit), static_cast<int>(formation));
}

// Linux XP2 RVA 0x2887e30
int Gold::GetBuildingPurchaseCost(YieldTypes yield, BuildingTypes building) const {
    return Simulation::PurchaseView{*this}.BuildingCost(static_cast<Simulation::PurchaseYield>(yield),
        static_cast<int>(building));
}

// Linux XP2 RVA 0x2887ff0
int Gold::GetDistrictPurchaseCost(YieldTypes yield, DistrictTypes district) const {
    return Simulation::PurchaseView{*this}.DistrictCost(static_cast<Simulation::PurchaseYield>(yield),
        static_cast<int>(district));
}

// Linux XP2 RVA 0x242cad0
void Gold::ChangePlotCostTerrainModifier(TerrainTypes terrain, int delta) {
    auto& entry = terrain_modifiers.at(static_cast<int>(terrain));
    entry = Simulation::Add(entry, delta);
}

// Linux XP2 RVA 0x2422180
void Gold::ChangePlotCostModifier(std::int32_t delta) noexcept {
    plot_cost_modifier = Simulation::Add(plot_cost_modifier, delta);
}

} // namespace GameCore::City

namespace Simulation {

void CityPurchase::ChangePlotCostModifier(Int delta) noexcept {
    if (gold) gold->ChangePlotCostModifier(delta);
    else plot_cost_modifier = Add(plot_cost_modifier, delta);
}

void CityPurchase::ChangePlotCostTerrainModifier(Int terrain, Int delta) {
    if (gold) gold->ChangePlotCostTerrainModifier(GameCore::TerrainTypes(terrain), delta);
    else terrain_modifiers.at(terrain) = Add(terrain_modifiers.at(terrain), delta);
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

namespace {
// Commands keep city attributes in Placement. AI evaluations read the same fields
// from the live plot view, including any newly acquired neighboring territory.
template<class Plots>
Int PlotQuote(PlotCoord location, bool ignore_adjacency, const GameCore::City::Instance& city,
              const Initialization::StartingGrants& grants, const Plots& plots,
              Int modifier, const std::vector<Int>& terrainModifiers) {
    if (!city.GetLocation().IsValid() || !grants.game.map) return -1;
    const auto& map = *grants.game.map;
    const auto* tile = map.GetPlot(location);
    if (!tile || !tile->location.IsValid()) return -1;
    const auto origin = map.GetPlotIndex(city.GetLocation());
    const auto& state = plots.at(tile->index);
    if (map.GetPlotDistance(tile->index, origin) > 3 || state.owner != -1) return -1;

    bool adjacent = false;
    for (Int direction = 0; direction < 6; ++direction) {
        const auto* neighbor = map.GetAdjacentPlot(tile->location, direction);
        if (neighbor && neighbor->location.IsValid() && plots.at(neighbor->index).owner == city.GetOwner()) {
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
    const auto& player = grants.players.at(city.GetOwner());
    const auto progress = std::max(player.techs.GetPercentCompleteAllTechs(grants.techs),
        player.culture.GetPercentCompleteAllCivics(grants.civics));
    const ProductionCosts scaling{grants.economic};
    const auto escalated = scaling.ComputeCostEscalation(1, base, 500, progress);
    Int cost = RoundQuote(AdjustWholeForGameSpeed(scaling.economic, escalated));
    const auto apply = [&](Int modifier) {
        if (modifier != 0) cost = Int(Wide{cost} * Add(100, modifier)) / 100;
    };
    apply(modifier);
    if (state.terrain != -1 && !terrainModifiers.empty()) apply(terrainModifiers.at(state.terrain));
    return cost;
}
}

Int CityPurchase::GetPlotPurchaseCost(PlotCoord location, bool ignore_adjacency) const {
    const auto* record = PlotCity(*this);
    if (!record) return -1;
    return PlotQuote(location, ignore_adjacency, *record, territory->grants, territory->plots,
                     GetPlotCostModifier(), gold ? gold->terrain_modifiers : terrain_modifiers);
}

} // namespace Simulation

namespace GameCore::City {

// Linux XP2 RVA 0x28884b0
std::int32_t Gold::GetPlotPurchaseCost(Simulation::PlotCoord location, bool ignoreAdjacency,
    const Instance& city, const GameCore::Map::Improvement::Builder& world) const {
    return Simulation::PlotQuote(location, ignoreAdjacency, city, world.game.grants, world.yields.plots,
                                 plot_cost_modifier, terrain_modifiers);
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x2889330
void CityPurchase::CheckOwningCity(const GameCore::Map::IInstance::Plot* tile, bool& found) const {
    if (tile && territory->plots.at(tile->index).purchased == WorkerCityID{owner.id, city}) found = true;
}

// Linux XP2 RVA 0x2888930
std::vector<std::uint32_t> CityPurchase::GetPurchasablePlots() const {
    using FoundCity::CityHexspace;
    std::vector<std::uint32_t> indices;
    const auto* record = PlotCity(*this);
    if (!record) return indices;
    const auto& map = *territory->grants.game.map;
    for (std::uint32_t index = 1; index < CityHexspace::GetNumPlots(); ++index) {
        const auto* tile = CityHexspace::GetPlotFromCityIndex(map, *record, index);
        if (!tile) continue;
        bool found = false;
        map.IterateRing(tile->location.x, tile->location.y, 1,
            [&](const GameCore::Map::IInstance::Plot* neighbor) { CheckOwningCity(neighbor, found); });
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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b9b1f0
bool Treasury::CanAffordUnit(std::uint32_t id, Simulation::Int unit, Simulation::Int formation, const Simulation::CityPurchase& purchase) const {
    return Simulation::HasCity(purchase, player_id_, id) && CanAfford(purchase.GetUnitPurchaseCost(Simulation::Yield::gold, unit, formation));
}

// Linux XP2 RVA 0x2b9b270
bool Treasury::CanAffordBuilding(std::uint32_t id, Simulation::Int building, const Simulation::CityPurchase& purchase) const {
    return Simulation::HasCity(purchase, player_id_, id) && CanAfford(purchase.GetBuildingPurchaseCost(Simulation::Yield::gold, building));
}

// Linux XP2 RVA 0x2b9b380
bool Treasury::CanAffordDistrict(std::uint32_t id, Simulation::Int district, const Simulation::CityPurchase& purchase) const {
    return Simulation::HasCity(purchase, player_id_, id) && CanAfford(purchase.GetDistrictPurchaseCost(Simulation::Yield::gold, district));
}

// Linux XP2 RVA 0x2b9b2f0
bool Treasury::CanAffordPlot(std::uint32_t id, Simulation::PlotCoord location, const Simulation::CityPurchase& purchase) const {
    if (purchase.owner.id != player_id_ || purchase.city != id || !Simulation::PlotCity(purchase)) return false;
    // Affordability alone accepts even the invalid-plot quote of -1.
    return CanAfford(purchase.GetPlotPurchaseCost(location, false));
}

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x2428500
void Gold::SetCanPurchaseDistricts(bool value) { purchase_districts = value; }

// Linux XP2 RVA 0x2705c40
bool Gold::CanPurchaseDistricts() const { return purchase_districts; }

} // namespace GameCore::City

namespace Simulation {

void CityPurchase::SetCanPurchaseDistricts(bool value) noexcept {
    if (gold) gold->SetCanPurchaseDistricts(value);
    else purchase_districts = value;
}

bool CityPurchase::CanPurchaseDistricts() const noexcept {
    return gold ? gold->CanPurchaseDistricts() : purchase_districts;
}

// A caller with an external governor effects manager can supply its own count.
bool CityPurchase::GetCanFaithPurchaseDistricts(const GameCore::Governor::Instance& governor) const {
    return faith_district_grants ? faith_district_grants(governor) > 0 : governor.GetCanFaithPurchaseDistricts();
}

}



namespace GameCore::Governor {

// Linux XP2 RVA 0x242b230
void Instance::ChangeFaithPurchaseDistricts(Simulation::Governors::Int delta) {
    faith_purchase_districts = Simulation::Add(faith_purchase_districts, delta);
}

// Linux XP2 RVA 0x2705c60
bool Instance::GetCanFaithPurchaseDistricts() const {
    return faith_purchase_districts > 0;
}

} // namespace GameCore::Governor



namespace Simulation {

namespace {
bool LivePlacement(const GameCore::City::BuildQueue& queue, Int unit, const PlotCoord& location) {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, unit) || !units->creation || !location.IsValid()) return false;
    const auto& live = *units->creation;
    if (!Valid(live.grants.types, unit)) return false;
    const auto* definition = GameCore::City::HasPurchaseCatalog()
        ? GameCore::Definitions::GetUnitDefinitions().At(unit) : nullptr;
    const auto domain = definition ? NameToDomainType(definition->GetDomainHash()) : units->definitions[unit].domain;
    const auto center = queue.parent ? queue.GetCity().GetLocation() : live.center;
    if (domain == 0 && location == center &&
        !live.CanBuildUnitsOfDomain(queue.effects.districts, 0, units->sea_domain_valid)) return false;
    return !live.Blocked(unit, location, true);
}

template<class CanPlace>
bool PlacementScan(const GameCore::City::BuildQueue& queue, Int unit, Int center, CanPlace can_place) {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, unit)) return false;
    const auto& def = units->definitions[unit];
    const auto* definition = GameCore::City::HasPurchaseCatalog()
        ? GameCore::Definitions::GetUnitDefinitions().At(unit) : nullptr;
    if (definition ? definition->IsStackable() : def.stackable) return true;
    bool holy = definition ? definition->IsTrackReligion() : def.tracks_religion;
    if (!holy) {
        const auto* grants = units->creation ? &units->creation->grants :
            queue.parent && queue.parent->districts.world ? &queue.parent->districts.world->grants : nullptr;
        if (const auto* heroes = Heroes::ForTraining(grants))
            holy = heroes->IsHeroUnitSpawnAtHolySite(static_cast<GameCore::UnitTypes>(unit));
    }
    const auto* work = queue.effects.districts;
    if (work && (holy || (definition ? definition->GetCombat() : def.combat) > 0)) {
        const auto domain = definition ? NameToDomainType(definition->GetDomainHash()) : def.domain;
        Int holy_site = -1;
        for (const auto* district : work->districts) {
            if (!district || !district->IsComplete() || district->IsPillaged()) continue;
            const auto type = district->GetType();
            if (work->IsOccupiedByEnemy(type) || !Valid(work->Roster().definitions, type)) continue;
            if (holy) {
                // The religious branch keeps the last eligible location.
                const auto* row = GameCore::City::HasPurchaseCatalog()
                    ? GameCore::Definitions::GetDistrictDefinitions().At(type) : nullptr;
                if (row ? row->IsAllowsHolyCity() : work->Roster().definitions[type].allows_holy_city)
                    holy_site = district->plot;
            } else if (district->GetMilitaryDomain(&work->Roster().definitions[type]) == domain &&
                       can_place(district->plot)) {
                return true;
            }
        }
        if (holy_site >= 0 && can_place(holy_site)) return true;
    }
    return center >= 0 && can_place(center);
}
} // namespace

bool CityPurchase::CanPlaceAtLocation(Int unit, Int plot) const {
    const auto* units = queue.effects.units;
    if (!units || !Valid(units->definitions, unit) || plot < 0) return false;
    if (const auto* live = units->creation) {
        if (!live->grants.game.map) return false;
        const auto* tile = live->grants.game.map->GetPlot(plot);
        return tile && LivePlacement(queue, unit, tile->location);
    }
    if (!units_at) return false;
    const auto residents = units_at(plot, unit);
    if (units->definitions[unit].domain == 0 && plot == center && !queue.IsValidDomainForUnit(unit)) return false;
    for (const auto resident : residents) {
        if (!blocks_placement || blocks_placement(unit, resident)) return false;
    }
    return true;
}

bool CityPurchase::CanPlaceUnit(Int unit) const {
    const auto* live = queue.effects.units ? queue.effects.units->creation : nullptr;
    if (live && gold && gold->record && &gold->GetCity().GetBuildQueue() == &queue)
        return gold->CanPlaceUnit(static_cast<GameCore::UnitTypes>(unit));
    return PlacementScan(queue, unit, live && live->grants.game.map ? live->grants.game.map->GetPlotIndex(live->center) : center,
        [&](Int plot) { return CanPlaceAtLocation(unit, plot); });
}

} // namespace Simulation

namespace GameCore::City {

// Linux XP2 RVA 0x2888e90
bool Gold::CanPlaceAtLocation(UnitTypes unit, const PlotCoord& location) const {
    return record && Simulation::LivePlacement(GetCity().GetBuildQueue(), static_cast<int>(unit), location);
}

// Linux XP2 RVA 0x2888bb0
bool Gold::CanPlaceUnit(UnitTypes unit) const {
    if (!record) return false;
    const auto& queue = GetCity().GetBuildQueue();
    const auto* units = queue.effects.units;
    const auto* definition = HasPurchaseCatalog()
        ? Definitions::GetUnitDefinitions().At(static_cast<std::uint32_t>(unit)) : nullptr;
    if (definition && definition->IsStackable()) return true;
    if (!units || !Simulation::Valid(units->definitions, static_cast<int>(unit))) return false;
    if (!definition && units->definitions[static_cast<int>(unit)].stackable) return true;
    const auto* live = units->creation;
    if (!live || !live->grants.game.map) return false;
    const auto& map = *live->grants.game.map;
    const auto& center = GetCity().GetLocation();
    return Simulation::PlacementScan(queue, static_cast<int>(unit), center.IsValid() ? map.GetPlotIndex(center) : -1,
        [&](int plot) {
            const auto* tile = map.GetPlot(plot);
            return tile && CanPlaceAtLocation(unit, tile->location);
        });
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2421670
void Resources::SetFullAccessOneStrategic(bool value) noexcept {
    full_access_one_strategic_ = value;
}

// Linux XP2 RVA 0x2bcd3c0
bool Resources::IsFullAccessOneStrategic() const noexcept {
    return full_access_one_strategic_;
}

// Linux XP2 RVA 0x2ae2a60
Simulation::Int Districts::GetMilitaryDomainDistrict(Simulation::Int domain) const {
    for (Simulation::Int index = 0; Simulation::Valid(definitions, index); ++index) {
        if (!CanEverZone(index)) continue;
        const auto& name = definitions[index].military_domain;
        if (Simulation::NameToDomainType(GameCore::Utilities::MakeHash(name.c_str())) == domain) return index;
    }
    return -1;
}

} // namespace GameCore::Player

namespace Simulation {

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
        const auto type = districts->Roster().GetMilitaryDomainDistrict(domain);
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

bool GoldDistrictAllowed(const CityPurchase& p, const GameCore::City::BuildQueueNode& node, bool preview,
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

bool PurchaseUnit(const CityPurchase& p, const GameCore::City::BuildQueueNode& node, Yield yield,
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

bool PurchaseBuilding(const CityPurchase& p, const GameCore::City::BuildQueueNode& node, Yield yield,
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

// Linux XP2 RVA 0x281d600
void CityPurchase::SetBuildingParameters(std::int32_t index, CityCommandRequests::Parameters* parameters) {
    auto* out = static_cast<CityCommandRequests::PurchaseBase*>(parameters);
    out->index = index;
    out->kind = 1;
}

// Linux XP2 RVA 0x281d660
void CityPurchase::SetUnitParameters(std::int32_t index, std::int32_t formation, CityCommandRequests::Parameters* parameters) {
    auto* out = static_cast<CityCommandRequests::PurchaseBase*>(parameters);
    out->kind = 0;
    out->index = index;
    out->formation = formation;
}

// Linux XP2 RVA 0x28212b0
void CityPurchase::SetDistrictParameters(std::int32_t index, CityCommandRequests::Parameters* parameters) {
    auto* out = EditParameters(parameters);
    out->kind = 2;
    out->index = index;
}

// Linux XP2 RVA 0x28212d0
void CityPurchase::SetDistrictParameters(std::int32_t index, const PlotCoord& location, CityCommandRequests::Parameters* parameters) {
    auto* out = EditParameters(parameters);
    out->kind = 2;
    out->index = index;
    out->location = location;
}

// Linux XP2 RVA 0x2705d50
CityCommandRequests::Purchase* CityPurchase::EditParameters(CityCommandRequests::Parameters* parameters) {
    return static_cast<CityCommandRequests::Purchase*>(parameters);
}

// Linux XP2 RVA 0x2705d60
const CityCommandRequests::Purchase* CityPurchase::GetParameters(const CityCommandRequests::Parameters* parameters) {
    return static_cast<const CityCommandRequests::Purchase*>(parameters);
}

}  // namespace Simulation
