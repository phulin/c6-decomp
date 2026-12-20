#include "GameCore/Definition/Happiness.hpp"
#include "GameEffects/Effects/GreatPeople.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"

#include <iostream>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace Simulation;
using namespace Simulation::GreatPeople;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

void add_class(const char* name, unsigned index) {
    using namespace GameCore::Definition;
    auto row = std::make_unique<GreatPersonClass>();
    row->SetGreatPersonClassType(name);
    row->SetCollectionIndex(index);
    const_cast<GreatPersonClassCollection&>(GameCore::Definitions::GetGreatPersonClassDefinitions()).push_back(std::move(row));
}

template<class Product>
GameEffects::ModifierEffectReference create(Test::CityProductionFixture& f, GameEffects::ArgumentList args) {
    f.definition->arguments = std::move(args);
    GameEffects::Factories::EffectFactory<Product> factory;
    auto product = factory.Create(f.params);
    check(product && !product->Apply(f.owner, 1) && !product->Remove(f.owner, 1), "reject untyped subject");
    return product;
}

struct ActivePeople {
    Components::Context parent;
    Components::Game registry{parent, {}};
    GameCore::Game::Instance active;
    GameCore::Game::Instance* previous = GameCore::Context::Globals::ms_pkCurrentGame;

    ActivePeople() {
        registry.great_people_index = registry.GetComponentCount();
        registry.AddComponent(GameCore::Game::GreatPeople::CreateComponent(), "GreatPeople");
        active.components = &registry;
        GameCore::Context::Globals::ms_pkCurrentGame = &active;
    }

    ~ActivePeople() { GameCore::Context::Globals::ms_pkCurrentGame = previous; }
};

