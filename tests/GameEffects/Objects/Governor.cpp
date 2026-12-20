#include "GameCore/City/Growth.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "ModifierObjectViews.hpp"
#include "GovernorEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Requirements/Governor.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Governors;
namespace req = Simulation::Requirements;
namespace mods = Simulation::Modifiers;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{12,9,true,false};
    Simulation::City base{1,0};
    GameCore::City::CulturalIdentity city{base,0,{4,5}};
    GameCore::Player::CulturalIdentity player{0};
    Simulation::Identity::Context world{.map=&map};
    Site site{65536,city};
    Rules rules;
    GameCore::Player::Governors manager{player,world,rules,{&site,1}};
    GameCore::Governor::Instance* g;
    Fixture() {
        rules.governors.resize(1);
        rules.promotions.resize(2);
        g = manager.Add();
        g->type = 0;
        g->owner = 0;
        g->SetPromotion(0);
    }
};

void identity() {
    Fixture f;
    auto& m = f.manager;
    auto& g = *f.g;
    check(g.GetID() == 65536 && g.GetType() == 0 && g.GetComponentID() == CityID{0,65536},
          "typed identity");
    check(!m.GetGovernorByID(0) && !m.EditGovernorByID(0) &&
          m.GetGovernorByID(g.id) == &g && m.EditGovernorByID(g.id) == &g, "generation is significant");
    check(!m.GetAssignedCity(nullptr) && !m.EditAssignedCity(nullptr), "missing governor");
    GameEffects::Objects::Governor obj(m,&g,1,-2), same(m,&g,1,-2), variant(m,&g,1,0), before(m,&g,0,4);
    namespace event = mods::Events;
    GovernorEffects effects(m, {});
    int misses = 0;
    effects.unsupported_interface = [&](const GameEffects::Objects::ModifierObject& owner, mods::ObjectTypeId type) {
        check(&owner == &obj && type == obj.GetTypeId(), "interface diagnostic arguments");
        ++misses;
    };
    auto* governor = obj.QueryInterface(GameEffects::IGovernorInterface::GetInterfaceTypeId(), true);
    auto* city = obj.QueryInterface(GameEffects::ICityInterface::GetInterfaceTypeId(), true);
    check(governor == static_cast<GameEffects::IGovernorInterface*>(&obj) && city == static_cast<GameEffects::ICityInterface*>(&obj) &&
          obj.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) == static_cast<GameEffects::IGameInterface*>(&obj) &&
          obj.QueryInterface(GameEffects::IPlayerInterface::GetInterfaceTypeId(), true) == static_cast<event::PlayerInterface*>(&obj) &&
          obj.QueryInterface(GameEffects::IPlotInterface::GetInterfaceTypeId(), true) == static_cast<GameEffects::IPlotInterface*>(&obj) &&
          obj.QueryInterface(GameEffects::ITeamInterface::GetInterfaceTypeId(), true) == static_cast<GameEffects::ITeamInterface*>(&obj),
          "governor exposes six distinct interfaces even before assignment");
    check(!obj.QueryInterface(obj.GetTypeId(), false) && !misses &&
          !obj.QueryInterface(obj.GetTypeId(), true) && misses == 1, "optional unsupported interface report");
    check(obj.GetGovernorComponentId() == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), g.id, GameCore::Player::ComponentID::GOVERNOR} && int(obj.GetPlayerId()) == 0 &&
          obj.GetGovernorSubType() == 1 && obj.GetGovernorSubValue() == -2 &&
          int(obj.GetGovernorType()) == 0 && !obj.IsFixedLocation() && !obj.IsTemporary(), "owner properties");
    check(obj.Equal(same) && !obj.Less(same) && !obj.Equal(variant) &&
          before.Less(obj) && obj.Less(variant) && !variant.Less(obj), "signed object comparison");
    struct Other : GameEffects::Objects::ModifierObject {
        using GameEffects::Objects::ModifierObject::ModifierObject;
        mods::ObjectTypeId type;
        mods::ObjectTypeId GetTypeId() const override { return type; }
    };
    Other low(123), high(-200);
    low.type = high.type = obj.GetTypeId();
    check(low.type == high.type && low.type.bytes.front() == 7 && low.type.bytes.back() == 0x23,
          "governor GUID in memory order");
    low.type.bytes[0]--;
    low.type.bytes[7]++;
    high.type.bytes[15]++;
    check(low.type < obj.GetTypeId() && obj.GetTypeId() < high.type && !(low.type == high.type) &&
          obj.Less(low) && !low.Less(obj) && !obj.Less(high) && high.Less(obj) &&
          !obj.Equal(low) && !high.Equal(obj), "reverse GUID comparison ignores instance ids");
    GameCore::Governor::Instance later = g;
    ++later.id;
    GameEffects::Objects::Governor after(m,&later,0,0);
    check(obj.Less(after) && !after.Less(obj), "component comparison precedes subtype");
    check(obj.GetGovernor() == &g && obj.EditGovernor() == &g && !obj.GetCity() &&
          !obj.EditCity() && obj.GetCityComponentId() == GameCore::Player::ComponentID{} && !obj.GeometryPlot() &&
          obj.GetPlotIndex() == -1, "unassigned owner");
    g.assigned = f.site.key();
    check(static_cast<GameEffects::IGovernorInterface*>(governor)->EditGovernor() == &g &&
          !static_cast<GameEffects::ICityInterface*>(city)->GetCity(), "site alone exposes no native city");
    check(m.GetAssignedCity(&g) == &f.site && m.EditAssignedCity(&g) == &f.site &&
          !obj.GetCity() && !obj.EditCity() && obj.GetCityComponentId() == GameCore::Player::ComponentID{} &&
          obj.GeometryPlot() == f.map.GetPlot(4,5) && obj.GetPlotIndex() == f.map.GetPlotIndex(4,5),
          "resolve at read time");
    m.instances.Clear();
    check(!obj.GetGovernor() && !obj.EditGovernor() && int(obj.GetGovernorType()) == -1 && !obj.GetCity(),
          "expired component");
}

