#include "GameCore/Player/Religion.hpp"
#include "PlayerArchiveFixture.hpp"
#include "ResearchFixture.hpp"
#include "PlotRows.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"

#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Resources/Luxury.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using namespace Simulation;
using Kind = ResourceOwnership;
using Int = std::int32_t;
const GameCore::Definition::Resource_Consumption iron{true, 0, 2, 50};

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void ConsumptionDefinition() {
    GameCore::Definition::Resource_Consumption row{false, 0, 0, 0};
    row.SetDatabaseRowId(-27);
    row.SetCollectionIndex(UINT32_MAX);
    Check(row.GetDatabaseRowId() == -27 && row.collection_index == UINT32_MAX, "row and collection identities");
    row.SetResourceType("RESOURCE_IRON");
    Check(std::string(row.GetTypeName()) == "RESOURCE_IRON" && row.GetTypeHash() == 0x6f229238u &&
          row.GetResourceTypeHash() == row.GetTypeHash(), "resource name and hash");
    row.SetResourceType("");
    Check(row.GetTypeHash() == UINT32_MAX, "empty name is hashed");
    row.SetResourceType(nullptr);
    Check(!*row.GetTypeName() && !row.GetResourceTypeHash(), "null resource clears name and hash");

    GameCore::Definition::Resource resource{};
    row.SetResourceReference(&resource);
    GameCore::Definition::Technology tech{};
    row.SetTechnologyReference(&tech);
    row.SetObsoleteTech("");
    Check(row.GetResourceReference() == &resource && row.GetTechnologyReference() == &tech &&
          row.obsolete_tech_name && row.obsolete_tech_name->empty(), "empty optional name and resolved references");
    row.SetObsoleteTech("TECH_STEEL");
    Check(row.obsolete_tech_name == "TECH_STEEL", "obsolete tech replacement");
    row.SetObsoleteTech(nullptr);
    Check(!row.obsolete_tech_name && row.GetTechnologyReference() == &tech, "clearing name preserves reference");
    row.SetTechnologyReference(nullptr);
    row.SetResourceReference(nullptr);
    Check(!row.GetResourceReference() && !row.GetTechnologyReference(), "clear resolved references");

    row.SetIsAccumulate(true);
    row.SetBaseExtractionRate(-4);
    row.SetImprovedExtractionRate(9);
    row.SetStockpileCap(55);
    row.SetPowerProvided(INT32_MAX);
    row.SetCO2perkWh(INT32_MIN);
    Check(row.IsAccumulate() && row.GetBaseExtractionRate() == -4 && row.GetImprovedExtractionRate() == 9 &&
          row.GetStockpileCap() == 55 && row.GetPowerProvided() == INT32_MAX &&
          row.GetCO2perkWh() == INT32_MIN, "independent signed consumption fields");
    row.SetIsAccumulate(false);
    Check(!row.IsAccumulate() && row.GetStockpileCap() == 55, "clear accumulation flag");
}

void ArchiveOwnership() {
    using Visibility = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
    using Amounts = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    using Ownership = ::Types::Vector<Amounts, ::Types::LinearAlloc::Default<1, 0>>;
    GameCore::Player::Instance player;
    player.id = 4;
    PlotYield::Player viewer;
    Test::PlayerArchiveFixture sync;
    {
        GameCore::Player::Resources accounts{Economic{100}, {iron}, {}, &sync};
        accounts.Initialize(player, viewer);
        Check(sync.active->owner == &accounts && sync.active->header.m_typeName == "Player::Resources" &&
              sync.fields.size() == 18 && sync.fields.front().name == "m_aFreeResourceVisibility" &&
              sync.fields.back().name == "m_aiResourceStockpileCapModifier", "resource archive members");
        viewer.unlocked[0] = true;
        accounts.Stock()[0].amounts[1] = 7;
        accounts.ChangeReservedResourceAmount(0, 3);
        accounts.ChangeExportResourceExtracted(0, 2);
        accounts.ChangeExportResourceExtracted(1, 4);
        Check(sync.value<Visibility>("m_aFreeResourceVisibility")[0] &&
              sync.value<Ownership>("m_aResourceOwnership")[0][1] == 7 &&
              sync.value<Amounts>("m_aiReservedResources")[0] == 3 &&
              sync.value<eastl::vector<int>>("m_iExportResourceExtracted")[0] == 2 &&
              sync.active->GetID() == 0x200004, "resource columns share stock and viewer writes");
    }
    Check(sync.valid && sync.detached && sync.ids == std::vector<std::uint64_t>{0x200004, UINT32_MAX} &&
          viewer.unlocked.size() == 0, "uninitialize before reverse release and viewer detachment");
}

