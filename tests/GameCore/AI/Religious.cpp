#include "GameCore/Player/Religion/ArchiveValues.hpp"
// XP2 test 0x21738b0 Religious::GetBestCityForMissionary
// XP2 test 0x2174670 Religious::OnReligionCreated
// XP2 test 0x2174a00 Religious::OnReligiousBeliefAdded
// XP2 test 0x2174cc0 Religious::DoOffTurn
// XP2 test 0x21760c0 Religious::LogBeliefAnalyzers

#include "BehaviorTreeGame.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Simulation/Religion/Faith.hpp"

#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace GameCore;

void require(bool cond, const char* msg) {
    if (!cond) throw std::runtime_error(msg);
}

struct StubFoundingEffects final : Simulation::Religion::FoundingEffects {
    int pantheonsFounded = 0;
    Simulation::Religion::Id lastPantheonBelief = Simulation::Religion::none;
    bool CanTrain(std::uint32_t, Simulation::Religion::Id) override { return false; }
    bool CanConstruct(std::uint32_t, Simulation::Religion::Id) override { return false; }
    std::int32_t PurchaseCost(std::uint32_t, Simulation::Religion::FaithItem, Simulation::Religion::Id, Simulation::Religion::Id) override { return 0; }
    void NotifyPurchase(Simulation::Religion::Id, Simulation::Religion::FaithItem, Simulation::Religion::Id) override {}
    void Notify(Simulation::Religion::Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Simulation::Religion::Id, Simulation::Religion::Q8, Simulation::Religion::Q8) override {}
    void BalanceSignal(Simulation::Religion::Id, Simulation::Religion::Q8) override {}
    void Report(Simulation::Religion::Id, Simulation::Religion::FaithReport) override {}
    void BeliefAdded(Simulation::Religion::Id, Simulation::Religion::Id, Simulation::Religion::Id) override {}
    void CityPantheonChanged(GameCore::City::Religion&, Simulation::Religion::Id, Simulation::Religion::Id) override {}
    void ReportPantheon(Simulation::Religion::Id, Simulation::Religion::Id) override {}
    void PantheonFounded(Simulation::Religion::Id, Simulation::Religion::Id belief) override {
        ++pantheonsFounded;
        lastPantheonBelief = belief;
    }
    void ReportOperation(Simulation::PlayerOperations::Id, Simulation::PlayerOperations::Hash) override {}
    void UpdateEndTurnBlockingState(Simulation::PlayerOperations::Id) override {}
    void ReportHolyCity(const GameCore::City::Religion&) override {}
    void ReportFounding(Simulation::Religion::Id, Simulation::Religion::Id) override {}
    void ReligionFounded(Simulation::Religion::Id, Simulation::Religion::Id) override {}
    void ReportBelief(Simulation::Religion::Id, Simulation::Religion::Id) override {}
    void FoundedReligionAIEvent(Simulation::Religion::Id) override {}
    void BeliefEarned(Simulation::Religion::Id) override {}
    void ReportBeliefsEarned(Simulation::Religion::Id) override {}
    void FounderActivated(GameCore::Unit::Instance&, Simulation::Religion::Id) override {}
    void FounderChosen(Simulation::Religion::Id) override {}
};

struct StubPlayerOpEffects final : Simulation::PlayerOperations::Effects {
    int reported = 0;
    void ReportOperation(Simulation::PlayerOperations::Id, Simulation::PlayerOperations::Hash) override { ++reported; }
    void UpdateEndTurnBlockingState(Simulation::PlayerOperations::Id) override {}
};

struct RecordingContract final : AI::Control::Contract {
    int tag = 0;
    bool valid = true;
    std::vector<std::string>* log = nullptr;

    bool Validate(const AI::Religious&) const override {
        if (log) log->push_back("V" + std::to_string(tag));
        return valid;
    }
    bool Update(const AI::Religious&) override {
        if (log) log->push_back("U" + std::to_string(tag));
        return true;
    }
    bool Execute(AI::Religious&) override {
        if (log) log->push_back("E" + std::to_string(tag));
        return true;
    }
};

void populateStockYields(Definition::Repository& repo) {
    auto& yields = const_cast<Definition::YieldCollection&>(repo.GetYieldDefinitions());
    const char* names[] = {
        "YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD",
        "YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH"
    };
    for (unsigned i = 0; i < 6; ++i) {
        auto y = std::make_unique<Definition::Yield>();
        y->SetCollectionIndex(i);
        y->SetYieldType(names[i]);
        y->m_YieldTypeHash = Utilities::MakeHash(names[i]);
        yields.push_back(std::move(y));
    }
}

void testChoosePantheonBelief() {
    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto& repo = *context.context.m_pkDefinitions;
    populateStockYields(repo);

    Definition::BeliefClass pantheonClass;
    pantheonClass.SetCollectionIndex(0);
    Definition::BeliefClass founderClass;
    founderClass.SetCollectionIndex(1);

    auto& beliefs = const_cast<Definition::BeliefCollection&>(repo.GetBeliefDefinitions());
    for (unsigned i = 0; i < 4; ++i) {
        auto b = std::make_unique<Definition::Belief>();
        b->SetCollectionIndex(i);
        b->SetBeliefClassTypeReference(i == 0 ? &founderClass : &pantheonClass);
        beliefs.push_back(std::move(b));
    }

    auto& player = context.game.players[1];
    player.id = 1;
    player.game = &context.game;
    context.processor.players[1].valid = true;

    AI::Religious ai;
    ai.Initialize(&player);
    auto& rows = ai.beliefAnalyzers();
    require(rows.size() == 4, "belief analyzers match catalog count");

    rows[0].setBonus(FixedPoint{100}); // Non-pantheon: must be ignored
    rows[1].setTaken(true);
    rows[1].setBonus(FixedPoint{50});  // Taken pantheon: must be ignored
    rows[2].setBonus(FixedPoint{-5});  // First untaken pantheon: picked even though negative
    rows[3].setBonus(FixedPoint{-5});  // Tie: strict > preserves belief 2

    require(ai.ChoosePantheonBelief() == BeliefTypes{2},
            "ChoosePantheonBelief picks first untaken pantheon even with negative bonus and breaks ties by earlier index");

    rows[3].setBonus(FixedPoint{2});
    require(ai.ChoosePantheonBelief() == BeliefTypes{3},
            "ChoosePantheonBelief updates on strictly higher bonus");

    rows[2].setTaken(true);
    rows[3].setTaken(true);
    require(ai.ChoosePantheonBelief() == BeliefTypes{-1},
            "ChoosePantheonBelief returns -1 when no untaken pantheon belief exists");
}