void live_owner() {
    Simulation::Test::ConstructionFixture live;
    Fixture f;
    GameEffects::Objects::Governor owner(f.manager, f.g, 0, 0);
    check(!owner.GetInitializer() && !owner.GetPlayer() && !owner.EditPlayer() &&
          owner.GetPlotLocation() == Simulation::PlotCoord::Default(), "unbound governor");
    auto& game = live.game;
    auto& player = game.players[0];
    player.id = 0;
    player.game = &game;
    live.processor.players[0].valid = true;
    live.config.slots[0].team = 8;
    auto& members = game.EditTeamPlayers(GameCore::TeamTypes(8));
    members = {&game.players[1], &game.players[0]};
    f.player.m_pkPlayer = &player;
    f.world.map = &live.map;
    f.site.city = &live.city;
    f.site.id = live.city.GetComponentID().GetID();
    f.g->assigned = f.site.key();
    GameEffects::IModifierObject& source = owner;
    live.city.name = "Assigned City";
    check(source.GetTypeName() == "LOC_MODIFIER_OBJECT_GOVERNOR" && source.GetName() == "Assigned City",
          "governor name follows assigned city");
    auto* city = source.QueryInterface<GameEffects::ICityInterface>();
    check(city && city->GetCity() == &live.city && city->EditCity() == &live.city &&
          city->GetCityComponentId() == live.city.GetComponentID(), "live governor city dispatch");
    f.site.city = nullptr;
    check(source.GetName() == "Unknown Governor", "governor loses assigned city");
    check(!city->GetCity() && !city->EditCity(), "assignment no longer resolves a live city");
    f.city.owner = 1;
    f.g->assigned = f.site.key();
    check(Simulation::Test::UsesCurrentGame(owner) && owner.GetInitializer() == &game &&
          owner.GetPlayer() == &player && owner.EditPlayer() == &player &&
          owner.GetTeam() == GameCore::TeamTypes(8) && owner.GetTeamPlayers() == &members &&
          owner.GetPlotLocation() == f.city.location, "foreign site retains governor player and team");
    game.player_to_index[0] = -1;
    check(!owner.EditPlayer() && !owner.GetPlayer() && owner.GetTeam() == GameCore::TeamTypes(-1) &&
          !owner.GetTeamPlayers(), "unmapped owner");
    GameEffects::Objects::Governor empty(f.manager, nullptr, 0, 0);
    check(!empty.GetPlayer() && !empty.EditPlayer(), "invalid component");
}