void ResourceOwner() {
    GameCore::Player::Instance owner;
    GameCore::Player::Resources fresh(&owner);
    bool detached = false;
    try { (void)fresh.GetPlayer(); }
    catch (const std::logic_error&) { detached = true; }
    Check(detached, "resource owner binding waits for initialization");
    Check(fresh.archive_id == UINT32_MAX && fresh.Stock().empty() && fresh.Assignments().empty() &&
          !fresh.IsPreventHarvestResource() && !fresh.GetExtraAmenitiesPerOwnedLuxuryResource() &&
          !fresh.GetExtraAmenitiesPerOwnedBonusResource(), "blank resource account before initialization");
    owner.id = 5;
    PlotYield::Player viewer;
    viewer.unlocked = {true};
    GameCore::Definition::Resource definitions[]{PlotRows::resource({.class_name = "RESOURCECLASS_LUXURY", .happiness = 1}), PlotRows::resource({.class_name = "RESOURCECLASS_LUXURY", .happiness = 1}),
                                     PlotRows::resource({.class_name = "RESOURCECLASS_BONUS", .happiness = 0})};
    GameCore::Player::Resources account{definitions};
    account.Stock()[0].amounts[0] = 12;
    account.Initialize(owner, viewer);
    Check(&account.GetPlayer() == &owner && &account.EditPlayer() == &owner &&
          account.archive_id == 0x200005 && viewer.unlocked == std::vector<bool>(3, false) &&
          !account.Stock()[0].amounts[0], "parent, visibility and archive initialization");
    account.Stock()[0].amounts = {3, 2, 4};
    account.Stock()[1].amounts = {0, 4, 0};
    account.Stock()[2].amounts[0] = 7;
    account.ChangeReservedResourceAmount(0, 1);
    Check(account.CalculateExcessLuxuries() == 6, "extra unreserved owned and imported luxuries only");
    account.ChangeBannedResource(1, 1);
    account.ChangeNoCapResource(0, 1);
    Check(account.CalculateExcessLuxuries() == 3, "ban excludes a type, no-cap leaves excess unchanged");
    account.ChangeNoCapResource(0, -1);
    LuxuryCity city{11, 1};
    account.AllocateLuxuries({&city, 1}, Economic{100});
    auto allocation = account.GetCityResourceAllocation();
    Check(allocation.size() == 1 && allocation.front() == CityResource{11, 0}, "live city allocation");
    account.SetFullAccessOneStrategic(true);
    account.ChangePreventHarvestResource(1);
    account.ChangePowerResourceDemandPerTurn(0, 2);
    account.ChangeExportResourceExtracted(0, 4);
    account.extra_per_owned_bonus = account.extra_per_owned_luxury = 8;
    viewer.unlocked[2] = true;
    account.Reset();
    Check(!account.GetPowerResourceDemandPerTurn(0) && !account.GetResourceExportedExtracted(0) &&
          !account.IsFullAccessOneStrategic() && !account.IsPreventHarvestResource() &&
          !account.extra_per_owned_bonus && !account.extra_per_owned_luxury && !viewer.unlocked[2] &&
          !account.GetReservedResourceAmount(0) && !account.IsBannedResource(1) &&
          !account.CalculateExcessLuxuries() && account.GetCityResourceAllocation().size() == 1 &&
          account.archive_id == 0x200005, "reset clears resource rows and preserves assignments and archive");
    account.ChangeFreeResources(1, 3);
    account.Uninitialize();
    Check(account.archive_id == UINT32_MAX && account.Stock()[1].amounts[0] == 3 &&
          &account.GetPlayer() == &owner, "uninitialize only clears archive");
}