void player_effects() {
    ActivePeople active;
    auto& game = *GameCore::Game::GreatPeople::Edit(active.registry);
    game.classes.resize(2);
    Player owner{.id = 1, .alive = true, .can_earn_great_people = true};
    GameCore::Player::GreatPeoplePoints p{game, &owner};
    game.past.timeline = {{0, 1}, {1, 0}, {1, 1}};

    using namespace GameEffects::Effects;
    Test::PlayerAmountFixture live;
    live.upkeep.great_people.emplace(p, Simulation::PlotYield::YieldTypes{});
    const auto& recipient = live.recipient;
    add_class("GREAT_PERSON_CLASS_ARTIST", 1);
    auto yield = std::make_unique<GameCore::Definition::Yield>();
    yield->SetYieldType("YIELD_FAITH");
    yield->SetCollectionIndex(3);
    const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions()).push_back(std::move(yield));
    auto earned = create<AdjustPlayerYieldModifierPerEarnedGreatPerson>(
        live, {{"YieldType", "YIELD_FAITH"}, {"Amount", "2.99609375"}});
    check(earned->Apply(recipient, 1) && p.GetYieldModifierFromEarnedGreatPeople(3) == 1024 &&
          earned->Remove(recipient, 1) && !p.GetYieldModifierPerEarnedGreatPerson(3), "whole percent per recipient");
    live.definition->arguments = {{"Amount", "-0.00390625"}};
    check(earned->Initialize(live.params) && earned->Apply(recipient, 1) &&
          p.GetYieldModifierPerEarnedGreatPerson(0) == -256 && earned->Remove(recipient, 1) &&
          !p.GetYieldModifierPerEarnedGreatPerson(0), "negative fraction floors, yield defaults to zero");
    live.definition->arguments = {{"Amount", "-8388608"}};
    check(earned->Initialize(live.params) && earned->Apply(recipient, 1) &&
          earned->Remove(recipient, 1) && !p.GetYieldModifierPerEarnedGreatPerson(0), "wrapped Q8 inverse");
    auto discount = create<AdjustGreatPersonPatronageDiscountPercent>(
        live, {{"YieldType", "YIELD_FAITH"}, {"Amount", "125.015625"}});
    check(!discount->Apply(recipient, 1) && p.GetPatronageDiscountPercent(3) == 100 &&
          !discount->Remove(recipient, 1) && !p.GetPatronageDiscountPercent(3),
          "false return despite clamped patronage changes");
    auto percent = create<AdjustGreatPersonPointPercent>(
        live, {{"GreatPersonClassType", "GREAT_PERSON_CLASS_ARTIST"}, {"Amount", "25.99609375"}});
    check(!percent->Apply(recipient, 1) && p.GetBonusPointsPerTurnPercent(1) == 25, "local bonus percent");
    auto each = create<AdjustGreatPersonPoints>(
        live, {{"GreatPersonClassType", "GREAT_PERSON_CLASS_ARTIST"}, {"Amount", "4.99609375"}});
    check(!each->Apply(recipient, 1) && p.GetBonusPointsPerTurn(1) == 1024 &&
          p.CalculatePointsPerTurn(1) == 1280, "apply whole points before the percentage");
    auto block = create<AdjustNoGreatPersonPoints>(live, {});
    check(block->Apply(recipient, 1) && !p.IsGreatPersonClassNoPoints(none), "absent exclusion ignored");
    live.definition->arguments = {{"GreatPersonClassType", "GREAT_PERSON_CLASS_ARTIST"}};
    check(block->Initialize(live.params) && block->Apply(recipient, 1) && block->Apply(recipient, 1) &&
          block->Remove(recipient, 1) && !p.CalculatePointsPerTurn(1) &&
          block->Remove(recipient, 1) && p.CalculatePointsPerTurn(1) == 1280,
          "only remove one matching class exclusion");
    check(!percent->Remove(recipient, 1) && !p.GetBonusPointsPerTurnPercent(1) &&
          !each->Remove(recipient, 1) && !p.GetBonusPointsPerTurn(1), "false removal results");
    live.definition->arguments = {{"GreatPersonClassType", "UNKNOWN"}, {"Amount", "2"}};
    check(each->Initialize(live.params) && !each->Apply(recipient, 1) && !p.GetBonusPointsPerTurn(0) &&
          !p.GetBonusPointsPerTurn(1), "unknown class clears previous class without changing player points");
    auto refund = create<AdjustGreatPersonPointsRefundPercent>(live, {{"Amount", "33.02734375"}});
    check(!refund->Apply(recipient, 1) && p.GetPointsRefundPercent() == 33 &&
          !refund->Remove(recipient, 1) && !p.GetPointsRefundPercent(), "refund percent");
    Int reports = 0;
    game.report_points = [&](Int player) { check(player == 1, "free points owner"); ++reports; };
    auto free = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerFreeGreatPersonPoints>(live, "-0.00390625");
    check(free->Apply(live.recipient, 0) && p.GetPointsTotal(0) == -256 && p.GetPointsTotal(1) == -256 &&
          free->Remove(live.recipient, 0) && !p.GetFreeGreatPersonPoints() && reports == 2, "free points apply to all classes");
    auto era = std::make_unique<GameCore::Definition::Era>();
    era->SetEraType("ERA_MODERN");
    era->SetCollectionIndex(4);
    const_cast<GameCore::Definition::EraCollection&>(GameCore::Definitions::GetEraDefinitions()).push_back(std::move(era));
    auto guarantee = create<AdjustGreatPersonGuarantee>(live, {});
    check(&GameCore::Game::GreatPeople::Edit() == &game && guarantee->Apply(recipient, 1) &&
          game.guarantees.empty(), "no class, no guarantee");
    live.definition->arguments = {{"GreatPersonClassType", "GREAT_PERSON_CLASS_ARTIST"}, {"EraType", "ERA_MODERN"}};
    check(guarantee->Initialize(live.params) && guarantee->Apply(recipient, 1) && !guarantee->SupportsRemove() &&
          !guarantee->Remove(recipient, 1) && game.guarantees.size() == 1 && game.guarantees[0].player == 0 &&
          game.guarantees[0].person_class == 1 && game.guarantees[0].era == 4, "permanent class guarantee");
    live.definition->arguments.pop_back();
    check(guarantee->Initialize(live.params) && guarantee->Apply(recipient, 1) &&
          game.guarantees.size() == 2 && game.guarantees.back().era == none, "era omitted on reinitialization");
}