void registered_amount() {
    Fixture f;
    auto& manager = f.manager;
    auto& subject = *f.g;
    auto& source = *manager.Add();
    source.owner = 0;
    source.type = 1;
    auto owner = std::make_shared<GameEffects::Objects::Governor>(manager, &source, 0, 0);
    Simulation::Test::GovernorEffectFixture effects(manager, subject);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->arguments = {{"Amount", "-1.00390625"}};
    mods::ModifierRegistry registry;
    auto hash = GameCore::Utilities::MakeHash(GameEffects::Effects::GovernorAdjustIdentityPerTitle::GetTypeName());
    registry.rows.push_back({0, hash, 17});
    mods::RegisterEffects(registry, effects.game);
    auto factory = registry.effects.at(0);
    check(factory->type == hash && !factory->validate(definition) && !factory->create({}, owner),
          "registered governor factory and missing definition");
    auto product = factory->create(definition, owner);
    std::weak_ptr<GameEffects::IModifierObject> weak = owner;
    owner.reset();
    definition.reset();
    check(weak.expired() && product && product->apply(effects.subject, 17) &&
          subject.per_title == -2 && !source.per_title, "dispatch to subject after owner release");
    check(product->remove(effects.subject, 17) && !subject.per_title, "signed title reversal");
    manager.Reset();
    check(!product->apply(effects.subject, 17) && !product->remove(effects.subject, 17),
          "expired governor ID cannot be edited");
}

void selection() {
    Fixture f;
    auto& m = f.manager;
    auto& g = *f.g;
    g.assigned = f.site.key();
    f.rules.governors[0].hash = 0x81234567;
    f.rules.governors[0].societies = {3};
    Simulation::Test::GovernorEffectFixture products(m, g);
    f.rules.modifiers = {{-1, products.Create<GameEffects::Effects::GovernorAdjustIdentityPerTitle>("100"), "invalid"},
                         {0, products.Create<GameEffects::Effects::GovernorAdjustIdentityPerTitle>("100"), "missing"},
                         {0, products.Create<GameEffects::Effects::GovernorAdjustIdentityPerTitle>("2"), "titles"},
                         {1, products.CreateWith<GameEffects::Effects::AdjustIgnoreIdentityPressure>({{"Ignore", "true"}}), "ignore"},
                         {0, products.CreateWith<GameEffects::Effects::AdjustGovernorIdentityPressure>({{"Amount", "4"}, {"DomesticCities", "true"}}), "pressure"}};
    auto definition = [](std::string id) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = std::move(id);
        return def;
    };
    auto titles = definition("titles"), pressure = definition("pressure"), ignore = definition("ignore");
    GovernorEffects effects(m, {pressure, ignore, titles, definition("invalid")});
    m.OnGovernorEstablished(nullptr,&f.site);
    m.OnGovernorEstablished(&g,nullptr);
    m.OnGovernorPromoted(nullptr,0);
    m.OnGovernorPromoted(&g,-1);
    m.OnGovernorPromoted(&g,0);
    check(!effects.Find(g), "absent signals and society alone do not create owner");
    const auto type = g.type;
    g.type = 15;
    m.OnGovernorEstablished(&g,&f.site);
    m.OnGovernorPromoted(&g,0);
    check(!effects.Find(g), "missing governor definition");
    g.type = type;
    std::vector<Int> changes;
    m.events.report = [&](Hash event, Int, Int, Int, CityID) {
        if (event != 0xcb6c9e05) return;
        changes.push_back(g.per_title + g.domestic);
        if (changes.size() == 1) {
            g.SetPromotion(1);
            effects.system.ClearAllModifierDefinitions();
        }
    };
    m.OnGovernorEstablished(&g,&f.site);
    auto owner = effects.Find(g);
    check(owner && changes == std::vector<Int>{2,6} && !g.ignore_pressure &&
          owner->GetOwnedModifiers().size() == 2 && effects.system.GetModifier(1)->GetDefinition() == titles &&
          effects.system.GetModifier(2)->GetDefinition() == pressure,
          "resolve definitions before activation, preserve rule order and skip missing joins");
    const auto first = owner->GetInstanceId();
    bool destroyed = false;
    owner->GetOnDestroyed().Subscribe([&](const auto& object) {
        destroyed = object == owner && !g.per_title && !g.domestic && m.GetAssignedCity(owner->GetGovernor()) == &f.site;
    });
    m.OnGovernorRemovedFromCity(nullptr,&f.site);
    m.OnGovernorRemovedFromCity(&g,nullptr);
    check(!destroyed && effects.Find(g) == owner, "invalid removal is silent");
    m.OnGovernorRemovedFromCity(&g,&f.site);
    check(destroyed && !effects.Find(g) && effects.system.GetAllModifiers().empty(),
          "owner destruction follows removal and precedes clearing assignment");
    m.OnGovernorEstablished(&g,&f.site);
    check(!effects.Find(g), "no owner when all definitions are absent");
    m.OnGovernorRemovedFromCity(&g,&f.site);
    GameCore::Definition::GovernorCannotAssign unrelated, allowed, blocked;
    unrelated.SetIsCannotAssign(true);
    allowed.hash = blocked.hash = 0x81234567;
    blocked.SetIsCannotAssign(true);
    f.rules.assignment_rules = {nullptr, &unrelated, &allowed};
    effects.system.AddModifierDefinition(ignore);
    effects.system.AddModifierDefinition(titles);
    m.OnGovernorPromoted(&g,1);
    check(!effects.Find(g), "false matching rule and true unrelated rule");
    f.rules.assignment_rules.push_back(&blocked);
    m.OnGovernorPromoted(&g,1);
    check(effects.Find(g) && effects.Find(g)->GetInstanceId() == first + 2 &&
          g.ignore_pressure == 1 && !g.per_title, "removal makes owner even without prior attachments");
    m.OnGovernorRemovedFromCity(&g,&f.site);
    check(!g.ignore_pressure, "promoted row removed");
    m.events.report = {};
}