void RateQueries() {
    using Values = std::vector<Int>;
    GameCore::Definition::Resource defs[4]{};
    defs[1].present = false;
    GameCore::Player::Resources account{Economic{150}, {iron, iron, std::nullopt, iron}, defs};
    account.ChangeExportResourceExtracted(-1, 40);
    account.ChangeExportResourceExtracted(3, INT32_MAX);
    account.ChangeExportResourceExtracted(3, 1);
    Check(account.GetResourceExportedExtracted(3) == INT32_MIN && !account.GetResourceExportedExtracted(-1),
          "signed export counter and sentinel");
    account.ChangeImportResourceExtracted(3, 3);
    account.ChangeFreeResourcesExtracted(3, -4);
    account.ChangeAccumulatedResourcesPerTurn(0, -5);
    account.ChangeReservedResourceAmount(2, 2);
    account.Stock()[2].amounts[2] = 6;
    account.Stock()[1].amounts[2] = 7;
    account.ChangeImportResourceExtracted(1, 4);
    account.ChangeAccumulatedResourcesPerTurn(1, 9);
    account.ChangeReservedResourceAmount(1, 1);
    account.ChangeResourceStockpileCapModifier(0, 2);
    Check(account.GetExportedResourceAmounts() == Values{0, 0, 6, 0} &&
          account.GetReservedResourceAmounts() == Values{0, 0, 2, 0} &&
          account.GetAccumulatedResourcesPerTurn() == Values{-5, 0, 0, 0} &&
          account.GetImportedResourcesPerTurn() == Values{0, 0, 0, 3} &&
          account.GetBonusResourcesPerTurn() == Values{0, 0, 0, -1} &&
          account.GetResourceStockpileCaps() == Values{78, 0, 0, 75}, "collection indices and sparse slots");
    ResourceClimate climate;
    UnitActivation units{4, climate};
    units.demand = {4, 0, 0, -2};
    account.ChangePowerResourceDemandPerTurn(3, 2);
    Check(account.GetPowerResourceDemandsPerTurn() == Values{0, 0, 0, 2} &&
          account.GetUnitResourceDemandsPerTurn(units) == units.demand &&
          account.GetUnitResourceDemandPerTurn(3, units) == -512 &&
          !account.GetUnitResourceDemandPerTurn(-1, units) && !account.GetUnitResourceDemandPerTurn(4, units),
          "vector demand returns whole values, scalar demand returns Q8");
}

void Advisor() {
    GameCore::Definition::Resource_Consumption first{true, 0, 0, 20, 7};
    GameCore::Player::Resources stock{Economic{100}, {first, std::nullopt, iron, iron, iron}};
    ResourceClimate climate;
    UnitActivation units{4, climate};
    units.demand = {2, 15, 3, 0, 0x7fffff};
    stock.ChangePowerResourceDemandPerTurn(0, 1);
    stock.ChangePowerResourceDemandPerTurn(4, 1);
    stock.ChangeAccumulatedResourcesPerTurn(0, 2);
    stock.ChangeAccumulatedResourcesPerTurn(2, 3);
    stock.ChangeAccumulatedResourcesPerTurn(3, -1);
    stock.ChangeFreeResources(0, 100);
    std::vector<Int> events;
    ResourceEffects signals{};
    signals.advisor_negative_rate = [&](Int owner, Int type) {
        Check(owner == 4, "negative-rate owner");
        events.push_back(type);
    };
    stock.CheckNotifications(units, signals);
    Check(events == std::vector<Int>{0, 3}, "strict shortfall, negative rate and Q8 overflow");
    units.demand[0] = 1;
    events.clear();
    stock.CheckNotifications(units, signals);
    Check(events == std::vector<Int>{3}, "reread live unit demand");
}

