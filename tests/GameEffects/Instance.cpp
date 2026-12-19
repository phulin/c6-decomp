#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance.hpp"

#include "Database/Sqlite.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"

#include "Serialization/MessageStream.hpp"
#include "Serialization/ModifierStream.hpp"
#include "Serialization/StringStream.hpp"

#include <iostream>
#include <sstream>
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

void archivedModifiers(Simulation::Test::PlayerAmountFixture& fixture) {
    GameCore::AI::ValueManager values{};
    Serialization::IStream in{std::cin, values, {}};
    Serialization::OStream out{std::cout, values, {}};
    // Replay the full definition table independently of available gameplay factories.
    std::size_t arguments = 0;
    for (int i = 0; i < 2637; ++i) {
        GameEffects::ModifierDefinitionReference definition;
        in >> definition;
        arguments += definition->GetArguments().size();
        out << definition;
    }
    check(arguments == 6696, "archive argument count");

    // Project the Maori player onto the one live roster in this fixture.
    auto& game = fixture.effects;
    auto& system = game.GetModifierSystem();
    game.pool().SetNextInstanceId(348);
    auto player = fixture.objects.MakeObject(&fixture.game.players[0]);
    check(game.pool().FindObject(348) == player, "archive player pool identity");
    fixture.resources.ChangePreventHarvestResource(1);
    in >> system;
    std::string closing;
    Simulation::MessageStream::ReadString(in.bytes, closing);
    check(closing == "GAME_EFFECTS" && in.bytes.peek() == std::char_traits<char>::eof() &&
          system.GetNextModifierId() == 66789, "archive modifier boundary and next ID");
    {
        auto modifier = system.GetModifier(1152);
        check(system.GetAllModifiers().size() == 1 && modifier && modifier->GetOwner() == player &&
              modifier->GetDefinition()->GetId() == "TRAIT_MAORI_PREVENT_HARVEST" &&
              modifier->GetSubjects() == Objects{player} && modifier->GetTrackedObjects() == Objects{player} &&
              modifier->GetIgnoredObjects().empty() && modifier->IsActivated() && modifier->WasActivated() &&
              fixture.resources.IsPreventHarvestResource(), "archive player modifier and affected objects");
    }
    system.ClearModifier(1152);
    check(!fixture.resources.IsPreventHarvestResource(), "restored harvest ban was not applied twice");
}