void governor_bonuses() {
    Fixture f;
    f.world.alive = {&f.player, 1};
    auto& m = f.manager;
    auto& g = *f.g;
    // Archived owner-effect arguments, with three synthetic promotion ordinals.
    f.rules.promotions.resize(3);
    g.Initialize(f.rules);
    g.SetPromotion(0);
    Simulation::Test::GovernorEffectFixture products(m, g);
    f.rules.modifiers = {{0, products.Create<GameEffects::Effects::AdjustGovernorAlliancePoints>("2")},
                         {1, products.CreateWith<GameEffects::Effects::AdjustGovernorGrievenceScore>({{"Score", "1"}, {"Turns", "1"}})},
                         {2, products.CreateWith<GameEffects::Effects::AdjustPreventStructuralDamage>({{"Prevent", "true"}})}};
    auto definition = [](std::string id) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = std::move(id);
        return def;
    };
    GovernorEffects effects(m, {definition("points"), definition("score"), definition("protection")});
    m.AssignGovernor(&g, &f.site);
    check(!g.GetAlliancePoints() && g.grievances.empty() && !g.GetPreventStructuralDamage(),
          "assignment alone grants no promotion effects");
    g.SetEstablished(m, true);
    check(g.GetAlliancePoints() == 2 && g.grievances.empty() &&
          !g.GetPreventStructuralDamage(), "establishment attaches the held bonus");
    check(m.PromoteGovernor(0, 1) && g.GetModifiedGrievancePointsCalculated(6) == 1 &&
          g.GetModifiedGrievancePointsCalculated(7) == 1 && g.GetAlliancePoints() == 2 &&
          !g.GetPreventStructuralDamage(), "first promotion grants a point on every turn");
    check(m.PromoteGovernor(0, 2) && g.GetPreventStructuralDamage() && g.grievances.size() == 1,
          "next promotion adds only the protection row");
    m.UnassignGovernor(g, true, false);
    check(!g.GetAlliancePoints() && g.grievances.empty() && !g.GetPreventStructuralDamage() &&
          !effects.Find(g), "unassignment clears governor effects");
}

