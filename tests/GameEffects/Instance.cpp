#include "GameEffects/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Game/Instance.hpp"

#include "Database/Sqlite.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"

#include <stdexcept>
#include <string_view>
#include <utility>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace Simulation::Modifiers;
void check(bool value, const char* name) {
    if (!value) throw std::runtime_error(name);
}

void signals() {
    using GameCore::Context::Globals;
    Simulation::Components::Context parent;
    Simulation::Components::Game components{parent, {}};
    auto fixture = std::make_unique<Simulation::Test::PlayerAmountFixture>();
    GameCore::Game::Instance active;
    active.components = &components;
    struct Restore {
        GameCore::Game::Instance* previous;
        ~Restore() { Globals::ms_pkCurrentGame = previous; }
    } restore{std::exchange(Globals::ms_pkCurrentGame, &active)};
    auto& effects = fixture->effects;
    bool rejected = false;
    try {
        effects.GetSignals();
    } catch (const std::logic_error&) {
        rejected = true;
    }
    check(rejected, "unrelated context cannot supply active game signals");
    fixture->game.components = &components;
    auto& expected = fixture->game.GetSignals();
    check(&effects.GetSignals() == &expected && &std::as_const(effects).GetSignals() == &expected,
          "standalone initializer supplies both effects signal accessors");
}