void testUnitRequestContractAndPurchases() {
    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto& repo = *context.context.m_pkDefinitions;
    populateStockYields(repo);

    constexpr unsigned faithHash = 0x7f0f8e76u;
    constexpr unsigned goldHash = 0xb761634au;

    auto& unitDefs = const_cast<Definition::UnitCollection&>(repo.GetUnitDefinitions());
    auto addUnit = [&](unsigned idx, unsigned purchaseHash, int combat, int relStr, int buildCharges, bool trade) {
        auto u = std::make_unique<Definition::Unit>();
        u->SetCollectionIndex(idx);
        u->m_PurchaseYieldHash = purchaseHash;
        u->SetCombat(combat);
        u->SetReligiousStrength(relStr);
        u->m_BuildCharges = buildCharges;
        u->m_MakeTradeRoute = trade;
        u->SetCost(100);
        unitDefs.push_back(std::move(u));
    };
    addUnit(0, faithHash, 0, 100, 0, false); // Missionary (faith purchase, non-combat, religious)
    addUnit(1, goldHash, 0, 0, 3, false);    // Builder (build charges -> rejected by Validate)
    addUnit(2, goldHash, 0, 0, 0, true);     // Trader (trade route -> rejected by Validate)
    addUnit(3, goldHash, 25, 0, 0, false);   // Swordsman (combat, gold unless faith-enabled)

    auto& bldgDefs = const_cast<Definition::BuildingCollection&>(repo.GetBuildingDefinitions());
    auto addBuilding = [&](unsigned idx, unsigned purchaseHash) {
        auto b = std::make_unique<Definition::Building>();
        b->SetCollectionIndex(idx);
        b->m_PurchaseYieldHash = purchaseHash;
        b->SetCost(80);
        bldgDefs.push_back(std::move(b));
    };
    addBuilding(0, faithHash); // Worship building (faith purchase)
    addBuilding(1, goldHash);  // Granary (gold unless faith-enabled)

    AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    Simulation::Test::ConstructionFixture cf;
    cf.game.grants = &cf.grants;
    auto& grantPlayer = cf.grants.State(1);
    grantPlayer.religion.id = 1;

    auto& player = cf.game.players[1];
    player.id = 1;
    player.game = &cf.game;
    cf.processor.players[1].valid = true;
    cf.config.slots[1].SetAsAI();
    cf.config.slots[1].level = Simulation::Initialization::major;
    cf.game.lists.majors = {1};
    cf.processor.players[1].active = true;

    Simulation::CityTransfer::World transferWorld{cf.cities};
    Simulation::CityTransfer::Player transferPlayer{transferWorld, 1};
    Simulation::CityTransfer::Roster roster{transferPlayer};
    player.roster = &roster;

    auto& cityA = cf.cities.players[1].cities.try_emplace(
        10u, Simulation::WorkerCityID{1, 10u}, grantPlayer.religion).first->second;
    cityA.identity.location = {1, 1};
    cityA.EditReligion().majority = Simulation::Religion::none;
    cityA.EditGold().unit_faith.resize(4);
    cityA.EditGold().building_faith.resize(2);

    auto& cityB = cf.cities.players[1].cities.try_emplace(
        20u, Simulation::WorkerCityID{1, 20u}, grantPlayer.religion).first->second;
    cityB.identity.location = {3, 1};
    cityB.EditReligion().majority = 1;
    cityB.EditGold().unit_faith.resize(4);
    cityB.EditGold().building_faith.resize(2);

    std::array<Simulation::TrainingDefinition, 4> trainDefs{};
    for (int i = 0; i < 4; ++i) {
        trainDefs[static_cast<std::size_t>(i)].cost = 100;
        trainDefs[static_cast<std::size_t>(i)].stackable = true;
        trainDefs[static_cast<std::size_t>(i)].combat = i == 3 ? 25 : 0;
        trainDefs[static_cast<std::size_t>(i)].religious_strength = i == 0 ? 100 : 0;
    }
    Simulation::PlayerUnitProduction playerUnitProd;
    playerUnitProd.entries.resize(4);
    for (auto& e : playerUnitProd.entries) e.cost = 100;

    std::vector<Unit::Instance> spawnedUnits;
    spawnedUnits.reserve(16);
    int lastFormation = -1;
    std::uint32_t lastSpawnCity = 0;

    auto makeUnitTraining = [&](Simulation::City& sc, std::uint32_t cid) {
        Simulation::UnitTraining ut{.definitions = trainDefs, .player = playerUnitProd, .city = &sc};
        ut.create_unit = [&, cid](std::int32_t unitType, std::int32_t formation) -> std::optional<std::uint32_t> {
            lastFormation = formation;
            lastSpawnCity = cid;
            Unit::Instance u;
            u.owner = 1;
            u.type = unitType;
            u.id = static_cast<std::uint32_t>(100 + spawnedUnits.size());
            spawnedUnits.push_back(u);
            player.GetSignals().unit_created.Emit(&spawnedUnits.back());
            return spawnedUnits.back().id;
        };
        return ut;
    };
    auto utA = makeUnitTraining(cityA.city, 10u);
    auto utB = makeUnitTraining(cityB.city, 20u);
    utA.city_religion = &cityA.GetReligion();
    utB.city_religion = &cityB.GetReligion();

    GameCore::City::Buildings ownedA, ownedB;
    ownedA.entries.resize(2);
    ownedB.entries.resize(2);
    Simulation::BuildingStats statsA, statsB;
    statsA.counts.resize(2);
    statsB.counts.resize(2);
    Simulation::BuildingWork workA, workB;
    workA.center = cf.map.GetPlotIndex({1, 1});
    workB.center = cf.map.GetPlotIndex({3, 1});
    Simulation::BuildingCompletion compA{ownedA, 10u, &statsA, 1};
    Simulation::BuildingCompletion compB{ownedB, 20u, &statsB, 1};
    compA.work = &workA;
    compB.work = &workB;

    std::array<Simulation::BuildingDefinition, 2> buildDefsA{}, buildDefsB{};
    for (int i = 0; i < 2; ++i) {
        buildDefsA[static_cast<std::size_t>(i)].rules.cost = 80;
        buildDefsA[static_cast<std::size_t>(i)].completion = &compA;
        buildDefsB[static_cast<std::size_t>(i)].rules.cost = 80;
        buildDefsB[static_cast<std::size_t>(i)].completion = &compB;
    }
    Simulation::BuildingProduction bpA{.definitions = buildDefsA};
    Simulation::BuildingProduction bpB{.definitions = buildDefsB};

    cityA.queue.Reset({2, 4, 0, 0, 0});
    cityB.queue.Reset({2, 4, 0, 0, 0});
    cityA.queue.effects.units = &utA;
    cityB.queue.effects.units = &utB;
    cityA.queue.effects.buildings = &bpA;
    cityB.queue.effects.buildings = &bpB;

    cf.faith.players[1].faith_q8 = 2000 * 256;
    const std::array<Simulation::Religion::FaithCity, 2> faithCities{{{10u}, {20u}}};
    Simulation::Religion::FaithInputs faithInputs{.world = cf.faith, .cities = faithCities};

    Simulation::CityPurchase purchaseA{
        .queue = cityA.queue, .city = 10u, .treasury = grantPlayer.treasury, .owner = grantPlayer.religion,
        .faith = faithInputs, .faith_effects = cf, .center = cf.map.GetPlotIndex({1, 1}),
    };
    Simulation::CityPurchase purchaseB{
        .queue = cityB.queue, .city = 20u, .treasury = grantPlayer.treasury, .owner = grantPlayer.religion,
        .faith = faithInputs, .faith_effects = cf, .majority_religion = 1, .center = cf.map.GetPlotIndex({3, 1}),
    };
    purchaseA.units_at = [](std::int32_t, std::int32_t) { return std::span<const std::int32_t>{}; };
    purchaseB.units_at = [](std::int32_t, std::int32_t) { return std::span<const std::int32_t>{}; };
    purchaseA.blocks_placement = [](std::int32_t, std::int32_t) { return false; };
    purchaseB.blocks_placement = [](std::int32_t, std::int32_t) { return false; };

    AI::CityManager cityMgr{roster};
    auto& buildA = cityMgr.allocateBuild();
    auto& buildB = cityMgr.allocateBuild();
    buildA.BindCity(cityA);
    buildB.BindCity(cityB);
    buildA.purchase = &purchaseA;
    buildB.purchase = &purchaseB;
    buildA.setThreatState(AI::Control::ControlPriority{1}, true);   // City A under threat
    buildB.setThreatState(AI::Control::ControlPriority{-1}, false); // City B safe
    cityA.SetCityBuildAI(&buildA);
    cityB.SetCityBuildAI(&buildB);

    AI::Control::Manager control;
    control.owner = &player;
    control.initialized = true;
    AI::Control::Callbacks cb;
    auto* controller = control.CreateController(&cb);
    const unsigned ownerCtrlId = controller->GetID();
    player.ai_control = &control;
    context.game.players[1].ai_control = &control;

    AI::Religious ai;
    ai.Initialize(&player);
    AI::GrandStrategic grandStrategic;
    grandStrategic.Initialize(&player);
    grandStrategic.unitPriorityBoosts().assign(unitDefs.GetCount(), 0);
    AI::Military military;
    military.AllowUnitConstruction(true);
    player.grand_strategic_ai = &grandStrategic;
    player.military_ai = &military;
    context.game.players[1].id = 1;
    context.game.players[1].game = &cf.game;
    context.game.players[1].roster = &roster;
    context.game.players[1].grand_strategic_ai = &grandStrategic;
    context.game.players[1].military_ai = &military;
    auto& factory = global.GetControlFactory();

    // --- Validate(Religious&) tests ---
    auto makeUnitContract = [&](UnitTypes u, unsigned reqCity = UINT32_MAX, bool keepCtrl = false) {
        auto h = factory.CreateContract(AI::Control::ContractType::CreateUnit);
        return h.As<AI::Control::UnitRequestContract>()->Initialize(
            u, player, ownerCtrlId, AI::Control::ControlPriority{2}, 50, reqCity, keepCtrl);
    };
    auto makeBuildingContract = [&](BuildingTypes b, unsigned reqCity = UINT32_MAX) {
        auto h = factory.CreateContract(AI::Control::ContractType::CreateUnit);
        return h.As<AI::Control::UnitRequestContract>()->Initialize(
            b, PlotCoord{0, 0}, player, ownerCtrlId, AI::Control::ControlPriority{2}, 50, reqCity);
    };
    auto makeDistrictContract = [&]() {
        auto h = factory.CreateContract(AI::Control::ContractType::CreateUnit);
        return h.As<AI::Control::UnitRequestContract>()->Initialize(
            DistrictTypes{0}, PlotCoord{0, 0}, player, ownerCtrlId, AI::Control::ControlPriority{2}, 50, UINT32_MAX);
    };

    require(makeUnitContract(UnitTypes{0})->Validate(ai), "faith-purchase unit validates immediately");
    cityA.EditGold().SetUnitFaithPurchaseEnabled(1, true);
    cityA.EditGold().SetUnitFaithPurchaseEnabled(2, true);
    require(!makeUnitContract(UnitTypes{1})->Validate(ai), "builder rejected even when city enables faith purchase");
    require(!makeUnitContract(UnitTypes{2})->Validate(ai), "trader rejected even when city enables faith purchase");
    require(!makeUnitContract(UnitTypes{3})->Validate(ai), "gold combat unit rejected without city faith enable");
    cityB.EditGold().SetUnitFaithPurchaseEnabled(3, true);
    require(makeUnitContract(UnitTypes{3})->Validate(ai), "gold combat unit validated when any city enables faith purchase");
    require(makeBuildingContract(BuildingTypes{0})->Validate(ai), "faith-purchase building validates immediately");
    require(!makeBuildingContract(BuildingTypes{1})->Validate(ai), "gold building rejected without city faith enable");
    cityB.EditGold().SetBuildingFaithPurchaseEnabled(1, true);
    require(makeBuildingContract(BuildingTypes{1})->Validate(ai), "gold building validated when city enables faith purchase");
    require(!makeDistrictContract()->Validate(ai), "district contract rejected by religious AI");

    // --- TryPurchaseUnit tests ---
    require(!ai.TryPurchaseUnit(nullptr, UnitTypes{0}, MilitaryFormationTypes{2}),
            "religious unit rejected when favored religion is -1 and city does not force faith enable");
    ai.SetFavoredReligion(ReligionTypes{1});
    // City A is under threat & has no majority religion -> falls through to City B (safe, majority 1)
    require(ai.TryPurchaseUnit(nullptr, UnitTypes{0}, MilitaryFormationTypes{2}),
            "religious unit bought in safe city matching favored religion");
    require(lastSpawnCity == 20u && lastFormation == 0,
            "skipped threatened city for non-combat unit and forced formation to 0");
    // Combat unit IS allowed in threatened city A when faith-enabled
    cityA.EditGold().SetUnitFaithPurchaseEnabled(3, true);
    require(ai.TryPurchaseUnit(&cityA, UnitTypes{3}, MilitaryFormationTypes{1}),
            "combat unit allowed in threatened city");
    require(lastSpawnCity == 10u && lastFormation == 0,
            "specific city honoured and formation still forced to 0");

    // --- TryPurchaseBuilding tests ---
    require(!ai.TryPurchaseBuilding(&cityA, BuildingTypes{0}),
            "building purchase rejected in city without majority religion");
    require(ai.TryPurchaseBuilding(nullptr, BuildingTypes{0}),
            "building purchase skips city without majority and succeeds in city B");

    // --- UnitRequestContract::Execute(Religious&) tests ---
    auto failedUnit = makeUnitContract(UnitTypes{0}, 10u, true);
    failedUnit->SetStatus(Simulation::AICities::Progress::CP_ACCEPTED);
    const auto before = cf.faith.players[1].faith_q8;
    require(!failedUnit->Execute(ai) && player.GetSignals().unit_created.Empty() &&
            failedUnit->GetProgress() == Simulation::AICities::Progress::CP_ACCEPTED &&
            cf.faith.players[1].faith_q8 == before,
            "a failed unit purchase releases its listener without spending faith or completing");
    auto cUnit = makeUnitContract(UnitTypes{0}, UINT32_MAX, true);
    cUnit->SetStatus(Simulation::AICities::Progress::CP_ACCEPTED);
    require(cUnit->Execute(ai) && player.GetSignals().unit_created.Empty() &&
            cf.faith.players[1].faith_q8 < before,
            "Execute purchases the unit with faith and releases its listener");
    require(cUnit->GetProgress() == Simulation::AICities::Progress::CP_COMPLETED,
            "Execute(Religious&) marks unit contract completed");
    require(spawnedUnits.back().GetAiController() == ownerCtrlId,
            "unit_created lambda (0x200d560) transfers unit controller when keepControl is true");

    // Verify unsubscribed: another unit_created signal must not get ownerCtrlId
    Unit::Instance extra;
    extra.owner = 1;
    extra.type = 0;
    extra.id = 999;
    player.GetSignals().unit_created.Emit(&extra);
    require(extra.GetAiController() == UINT32_MAX, "unit_created handle unsubscribed after Execute");

    // Failure case: required city without majority religion for building
    auto cBuildFail = makeBuildingContract(BuildingTypes{0}, 10u);
    cBuildFail->SetStatus(Simulation::AICities::Progress::CP_ACCEPTED);
    require(!cBuildFail->Execute(ai) &&
            cBuildFail->GetProgress() == Simulation::AICities::Progress::CP_ACCEPTED,
            "Execute(Religious&) returns false and preserves status on failed building purchase");

    // Success case: building purchase in city 20 (building 1 enabled by faith)
    auto cBuildOk = makeBuildingContract(BuildingTypes{1}, 20u);
    cBuildOk->SetStatus(Simulation::AICities::Progress::CP_ACCEPTED);
    require(cBuildOk->Execute(ai) &&
            cBuildOk->GetProgress() == Simulation::AICities::Progress::CP_COMPLETED,
            "Execute(Religious&) completes building contract");

    // District contract always fails Execute
    require(!makeDistrictContract()->Execute(ai), "district contract fails Execute(Religious&)");

    // Install the hero mapping after testing ordinary purchases of this unit.
    {
        auto hero = std::make_unique<Definition::HeroClass>();
        hero->SetCollectionIndex(0);
        hero->SetUnitReference(unitDefs.At(3));
        auto& classes = const_cast<Definition::HeroClassCollection&>(repo.GetHeroClassDefinitions());
        classes.push_back(std::move(hero));
        auto heroes = Game::HeroesManager::CreateComponent(transferWorld.pressure);
        auto& claims = heroes->claimants;
        claims.push_back(2);
        active.components.heroes_index = active.components.GetComponentCount();
        active.components.AddComponent(std::move(heroes), "HeroesManager");

        cf.config.slots[1].level = Simulation::Religion::minor_level;
        AI::Religious minor;
        minor.Initialize(&player);
        auto& signals = player.GetSignals();
        require(!signals.needs_unit_efficiency.Dispatch(UnitTypes{3}), "foreign hero claim");
        claims[0] = 1;
        require(signals.needs_unit_efficiency.Dispatch(UnitTypes{3}) &&
                !signals.needs_unit_efficiency.Dispatch(UnitTypes{0}), "only the owner's claimed hero qualifies");
        auto rejected = makeDistrictContract();
        auto accepted = makeUnitContract(UnitTypes{0});
        require(!signals.received_new_contract.Dispatch(rejected) && minor.managedContracts().empty(),
                "invalid contract leaves no subscription");
        require(signals.received_new_contract.Dispatch(accepted) && minor.managedContracts().size() == 1 &&
                minor.managedContracts().front().get() == accepted.get(), "accepted contract retains the same request");
        accepted.Release();
        require(minor.managedContracts().front().get(), "managed handle retains ownership");
        minor.Uninitialize();
        cf.config.slots[1].level = Simulation::Initialization::major;
    }
}

