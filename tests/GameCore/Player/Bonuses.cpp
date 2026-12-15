#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Effects/Bonuses.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::PlayerEffects;
using List = std::vector<Id>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void lifecycle() {
    GameCore::Player::Instance owner;
    owner.id = 6;
    Bonuses b{owner};
    const Hash keys[]{0x10001, 0x20002, 0x10001};
    b.flat = {{33, 123}};
    b.Initialize(keys);
    check(b.archive_id == 0x130006 && b.flat.size() == 3 && b.GetIndex(keys[0]) == 0 &&
          b.flat.back().hash == keys[0] && !b.GetFlatBonus(0),
          "nonscratch nonparticipant keeps a component ID and every definition row");
    b.ChangeFlatBonus(1, 4);
    b.Uninitialize();
    check(b.archive_id == UINT32_MAX && b.GetFlatBonus(1) == 4, "teardown only clears archive id");
    b.Reset(std::span(keys).first(2));
    check(b.flat.size() == 2 && b.GetIndex(keys[1]) == 1 && !b.GetFlatBonus(1), "reset amounts");
    owner.scratch = true;
    b.Initialize({});
    check(b.archive_id == UINT32_MAX && b.flat.empty(), "scratch bonus reset");
}

void flat_bonus() {
    Components::Context context;
    Components::Game components{context, {}};
    Test::PlayerAmountFixture live;
    auto& manager = components.CreatePlayerManager();
    live.game.components = &components;
    live.game.players[0].game = &live.game;
    const auto key = GameCore::Utilities::MakeHash("BONUS_TEST");
    const Hash keys[]{0x7000, key, 7};
    auto component = GameCore::Player::Bonuses::Create(live.game, keys);
    component->InitializePlayer(0);
    auto& b = *component->state;
    manager.bonuses_index = 0;
    manager.roster[0].regular.push_back(std::move(component));
    Policies::Rules rules;
    Policies::PlayerPolicies policies{rules};
    b.policies = &policies;
    b.flat[0].amount = 9;
    b.flat[2].amount = 4;
    check(b.GetTypeIndex(0) == 0 && b.GetTypeIndex(key) == 1 &&
          b.GetIndex(7) == -1 && b.GetIndex(0x8000) == -1, "direct and hashed bonus lookup");
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus> factory;
    auto effect = factory.Create(live.params);
    check(effect && effect->Apply(live.recipient, 0) && !b.GetFlatBonus(key), "empty bonus defaults");
    live.definition->arguments = {{"Amount", "-1.00390625"}, {"BonusType", "BONUS_TEST"}};
    effect = factory.Create(live.params);
    check(effect && effect->Apply(live.recipient, 0) && b.GetFlatBonus(1) == -2 && b.GetTotalBonus(key) == -2,
          "negative flat bonus");
    policies.anarchy_end = 0;
    check(!b.GetFlatBonus(0) && !b.GetTotalBonus(key) && effect->Remove(live.recipient, 0) && effect->Apply(live.recipient, 0),
          "anarchy suppresses reads and allows changes");
    b.ChangeFlatBonus(1, 3);
    policies.anarchy_end = -1;
    check(b.GetTotalBonus(key) == 1 && effect->Remove(live.recipient, 0) && b.GetFlatBonus(key) == 3,
          "flat bonus survives anarchy");
    b.ChangeFlatBonus(2, INT32_MAX);
    live.definition->arguments = {{"Amount", "2"}, {"BonusType", "MISSING"}};
    effect = factory.Create(live.params);
    check(b.GetFlatBonus(2) == INT32_MIN + 3 && effect &&
          effect->Apply(live.recipient, 0) && effect->Remove(live.recipient, 0) && !b.GetFlatBonus(GameCore::Utilities::MakeHash("MISSING")) &&
          b.GetFlatBonus(0) == 9, "wrap and missing bonus");
}