void stockOwnerEffects(sqlite3* db) {
    // XP2 gameplay.sqlite owner collection rows.
    check(!sqlite3_exec(db, R"(
        INSERT INTO Types VALUES ('MODIFIER_SINGLE_CITY_ADJUST_BUILDING_HOUSING', -2056241268),
                                 ('COLLECTION_OWNER', 68787000), ('EFFECT_ADJUST_BUILDING_HOUSING', 476100580);
        INSERT INTO DynamicModifiers VALUES ('MODIFIER_SINGLE_CITY_ADJUST_BUILDING_HOUSING',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_BUILDING_HOUSING');
        INSERT INTO Modifiers VALUES ('FEED_THE_WORLD_SHRINE_HOUSING_MODIFIER',
                      'MODIFIER_SINGLE_CITY_ADJUST_BUILDING_HOUSING',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES ('FEED_THE_WORLD_SHRINE_HOUSING_MODIFIER',
                                              'Amount','2','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO Types VALUES ('MODIFIER_CITY_ADJUST_CAN_PURCHASE_DISTRICTS', -776852942),
                                 ('EFFECT_ADJUST_CITY_CAN_PURCHASE_DISTRICTS', -344338779);
        INSERT INTO DynamicModifiers VALUES ('MODIFIER_CITY_ADJUST_CAN_PURCHASE_DISTRICTS',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_CITY_CAN_PURCHASE_DISTRICTS');
        INSERT INTO Modifiers VALUES ('CONTRACTOR_ENABLE_DISTRICT_PURCHASE',
                      'MODIFIER_CITY_ADJUST_CAN_PURCHASE_DISTRICTS',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES ('CONTRACTOR_ENABLE_DISTRICT_PURCHASE',
                                              'CanPurchase','1','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO Types VALUES ('MODIFIER_PLAYER_ADJUST_PREVENT_HARVEST_RESOURCE', -1058904931),
                                 ('EFFECT_ADJUST_PLAYER_PREVENT_HARVEST_RESOURCE', -511602605),
                                 ('MODIFIER_PLAYER_ADJUST_SKIP_FREE_CITY_STEP', -1458255567),
                                 ('EFFECT_ADJUST_PLAYER_SKIP_FREE_CITY_STEP', -2025733739);
        INSERT INTO DynamicModifiers VALUES ('MODIFIER_PLAYER_ADJUST_PREVENT_HARVEST_RESOURCE',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_PLAYER_PREVENT_HARVEST_RESOURCE'),
                                            ('MODIFIER_PLAYER_ADJUST_SKIP_FREE_CITY_STEP',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_PLAYER_SKIP_FREE_CITY_STEP');
        INSERT INTO Modifiers VALUES ('TRAIT_MAORI_PREVENT_HARVEST',
                      'MODIFIER_PLAYER_ADJUST_PREVENT_HARVEST_RESOURCE',0,0,0,0,NULL,NULL,NULL,NULL),
                     ('SKIP_FREE_CITY','MODIFIER_PLAYER_ADJUST_SKIP_FREE_CITY_STEP',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES ('TRAIT_MAORI_PREVENT_HARVEST','Enable','1','ARGTYPE_IDENTITY',NULL,NULL),
                                             ('SKIP_FREE_CITY','Skip','1','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO Types VALUES ('MODIFIER_CITY_ADJUST_UNIT_DOMAIN_PRODUCTION', -84914937),
                                 ('EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION', 1705310343),
                                 ('MODIFIER_SINGLE_CITY_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION', 1392263446),
                                 ('EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION', -1185741730);
        INSERT INTO DynamicModifiers VALUES ('MODIFIER_CITY_ADJUST_UNIT_DOMAIN_PRODUCTION',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION'),
                                            ('MODIFIER_SINGLE_CITY_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION');
        INSERT INTO Modifiers VALUES ('COTHON_NAVAL_UNIT_PRODUCTION',
                      'MODIFIER_CITY_ADJUST_UNIT_DOMAIN_PRODUCTION',0,0,0,0,NULL,NULL,NULL,NULL),
                     ('EDUCATOR_FASTER_SPACE_RACE_PRODUCTION',
                      'MODIFIER_SINGLE_CITY_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES ('COTHON_NAVAL_UNIT_PRODUCTION','Domain','DOMAIN_SEA','ARGTYPE_IDENTITY',NULL,NULL),
                                             ('COTHON_NAVAL_UNIT_PRODUCTION','Amount','50','ARGTYPE_IDENTITY',NULL,NULL),
                                             ('EDUCATOR_FASTER_SPACE_RACE_PRODUCTION','Amount','30','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO Types VALUES ('MODIFIER_PLAYER_ADJUST_RESOURCE_STOCKPILE_CAP', -1665003242),
                                 ('EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP', -1855206409),
                                 ('MODIFIER_PLAYER_ADJUST_RESOURCE_ACCUMULATION_MODIFIER', -1564656789),
                                 ('EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER', 620217864);
        INSERT INTO DynamicModifiers VALUES ('MODIFIER_PLAYER_ADJUST_RESOURCE_STOCKPILE_CAP',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP'),
                                            ('MODIFIER_PLAYER_ADJUST_RESOURCE_ACCUMULATION_MODIFIER',
                                             'COLLECTION_OWNER', 'EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER');
        INSERT INTO Modifiers VALUES ('BARRACKS_ADJUST_RESOURCE_STOCKPILE_CAP',
                      'MODIFIER_PLAYER_ADJUST_RESOURCE_STOCKPILE_CAP',0,0,0,0,NULL,NULL,NULL,NULL),
                     ('EQUESTRIAN_ORDERS_ADDITIONAL_IRON_EXTRACTION',
                      'MODIFIER_PLAYER_ADJUST_RESOURCE_ACCUMULATION_MODIFIER',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES ('BARRACKS_ADJUST_RESOURCE_STOCKPILE_CAP',
                                              'Amount','10','ARGTYPE_IDENTITY',NULL,NULL),
                                             ('EQUESTRIAN_ORDERS_ADDITIONAL_IRON_EXTRACTION',
                                              'ResourceType','RESOURCE_IRON','ARGTYPE_IDENTITY',NULL,NULL),
                                             ('EQUESTRIAN_ORDERS_ADDITIONAL_IRON_EXTRACTION',
                                              'Amount','1','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO BuildingModifiers VALUES ('BUILDING_BARRACKS','BARRACKS_ADJUST_RESOURCE_STOCKPILE_CAP');
        CREATE TABLE PolicyModifiers(PolicyType, ModifierId);
        INSERT INTO PolicyModifiers VALUES ('POLICY_EQUESTRIAN_ORDERS','EQUESTRIAN_ORDERS_ADDITIONAL_IRON_EXTRACTION');
        INSERT INTO Types VALUES ('MODIFIER_PLAYER_GRANT_CITIES_URBAN_DEFENSES', 1953710195),
                                 ('EFFECT_ADJUST_CITIES_HAS_URBAN_DEFENSES', -1235662573),
                                 ('MODIFIER_SINGLE_CITY_ADJUST_PREVENT_MELEE_ATTACK_OUTER_DEFENSES', 1337180383),
                                 ('EFFECT_ADJUST_CITY_PREVENT_MELEE_ATTACK_OUTER_DEFENSES', -1889519164),
                                 ('MODIFIER_SINGLE_CITY_ADJUST_PREVENT_BYPASS_OUTER_DEFENSE', -469764712),
                                 ('EFFECT_ADJUST_CITY_PREVENT_BYPASS_OUTER_DEFENSES', -512838676);
        INSERT INTO DynamicModifiers VALUES
            ('MODIFIER_PLAYER_GRANT_CITIES_URBAN_DEFENSES','COLLECTION_OWNER','EFFECT_ADJUST_CITIES_HAS_URBAN_DEFENSES'),
            ('MODIFIER_SINGLE_CITY_ADJUST_PREVENT_MELEE_ATTACK_OUTER_DEFENSES','COLLECTION_OWNER',
             'EFFECT_ADJUST_CITY_PREVENT_MELEE_ATTACK_OUTER_DEFENSES'),
            ('MODIFIER_SINGLE_CITY_ADJUST_PREVENT_BYPASS_OUTER_DEFENSE','COLLECTION_OWNER',
             'EFFECT_ADJUST_CITY_PREVENT_BYPASS_OUTER_DEFENSES');
        INSERT INTO Modifiers VALUES
            ('CASTLE_PREVENT_MELEE_ATTACK_OUTER_DEFENSES',
             'MODIFIER_SINGLE_CITY_ADJUST_PREVENT_MELEE_ATTACK_OUTER_DEFENSES',0,0,0,0,NULL,NULL,NULL,NULL),
            ('STAR_FORT_PREVENT_MELEE_ATTACK_OUTER_DEFENSES',
             'MODIFIER_SINGLE_CITY_ADJUST_PREVENT_MELEE_ATTACK_OUTER_DEFENSES',0,0,0,0,NULL,NULL,NULL,NULL),
            ('STAR_FORT_PREVENT_BYPASS_OUTER_DEFENSE',
             'MODIFIER_SINGLE_CITY_ADJUST_PREVENT_BYPASS_OUTER_DEFENSE',0,0,0,0,NULL,NULL,NULL,NULL),
            ('STEEL_UNLOCK_URBAN_DEFENSES','MODIFIER_PLAYER_GRANT_CITIES_URBAN_DEFENSES',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES ('STEEL_UNLOCK_URBAN_DEFENSES','DefenseValue','400','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO BuildingModifiers VALUES ('BUILDING_CASTLE','CASTLE_PREVENT_MELEE_ATTACK_OUTER_DEFENSES'),
                                              ('BUILDING_STAR_FORT','STAR_FORT_PREVENT_MELEE_ATTACK_OUTER_DEFENSES'),
                                              ('BUILDING_STAR_FORT','STAR_FORT_PREVENT_BYPASS_OUTER_DEFENSE');
        CREATE TABLE TechnologyModifiers(TechnologyType, ModifierId);
        INSERT INTO TechnologyModifiers VALUES ('TECH_STEEL','STEEL_UNLOCK_URBAN_DEFENSES');
    )", nullptr, nullptr, nullptr), "stock owner effect rows");
    auto fixture = std::make_unique<Simulation::Test::PlayerAmountFixture>();
    fixture->catalog.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(db);
    auto& game = fixture->effects;
    game.Initialize();
    auto& system = game.GetModifierSystem();
    ModifierRegistry registry;
    registry.rows = {{68787000, 476100580, 1}, {68787000, 476100580, 2},
                     {68787000, GameCore::Utilities::MakeHash("EFFECT_DIPLOMACY_SIMPLE_EFFECT"), 3}};
    RegisterEffects(registry, game);
    check(registry.effects.size() == 1 && registry.effects.front()->type == 476100580,
          "repeated scalar rows share a factory and diplomacy needs its context");
    auto original = registry.effects.front();
    RegisterEffects(registry, game);
    check(registry.effects.size() == 1 && registry.effects.front() == original,
          "existing registration takes precedence");
    auto definition = system.GetModifierDefinition("FEED_THE_WORLD_SHRINE_HOUSING_MODIFIER");
    auto factory = system.GetLibrary().GetModifierFactoryByType(static_cast<std::uint32_t>(-2056241268));
    check(definition && factory && !factory->collection && factory->GetEffectTypeId() == 476100580 &&
          factory->ValidateDefinition(definition) == 0, "stock effect registry and owner collection");
    game.Initialize();
    check(system.GetLibrary().GetModifierFactoryByType(definition->type) == factory,
          "repeated startup keeps the original dynamic factory");
    auto city = fixture->objects.MakeObject(&fixture->city);
    auto& housing = fixture->city.growth.housing.building_adjustment;
    housing = 3;
    auto result = system.AttachModifier(city, definition->GetId(), true);
    check(!result.code && result.modifier && result.modifier->GetSubjects() == Objects{city} &&
          housing == 5, "owner city receives shrine housing through the registered effect");
    system.ClearModifier(result.modifier);
    check(housing == 5, "retained modifier still owns its product");
    result.modifier.reset();
    check(housing == 3 && city->GetOwnedModifiers().empty(), "last release reverses shrine housing");

    auto naval = std::make_unique<GameCore::Definition::Unit>();
    naval->SetDomain("DOMAIN_SEA");
    naval->SetCollectionIndex(1);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(naval));
    auto project = std::make_unique<GameCore::Definition::Project>();
    project->space_race = true;
    project->collection_index = 1;
    const_cast<GameCore::Definition::ProjectCollection&>(GameCore::Definitions::GetProjectDefinitions()).push_back(std::move(project));
    auto& queue = fixture->queue;
    queue.unit_modifiers.resize(2);
    queue.project_multipliers_q8.assign(2, 256);
    auto cothon = system.AttachModifier(city, "COTHON_NAVAL_UNIT_PRODUCTION", true);
    auto educator = system.AttachModifier(city, "EDUCATOR_FASTER_SPACE_RACE_PRODUCTION", true);
    check(!cothon.code && cothon.modifier && !educator.code && educator.modifier &&
          queue.GetUnitProductionMultiplier(0) == 256 && queue.GetUnitProductionMultiplier(1) == 384 &&
          queue.project_multipliers_q8 == std::vector{256, 332}, "registered production effects use collection indices");
    system.ClearModifier(cothon.modifier);
    system.ClearModifier(educator.modifier);
    cothon.modifier.reset();
    check(queue.GetUnitProductionMultiplier(1) == 256 && queue.project_multipliers_q8[1] == 332,
          "retained educator still owns the space project bonus");
    educator.modifier.reset();
    check(queue.project_multipliers_q8 == std::vector{256, 255} && city->GetOwnedModifiers().empty(),
          "removing thirty percent rounds the negative Q8 change independently");

    const auto& gold = fixture->city.GetGold();
    auto& dirty = Simulation::Test::ComponentDirty(*fixture, "m_kGold");
    dirty = false;
    auto permission = system.AttachModifier(city, "CONTRACTOR_ENABLE_DISTRICT_PURCHASE", true);
    check(!permission.code && permission.modifier && dirty && gold.CanPurchaseDistricts(),
          "registered owner effect grants district purchases");
    dirty = false;
    system.ClearModifier(permission.modifier);
    check(!dirty && gold.CanPurchaseDistricts(), "retained modifier keeps the purchase grant");
    permission.modifier.reset();
    check(dirty && !gold.CanPurchaseDistricts() && city->GetOwnedModifiers().empty(),
          "last release edits city gold and removes the grant");

    auto& loyalty = fixture->transfers.loyalty.emplace_back();
    loyalty.id = 0;
    auto player = fixture->objects.MakeObject(&fixture->game.players[0]);
    Simulation::PlayerBuildingProduction defenseProduction;
    fixture->transfers.city_rules.at(0).buildings = &defenseProduction;
    auto& utility = game.GetDatabaseUtility();
    auto castleRows = utility.GetModifierDefinitions(utility.GetBuildingModifiersSql(), "BUILDING_CASTLE");
    auto fortRows = utility.GetModifierDefinitions(utility.GetBuildingModifiersSql(), "BUILDING_STAR_FORT");
    auto steelRows = utility.GetModifierDefinitions(utility.GetTechModifiersSql(), "TECH_STEEL");
    check(castleRows.size() == 1 && fortRows.size() == 2 && steelRows.size() == 1, "stock defense sources");
    auto castle = system.AttachModifier(city, castleRows[0], true);
    auto bypass = system.AttachModifier(city, fortRows[0], true);
    auto fort = system.AttachModifier(city, fortRows[1], true);
    auto steel = system.AttachModifier(player, steelRows[0], true);
    check(castle.modifier && fort.modifier && bypass.modifier && steel.modifier &&
          fixture->city.prevent_melee == 2 && fixture->city.prevent_bypass == 1 &&
          defenseProduction.GetCityUrbanDefenses() == 400, "Castle, Star Fort and Steel owner effects");
    auto release = [&](auto& grant) {
        system.ClearModifier(grant.modifier);
        grant.modifier.reset();
    };
    release(fort);
    release(bypass);
    check(fixture->city.prevent_melee == 1 && !fixture->city.prevent_bypass &&
          defenseProduction.GetCityUrbanDefenses() == 400, "removing Star Fort leaves Castle and Steel");
    release(castle);
    release(steel);
    check(!fixture->city.prevent_melee && !defenseProduction.GetCityUrbanDefenses() &&
          city->GetOwnedModifiers().empty() && player->GetOwnedModifiers().empty(), "last defense grants removed");

    auto harvest = system.AttachModifier(player, "TRAIT_MAORI_PREVENT_HARVEST", true);
    auto skip = system.AttachModifier(player, "SKIP_FREE_CITY", true);
    check(!harvest.code && harvest.modifier && !skip.code && skip.modifier &&
          fixture->resources.IsPreventHarvestResource() && loyalty.GetSkipFreeCityStep(),
          "stock owner modifiers resolve the player resource and loyalty editors");
    system.ClearModifier(skip.modifier);
    system.ClearModifier(harvest.modifier);
    check(fixture->resources.IsPreventHarvestResource() && loyalty.GetSkipFreeCityStep(),
          "retained player modifiers stay active");
    skip.modifier.reset();
    check(!loyalty.GetSkipFreeCityStep() && fixture->resources.IsPreventHarvestResource(),
          "releasing Skip preserves the harvest ban");
    harvest.modifier.reset();
    check(!fixture->resources.IsPreventHarvestResource() && player->GetOwnedModifiers().empty(),
          "last release lifts the harvest ban");

    using namespace GameCore::Definition;
    auto& resources = const_cast<ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    auto& rules = const_cast<Resource_ConsumptionCollection&>(GameCore::Definitions::GetResource_ConsumptionDefinitions());
    const Resource_Consumption mine{true, 0, 2, 50};
    auto& stock = fixture->resources;
    stock = GameCore::Player::Resources{Simulation::Economic{100}, {mine, std::nullopt, mine}};
    for (const auto* name : {"RESOURCE_COAL", "RESOURCE_WHEAT", "RESOURCE_IRON"}) {
        auto row = std::make_unique<Resource>();
        row->SetResourceType(name);
        row->collection_index = resources.size();
        resources.push_back(std::move(row));
        if (std::string_view(name) == "RESOURCE_WHEAT") continue;
        auto rule = std::make_unique<Resource_Consumption>(mine);
        rule->SetResourceType(name);
        rule->SetCollectionIndex(rules.size());
        rules.push_back(std::move(rule));
    }
    const auto buildings = utility.GetModifierDefinitions(utility.GetBuildingModifiersSql(), "BUILDING_BARRACKS");
    const auto policies = utility.GetModifierDefinitions(utility.GetPolicyModifiersSql(), "POLICY_EQUESTRIAN_ORDERS");
    check(buildings.size() == 1 && policies.size() == 1, "Barracks and Equestrian Orders catalog links");
    std::vector<int> reports;
    fixture->upkeep.resource_effects.report_change = [&](int resource) { reports.push_back(resource); };
    auto barracks = system.AttachModifier(city, buildings.front()->GetId(), true);
    auto policy = system.AttachModifier(player, policies.front()->GetId(), true);
    check(!barracks.code && barracks.modifier && !policy.code && policy.modifier &&
          stock.GetResourceStockpileCaps() == std::vector{60, 0, 60} && reports == std::vector{-1} &&
          stock.GetExtraAccumulationModifier(2) == 1 && !stock.GetExtraAccumulationModifier(0),
          "Barracks adds ten to eligible caps via its city and Equestrian Orders adds one to Iron");
    system.ClearModifier(barracks.modifier);
    system.ClearModifier(policy.modifier);
    check(stock.GetResourceStockpileCap(2) == 60 && stock.GetExtraAccumulationModifier(2) == 1,
          "retained products preserve cap and extraction");
    policy.modifier.reset();
    check(stock.GetResourceStockpileCap(2) == 60 && !stock.GetExtraAccumulationModifier(2),
          "policy removal only reverses Iron extraction");
    barracks.modifier.reset();
    check(stock.GetResourceStockpileCaps() == std::vector{50, 0, 50} && reports == std::vector{-1, -1},
          "last Barracks release restores eligible caps and reports once");
    fixture->upkeep.resource_effects.report_change = {};
}

void catalog() {
    sqlite3* raw = nullptr;
    check(!sqlite3_open(":memory:", &raw), "open catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    Simulation::Test::DefinitionContext fixture;
    fixture.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    auto execute = [&](const char* sql) {
        check(!sqlite3_exec(raw, sql, nullptr, nullptr, nullptr), sql);
    };
    execute(R"(
        CREATE TABLE Types(Type, Hash);
        INSERT INTO Types VALUES ('M', -2), ('C', 32), ('E', 55), ('R', 17), ('S', 60);
        CREATE TABLE DynamicModifiers(ModifierType, CollectionType, EffectType);
        INSERT INTO DynamicModifiers VALUES ('M','C','E'), ('M','C','missing'), ('M','C','R');
        CREATE TABLE Modifiers(ModifierId, ModifierType, RunOnce, Permanent, NewOnly, Repeatable,
                               OwnerRequirementSetId, SubjectRequirementSetId, OwnerStackLimit, SubjectStackLimit);
        INSERT INTO Modifiers VALUES ('Z','M',1,0,1,0,NULL,'set',-4,65538), ('A','M',0,1,0,1,'own',NULL,7,NULL),
                                     ('','M',0,0,0,0,NULL,NULL,0,0), ('unknown','?',0,0,0,0,NULL,NULL,0,0);
        CREATE TABLE Requirements(RequirementId, RequirementType, Inverse, Persistent, Reverse, Triggered,
                                  Impact, Likeliness, ProgressWeight);
        INSERT INTO Requirements VALUES ('r1','R',1,0,1,0,-11,55,3), ('r2','R',0,1,0,1,4,0,2),
                                        ('r3','R',1,0,1,0,-11,55,3), (NULL,'R',0,1,0,1,4,0,2);
        CREATE TABLE RequirementSets(RequirementSetId, RequirementSetType);
        INSERT INTO RequirementSets VALUES ('set','S'), ('own','S'), ('','S');
    )");
    GameEffects::ObjectPool pool;
    GameEffects::Instance incomplete(pool);
    check(!incomplete.GetModifierSystem().GetModifierDefinition("Z") &&
          !incomplete.GetRequirementSystem().GetRequirementDefinition("r1") &&
          !incomplete.GetRequirementSystem().GetRequirementSetDefinition("set"), "missing companion queries");
    execute(R"(
        CREATE TABLE ModifierArguments(ModifierId, Name, Value, Type, Extra, SecondExtra);
        INSERT INTO ModifierArguments VALUES ('Z','Amount','-7','kind','one','two'), ('Z',NULL,'v',NULL,NULL,NULL);
        CREATE TABLE RequirementArguments(RequirementId, Name, Value, Type, Extra, SecondExtra);
        INSERT INTO RequirementArguments VALUES ('r1','a','b','c','d','e'), ('r3','a','b','c','d','e');
        CREATE TABLE RequirementSetRequirements(RequirementSetId, RequirementId);
        INSERT INTO RequirementSetRequirements VALUES ('set','r2'), ('set',NULL), ('set','r2'),
                                                        ('set',''), ('set','missing'), ('set','r1');
        CREATE TABLE GameModifiers(ModifierId);
        INSERT INTO GameModifiers VALUES ('Z'), ('A'), ('A'), ('unknown'), (NULL), ('');
        CREATE TABLE BuildingModifiers(BuildingType, ModifierId);
        INSERT INTO BuildingModifiers VALUES ('B','Z'), ('B2','A');
        CREATE TABLE AllianceEffects(AllianceType, LevelRequirement INTEGER, ModifierId);
        INSERT INTO AllianceEffects VALUES ('X',2,'Z'), ('X',1,'A'), ('Y',2,'A');
    )");
    EffectBindings bindings;
    auto collection = std::make_shared<CollectionFactory>();
    collection->type = 32;
    auto effect = std::make_shared<EffectFactory>();
    effect->type = 55;
    bindings.modifiers.collections.push_back(collection);
    bindings.modifiers.effects.push_back(effect);
    GameEffects::Instance game(pool, std::move(bindings));
    auto& utility = game.GetDatabaseUtility();
    auto& system = game.GetModifierSystem();
    auto& requirements = game.GetRequirementSystem();
    const auto dynamic = utility.GetDynamicModifiers();
    check(dynamic.size() == 2 && dynamic[0].ModifierTypeId == 0xfffffffeu && dynamic[0].CollectionTypeId == 32 &&
          dynamic[0].EffectTypeId == 55 && dynamic[1].EffectTypeId == 17, "inner joins and dynamic row order");
    auto factory = system.GetLibrary().GetModifierFactoryByType(0xfffffffeu);
    check(factory && factory->collection == collection && factory->effect == effect, "dynamic factory binding");
    auto z = system.GetModifierDefinition("Z"), a = system.GetModifierDefinition("A");
    check(z && a && !system.GetModifierDefinition("") && !system.GetModifierDefinition("unknown") &&
          z->type == 0xfffffffeu && z->run_once && !z->permanent && z->new_only && !z->repeatable &&
          a->permanent && a->repeatable && !a->run_once && !a->new_only && a->owner_set == "own" &&
          z->owner_set.empty() && z->subject_set == "set" && z->owner_limit == 0 && z->subject_limit == 2 &&
          a->owner_limit == 7 && a->subject_limit == 0, "modifier fields");
    check(z->arguments == ModifierArguments{{"Amount","-7","kind","one","two"},{"","v"}} &&
          a->arguments.empty(), "ordered arguments and null fields");
    auto leaf = requirements.GetRequirementDefinition("r1");
    auto peer = requirements.GetRequirementDefinition("r3");
    check(leaf && peer && leaf != peer, "distinct registered requirement definitions");
    auto other = *peer;
    check(leaf->Matches(&other) && leaf->type == 17 &&
          leaf->inverse && !leaf->persistent && leaf->reverse && !leaf->triggered && leaf->impact == -11 &&
          leaf->likeliness == 55 && leaf->progress_weight == 3 &&
          leaf->arguments == GameEffects::ArgumentList{{"a","b","c","d","e"}}, "requirement metadata and distinct IDs");
    auto set = requirements.GetRequirementSetDefinition("set");
    auto own = requirements.GetRequirementSetDefinition("own");
    check(set && own && set->type == 60 && set->members == std::vector<std::string>{"r2","r2","missing","r1"} &&
          own->members.empty(), "set members and reset");
    std::vector<std::string> registrations;
    requirements.ClearAllRequirementDefinitions();
    requirements.leaf_types[17].registered = [&](const auto& d) { registrations.push_back(d->GetId()); };
    utility.Initialize();
    check(registrations == std::vector<std::string>{"r1","r3","r2"} && z == system.GetModifierDefinition("Z"),
          "equivalent definitions register together, existing modifiers retained");

    using List = GameEffects::DatabaseUtility::DefinitionList;
    check(utility.GetModifierDefinitions(utility.GetGameModifiersSql()) == List{a,a,z} &&
          utility.GetModifierDefinitions(utility.GetBuildingModifiersSql(), "B") == List{z} &&
          utility.GetModifierDefinitions(utility.GetAllianceModifiersSql(), "X", "2") == List{a,z} &&
          utility.GetModifierDefinitions(utility.GetAllianceModifiersSingleLevelSql(), "X", "2") == List{z},
          "bound query ordering, filter, duplicates and shared definition identity");
    auto query = utility.CreateModifierQuery("SELECT ? UNION ALL SELECT 'A'");
    check(query && query->Bind(1, "Z", false) && utility.GetModifierDefinitions(query.get()) == List{z,a} &&
          utility.GetModifierDefinitions(query.get()) == List{a}, "value query resets bindings");
    check(query->Bind(1, "A", false), "bind for append");
    List appended{z};
    check(!utility.GetModifierDefinitions(query.get(), appended) && appended == List{z,a,a} &&
          !query->Bind(1, "Z", false) && !utility.GetModifierDefinitions(nullptr, appended) && appended == List{z,a,a}, "append returns false");
    check(utility.GetModifierDefinitions("bad SQL").empty() && utility.GetModifierDefinitions("bad", "x").empty() &&
          utility.GetModifierDefinitions("bad", "x", "y").empty(), "prepare failures");

    struct QueryCheck { std::string_view sql, clause; };
    const QueryCheck queries[] = {
        {GameEffects::DatabaseUtility::GetAllianceModifiersSingleLevelSql(), "LevelRequirement = ?"},
        {GameEffects::DatabaseUtility::GetAllianceModifiersSql(), "LevelRequirement <= ?"},
        {GameEffects::DatabaseUtility::GetBuildingModifiersSql(), "BuildingModifiers where BuildingType = ?"},
        {GameEffects::DatabaseUtility::GetCivicModifiersSql(), "CivicModifiers where CivicType = ?"},
        {GameEffects::DatabaseUtility::GetDistrictModifiersSql(), "DistrictModifiers where DistrictType = ?"},
        {GameEffects::DatabaseUtility::GetGameModifiersSql(), "GameModifiers ORDER BY ModifierId"},
        {GameEffects::DatabaseUtility::GetImprovementModifiersSql(), "ImprovementModifiers where ImprovementType = ?"},
        {GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql(),
         "LeaderTraits.LeaderType IN Leader_Tree OR CivilizationTraits.CivilizationType = ?"},
        {GameEffects::DatabaseUtility::GetProjectModifiersSql(), "ProjectCompletionModifiers where ProjectType = ?"},
        {GameEffects::DatabaseUtility::GetAgendaTraitModifiersSql(), "AgendaTraits.AgendaType = ?"},
        {GameEffects::DatabaseUtility::GetPolicyModifiersSql(), "PolicyModifiers where PolicyType = ?"},
        {GameEffects::DatabaseUtility::GetGovernmentModifiersSql(), "GovernmentModifiers where GovernmentType = ?"},
        {GameEffects::DatabaseUtility::GetBeliefModifiersSql(), "BeliefModifiers where BeliefType = ?"},
        {GameEffects::DatabaseUtility::GetTechModifiersSql(), "TechnologyModifiers where TechnologyType = ?"},
        {GameEffects::DatabaseUtility::GetUnitAbilityModifiersSql(), "UnitAbilityModifiers where UnitAbilityType = ?"},
        {GameEffects::DatabaseUtility::GetUnitAbilityModifiersForUnitSql(), "Abilities.Inactive = 0 AND AbilityTags.Tag IN"},
        {GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql(), "UnitPromotionModifiers where UnitPromotionType = ?"},
        {GameEffects::DatabaseUtility::GetGoodyHutSql(), "GoodyHutSubTypes where SubTypeGoodyHut = ?"},
        {GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql(),
         "GreatPersonIndividualBirthModifiers where GreatPersonIndividualType = ?"},
        {GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersSql(),
         "GreatPersonIndividualActionModifiers where GreatPersonIndividualType = ?"},
        {GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersWithTargetSql(), "AND AttachmentTargetType = ?"},
        {GameEffects::DatabaseUtility::GetProjectCompletionModifiersSql(), "ProjectCompletionModifiers where ProjectType = ?"},
        {GameEffects::DatabaseUtility::GetGovernorModifiersSql(), "gps.GovernorType = ? and gp.BaseAbility = 1"},
        {GameEffects::DatabaseUtility::GetGovernorPromotionsModifiersSql(),
         "GovernorPromotionModifiers where GovernorPromotionType = ?"},
        {GameEffects::DatabaseUtility::GetCommemorationModifiersSql(), "CommemorationModifiers where CommemorationType = ?"},
        {GameEffects::DatabaseUtility::GetComplimentModifiersSql(), "ComplimentModifiers where CommemorationType = ?"},
        {GameEffects::DatabaseUtility::GetCongressResolutionModifiersSql(), "ResolutionType = ? AND WhichEffect = ?"},
        {GameEffects::DatabaseUtility::GetGreatWorkModifiersSql(), "GreatWorkModifiers where GreatWorkType = ?"},
    };
    for (const auto& [sql, clause] : queries)
        check(sql.find(clause) != std::string_view::npos, "modifier query filter");
    stockOwnerEffects(raw);
}
}

int main() {
    signals();
    catalog();
    using GameCore::Utilities::MakeHash;
    GameEffects::ObjectPool pool;
    auto object = std::make_shared<GameEffects::Objects::ModifierObject>(1);
    pool.Append(object);
    EffectBindings bindings;
    std::vector<int> trace;
    auto first = [&] { trace.push_back(1); return Simulation::Requirements::Leaf{}; };
    auto second = [&] { trace.push_back(2); return Simulation::Requirements::Leaf{}; };
    auto set = [&] { trace.push_back(3); return Set{}; };
    bindings.requirements.leaves = {{"A", {first}}, {"A", {second}}};
    bindings.requirements.sets = {{"A", set}};
    bindings.bind_events = [&](auto&) { trace.push_back(4); };
    bindings.initialize_logging = [&] { trace.push_back(5); };
    bindings.before_load = [&](Validation& check_state) {
        check(pool.GetObjects().empty() && &check_state.owner.GetTextProvider().owner == &check_state.owner,
              "clear before validation");
        trace.push_back(6);
    };
    bindings.after_load = [&](auto&) { trace.push_back(10); };
    GameEffects::Instance game(pool, std::move(bindings));
    check(trace == std::vector<int>{4, 5, 6, 10}, "initialization order");
    const auto& view = game;
    check(&game.GetModifierSystem() == &view.GetModifierSystem(), "ModifierSystem identity");
    check(&game.GetRequirementSystem() == &view.GetRequirementSystem(), "RequirementSystem identity");
    check(&game.GetGameEventHandler() == &view.GetGameEventHandler(), "GameEventHandler identity");
    check(&game.GetMetaDataProvider() == &view.GetMetaDataProvider(), "MetaDataProvider identity");
    check(&game.GetTextProvider() == &view.GetTextProvider(), "TextProvider identity");
    check(&game.GetDatabaseUtility() == &view.GetDatabaseUtility(), "DatabaseUtility identity");
    check(&game.GetCombatProposals() == &view.GetCombatProposals(), "CombatProposals identity");
    check(&game.GetPlotYields() == &view.GetPlotYields(), "PlotYields identity");
    check(&game.GetTextProvider().owner == &game && &game.GetMetaDataProvider().owner == &game &&
          &game.GetDatabaseUtility().modifiers == &game.GetModifierSystem() &&
          &game.GetDatabaseUtility().requirements == &game.GetRequirementSystem() &&
          game.GetPlotYields().system == &game.GetModifierSystem() &&
          game.GetCombatProposals().GetCollection().empty(), "service owners");
    auto& requirements = game.GetRequirementSystem();
    const auto a = MakeHash("A");
    requirements.leaf_types[a] = {second};
    requirements.set_types[a] = {};
    requirements.leaf_types[7] = {second};
    requirements.set_types[7] = set;
    trace.clear();
    requirements.GetRequirementFactoryByType(a)->create();
    (*requirements.GetRequirementSetFactoryByType(a))();
    check(trace == std::vector<int>{1, 3}, "first static registration wins");
    check(requirements.GetRequirementFactoryByType(7) == &requirements.leaf_types.at(7) &&
          requirements.GetRequirementSetFactoryByType(7) == &requirements.set_types.at(7) &&
          !requirements.GetRequirementFactoryByType(8) &&
          !requirements.GetRequirementSetFactoryByType(8), "dynamic fallback and misses");
    trace.clear();
    pool.Append(object);
    game.Initialize();
    check(trace == std::vector<int>{5, 6, 10}, "reinitialize with active registry");
    check(!game.GetDatabaseUtility().CreateModifierQuery("SELECT 1") &&
          game.GetDatabaseUtility().GetDynamicModifiers().empty() &&
          game.GetModifierSystem().GetLibrary().owner_type == MakeHash("COLLECTION_OWNER"),
          "no active gameplay database");
}

// XP2 test 0x232eac0 MetaDataProvider::GetValue
// XP2 test 0x232eb10 MetaDataProvider::GetValue
// XP2 test 0x232eb60 MetaDataProvider::GetValue
// XP2 test 0x232ebd0 MetaDataProvider::GetValue

// XP2 test 0x233b950 TextProvider::GetDescription
// XP2 test 0x233bbb0 TextProvider::GetText
// XP2 test 0x233bc70 TextProvider::GetSummary
// XP2 test 0x233bd70 TextProvider::GetText
// XP2 test 0x233be20 TextProvider::GetRequirementDescription
// XP2 test 0x233c060 TextProvider::GetRequirementText
// XP2 test 0x233c0d0 TextProvider::GetRequirementSummary
// XP2 test 0x233c1d0 TextProvider::GetRequirementText
// XP2 test 0x233c280 TextProvider::GetEffectDescription
// XP2 test 0x233c360 TextProvider::GetEffectDescriptionWithSource
// XP2 test 0x233c460 TextProvider::PushKnownArguments
// XP2 test 0x233c5b0 TextProvider::PushKnownArguments
// XP2 test 0x233c700 TextProvider::GetTextByContext
// XP2 test 0x233c7b0 TextProvider::GetTextByContext
// XP2 test 0x233c8d0 TextProvider::GetRequirementTextByContext
// XP2 test 0x233c980 TextProvider::GetRequirementTextByContext