void attachment() {
    Fixture f;
    auto& m = f.manager;
    auto& g = *f.g;
    Simulation::Test::GovernorEffectFixture products(m, g);
    f.rules.modifiers = {{0, products.CreateWith<GameEffects::Effects::AdjustGovernorIdentityPressure>({{"Amount", "4"}, {"DomesticCities", "true"}})},
                         {1, products.Create<GameEffects::Effects::GovernorAdjustIdentityPerTitle>("2")}};
    auto base = std::make_shared<GameEffects::SimpleModifierDefinition>();
    base->id = "pressure";
    base->subject_set = "eligible";
    base->owner_limit = 1;
    auto promotion = std::make_shared<GameEffects::SimpleModifierDefinition>();
    promotion->id = "titles";
    promotion->owner_limit = 1;
    GovernorSignals signals;
    m.events.signal = [&](Signal event, const GameCore::Governor::Instance& source, Site* site, Int promotion) {
        signals.Dispatch(event, source, site, promotion);
    };
    GovernorQueries queries{signals,
        [&](const req::Object& object) -> std::optional<const Site*> {
            const auto live = m.game_effects->Find(g);
            if (!live || object != live) return {};
            return m.GetAssignedCity(live->GetGovernor());
        },
        [&](Int player) { return player == f.player.id ? &m : nullptr; }};
    GameEffects::RequirementSystem requirements;
    requirements.leaf_types[1].create = [&] {
        return std::make_shared<GameEffects::Requirements::CityHasGovernorWithXTitles>(queries, 2 * 256);
    };
    requirements.set_types[2] = [] { return std::make_shared<GameEffects::RequirementSets::TestAll>(); };
    requirements.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        GameEffects::SimpleRequirementDefinition{"gate",1}));
    requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        GameEffects::SimpleRequirementSetDefinition{{"gate"},"eligible",2}));
    GovernorEffects effects(m, {base,promotion}, requirements.Resolver());
    g.assigned = f.site.key();
    g.SetEstablished(m,true);
    auto owner = effects.Find(g);
    check(owner && owner->GetOwnedModifiers() == std::vector<Int>{1} && !g.domestic &&
          effects.system.GetModifiersAffecting(owner).empty(), "attached, awaiting requirement");
    m.OnGovernorEstablished(g,f.site);
    check(owner->GetOwnedModifiers().size() == 1, "owner stack limit");
    auto gate = requirements.GetRequirement(owner,owner,"gate");
    check(gate && !gate->IsMet(), "one title below threshold");
    check(m.PromoteGovernor(0,1) && gate->IsMet(), "promotion rechecks cached condition");
    check(g.per_title == 2 && g.domestic == 4 && owner->GetOwnedModifiers().size() == 2 &&
          effects.system.GetModifiersAffecting(owner).size() == 2, "live promoted row");
    g.SetEstablished(m,false);
    signals.removed.Emit(f.site);
    check(!gate->IsMet() && !g.domestic && g.per_title == 2, "only conditional row reversed");
    g.SetEstablished(m,true);
    check(gate->IsMet() && g.domestic == 4, "reestablishment restores pressure once");
    m.OnGovernorRemovedFromCity(g,f.site);
    check(!g.domestic && !g.per_title && !effects.Find(g) && effects.system.GetAllModifiers().empty() &&
          owner->GetOwnedModifiers().empty(), "unwind while assigned");
    m.OnGovernorEstablished(g,f.site);
    check(g.per_title == 2 && effects.Find(g) != owner, "fresh object on reassignment");
    m.Reset();
    check(effects.system.GetAllModifiers().empty(), "reset detaches before slot recycling");
}
} // namespace

int main() {
    try {
        identity();
        live_owner();
        registered_amount();
        selection();
        governor_bonuses();
        attachment();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x23ebeb0 Governor::ToString