void ResourceSources() {
    Test::ConstructionFixture f;
    auto& owner = f.game.players[0];
    owner.id = 0;
    GameCore::Player::Resources stock{Economic{100}, {std::nullopt, GameCore::Definition::Resource_Consumption{true, 1, 3, 50}}};
    stock.Initialize(owner, f.viewer);
    f.viewer.unlocked = {true, true};
    f.builder.definitions.resize(1);
    f.builder.definitions[0].resources = {{1}};
    const auto a = f.p->index, b = f.neighbor(0)->index, c = f.neighbor(1)->index, d = f.neighbor(2)->index;
    PlotYield::DistrictState district{0, true};
    for (auto index : {a, b, c, d}) {
        auto& tile = f.yields.plots.at(index);
        tile.owner = 0;
        tile.resource = index == d ? 0 : 1;
        tile.district = index == a ? nullptr : &district;
        tile.improvement = index == a || index == c ? 0 : -1;
        tile.pillaged = index == c;
        f.builder.tiles.at(index).resource_count = 2;
    }
    Int purchased[]{-1, a, d, b, c};
    using GameCore::Player::ResourceSource;
    using GameCore::Player::ResourceSourceSummary;
    const ResourceSource empty;
    const ResourceSourceSummary initial;
    Check(empty.m_eResource == GameCore::ResourceTypes(-1) && !empty.m_iResourceAmount &&
          !empty.m_uiPlotIndex && !empty.m_bPillaged && initial.m_eResource == GameCore::ResourceTypes(-1) &&
          !initial.m_iResourceAmount && !initial.m_bAnyPillaged, "source defaults");
    auto source = [](int id, int amount, unsigned plot, bool pillaged) {
        ResourceSource row;
        row.m_eResource = GameCore::ResourceTypes(id);
        row.m_iResourceAmount = amount;
        row.m_uiPlotIndex = plot;
        row.m_bPillaged = pillaged;
        return row;
    };
    auto summary = [](int id, int amount, bool pillaged) {
        ResourceSourceSummary row;
        row.m_eResource = GameCore::ResourceTypes(id);
        row.m_iResourceAmount = amount;
        row.m_bAnyPillaged = pillaged;
        return row;
    };
    std::vector<ResourceSource> sources{source(9, 9, 9, false)};
    stock.GetResourcesExtractedByCity(f.builder, purchased, sources);
    Check(sources == std::vector<ResourceSource>{source(9, 9, 9, false), source(1, 4, a, false), source(0, 2, d, false),
          source(1, 1, b, false), source(1, 1, c, true)}, "append individual sources in purchased order");
    std::vector<ResourceSourceSummary> summaries{summary(0, 5, false)};
    stock.GetResourcesExtractedByCity(f.builder, purchased, summaries);
    Check(summaries == std::vector<ResourceSourceSummary>{summary(0, 7, false), summary(1, 9, true)},
          "merge first match, count complete district without improvement, combine pillage flags");
    summaries = {summary(257, 1, false), summary(1, 3, false), summary(1, 6, false)};
    stock.GetResourcesExtractedByCity(f.builder, purchased, summaries);
    Check(summaries == std::vector<ResourceSourceSummary>{summary(257, 1, false), summary(1, 12, true),
          summary(1, 6, false), summary(0, 2, false)}, "compare the full resource ID and update only its first match");
    district.pillaged = true;
    summaries.clear();
    stock.GetResourcesExtractedByCity(f.builder, purchased, summaries);
    Check(summaries == std::vector<ResourceSourceSummary>{summary(1, 4, false)}, "live extractability changes");
}

void MinorRates() {
    Test::ConstructionFixture f;
    f.game.players[0].id = 0;
    GameCore::Player::Resources stock{Economic{100}, {iron, std::nullopt}};
    stock.Initialize(f.game.players[0], f.viewer);
    f.game.lists.minors = {1, 2};
    GameCore::Game::DiplomaticRelations relations{3};
    Influence::EnvoyOrders envoys{relations};
    std::array<GameCore::Player::Influence, 3> influence;
    std::array<DismissalCommands::Player, 3> levies;
    for (Int i : {1, 2}) envoys.players.emplace(i, Influence::EnvoyPlayer{influence[i], levies[i],
                                                                       Influence::Kind::minor});
    levies[1].suzerain = 0;
    GameCore::Player::Resources minor{Economic{100}, {iron, std::nullopt}};
    auto& state = f.grants.State(1);
    PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, influence[1], minor};
    f.game.players[1].upkeep = &upkeep;
    minor.ChangeAccumulatedResourcesPerTurn(0, 3);
    minor.ChangeAccumulatedResourcesPerTurn(1, 7);
    Check(stock.GetCityStateResourcesPerTurn(f.game, envoys) == std::vector<Int>{3, 0},
          "only strategic rates from a tributary");
    envoys.players.at(1).copy_strategics[0] = 8;
    Check(stock.GetCityStateResourcesPerTurn(f.game, envoys) == std::vector<Int>{6, 0},
          "any positive copy count doubles once");
    levies[1].suzerain = 2;
    Check(stock.GetCityStateResourcesPerTurn(f.game, envoys) == std::vector<Int>{0, 0},
          "suzerain change observed");
}

void Mine() {
    GameCore::Player::Resources player{Economic{100}, {iron}};
    const ResourcePlot mine[]{ {.visible_resource = 0, .compatible_improvement = true} };
    const ResourceCity cities[]{ {mine} };
    Check(player.GetResourceAmount(0, Kind::Owned) == 0 && player.GetResourceAccumulationPerTurn(0) == 0,
          "archived post-build starting state");
    player.DoTurnActivate(cities);
    Check(player.GetResourceAmount(0, Kind::Owned) == 2 && player.GetResourceAccumulationPerTurn(0) == 512,
          "following round Iron mine");
    player.IncrementAccumulatedResources({});
    Check(player.GetResourceAmount(0, Kind::Owned) == 2 && player.GetResourceAccumulationPerTurn(0) == 0,
          "reset counters without losing stock");
}