void stockOwnerEffects(sqlite3* db, bool replay) {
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
    if (replay) return archivedModifiers(*fixture);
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

    {
        using Simulation::MessageStream::Write;
        using Simulation::MessageStream::WriteString;
        GameCore::AI::ValueManager values{};
        std::stringstream data;
        Serialization::IStream in{data, values, {}};
        std::ostringstream written;
        Serialization::OStream out{written, values, {}};
        const int owner = city->GetInstanceId();
        check(game.pool().FindObject(owner) == city, "city is pooled");
        const auto next = system.GetNextModifierId();
        Write(data, std::uint8_t{5});
        Write(data, 66789);
        Write(data, 2u);
        for (int i = 0; i < 2; ++i) {
            Write(data, std::uint8_t{3});
            WriteString(data, definition->GetId());
            Write(data, definition->GetTypeId());
            Write(data, false);
            Write(data, false);
            WriteString(data, "");
            WriteString(data, "");
            Write(data, 1u);
            WriteString(data, "a");
            WriteString(data, "Amount");
            WriteString(data, "2");
            WriteString(data, "ARGTYPE_IDENTITY");
            WriteString(data, "");
            WriteString(data, "");
            Write(data, false);
            Write(data, std::uint16_t{0});
            Write(data, std::uint16_t{0});
            Write(data, false);
        }
        Write(data, 3u);
        for (int id = 309; id <= 311; ++id) {
            Write(data, owner);
            Write(data, id == 310 ? 1u : 0u);
            Write(data, 1u);
            Write(data, owner);
            Write(data, true);
            Write(data, true);
            Write(data, id);
            Write(data, 1u);
            Write(data, owner);
            Write(data, 0u);
        }
        const auto expected = data.str();
        data.put('!');
        housing = 9;
        check(&(in >> system) == &in && data.get() == '!' && system.GetNextModifierId() == 66789 &&
              housing == 9, "load active modifiers without replay");
        {
            auto a = system.GetModifier(309), b = system.GetModifier(310), c = system.GetModifier(311);
            check(a && b && c && a->GetDefinition() == c->GetDefinition() &&
                  a->GetDefinition() != b->GetDefinition() && a->GetDefinition() != definition &&
                  a->GetOwner() == city && a->GetSubjects() == Objects{city} &&
                  a->GetTrackedObjects() == Objects{city}, "definition pointer identity and pooled objects");
            check(&(out << system) == &out && written.str() == expected, "modifier wire order");
        }
        for (int id = 309; id <= 311; ++id) system.ClearModifier(id);
        check(housing == 3 && city->GetOwnedModifiers().empty(), "restored effects removed exactly once");
        system.SetNextModifierId(next);
    }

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

void stockCombatEffects(sqlite3* db, GameCore::Context::Instance& context) {
    // Stock XP2 dynamic rows, arguments and requirement trees.
    check(!sqlite3_exec(db, R"(
        INSERT INTO Types VALUES
            ('COLLECTION_PLAYER_COMBAT', -327288896), ('COLLECTION_UNIT_COMBAT', -1966494364),
            ('EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER', -182349635), ('MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH', -1889105973),
            ('EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD', -1982297785), ('MODIFIER_PLAYER_UNITS_ADJUST_POST_COMBAT_YIELD', 111617181),
            ('REQUIREMENTSET_TEST_ALL', -1116364298), ('REQUIREMENTSET_TEST_ANY', -492951649),
            ('REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES', 1121599841), ('REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES', -1388312466),
            ('REQUIREMENT_PLAYER_IS_ATTACKING', -918459071), ('REQUIREMENT_REQUIREMENTSET_IS_MET', -1805287312);
        INSERT INTO DynamicModifiers VALUES
            ('MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH','COLLECTION_UNIT_COMBAT','EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER'),
            ('MODIFIER_PLAYER_UNITS_ADJUST_POST_COMBAT_YIELD','COLLECTION_PLAYER_COMBAT','EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD');
        INSERT INTO Modifiers VALUES
            ('ANTI_CAVALRY_COMBAT_BONUS','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'ANTI_CAVALRY_OPPONENT_REQUIREMENTS',NULL,NULL),
            ('BATTLECRY_BONUS_VS_MELEE_RANGED','MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH',0,0,0,0,NULL,'BATTLECRY_REQUIREMENTS',NULL,NULL),
            ('NATIVECONQUEST_ADJUSTPOSTCOMBATYIELD','MODIFIER_PLAYER_UNITS_ADJUST_POST_COMBAT_YIELD',0,0,0,0,NULL,NULL,NULL,NULL);
        INSERT INTO ModifierArguments VALUES
            ('ANTI_CAVALRY_COMBAT_BONUS','Amount','10','ARGTYPE_IDENTITY',NULL,NULL),
            ('BATTLECRY_BONUS_VS_MELEE_RANGED','Amount','7','ARGTYPE_IDENTITY',NULL,NULL),
            ('NATIVECONQUEST_ADJUSTPOSTCOMBATYIELD','OnlyWhenDefeatedEarlierEraUnit','1','ARGTYPE_IDENTITY',NULL,NULL),
            ('NATIVECONQUEST_ADJUSTPOSTCOMBATYIELD','PercentDefeatedStrength','50','ARGTYPE_IDENTITY',NULL,NULL),
            ('NATIVECONQUEST_ADJUSTPOSTCOMBATYIELD','YieldType','YIELD_GOLD','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO RequirementSets VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','REQUIREMENTSET_TEST_ANY'),
            ('BATTLECRY_REQUIREMENTS','REQUIREMENTSET_TEST_ALL'), ('BATTLECRY_OPPONENT_REQUIREMENTS','REQUIREMENTSET_TEST_ANY');
        INSERT INTO Requirements VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_HC','REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES',0,0,0,0,0,1,0),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_LC','REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES',0,0,0,0,0,1,0),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_RC','REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES',0,0,0,0,0,1,0),
            ('PLAYER_IS_ATTACKER_REQUIREMENTS','REQUIREMENT_PLAYER_IS_ATTACKING',0,0,0,0,0,1,0),
            ('BATTLECRY_OPPONENT_REQUIREMENTS_MET','REQUIREMENT_REQUIREMENTSET_IS_MET',0,0,0,0,0,1,0),
            ('OPPONENT_IS_PROMOTION_CLASS_MELEE','REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES',0,0,0,0,0,1,0),
            ('OPPONENT_RANGED_REQUIREMENT','REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES',0,0,0,0,0,1,0),
            ('OPPONENT_ANTI_CAVALRY_REQUIREMENT','REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES',0,0,0,0,0,1,0);
        INSERT INTO RequirementArguments VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_HC','Tag','CLASS_HEAVY_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_LC','Tag','CLASS_LIGHT_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENT_RC','Tag','CLASS_RANGED_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL),
            ('BATTLECRY_OPPONENT_REQUIREMENTS_MET','RequirementSetId','BATTLECRY_OPPONENT_REQUIREMENTS','ARGTYPE_IDENTITY',NULL,NULL),
            ('OPPONENT_IS_PROMOTION_CLASS_MELEE','UnitPromotionClass','PROMOTION_CLASS_MELEE','ARGTYPE_IDENTITY',NULL,NULL),
            ('OPPONENT_RANGED_REQUIREMENT','UnitPromotionClass','PROMOTION_CLASS_RANGED','ARGTYPE_IDENTITY',NULL,NULL),
            ('OPPONENT_ANTI_CAVALRY_REQUIREMENT','UnitPromotionClass','PROMOTION_CLASS_ANTI_CAVALRY','ARGTYPE_IDENTITY',NULL,NULL);
        INSERT INTO RequirementSetRequirements VALUES
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','ANTI_CAVALRY_OPPONENT_REQUIREMENT_HC'),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','ANTI_CAVALRY_OPPONENT_REQUIREMENT_LC'),
            ('ANTI_CAVALRY_OPPONENT_REQUIREMENTS','ANTI_CAVALRY_OPPONENT_REQUIREMENT_RC'),
            ('BATTLECRY_REQUIREMENTS','PLAYER_IS_ATTACKER_REQUIREMENTS'),
            ('BATTLECRY_REQUIREMENTS','BATTLECRY_OPPONENT_REQUIREMENTS_MET'),
            ('BATTLECRY_OPPONENT_REQUIREMENTS','OPPONENT_IS_PROMOTION_CLASS_MELEE'),
            ('BATTLECRY_OPPONENT_REQUIREMENTS','OPPONENT_RANGED_REQUIREMENT'),
            ('BATTLECRY_OPPONENT_REQUIREMENTS','OPPONENT_ANTI_CAVALRY_REQUIREMENT');
    )", nullptr, nullptr, nullptr), "stock combat rules");
    using GameCore::Utilities::MakeHash;
    using namespace Simulation::Combat;
    context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto ability = std::make_unique<GameCore::Definition::UnitAbility>();
    ability->SetUnitAbilityType("ABILITY_ANTI_CAVALRY");
    ability->SetCollectionIndex(0);
    const_cast<GameCore::Definition::UnitAbilityCollection&>(GameCore::Definitions::GetUnitAbilityDefinitions()).push_back(std::move(ability));
    auto& defs = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
    for (auto name : {"UNIT_SPEARMAN", "UNIT_HORSEMAN", "UNIT_WARRIOR"}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetUnitType(name);
        row->SetCollectionIndex(defs.size());
        defs.push_back(std::move(row));
    }
    defs.m_Definitions[0]->SetPromotionClass("PROMOTION_CLASS_ANTI_CAVALRY");
    defs.m_Definitions[1]->SetPromotionClass("PROMOTION_CLASS_LIGHT_CAVALRY");
    defs.m_Definitions[2]->SetPromotionClass("PROMOTION_CLASS_MELEE");
    using Tags = GameCore::Tag::Repository;
    context.m_pkTags = std::make_unique<Tags>(Tags{
        {"UNIT_HORSEMAN"}, {"CLASS_LIGHT_CAVALRY"}, {{defs.At(1)->GetTypeHash(), 0}}, {{0, 0}}});
    auto gold = std::make_unique<GameCore::Definition::Yield>();
    gold->SetYieldType("YIELD_GOLD");
    gold->SetCollectionIndex(2);
    const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions()).push_back(std::move(gold));

    auto f = std::make_unique<Simulation::Test::ConstructionFixture>();
    auto unit = [&](int player, int type, unsigned id) -> GameCore::Unit::Instance& {
        f->processor.players[player].valid = true;
        f->game.player_to_index[player] = f->game.players[player].id = player;
        auto& unit = f->grants.State(player).units.try_emplace(id, GameCore::Unit::Instance{player, type, id}).first->second;
        unit.roster = &f->grants;
        return unit;
    };
    auto& spear = unit(0, 0, 4);
    auto& horse = unit(1, 1, 4);
    auto& warrior = unit(1, 2, 5);
    auto& other = unit(0, 0, 6);
    auto& cavalry = unit(0, 1, 8);
    Events::Objects objects{f->cities, f->yields, {}};
    std::weak_ptr<GameEffects::Objects::ModifierObject> outstanding;
    int destroyed = 0;
    {
        GameEffects::Instance effects{objects.pool, {.objects = &objects}};
        auto& proposals = effects.GetCombatProposals();
        auto& system = effects.GetModifierSystem();
        Events::GameplayEvents events{objects, system};
        events.BindUnitEffects();
        objects.rules[{Events::Source::ability, 0}] = {MakeHash("ABILITY_ANTI_CAVALRY"), {"ANTI_CAVALRY_COMBAT_BONUS"}};
        objects.rules[{Events::Source::promotion, 2}] = {MakeHash("PROMOTION_BATTLECRY"), {"BATTLECRY_BONUS_VS_MELEE_RANGED"}};
        objects.rules[{Events::Source::policy, 3}] = {MakeHash("POLICY_NATIVE_CONQUEST"), {"NATIVECONQUEST_ADJUSTPOSTCOMBATYIELD"}};
        const auto draws = f->gameplay.GetCallCount();
        spear.veteran.abilities.resize(1);
        f->grants.abilities = {{.tags = {MakeHash("CLASS_ANTI_CAVALRY")}}};
        f->grants.types.resize(3);
        f->grants.unit_tags[0] = {MakeHash("CLASS_ANTI_CAVALRY")};
        f->grants.AddInitialAbilities(spear);
        Simulation::PlayerPromotions promotions{f->gameplay, 1, {}, {}};
        bool ready = false, notify = false;
        GameCore::Unit::Experience xp{warrior, warrior.health, promotions, ready, notify};
        xp.report = [&](auto, int type) {
            check(xp.HasPromotion(type) && system.GetAllModifiers().size() == 2, "promotion dispatch precedes report");
        };
        xp.SetPromotion(2);
        events.OnPolicyEnacted_AttachGameEffects(&f->game.players[0], 3);
        check(system.GetAllModifiers().size() == 3 && proposals.objects == &objects, "three combat owners at startup");
        MeleeContext combat{};
        combat.proposals = &proposals;
        check(GetAttackStrengthModifier(spear.health, horse.health, f->p, combat) == 10 * 256 &&
              GetDefenseStrengthModifier(spear.health, horse.health, f->p, combat) == 10 * 256 &&
              !GetAttackStrengthModifier(other.health, horse.health, f->p, combat), "anti-cavalry uses the full unit key");
        check(GetAttackStrengthModifier(warrior.health, spear.health, f->p, combat) == 7 * 256 &&
              !GetDefenseStrengthModifier(warrior.health, spear.health, f->p, combat) &&
              !GetAttackStrengthModifier(warrior.health, cavalry.health, f->p, combat) &&
              !GetAttackStrengthModifier(spear.health, warrior.health, f->p, combat), "Battlecry is limited to eligible attacks");
        const auto active = proposals.ProposeCombat({warrior.health, other.health, f->p, CombatType::melee});
        const auto* info = proposals.GetCombatInfo(active);
        check(info && info->defense_yields.size() == 1 && info->attack_yields.empty() && info->attack == 7 &&
              info->defense_yields[0].yield == 2 && info->defense_yields[0].percent_defeated_strength == 50 &&
              info->defense_yields[0].earlier_era_only, "policy follows the player across units");
        proposals.ForgetCombat(active);
        check(proposals.GetCollection().empty() && effects.GetRequirementSystem().GetAllRequirementSets().empty(),
              "proposal subjects and requirement sets released");
        for (const auto& modifier : system.GetAllModifiers())
            check(modifier->GetSubjects().empty(), "forgotten subject removed from modifier");
        check(spear.RemoveAbilityCount(GameCore::UnitAbilityTypes{0}), "remove last ability count");
        f->game.GetSignals().unit_promotion_revoked.Emit(&warrior, 2);
        events.OnPolicyRetracted_DetachGameEffects(&f->game.players[0], 3);
        check(system.GetAllModifiers().empty() && !GetAttackStrengthModifier(warrior.health, spear.health, f->p, combat) &&
              !GetAttackStrengthModifier(spear.health, horse.health, f->p, combat) &&
              f->gameplay.GetCallCount() == draws, "revoked combat effects stay detached without RNG draws");

        f->grants.AddInitialAbilities(spear);
        const auto last = proposals.ProposeCombat({spear.health, horse.health, f->p, CombatType::melee});
        check(proposals.GetCombatInfo(last)->attack == 10, "reactivated bonus before shutdown");
        outstanding = proposals.GetCollection().front();
        proposals.destroyed = [&destroyed](auto, auto&) { ++destroyed; };
    }
    check(destroyed == 1 && outstanding.expired() && f->grants.unit_services.expired(),
          "shutdown forgets outstanding combat and releases the unit service");
}