void dispatch() {
    using GameCore::Utilities::MakeHash;
    GameCore::Game::GreatPeople game;
    game.classes.resize(2);
    Player owner{.id = 0, .alive = true, .can_earn_great_people = true};
    GameCore::Player::GreatPeoplePoints points{game, &owner};
    Test::PlayerAmountFixture live;
    live.upkeep.great_people.emplace(points, Simulation::PlotYield::YieldTypes{});
    add_class("GREAT_PERSON_CLASS_ARTIST", 1);

    constexpr std::array names{
        "EFFECT_ADJUST_GREAT_PERSON_GUARANTEE", "EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT",
        "EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT", "EFFECT_ADJUST_GREAT_PERSON_POINTS",
        "EFFECT_ADJUST_GREAT_PERSON_POINTS_REFUND_PERCENT", "EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER",
        "EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS", "EFFECT_ADJUST_NO_GREAT_PERSON_POINTS"
    };
    Modifiers::ModifierRegistry registry;
    for (auto it = names.rbegin(); it != names.rend(); ++it)
        registry.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(*it), MakeHash(*it)});
    const auto type = MakeHash("MODIFIER_PLAYER_ADJUST_GREAT_PERSON_POINTS");
    registry.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(names[3]), type});
    Modifiers::RegisterEffects(registry, live.effects);
    check(registry.effects.size() == names.size(), "one factory per effect");
    for (unsigned i = 0; i < names.size(); ++i)
        check(registry.effects[i]->type == MakeHash(names[i]), "native registration order");

    auto& system = live.effects.GetModifierSystem();
    system.Initialize(registry);
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->id = "FRESCOES_GREATARTISTPOINTS";
    def->type = type;
    def->arguments = {{"Amount", "2"}, {"GreatPersonClassType", "GREAT_PERSON_CLASS_ARTIST"}};
    system.AddModifierDefinition(def);
    auto player = live.objects.MakeObject(&live.game.players[0]);
    auto attached = system.AttachModifier(player, def->id, true);
    check(!attached.code && attached.modifier && points.CalculatePointsPerTurn(1) == 512 &&
          !points.CalculatePointsPerTurn(0), "Frescoes applies despite the native false return");
    system.ClearModifier(attached.modifier);
    check(points.CalculatePointsPerTurn(1) == 512, "retained modifier still owns the effect");
    attached.modifier.reset();
    check(!points.CalculatePointsPerTurn(1) && player->GetOwnedModifiers().empty(), "last release removes Frescoes");
}