void Accounts() {
    GameCore::Player::Resources player{Economic{100}, {iron, std::nullopt, GameCore::Definition::Resource_Consumption{false, 1, 1, 4}}};
    player.ChangeReservedResourceAmount(-1, 3);
    player.ChangeAccumulatedResourcesPerTurn(-1, 2);
    player.ChangeExtraAccumulationModifier(-1, 4);
    player.ChangeResourceStockpileCapModifier(-1, 3);
    player.ChangeFreeResourcesExtracted(-1, 5);
    player.ChangeImportResourceExtracted(-1, 6);
    Check(player.GetReservedResourceAmount(-1) == 0 && player.GetResourceAccumulationPerTurn(-1) == 0 &&
          player.GetExtraAccumulationModifier(-1) == 0 && player.GetResourceStockpileCap(-1) == 0 &&
          player.GetFreeResourcesExtracted(-1) == 0 && player.GetResourceImportedExtracted(-1) == 0,
          "missing resource sentinel ignores changes");
    int changes = 0;
    ResourceEffects effects{};
    effects.amount_changed = [&](Int id, Kind kind, Int delta) {
        ++changes;
        Check(id == 0 && kind == Kind::Owned && delta == -6, "signal carries attempted debit");
        Check(player.GetResourceAmount(id, kind, false) == 0, "signal after clamping to zero");
    };
    player.ChangeResourceAmount(-1, Kind::Owned, 1, effects);
    player.ChangeResourceAmount(3, Kind::Owned, 1, effects);
    player.ChangeResourceAmount(1, static_cast<Kind>(3), 1, effects);
    player.ChangeResourceAmount(0, Kind::Imported, 1, effects);
    player.ChangeResourceAmount(0, Kind::Exported, 1, effects);
    Check(!changes && !player.HasResource(-1, Kind::Owned) && !player.HasResource(0, Kind::Imported),
          "invalid ownership and direct strategic imports rejected");
    player.ChangeResourceAmount(0, Kind::Owned, 5);
    player.ChangeReservedResourceAmount(0, 6);
    Check(player.GetAvailableResourceAmount(0, false) == 5 && player.GetAvailableResourceAmount(0) == -1 &&
          !player.HasResource(0, Kind::Owned), "reservations can exceed holdings");
    player.ChangeResourceAmount(0, Kind::Owned, -6, effects);
    Check(changes == 1 && player.GetReservedResourceAmount(0) == 6, "debit leaves reservation intact");
    player.ChangeReservedResourceAmount(0, -8);
    Check(player.GetReservedResourceAmount(0) == 0, "reservation floor");
    player.ChangeResourceAmount(1, Kind::Owned, -3);
    player.ChangeResourceAmount(1, Kind::Imported, 7);
    player.ChangeResourceAmount(1, Kind::Exported, 12);
    player.ChangeReservedResourceAmount(1, 2);
    player.ChangeResourceStockpileCapModifier(1, 10);
    Check(player.GetResourceStockpileCap(1) == 0 && player.GetAvailableResourceAmount(1) == 2 &&
          player.GetResourceAmount(1, Kind::Exported) == 12, "missing consumption row and signed ownership");
    player.ChangeResourceAmount(2, Kind::Owned, 6);
    player.DoTurnDeactivate();
    Check(player.GetAvailableResourceAmounts() == std::vector<Int>{0, 2, 4} &&
          player.GetResourceAmount(2, Kind::Owned) == 6, "vector cap and nonaccumulating deactivation");
    player.ChangeResourceAmount(0, Kind::Owned, std::numeric_limits<Int>::max());
    player.ChangeResourceAmount(0, Kind::Owned, 1);
    Check(!player.HasResource(0, Kind::Owned), "signed wrap before clamp");
    player.ChangeAccumulatedResourcesPerTurn(0, 8388607);
    player.ChangeAccumulatedResourcesPerTurn(0, 1);
    Check(player.GetResourceAccumulationPerTurn(0) == std::numeric_limits<Int>::min(), "Q8 wrap");
}