void catalog(bool replay) {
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
    stockCombatEffects(raw, fixture.context);
    stockOwnerEffects(raw, replay);
}
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--modifiers") {
        catalog(true);
        return 0;
    }
    signals();
    catalog(false);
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

    struct TestMetaModifier final : GameEffects::IModifier {
        int id = 1;
        bool active = false, was_active = false;
        FAutoArchive archive{this, "TestMetaModifier"};
        std::string last_field;
        GameEffects::ModifierObjectReference last_subject;
        int GetInstanceId() const override { return id; }
        void SetInstanceId(int value) override { id = value; }
        void Activate() override { active = was_active = true; }
        void Deactivate() override { active = false; }
        bool IsActivated() const override { return active; }
        bool WasActivated() const override { return was_active; }
        void Disable() override { active = false; }
        FAutoArchive& GetAutoArchive() override { return archive; }
        bool GetMetaDataValue(const std::string& field, GameEffects::ModifierObjectReference subject,
                              GameCore::FixedPoint& value) const override {
            auto* self = const_cast<TestMetaModifier*>(this);
            self->last_field = field;
            self->last_subject = subject;
            if (field == "Amount") {
                value = subject ? GameCore::FixedPoint::FromRaw(768) : GameCore::FixedPoint::FromRaw(256);
                return true;
            }
            return false;
        }
        bool GetMetaDataValue(const std::string& field, GameEffects::ModifierObjectReference subject,
                              std::string& value) const override {
            auto* self = const_cast<TestMetaModifier*>(this);
            self->last_field = field;
            self->last_subject = subject;
            if (field == "Text") {
                value = subject ? "subject-text" : "base-text";
                return true;
            }
            return false;
        }
    };

    auto meta_mod = std::make_shared<TestMetaModifier>();
    GameEffects::ModifierReference mod_ref = meta_mod;
    GameCore::FixedPoint fp;
    std::string str;
    check(game.GetMetaDataProvider().GetValue(mod_ref, "Amount", fp) && fp.raw == 256 &&
          meta_mod->last_field == "Amount" && !meta_mod->last_subject,
          "MetaDataProvider numeric overload without subject");
    check(game.GetMetaDataProvider().GetValue(mod_ref, "Text", str) && str == "base-text" &&
          meta_mod->last_field == "Text" && !meta_mod->last_subject,
          "MetaDataProvider string overload without subject");
    check(game.GetMetaDataProvider().GetValue(mod_ref, "Amount", object, fp) && fp.raw == 768 &&
          meta_mod->last_subject == object,
          "MetaDataProvider numeric overload with subject");
    check(game.GetMetaDataProvider().GetValue(mod_ref, "Text", object, str) && str == "subject-text" &&
          meta_mod->last_subject == object,
          "MetaDataProvider string overload with subject");
    check(!game.GetMetaDataProvider().GetValue(mod_ref, "Missing", fp) &&
          !game.GetMetaDataProvider().GetValue(mod_ref, "Missing", object, str),
          "MetaDataProvider forwards false on missing metadata");
}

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