void stock(const char* path) {
    namespace col = Modifiers::Collections;
    using GameCore::Utilities::MakeHash;
    sqlite3* raw = nullptr;
    const auto rc = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!rc, "open gameplay catalog read-only");
    Test::PlayerAmountFixture f;
    auto& context = f.catalog.context;
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context.LoadCatalogs();
    {
        const auto& classes = GameCore::Definitions::GetGreatPersonClassDefinitions();
        const int artist = classes.FindIndex("GREAT_PERSON_CLASS_ARTIST");
        const int prophet = classes.FindIndex("GREAT_PERSON_CLASS_PROPHET");
        check(artist >= 0 && prophet >= 0, "stock person classes");
        ActivePeople active;
        auto& game = *GameCore::Game::GreatPeople::Edit(active.registry);
        game.classes.resize(classes.size());
        Player owner{.id = 0, .alive = true, .can_earn_great_people = true};
        GameCore::Player::GreatPeoplePoints points{game, &owner};
        f.upkeep.great_people.emplace(points, Simulation::PlotYield::YieldTypes{});
        DistrictConstruction::Placed site{f.yields, *f.p, classes.size()};
        site.work.SetLocation(f.map, f.p->location.x, f.p->location.y);
        site.work.id = 77;
        site.work.city_id = f.city.GetID();
        f.objects.district = [&](auto key) {
            return key == site.work.GetComponentID(f.yields) ? &site.instance : nullptr;
        };
        col::Roster roster;
        Congress::EmergencyStore emergencies;
        GameCore::Game::DiplomaticRelations relations{2};
        col::DiplomaticRoster groups{roster, emergencies, relations};
        Modifiers::EffectBindings bindings;
        auto& collections = bindings.modifiers.collections;
        for (const auto* name : {"COLLECTION_PLAYER_CITIES", "COLLECTION_CITY_DISTRICTS", "COLLECTION_MAJOR_PLAYERS"})
            collections.push_back(std::make_shared<Modifiers::CollectionFactory>(roster.Factory(MakeHash(name), name).value()));
        const char* alliance = "COLLECTION_ALLIANCE_DISTRICTS";
        collections.push_back(std::make_shared<Modifiers::CollectionFactory>(groups.Factory(MakeHash(alliance), alliance).value()));
        GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
        auto& system = effects.GetModifierSystem();
        auto player = f.objects.MakeObject(&f.game.players[0]);
        auto city = f.objects.MakeObject(&f.city);
        auto district = f.objects.MakeObject(&site.instance);

        // Choose resolved subjects here. Conditional and alliance rows still depend on
        // collection membership and requirement evaluation during a turn.
        auto rows = effects.GetDatabaseUtility().GetModifierDefinitions(R"(
            SELECT ModifierId FROM Modifiers JOIN DynamicModifiers USING (ModifierType)
            WHERE EffectType IN (
                'EFFECT_ADJUST_GREAT_PERSON_GUARANTEE', 'EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT',
                'EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT', 'EFFECT_ADJUST_GREAT_PERSON_POINTS',
                'EFFECT_ADJUST_GREAT_PERSON_POINTS_REFUND_PERCENT', 'EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER',
                'EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS', 'EFFECT_ADJUST_NO_GREAT_PERSON_POINTS')
            ORDER BY Modifiers.rowid)");
        check(rows.size() == 71, "stock Great Person effect rows");
        for (const auto& row : rows) {
            auto dynamic = system.GetLibrary().GetModifierFactoryByType(row->GetTypeId());
            check(dynamic && dynamic->effect, row->GetId().c_str());
            const auto type = dynamic->GetEffectTypeId();
            const bool zone = type == MakeHash("EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS");
            const bool local = type == MakeHash("EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER");
            const bool guarantee = type == MakeHash("EFFECT_ADJUST_GREAT_PERSON_GUARANTEE");
            const bool block = type == MakeHash("EFFECT_ADJUST_NO_GREAT_PERSON_POINTS");
            const auto& subject = zone ? district : local ? city : player;
            auto effect = dynamic->effect->create(row, zone ? city : player);
            check(effect && effect->apply(subject, 1) == (zone || local || guarantee || block), row->GetId().c_str());
            if (row->GetId() == "DIVINE_SPARK_HOLY_SITE_MODIFIER")
                check(site.instance.PointChanges()[prophet].GetRaw() == 256, "stock Divine Spark prophet delta");
            if (row->GetId() == "DIVINE_SPARK_SCIENTIST_MODIFIER")
                check(points.GetBonusPointsPerTurn(classes.FindIndex("GREAT_PERSON_CLASS_SCIENTIST")) == 256,
                      "stock Divine Spark scientist delta");
            check(effect->remove(subject, 1) == (zone || local || block), row->GetId().c_str());
        }
        check(game.guarantees.size() == 1 && game.guarantees[0].person_class == prophet &&
              game.guarantees[0].era == none, "stock prophet guarantee survives removal");
        auto attached = system.AttachModifier(player, "FRESCOES_GREATARTISTPOINTS", true);
        check(!attached.code && attached.modifier && points.CalculatePointsPerTurn(artist) == 512,
              "Frescoes from gameplay catalog");
        system.ClearModifier(attached.modifier);
        attached.modifier.reset();
        check(!points.CalculatePointsPerTurn(artist), "Frescoes release from gameplay catalog");
        const auto scientist = int(classes.FindIndex("GREAT_PERSON_CLASS_SCIENTIST"));
        auto library = system.AttachModifier(player, "GREATLIBRARY_BOOST_SCIENTIST", true);
        check(!library.code && library.modifier && scientist >= 0 &&
              points.earned_boosts == eastl::vector<GreatPersonEarnedBoost>{{scientist, true, true}},
              "Great Library stores the foreign scientist technology filter");
        system.ClearModifier(library.modifier);
        library.modifier.reset();
        check(points.earned_boosts.empty(), "Great Library release removes its scientist filter");
        const auto calls = f.gameplay.calls;
        auto seoul = system.AttachModifier(player, "MINOR_CIV_SEOUL_TECH_BOOST_BONUS", true);
        check(!seoul.code && seoul.modifier && f.upkeep.techs.free_boosts_on_new_era == 1 &&
              f.gameplay.calls == calls, "Seoul defers its free technology boost");
        system.ClearModifier(seoul.modifier);
        seoul.modifier.reset();
        check(!f.upkeep.techs.free_boosts_on_new_era && f.gameplay.calls == calls, "Seoul release preserves RNG");
    }
    context.ShutdownGame();
    context.Uninitialize();
}