void Lifecycle() {
    const GameCore::Definition::Resource definitions[]{{}, PlotRows::resource({.present = false})};
    GameCore::Player::Resources player{Economic{100}, {iron, std::nullopt}, definitions};
    std::string trace;
    ResourceEffects effects{};
    effects.allocate_luxuries = [&] {
        Check(player.GetResourceAmount(0, Kind::Owned) == 3, "credit visible before allocation");
        trace += "allocate ";
    };
    effects.amount_changed = [&](Int id, Kind kind, Int delta) {
        Check(id == 0 && kind == Kind::Owned, "owner signal");
        trace += "signal" + std::to_string(delta) + " ";
    };
    effects.report_change = [&](Int id) {
        Check(id == 0, "report resource");
        trace += "report ";
    };
    player.ChangeResourceAmount(1, Kind::Owned, 2, effects);
    player.ChangeResourceAmount(0, static_cast<Kind>(-1), 2, effects);
    Check(trace.empty() && !player.HasResource(1, Kind::Owned), "reject missing definition and bad channel");

    player.ChangeFreeResources(0, 3, effects);
    player.ChangeResourceAmount(0, Kind::Owned, 0, effects);
    Check(trace == "allocate signal3 report allocate signal0 report " &&
          player.GetFreeResourcesExtracted(0) == 0, "immediate free stock and zero delta both notify");
    trace.clear();
    effects.uninitializing = true;
    player.ChangeResourceAmount(0, Kind::Owned, -5, effects);
    Check(trace == "signal-5 report " && !player.HasResource(0, Kind::Owned),
          "teardown skips allocation, signals requested debit");
    trace.clear();
    effects.game_present = false;
    effects.uninitializing = false;
    player.ChangeResourceAmount(0, Kind::Owned, 4, effects);
    Check(trace == "report " && player.GetAvailableResourceAmount(0) == 4,
          "no game still stores and reports change");
}

void SparseAmounts() {
    const GameCore::Definition::Resource definitions[]{{}, PlotRows::resource({.present = false}), {}, {}};
    GameCore::Player::Resources player{Economic{100}, {iron, iron, std::nullopt, iron}, definitions};
    auto stock = player.Stock();
    stock[0] = {{52, 1}, 2};
    stock[1] = {{12, 1}};
    stock[2] = {{120, 1}};
    stock[3] = {{1, 2}, 5};
    Check(player.GetAvailableResourceAmounts() == std::vector<Int>{50, 0, 121, -2},
          "zero null slots, preserve definition indices and apply only positive caps");
    Check(player.GetAvailableResourceAmount(1) == 13 && player.GetAvailableResourceAmount(0) == 51,
          "vector query leaves scalar stock untouched");
    Check(GameCore::Player::Resources{Economic{100}, {}}.GetAvailableResourceAmounts().empty(), "empty collection");
}

void Caps() {
    GameCore::Player::Resources player{Economic{67}, {iron, GameCore::Definition::Resource_Consumption{true, 0, 0, 0}}};
    Check(player.GetResourceStockpileCap(0) == 33, "scaled cap");
    player.ChangeResourceStockpileCapModifier(0, 5);
    player.ChangeResourceStockpileCapModifier(0, -5);
    Check(player.GetResourceStockpileCap(0) == 32, "each cap adjustment rounds down independently");
    player.ChangeResourceAmount(0, Kind::Owned, 40);
    player.ChangeReservedResourceAmount(0, 5);
    player.ChangeResourceAmount(1, Kind::Owned, 10);
    Check(player.GetAvailableResourceAmount(0) == 35 && player.GetAvailableResourceAmounts() == std::vector<Int>{32,10},
          "scalar uncapped, vector uses positive caps only");
    player.DoTurnDeactivate();
    Check(player.GetResourceAmount(0, Kind::Owned, false) == 37 && player.GetResourceAmount(1, Kind::Owned) == 0,
          "deactivation protects reservations and enforces zero cap");
}