void testCalculateMissionaryMoves() {
    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    populateStockYields(*context.context.m_pkDefinitions);

    Simulation::Test::ConstructionFixture cf;
    cf.game.grants = &cf.grants;
    auto& grantPlayer = cf.grants.State(1);
    grantPlayer.religion.id = 1;

    auto& player = cf.game.players[1];
    player.id = 1;
    player.game = &cf.game;
    cf.processor.players[1].valid = true;

    Simulation::CityTransfer::World transferWorld{cf.cities};
    Simulation::CityTransfer::Player transferPlayer{transferWorld, 1};
    Simulation::CityTransfer::Roster roster{transferPlayer};
    player.roster = &roster;

    auto addUnit = [&](std::uint32_t id, PlotCoord loc, int relStr, int actionCharges, bool noForeign, bool cannotAttack) {
        auto* u = grantPlayer.CreateAt(id);
        u->owner = 1;
        u->id = id;
        u->action_charges = actionCharges;
        u->EditReligion().SetNoForeignSpread(noForeign);
        u->EditCombatModifiers().cannot_attack = cannotAttack;
        u->operations.location = loc;
        auto& mv = grantPlayer.movement.units[id];
        mv.religious_strength = relStr;
        u->roster = &cf.grants;
    };

    addUnit(10, {1, 1}, 100, 0, false, false); // Standard religious spreader
    addUnit(20, {1, 1}, 100, 0, true, false);  // No foreign spread -> own city only
    addUnit(30, {1, 1}, 0, 2, false, false);   // Action-charge unit -> foreign city only
    addUnit(40, {1, 1}, 0, 0, false, false);   // Zero strength & zero charges -> excluded

    AI::Religious ai;
    ai.Initialize(&player);
    auto& cities = ai.conversionInfo();

    AI::CityReligionAnalysis ownCity;
    ownCity.CityId = Player::CityID{PlayerTypes{1}, 1u};
    ownCity.Location = {2, 1};
    ownCity.ReachableLocation = {2, 1};
    ownCity.ConversionScore = FixedPoint{50};
    ownCity.StrengthNeededForMajority = FixedPoint{100};
    cities.push_back(ownCity);

    AI::CityReligionAnalysis foreignCity;
    foreignCity.CityId = Player::CityID{PlayerTypes{2}, 2u};
    foreignCity.Location = {3, 1};
    foreignCity.ReachableLocation = {3, 1};
    foreignCity.ConversionScore = FixedPoint{80};
    foreignCity.StrengthNeededForMajority = FixedPoint{40}; // capacity clamped up to 100
    cities.push_back(foreignCity);

    ai.CalculateMissionaryMoves();

    const auto hasId = [](const auto& vec, unsigned id) {
        return std::find(vec.begin(), vec.end(), id) != vec.end();
    };
    require(hasId(cities[0].AssignedUnits, 20u), "noForeignSpread unit assigned to own city");
    require(!hasId(cities[1].AssignedUnits, 20u), "noForeignSpread unit never assigned to foreign city");
    require(hasId(cities[1].AssignedUnits, 10u), "religious spreader assigned to higher-value foreign city");
    require(hasId(cities[1].AssignedUnits, 30u), "action-charge unit assigned to foreign city");
    require(!hasId(cities[0].AssignedUnits, 30u), "action-charge unit never assigned to own city");
    require(!hasId(cities[0].AssignedUnits, 40u) && !hasId(cities[1].AssignedUnits, 40u),
            "non-religious zero-charge unit excluded from GAP");
    require(cities[0].CommittedConversionScore == FixedPoint{100} &&
            cities[1].CommittedConversionScore == FixedPoint{100},
            "CommittedConversionScore reflects assigned religious strengths");

    cities.clear();
    ownCity.StrengthNeededForMajority = FixedPoint{50};
    cities.push_back(ownCity);
    ai.CalculateMissionaryMoves();
    require(cities[0].AssignedUnits.size() == 1 && cities[0].AssignedUnits[0] == 10u &&
            cities[0].CommittedConversionScore == FixedPoint{100},
            "equal profits keep the first unit when capacity only fits one");
}