void cities() {
    Test::CityProductionFixture f;
    f.game.players[0].id = 0;
    add_class("GREAT_PERSON_CLASS_PROPHET", 1);
    auto& record = f.city;
    record.yields.emplace(record.city, record.citizens, record.queue, f.yields, record.plot_state);
    auto& yields = *record.yields;
    DistrictConstruction::Placed site{f.yields, *f.p, 2};
    auto& state = site.state;
    auto& work = site.work;
    work.SetLocation(f.map, f.p->location.x, f.p->location.y);
    work.SetType(1);
    work.SetComplete(true, false, nullptr);
    District district{.type = none, .instance = &work};
    CityView view{.districts = {&district, 1}, .happiness = Happiness::Happy, .record = &record};
    GameCore::Game::GreatPeople game;
    game.classes.resize(2);
    game.district_rules = {{1, 1, 4}};
    Player owner{.id = 0, .alive = true, .can_earn_great_people = true, .cities = {&view, 1}};
    GameCore::Player::GreatPeoplePoints p{game, &owner};

    auto percent = create<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>(f, {{"Amount", "25.03125"}});
    auto& dirty = Test::ComponentDirty(f, "m_iGreatPersonPointBonusPercent");
    dirty = false;
    check(percent->Apply(f.subject, 1) && dirty && record.GetGreatPersonPointBonusPercent() == 25 &&
          p.CalculatePointsPerTurn(1) == 5 * 256, "live district and city percent");
    auto happy = std::make_unique<GameCore::Definition::Happiness>();
    happy->SetHappinessType("HAPPY");
    happy->SetCollectionIndex(unsigned(Happiness::Happy));
    const_cast<GameCore::Definition::HappinessCollection&>(GameCore::Definitions::GetHappinessDefinitions()).push_back(std::move(happy));
    auto mood = create<GameEffects::Effects::AdjustCityHappinessGreatPerson>(f, {
        {"HappinessType", "HAPPY"}, {"GreatPersonClassType", "GREAT_PERSON_CLASS_PROPHET"}, {"Amount", "2.99609375"}});
    check(mood->Apply(f.subject, 2) &&
          p.CalculatePointsPerTurn(1) == 7 * 256 && !p.CalculatePointsPerTurn(0) &&
          mood->Remove(f.subject, 2) && p.CalculatePointsPerTurn(1) == 7 * 256,
          "happiness follows the city percentage and a positive removal does nothing");
    dirty = false;
    f.definition->arguments.back().value = "-0.00390625";
    check(mood->Initialize(f.params) && mood->Apply(f.subject, 2) &&
          yields.happiness_modifiers.size() == 1 && mood->Remove(f.subject, 2) && yields.happiness_modifiers.empty() &&
          percent->Remove(f.subject, 1) && dirty && !record.GetGreatPersonPointBonusPercent(), "negative removal reaches the city list");

    site.instance.SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(1), GameCore::FixedPoint::FromRaw(-17));
    check(p.CalculatePointsPerTurn(1) == 1007, "district setter reaches player scoring without rounding");
    site.instance.SetGreatPersonPointChange(GameCore::GreatPersonClassTypes(1), GameCore::FixedPoint{});
    work.id = 77;
    f.objects.district = [&](GameCore::Player::ComponentID key) {
        return key == work.GetComponentID(f.yields) ? work.native : nullptr;
    };
    auto subject = f.objects.MakeObject(&site.instance);
    auto effect = create<GameEffects::Effects::AdjustDistrictGreatPersonPoints>(
        f, {{"Amount", "1"}, {"GreatPersonClassType", "GREAT_PERSON_CLASS_PROPHET"}});
    check(effect->Apply(subject, 1) && p.CalculatePointsPerTurn(1) == 1280 && !p.CalculatePointsPerTurn(0),
          "Divine Spark holy site class points");
    work.id = 78;
    check(!effect->Remove(subject, 1) && p.CalculatePointsPerTurn(1) == 1280, "stale district rejected");
    work.id = 77;
    check(effect->Remove(subject, 1) && p.CalculatePointsPerTurn(1) == 1024, "live district removal");
    f.definition->arguments = {{"Multiplicative", "true"}, {"GreatPersonClassType", "GREAT_PERSON_CLASS_PROPHET"},
                               {"Amount", "0.50390625"}};
    check(effect->Initialize(f.params) && effect->Apply(subject, 1) && site.instance.PointChanges()[1].GetRaw() == 129 &&
          p.CalculatePointsPerTurn(1) == 1153 && effect->Remove(subject, 1) && !site.instance.PointChanges()[1].GetRaw(),
          "class-specific fractional change takes priority");
    f.definition->arguments = {{"Multiplicative", "true"}, {"Amount", "25"}};
    check(effect->Initialize(f.params) && effect->Apply(subject, 1) && site.instance.GetGreatPersonPointMultiplier() == 25 &&
          p.CalculatePointsPerTurn(1) == 1280 && effect->Remove(subject, 1) && !site.instance.GetGreatPersonPointMultiplier(),
          "classless multiplier");
    f.definition->arguments = {{"Amount", "1.99609375"}};
    check(effect->Initialize(f.params) && effect->Apply(subject, 1) && site.instance.GetGreatPersonPointAdjuster() == 1 &&
          p.CalculatePointsPerTurn(1) == 1280 && effect->Remove(subject, 1) && site.instance.GetGreatPersonPointAdjuster() == -1,
          "adjuster floors each signed Q8 change separately");
    state.pillaged = true;
    check(!p.CalculatePointsPerTurn(1), "live pillage stops earnings");
}
} // namespace

int main(int argc, char** argv) {
    try {
        ::player_effects();
        cities();
        dispatch();
        if (argc == 2) stock(argv[1]);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