void Extraction() {
    GameCore::Player::Resources player{Economic{100}, {iron, GameCore::Definition::Resource_Consumption{true, 1, 2, 50}, std::nullopt}};
    player.ChangeImportResourceExtracted(0, 3);
    player.ChangeFreeResourcesExtracted(0, 5);
    player.ChangeFreeResourcesExtracted(1, -5);
    player.ChangeImportResourceExtracted(2, 8);
    player.ChangeExtraAccumulationModifier(0, 1);
    player.ChangeExtraAccumulationModifier(1, -1);
    Check(player.GetResourceImportedExtracted(0) == 3 && player.GetFreeResourcesExtracted(0) == 5 &&
          player.GetExtraAccumulationModifier(1) == -1, "persistent extraction inputs");

    const Int counts[]{4, 1, 9};
    const ResourcePlot first[]{
        {},
        {.visible_resource = 2, .district = true},
        {.visible_resource = 0, .compatible_improvement = true, .improvement_pillaged = true},
        {.visible_resource = 0, .compatible_improvement = true, .district = true,
         .specific_bonus = 3, .terrain_percent = 25},
        {.visible_resource = 0, .district = true, .district_pillaged = true},
    };
    const ResourcePlot second[]{
        {.visible_resource = 1, .terrain_percent = 1},
        {.visible_resource = 1, .compatible_improvement = true, .improvement_pillaged = true,
         .district = true, .specific_bonus = -1, .terrain_percent = -50},
    };
    const ResourceCity cities[]{ {first, 2, 1, counts}, {second, -2, -1} };
    std::string order;
    ResourceEffects effects{};
    effects.begin_change_block = [&] { order += '['; };
    effects.end_change_block = [&] { order += ']'; };
    effects.allocate_luxuries = [&] { order += 'L'; };
    effects.compute_park_amenities = [&] { order += 'P'; };
    effects.report_change = [&](Int id) { order += std::to_string(id); };
    effects.amount_changed = [&](Int id, Kind kind, Int delta) {
        Check(kind == Kind::Owned, "owned credits only");
        order += std::to_string(delta) + "/";
        Check(player.GetResourceAccumulationPerTurn(id) == (delta == 3 && id == 1 ? 512 : 0),
              "signal before updating per-turn rate");
    };
    player.DoTurnActivate(cities, effects);
    Check(order == "[L3/0L5/0L13/0L2/1L3/1]1LP", "per-source effects and final report");
    Check(player.GetResourceAmount(0, Kind::Owned) == 21 && player.GetResourceAccumulationPerTurn(0) == 13 * 256,
          "diversity per type, terrain ceiling and separate import credits");
    Check(player.GetResourceAmount(1, Kind::Owned) == 5 && player.GetResourceAccumulationPerTurn(1) == 5 * 256 &&
          !player.HasResource(2, Kind::Owned), "base extraction, district fallback and negative modifiers");
    order.clear();
    player.IncrementAccumulatedResources({}, effects);
    Check(order == "[L3/0L5/0]" && player.GetResourceAccumulationPerTurn(0) == 0,
          "persistent import and free rates without final plot report");
}

void Obsolescence() {
    static const GameCore::Definition::Resource_Consumption strategic{true, 0, 2, 50, 4};
    static const GameCore::Definition::Resource_Consumption ordinary{false, 9, 0, 0, 6};
    const GameCore::Definition::Resource definitions[]{{}, {}, {}, {}, PlotRows::resource({.present = false})};
    GameCore::Player::Resources player{Economic{100}, {strategic, ordinary, iron, std::nullopt, strategic}, definitions};
    Check(strategic.obsolete_tech == 4 && !iron.GetTechnologyReference(), "optional ObsoleteTech");
    ResourceEffects effects{};
    for (int id : {-1, 0, 1, 2, 3, 4, 5})
        Check(!player.IsObsolete(id), "XP2 discards the player's acquisition result");
    std::string trace;
    effects.begin_change_block = [&] { trace += '['; };
    effects.end_change_block = [&] { trace += ']'; };
    effects.amount_changed = [&](Int, Kind, Int) { trace += '+'; };
    effects.report_change = [&](Int) { trace += 'R'; };
    player.ChangeFreeResourcesExtracted(0, 1);
    player.ChangeFreeResourcesExtracted(4, 2);
    const ResourcePlot purchased[]{{.visible_resource = 1}, {.visible_resource = 0},
        {.visible_resource = 0, .district = true}, {.visible_resource = 3}, {.visible_resource = 4}};
    const ResourceCity cities[]{{purchased}};
    player.IncrementAccumulatedResources(cities, effects);
    Check(trace == "[+R+R]R", "definition check follows accumulate, plot check precedes it");
    Check(player.GetAvailableResourceAmount(0) == 3 && player.GetResourceAccumulationPerTurn(0) == 512 &&
          player.GetAvailableResourceAmount(1) == 0, "known ObsoleteTech does not suppress extraction");

    Test::ConstructionFixture live_fixture;
    auto& owner = live_fixture.game.players[0];
    owner.id = 0;
    owner.game = &live_fixture.game;
    live_fixture.game.grants = &live_fixture.grants;
    Initialization::ResearchComponents graphs{live_fixture.culture, live_fixture.techs, 0, 1};
    live_fixture.game.graphs = &graphs;
    live_fixture.techs.definitions = {{100}};
    Simulation::Test::SetResearchNodes(live_fixture.techs, {{0}});
    auto& state = live_fixture.grants.State(0);
    state.techs.acquired = {true};
    static const GameCore::Definition::Resource_Consumption known{true, 0, 2, 50, 0};
    static const GameCore::Definition::Resource live_definition{};
    GameCore::Player::Resources live{Economic{100}, {known}, std::span{&live_definition, 1}};
    live.Initialize(owner, live_fixture.viewer);
    Check(!live.IsObsolete(0), "live HasTech result is discarded for acquired owner");
    state.techs.acquired[0] = false;
    Check(!live.IsObsolete(0), "live HasTech result is discarded for unacquired owner");
}