void testPurchaseGreatPeople() {
    Simulation::Test::DefinitionContext context;
    context.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto& repo = *context.context.m_pkDefinitions;
    populateStockYields(repo);

    auto& gpClasses = const_cast<Definition::GreatPersonClassCollection&>(repo.GetGreatPersonClassDefinitions());
    for (unsigned c = 0; c < 3; ++c) {
        auto def = std::make_unique<Definition::GreatPersonClass>();
        def->SetCollectionIndex(c);
        gpClasses.push_back(std::move(def));
    }

    AI::GlobalAi global;
    Simulation::Test::ConstructionFixture cf;
    Simulation::Test::BehaviorTreeGame active(&global);
    cf.game.grants = &cf.grants;
    cf.game.components = &active.components;
    auto& grantPlayer = cf.grants.State(1);
    grantPlayer.religion.id = 1;

    cf.grants.types.resize(1);
    cf.grants.types[0].domain = 2;
    cf.grants.plot = [](const Unit::Instance&, const Map::IInstance::Plot&) {
        return Simulation::Initialization::PlacementPlot{};
    };

    auto gp = std::make_unique<Game::GreatPeople>();
    gp->has_game = true;
    gp->eras.push_back({0, 100});
    for (int c = 0; c < 3; ++c) {
        Simulation::GreatPeople::PersonClass pc;
        pc.available_in_timeline = true;
        pc.has_unit = true;
        pc.unit = 0;
        pc.district = 0;
        gp->classes.push_back(pc);
        gp->individuals.push_back({c, 0, 1, false, {}});
    }
    gp->present = {
        {.person_class = 0, .player = -1, .individual = 0, .era = 0, .cost = 50, .turn = -1}, // Cheapest, 0 activation plots -> skipped
        {.person_class = 1, .player = -1, .individual = 1, .era = 0, .cost = 80, .turn = -1}, // Has activation plots
        {.person_class = 2, .player = -1, .individual = 2, .era = 0, .cost = 60, .turn = -1}, // Cheaper than 1 & valid -> chosen
    };

    auto* gpPtr = gp.get();
    active.components.great_people_index = active.components.GetComponentCount();
    active.components.AddComponent(std::move(gp), "GreatPeople");

    Game::Eras eras{cf.game, *gpPtr, nullptr};
    Simulation::GreatPeople::GreatGrants gpGrants{cf.grants, eras, cf.defs};
    gpPtr->grants = &gpGrants;

    Simulation::GreatPeople::Player gpOwner;
    gpOwner.id = 1;
    gpOwner.alive = true;
    gpOwner.can_earn_great_people = true;
    gpOwner.human = false;
    gpOwner.has_spawn_location = [](Simulation::GreatPeople::Int) { return true; };

    Player::GreatPeoplePoints points(*gpPtr, &gpOwner);
    Player::Influence influence;
    Player::Resources resources{std::span<const Definition::Resource>{}};
    Simulation::PlayerUpkeep upkeep{
        cf.techs, grantPlayer.techs, grantPlayer.treasury,
        cf.culture, grantPlayer.culture, influence, resources,
    };
    Simulation::Religion::FaithInputs faithInputs{cf.faith};
    upkeep.faith.emplace(Simulation::FaithUpkeep{grantPlayer.religion, cf.religions, faithInputs, cf});
    upkeep.great_people.emplace(Simulation::GreatPeopleUpkeep{points, {0, 1, 2, 3, 4, 5}});

    auto& player = cf.game.players[1];
    player.id = 1;
    player.game = &cf.game;
    player.upkeep = &upkeep;
    player.capital = Simulation::PlotCoord{5, 6};
    cf.processor.players[1].valid = true;
    cf.config.slots[1].SetAsAI();
    cf.config.slots[1].level = Simulation::Initialization::major;
    cf.game.allocation = cf.game.lists.ever_alive = {1};
    Map::Player::Visibility::Manager sight(cf.game);
    sight.Initialize(16, 12, true, false);
    cf.game.visibility = &sight;
    sight.EditVisibility(1).SetGroupRevealed(Simulation::Visibility::combined, 0, true);

    Simulation::Relics::Rules relicRules;
    Simulation::Relics::Culture relicCulture{cf.gameplay, relicRules};
    Simulation::GreatPeople::GreatActivation activation{*gpPtr, cf.cities, relicCulture};
    activation.actions.resize(3);
    activation.actions[0].owned = true; // Player 1 owns no plots -> 0 activation plots for person 0
    XP2::Unit::Commands::Manager unitCmds;
    unitCmds.worlds.great_people = &activation;
    cf.game.commands = &unitCmds;

    Player::Operations::Manager opRegistry;
    opRegistry.Initialize();
    StubPlayerOpEffects opEffects;
    Simulation::PlayerOperations::Manager opMgr{
        .registry = opRegistry, .effects = opEffects, .player = 1,
        .turn_active = true, .strategic_commands = true, .human = false, .paused = false,
        .people = gpPtr, .points = &points,
    };
    Simulation::Messages::Manager messages;
    messages.Initialize();
    messages.BindPlayerOperations([&](Simulation::Messages::Id id) -> const Simulation::PlayerOperations::Manager* {
        return id == 1 ? &opMgr : nullptr;
    });
    cf.game.messages = &messages;

    const int cost2 = gpPtr->GetPatronizeCost(points, 2, 5);
    require(cost2 > 0, "valid faith patronize cost");

    AI::Religious ai;
    ai.Initialize(&player);

    // Human player skipped even with huge faith
    cf.config.slots[1].SetAsHuman();
    cf.faith.players[1].faith_q8 = (cost2 + 500) * 256;
    ai.PurchaseGreatPeople();
    require(gpPtr->past.timeline.empty(), "human player skipped by PurchaseGreatPeople");

    // AI with faith == exact cost (NOT strictly greater) -> skipped
    cf.config.slots[1].SetAsAI();
    cf.faith.players[1].faith_q8 = cost2 * 256;
    ai.PurchaseGreatPeople();
    require(gpPtr->past.timeline.empty(), "strict balance > cost prevents purchase at exact cost");

    // AI with faith == cost2 + 1 -> skips person 0 (no activation plots), chooses person 2 over person 1
    cf.faith.players[1].faith_q8 = (cost2 + 1) * 256;
    ai.PurchaseGreatPeople();
    require(gpPtr->past.timeline.size() == 1 && gpPtr->past.timeline[0].individual == 2,
            "PurchaseGreatPeople skips unactivatable person 0 and buys cheapest valid person 2");
    require(cf.faith.players[1].faith_q8 == 256, "PurchaseGreatPeople deducts patronize cost");
    cf.game.visibility = nullptr;
    gpPtr->grants = nullptr;
}