void handlers() {
    Components::Context context;
    Components::Game components{context, {}};
    Test::PlayerAmountFixture live;
    auto& manager = components.CreatePlayerManager();
    live.game.components = &components;
    auto& p = live.game.players[8];
    p.game = &live.game;
    p.id = live.game.player_to_index[8] = live.game.player_to_id[8] = 8;
    live.processor.players[8].valid = true;
    auto subject = live.objects.MakeObject(&p);
    Bonuses b{p};
    FoundCity::Player cities;
    cities.home_continent = 2;
    GameCore::Map::IInstance map{8, 1, false, false};
    GameCore::Trade::Manager routes{map};
    auto& trade = routes.players[p.id];
    trade.Initialize(p.id, true, {});
    trade.manager = &routes;
    GameCore::Player::Treasury treasury{p.id};
    manager.congress_index = 0;
    manager.roster[p.id].regular.push_back(std::make_unique<GameCore::Player::Congress>());
    auto& congress = *GameCore::Player::Congress::Edit(manager, p.id);
    congress.id = p.id;
    GameCore::Player::Stats stats{treasury, congress};
    Stats::UnitDefinition units[]{{2, 4}, {2, 4}, {0, 5}};
    units[0].combat = 8;
    units[1].combat = 15;
    stats.definitions = units;
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Stats::Training training{techs, culture, [](Id) { return true; }};
    PlayerEvents events{b, cities, trade, stats, training, Economic{150}};
    List trace;
    CitySite city{8, 17, {3,4}};
    events.world_builder_active = [&] {
        trace.push_back(21);
        return trace.size() == 1;
    };
    events.OnCityDestroyed(&city);
    events.CityDestroyed(4, nullptr);
    check(trace == List{21,21}, "city destruction probes editor even for null city");
    trace.clear();
    auto levy = Test::CreateAmount<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>(live, "2");
    p.ChangeModifiedLevyTokens(1);
    check(!levy->Apply(subject, 0) && p.modifiers.levy_tokens == 3 &&
          !levy->SupportsRemove() && !levy->Remove(subject, 0), "levy grant returns false after mutation");
    events.give_token = [&](Id id) {
        trace.push_back(id);
        if (trace.size() == 1) p.ChangeModifiedLevyTokens(-1);
    };
    events.OnPlayerLevyMilitary(7, 3);
    events.OnPlayerLevyMilitary(8, 5);
    check(trace == List{5,5}, "each token rechecks current count");
    trace.clear();
    auto golden = Test::CreateAmount<GameEffects::Effects::GoldenAgeTradeRouteCapacity>(live, "2");
    auto abroad = Test::CreateAmount<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>(live, "3");
    check(golden->SupportsRemove() && golden->Apply(subject, 0) &&
          abroad->SupportsRemove() && abroad->Apply(subject, 0),
          "trade capacity grants");
    routes.effects.report_capacity = [&](Id id) { trace.push_back(id); };
    events.OnPlayerGoldenAgeChanged(8, false);
    events.OnPlayerGoldenAgeChanged(7, true);
    events.OnPlayerGoldenAgeChanged(8, true);
    check(trade.GetOutgoingRouteCapacity() == 2 && trace == List{8}, "owner starts golden age");
    check(events.GetHomeContinent() == 2 && events.GetCapitalContinent() == 2, "capital continent");
    p.SetFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes(4));
    p.SetFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes(3));
    events.create_unit = [&](Id id, Id type, PlotCoord location, Id formation, bool flag) {
        check(id == city.city && location == city.location && !formation && !flag, "creation arguments");
        trace.push_back(type);
        p.foreign_continent_units.clear();
    };
    events.OnCityFoundedNewContinent(nullptr, 6);
    events.OnCityFoundedNewContinent(&city, 2);
    city.owner = 1;
    events.OnCityFoundedNewContinent(&city, 6);
    city.owner = 8;
    events.OnCityFoundedNewContinent(&city, 6);
    check(trace == List{8,8,1,-1} && trade.GetOutgoingRouteCapacity() == 5,
          "trade then snapshot of unit classes including missing best type");
    trace.clear();
    check(golden->Remove(subject, 0) && abroad->Remove(subject, 0), "remove future route grants");
    p.ChangeGoldenAgeAddTradeRoute(-1);
    p.ChangeFoundForeignContinentCityTradeRoute(-1);
    events.OnPlayerGoldenAgeChanged(8, true);
    events.OnCityFoundedNewContinent(&city, 6);
    check(trace.empty() && trade.GetOutgoingRouteCapacity() == 5, "nonpositive amounts suppressed");
    DistrictSite district{8,17,4,city.location};
    events.OnDistrictConstructed(nullptr, true);
    events.OnDistrictConstructed(&district, true);
    p.SetDistrictAddNavalUnits(GameCore::DistrictTypes(4));
    p.SetDistrictAddNavalUnits(GameCore::DistrictTypes(4));
    events.OnDistrictConstructed(&district, false);
    district.owner = 1;
    events.OnDistrictConstructed(&district, true);
    district.owner = 8;
    district.district = 3;
    events.OnDistrictConstructed(&district, true);
    district.district = 4;
    events.OnDistrictConstructed(&district, true);
    check(trace == List{2}, "one domain zero unit despite duplicate grants");
    auto favor = Test::CreateAmount<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>(live, "4");
    check(favor->SupportsRemove() && favor->Apply(subject, 0) &&
          congress.GetGreatPersonFavorModifier() == 4, "favor grant");
    trace.clear();
    congress.favor_changed = [&](Id id, Id amount, Id reason) { trace = {id, amount, reason}; };
    Id other = 9;
    events.OnGreatPersonCreated(nullptr);
    events.OnGreatPersonCreated(&other);
    events.OnGreatPersonCreated(&p.id);
    check(trace == List{8,6,8} && congress.favor == 6 && congress.favor_earned == 6,
          "great person favor speed and reason");
    check(favor->Remove(subject, 0), "favor removal");
    congress.ChangGreatPersonFavorModifier(-1);
    events.OnGreatPersonCreated(&p.id);
    check(congress.favor == 6 && congress.GetGreatPersonFavorModifier() == -1, "nonpositive favor suppressed");
}
} // namespace

int main() try {
    lifecycle();
    flat_bonus();
    handlers();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

// XP2 test 0x2a56710 Bonuses::~Bonuses
// XP2 test 0x2a56780 Bonuses::~Bonuses
// XP2 test 0x2a567a0 Bonuses::operator=