void TerrainAndDiversity() {
    const Simulation::Map::LiveCityMap map{10, 8, true, false};
    GameCore::AI::ValueManager defs{};
    defs.resources = PlotRows::resources({{101, 1, "iron"}, {102, 1, "other"}});
    GameCore::Map::Improvement::Yields rules{map, defs};
    PlotYield::Player owner;
    owner.unlocked = {true, true};
    rules.players.slots[0] = {0, &owner};
    const GameCore::Player::Religion faith{0};
    GameCore::City::Instance record{{0, 65536}, faith};
    record.identity.location = {3, 4};
    rules.cities = {{record.key}};
    std::vector<GameCore::Map::Plot::CityAttributes> plots(map.GetPlotCount());
    const GrowthPlots area{record, rules, plots};
    const auto index = FoundCity::CityHexspace::GetPlotFromCityIndex(map, record, 0)->index;
    auto& tile = rules.plots.at(index);
    tile.resource = 1;
    tile.improvement = 2;
    plots[index].owner = 0;
    plots[index].SetWorkingCity(0, record.key.id);

    constexpr Int terrain[]{-20, 50};
    const ResourceCity owner_city{.purchased_plots = {}, .terrain_modifiers = terrain};
    const ResourcePlot purchased[]{
        {.visible_resource = 0, .terrain = ResourceTerrain{-1}},
        {.visible_resource = 0, .terrain = ResourceTerrain{0}},
        {.visible_resource = 0, .terrain = ResourceTerrain{0, &owner_city}},
        {.visible_resource = 0, .district = true, .specific_bonus = 100, .terrain = ResourceTerrain{1, &owner_city}},
    };
    constexpr Int specific[]{3, -1};
    constexpr Int stale[]{1, 1};
    const ResourceCity city{purchased, 1, 2, stale, &area, specific};
    Check(city.GetExtraAccumulationModifier() == 1 && city.GetExtraAccumulationForStrategicDiversityModifier() == 2 &&
          city.GetExtraAccumulationSpecificResourceModifier(0) == 3 &&
          city.GetExtraAccumulationSpecificResourceModifier(1) == -1 &&
          owner_city.GetExtraAccumulationTerrainModifier(0) == -20 &&
          owner_city.GetExtraAccumulationTerrainModifier(1) == 50, "city and owning-city modifier indices");
    GameCore::Player::Resources player{Economic{100}, {GameCore::Definition::Resource_Consumption{true, 1, 2, 50}, iron}};
    std::vector<Int> rates;
    ResourceEffects effects{};
    effects.amount_changed = [&](Int, Kind, Int delta) { rates.push_back(delta); };
    player.IncrementAccumulatedResources({&city, 1}, effects);
    Check(rates == std::vector<Int>{1, 2, 1, 14}, "no terrain, missing owner, negative and positive modifiers");
    tile.pillaged = true;
    rates.clear();
    player.IncrementAccumulatedResources({&city, 1}, effects);
    Check(rates == std::vector<Int>{1, 2, 1, 11}, "diversity follows live improved plots each turn");
}

void Maintenance() {
    GameCore::Player::Resources player{Economic{100}, {iron}};
    player.ChangeResourceAmount(0, Kind::Owned, 8);
    player.ChangeReservedResourceAmount(0, 3);
    const BuildingResourceCost costs[]{
        {0, 5, false}, {0, 5, true, true}, {0, 0, true}, {-1, 1, true},
        {0, 3, true}, {0, 4, true}, {0, 1, true},
    };
    std::vector<Int> events;
    ResourceEffects effects{};
    effects.amount_changed = [&](Int, Kind, Int delta) { events.push_back(delta); };
    effects.consume_for_building = [&](Int id, Int paid) {
        events.push_back(paid);
        Check(player.GetResourceAccumulationPerTurn(id) == (paid == 3 ? -768 : -1280),
              "climate consumption after counter debit");
    };
    player.PayResourceMaintenanceCosts(costs, effects);
    Check(events == std::vector<Int>{-3, 3, -2, 2} && player.GetResourceAmount(0, Kind::Owned, false) == 3,
          "ordered partial payments stop at reservations");
}

}  // namespace

int main() {
    try {
        ConsumptionDefinition();
        ArchiveOwnership();
        ResourceOwner();
        RateQueries();
        Advisor();
        ResourceSources();
        MinorRates();
        Mine();
        Accounts();
        Lifecycle();
        SparseAmounts();
        Caps();
        Extraction();
        Obsolescence();
        TerrainAndDiversity();
        Maintenance();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