void testDoTurnActivateAndDoTurn() {
    Simulation::Test::ConstructionFixture cf;
    Simulation::Test::DefinitionContext context{cf.game};
    context.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto& repo = *context.context.m_pkDefinitions;
    populateStockYields(repo);

    Definition::BeliefClass pantheonClass;
    pantheonClass.SetCollectionIndex(0);
    auto& beliefs = const_cast<Definition::BeliefCollection&>(repo.GetBeliefDefinitions());
    {
        auto b = std::make_unique<Definition::Belief>();
        b->SetCollectionIndex(0);
        b->SetBeliefClassTypeReference(&pantheonClass);
        beliefs.push_back(std::move(b));
    }

    auto& pseudos = const_cast<Definition::PseudoYieldCollection&>(repo.GetPseudoYieldDefinitions());
    auto pyRel = std::make_unique<Definition::PseudoYield>();
    pyRel->SetCollectionIndex(0);
    pyRel->SetPseudoYieldType("PSEUDOYIELD_UNIT_RELIGIOUS");
    auto* pyRelPtr = pyRel.get();
    pseudos.push_back(std::move(pyRel));

    auto& unitDefs = const_cast<Definition::UnitCollection&>(repo.GetUnitDefinitions());
    {
        auto u0 = std::make_unique<Definition::Unit>();
        u0->SetCollectionIndex(0);
        u0->SetCost(100);
        u0->SetPseudoYieldReference(pyRelPtr);
        unitDefs.push_back(std::move(u0));

        auto u1 = std::make_unique<Definition::Unit>();
        u1->SetCollectionIndex(1);
        u1->SetCost(120);
        unitDefs.push_back(std::move(u1));
    }

    AI::GlobalAi global;
    global.indices.pseudo_yields.PSEUDOYIELD_UNIT_RELIGIOUS = PseudoYieldTypes{0};
    Simulation::Test::BehaviorTreeGame active(&global);
    cf.game.grants = &cf.grants;
    cf.game.components = &active.components;

    auto gameRel = Game::Religion::CreateComponent(cf.map, cf, cf.faith);
    auto* gameRelPtr = gameRel.get();
    const std::uint32_t beliefHashes[]{Utilities::MakeHash("BELIEF_TEST_PANTHEON")};
    gameRelPtr->beliefs.hashes = beliefHashes;
    active.components.religion_index = active.components.GetComponentCount();
    active.components.AddComponent(std::move(gameRel), "GameReligion");

    // 3 ever-alive majors -> ceil(3 * 2 / 3) = 2 cities threshold for Mvemba fallback
    for (int pid : {1, 2, 3}) {
        auto& p = cf.game.players[pid];
        p.id = pid;
        p.game = &cf.game;
        p.ever_alive = true;
        cf.processor.players[pid].valid = true;
        cf.config.slots[pid].SetAsAI();
        cf.config.slots[pid].level = Simulation::Initialization::major;
    }
    cf.game.lists.majors = cf.game.lists.ever_majors = {1, 2, 3};

    // Context::Globals::GetPlayer reads context.game.players, so mirror players 2 & 3 there for founder lookup
    auto& g1 = cf.grants.State(1);
    auto& g2 = cf.grants.State(2);
    auto& g3 = cf.grants.State(3);
    g1.religion.SetFounderBeliefOfMajorityReligion(true);

    Simulation::CityTransfer::World transferWorld{cf.cities};
    Simulation::CityTransfer::Player tp1{transferWorld, 1}, tp2{transferWorld, 2}, tp3{transferWorld, 3};
    Simulation::CityTransfer::Roster r1{tp1}, r2{tp2}, r3{tp3};
    cf.game.players[1].roster = &r1;
    cf.game.players[2].roster = &r2;
    cf.game.players[3].roster = &r3;

    // Player 2 founded religion 1 (1 city); Player 3 founded religion 2 (2 cities >= threshold 2)
    Simulation::City sc1{1, 2}, sc2{2, 3}, sc3{3, 3};
    Simulation::Religion::CityView cv1{sc1, g2.religion, {1, 1}}, cv2{sc2, g3.religion, {2, 1}}, cv3{sc3, g3.religion, {3, 1}};
    City::Religion cr1{&cv1}, cr2{&cv2}, cr3{&cv3};
    cr1.majority = 1;
    cr2.majority = 2;
    cr3.majority = 2;
    City::Religion* allCities[]{&cr1, &cr2, &cr3};
    gameRelPtr->alive_cities = gameRelPtr->ever_alive_cities = allCities;
    gameRelPtr->religions.Edit().push_back({1, 2, {1, 1}, true});
    gameRelPtr->religions.Edit().push_back({2, 3, {2, 1}, true});

    Player::Operations::Manager opRegistry;
    opRegistry.Initialize();
    StubPlayerOpEffects opEffects;
    StubFoundingEffects foundingEffects;
    Simulation::PlayerOperations::Manager opMgr{
        .registry = opRegistry, .effects = opEffects, .player = 1,
        .turn_active = true, .strategic_commands = true, .human = false, .paused = false,
        .faith = Simulation::PlayerOperations::Religion{*gameRelPtr, cf.faith, g1.religion, foundingEffects, 0},
    };
    Simulation::Messages::Manager messages;
    messages.Initialize();
    messages.BindPlayerOperations([&](Simulation::Messages::Id id) -> const Simulation::PlayerOperations::Manager* {
        return id == 1 ? &opMgr : nullptr;
    });
    cf.game.messages = &messages;

    std::vector<std::string> log;
    auto makeRecordingContract = [&](int tag, int value, bool valid = true) {
        auto contract = std::make_unique<RecordingContract>();
        contract->tag = tag;
        contract->log = &log;
        contract->valid = valid;
        contract->SetPresentValue(value);
        contract->SetStatus(Simulation::AICities::Progress::CP_ACCEPTED);
        AI::Control::Handle handle;
        handle.Subscribe(contract.release());
        return handle;
    };

    auto& p1 = cf.game.players[1];
    AI::Control::Manager control;
    control.owner = &p1;
    control.initialized = true;
    p1.ai_control = &control;
    AI::GrandStrategic grandStrategic;
    grandStrategic.Initialize(&p1);
    grandStrategic.unitPriorityBoosts().assign(unitDefs.GetCount(), 0);
    AI::Military military;
    military.AllowUnitConstruction(true);
    p1.grand_strategic_ai = &grandStrategic;
    p1.military_ai = &military;

    AI::Religious ai;
    ai.Initialize(&p1);
    ai.ChoosePantheon();
    ai.beliefAnalyzers()[0].setBonus(FixedPoint{15});
    ai.managedContracts().push_back(makeRecordingContract(1, 10));
    ai.managedContracts().push_back(makeRecordingContract(2, 99, false));
    ai.managedContracts().push_back(makeRecordingContract(3, 50));
    ai.managedContracts().push_back(makeRecordingContract(4, 50));

    ai.DoTurnActivate(AI::Control::ControlPriority{2}, true);

    require(!ai.pantheonPending() && foundingEffects.pantheonsFounded == 1 &&
            foundingEffects.lastPantheonBelief == 0,
            "DoTurnActivate founds pantheon via ChoosePantheonBelief and clears m_mustFoundPantheon");
    require(ai.managedContracts().size() == 3, "invalid contract pruned from m_managedContracts");
    const std::vector<std::string> expectedLog{"V1", "V2", "V3", "V4", "U1", "U3", "U4", "E3", "E4", "E1"};
    require(log == expectedLog, "DoTurnActivate prunes, updates, stably sorts descending by PV, and executes");
    require(ai.onlyConvertOwnCities() && ai.GetFavoredReligion() == ReligionTypes{2},
            "DoTurnActivate Mvemba fallback sets onlyConvertOwnCities and picks world religion >= ceil(2/3 majors)");

    // --- DoTurn tests: religious unit contract + faith yieldPriorityBoost adjustments ---
    auto& city = cf.cities.players[1].cities.try_emplace(
        10u, Simulation::WorkerCityID{1, 10u}, g1.religion).first->second;
    city.identity.location = {1, 1};

    std::array<Simulation::TrainingDefinition, 2> trainDefs{};
    trainDefs[0].cost = 100;
    trainDefs[1].cost = 120;
    Simulation::PlayerUnitProduction unitProd;
    unitProd.entries.resize(2);
    unitProd.entries[0].cost = 100;
    unitProd.entries[1].cost = 120;
    Simulation::UnitTraining ut{.definitions = trainDefs, .player = unitProd, .city = &city.city};
    city.queue.Reset({0, 2, 0, 0, 0});
    city.queue.effects.units = &ut;

    AI::CityManager cityMgr{r1};
    cityMgr.units.resize(unitDefs.GetCount());
    cityMgr.units[0].must_purchase = true;
    auto& build = cityMgr.allocateBuild();
    build.BindCity(city);
    build.unitValues().resize(2);
    build.unitValues()[0] = FixedPoint{500}; // High PV > normalized cost
    city.SetCityBuildAI(&build);

    Player::Influence influence;
    Player::Resources resources{std::span<const Definition::Resource>{}};
    Simulation::PlayerUpkeep upkeep{
        cf.techs, g1.techs, g1.treasury,
        cf.culture, g1.culture, influence, resources,
    };
    Simulation::Religion::FaithInputs faithInputs{cf.faith};
    cf.faith.players[1].faith_q8 = 150 * 256; // > cost (100) -> -0.25 boost
    g1.religion.Values().faith_rate_change = 60 * 256; // > cost * 0.5 (50) -> another -0.25 boost
    upkeep.faith.emplace(Simulation::FaithUpkeep{g1.religion, *gameRelPtr, faithInputs, cf});
    r1.manager.upkeep = &upkeep;

    require(ai.DoTurn(AI::Control::ControlPriority{2}), "DoTurn returns true on major AI");
    auto* submitted = ai.religiousUnitContract().As<AI::Control::UnitRequestContract>();
    require(submitted && submitted->GetUnit() == UnitTypes{0},
            "DoTurn submits UnitRequestContract for best religious unit");
    require(ai.YieldBonus(YieldTypes{5}) == FixedPoint{-0.5f},
            "DoTurn subtracts 0.25 for balance > cost and 0.25 for faith yield > cost * 0.5");

    // Re-running DoTurn cancels previous contract; when faith & rate drop below thresholds, boost stays 0
    auto prevHandle = ai.religiousUnitContract();
    cf.faith.players[1].faith_q8 = 50 * 256;
    g1.religion.Values().faith_rate_change = 10 * 256;
    require(ai.DoTurn(AI::Control::ControlPriority{2}), "second DoTurn succeeds");
    require(prevHandle->GetProgress() == Simulation::AICities::Progress::CP_CANCELLED,
            "DoTurn cancels prior m_religiousUnitContract");
    require(ai.YieldBonus(YieldTypes{5}) == FixedPoint{0},
            "DoTurn resets faith boost to 0 and skips reductions when balance/rate below thresholds");
}

} // namespace

void CheckReligiousAiAndContracts() {
    testChoosePantheonBelief();
    testUnitRequestContractAndPurchases();
    testCalculateMissionaryMoves();
    testPurchaseGreatPeople();
    testDoTurnActivateAndDoTurn();
}
