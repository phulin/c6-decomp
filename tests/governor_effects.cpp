#include "c6/governor_requirements.hpp"
#include "c6/requirement_system.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::governors;
namespace req = c6::requirements;
namespace mods = c6::modifiers;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    c6::Map map{12,9,true,false};
    c6::City base{1,0};
    c6::identity::CulturalIdentity city{base,0,{4,5}};
    c6::identity::Player player{.id=0};
    c6::identity::Context world{.map=&map};
    Site site{65536,city};
    Rules rules;
    Governors manager{player,world,rules,{&site,1}};
    Instance* g;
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
    GovernorObject obj(m,&g,1,-2), same(m,&g,1,-2), variant(m,&g,1,0), before(m,&g,0,4);
    namespace event = mods::events;
    GovernorEffects effects(m, {});
    int misses = 0;
    effects.unsupported_interface = [&](const mods::ModifierObject& owner, mods::ObjectTypeId type) {
        check(&owner == &obj && type == obj.GetTypeId(), "interface diagnostic arguments");
        ++misses;
    };
    auto* governor = obj.QueryInterface(event::IGovernorInterface::GetInterfaceTypeId(), true);
    auto* city = obj.QueryInterface(event::ICityInterface::GetInterfaceTypeId(), true);
    check(governor == static_cast<GovernorInterface*>(&obj) && city == static_cast<AssignedCityInterface*>(&obj) &&
          obj.QueryInterface(event::IGameInterface::GetInterfaceTypeId(), true) == static_cast<event::GameInterface*>(&obj) &&
          obj.QueryInterface(event::IPlayerInterface::GetInterfaceTypeId(), true) == static_cast<event::PlayerInterface*>(&obj) &&
          obj.QueryInterface(event::IPlotInterface::GetInterfaceTypeId(), true) == static_cast<event::PlotInterface*>(&obj) &&
          obj.QueryInterface(event::ITeamInterface::GetInterfaceTypeId(), true) == static_cast<event::TeamInterface*>(&obj),
          "governor exposes six distinct interfaces even before assignment");
    check(!obj.QueryInterface(obj.GetTypeId(), false) && !misses &&
          !obj.QueryInterface(obj.GetTypeId(), true) && misses == 1, "optional unsupported interface report");
    check(obj.GetGovernorComponentId() == g.GetComponentID() && obj.GetPlayerId() == 0 &&
          obj.GetGovernorSubType() == 1 && obj.GetGovernorSubValue() == -2 &&
          obj.GetGovernorType() == 0 && !obj.IsFixedLocation() && !obj.IsTemporary(), "owner properties");
    check(obj.Equal(same) && !obj.Less(same) && !obj.Equal(variant) &&
          before.Less(obj) && obj.Less(variant) && !variant.Less(obj), "signed object comparison");
    struct Other : mods::ModifierObject {
        using ModifierObject::ModifierObject;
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
    Instance later = g;
    ++later.id;
    GovernorObject after(m,&later,0,0);
    check(obj.Less(after) && !after.Less(obj), "component comparison precedes subtype");
    check(obj.GetGovernor() == &g && obj.EditGovernor() == &g && !obj.GetCity() &&
          !obj.EditCity() && obj.GetCityComponentId() == unassigned && !obj.GetPlot() &&
          obj.GetPlotIndex() == -1, "unassigned owner");
    g.assigned = f.site.key();
    check(static_cast<GovernorInterface*>(governor)->EditGovernor() == &g &&
          static_cast<AssignedCityInterface*>(city)->GetCity() == &f.site, "interfaces follow current assignment");
    check(m.GetAssignedCity(&g) == &f.site && m.EditAssignedCity(&g) == &f.site &&
          obj.GetCity() == &f.site && obj.EditCity() == &f.site && obj.GetCityComponentId() == f.site.key() &&
          obj.GetPlot() == f.map.GetPlot(4,5) && obj.GetPlotIndex() == f.map.GetPlotIndex(4,5),
          "resolve at read time");
    m.instances.clear();
    check(!obj.GetGovernor() && !obj.EditGovernor() && obj.GetGovernorType() == -1 && !obj.GetCity(),
          "expired component");
}

void live_owner() {
    c6::test::ConstructionFixture live;
    Fixture f;
    GovernorObject owner(f.manager, f.g, 0, 0);
    check(!owner.EditGame() && !owner.GetGame() && !owner.GetPlayer() && !owner.EditPlayer() &&
          owner.GetPlotLocation() == c6::PlotCoord::Default(), "unbound governor");
    auto& game = live.game;
    auto& player = game.players[0];
    player.id = 0;
    player.game = &game;
    live.processor.players[0].valid = true;
    live.config.slots[0].team = 8;
    auto& members = game.EditTeamPlayers(8);
    members = {1, 0};
    f.player.parent = &player;
    f.world.map = &live.map;
    f.city.owner = 1;
    f.g->assigned = f.site.key();
    check(owner.EditGame() == &game && owner.GetGame() == &game &&
          owner.GetPlayer() == &player && owner.EditPlayer() == &player &&
          owner.GetTeam() == 8 && owner.GetTeamPlayers() == &members &&
          owner.GetPlotLocation() == f.city.location, "foreign site retains governor player and team");
    game.player_to_index[0] = -1;
    check(!owner.EditPlayer() && !owner.GetPlayer() && owner.GetTeam() == -1 &&
          !owner.GetTeamPlayers(), "unmapped owner");
    GovernorObject empty(f.manager, nullptr, 0, 0);
    check(!empty.GetPlayer() && !empty.EditPlayer(), "invalid component");
}

void selection() {
    Fixture f;
    auto& m = f.manager;
    auto& g = *f.g;
    g.assigned = f.site.key();
    f.rules.governors[0].hash = 0x81234567;
    f.rules.governors[0].societies = {3};
    f.rules.modifiers = {{-1, GovernorAdjustIdentityPerTitle{100}, "invalid"},
                         {0, GovernorAdjustIdentityPerTitle{100}, "missing"},
                         {0, GovernorAdjustIdentityPerTitle{2}, "titles"},
                         {1, AdjustIgnoreIdentityPressure{true}, "ignore"},
                         {0, AdjustGovernorIdentityPressure{4,true}, "pressure"}};
    auto definition = [](std::string id) {
        auto def = std::make_shared<mods::SimpleModifierDefinition>();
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
        destroyed = object == owner && !g.per_title && !g.domestic && owner->GetCity() == &f.site;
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
    f.rules.assignment_rules = {std::nullopt, GovernorCannotAssign{0,true},
                                GovernorCannotAssign{0x81234567,false}};
    effects.system.AddModifierDefinition(ignore);
    effects.system.AddModifierDefinition(titles);
    m.OnGovernorPromoted(&g,1);
    check(!effects.Find(g), "false matching rule and true unrelated rule");
    f.rules.assignment_rules.push_back(GovernorCannotAssign{0x81234567,true});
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
    f.rules.modifiers = {{0, AdjustGovernorAlliancePoints{2}},
                         {1, AdjustGovernorGrievenceScore{1, 1}},
                         {2, AdjustPreventStructuralDamage{true}}};
    auto definition = [](std::string id) {
        auto def = std::make_shared<mods::SimpleModifierDefinition>();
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
    f.rules.modifiers = {{0, AdjustGovernorIdentityPressure{4,true}},
                         {1, GovernorAdjustIdentityPerTitle{2}}};
    auto base = std::make_shared<mods::SimpleModifierDefinition>();
    base->id = "pressure";
    base->subject_set = "eligible";
    base->owner_limit = 1;
    auto promotion = std::make_shared<mods::SimpleModifierDefinition>();
    promotion->id = "titles";
    promotion->owner_limit = 1;
    GovernorSignals signals;
    m.events.signal = [&](Signal event, const Instance& source, Site* site, Int promotion) {
        signals.Dispatch(event, source, site, promotion);
    };
    GovernorQueries queries{signals,
        [&](const req::Object& object) -> std::optional<const Site*> {
            const auto live = m.game_effects->Find(g);
            if (!live || object != live) return {};
            return live->GetCity();
        },
        [&](Int player) { return player == f.player.id ? &m : nullptr; }};
    mods::RequirementSystem requirements;
    requirements.leaf_types[1].create = [&] {
        return std::make_shared<CityHasGovernorWithXTitles>(queries, 2 * 256);
    };
    requirements.set_types[2] = [] { return std::make_shared<req::TestAll>(); };
    requirements.AddRequirementDefinition(std::make_shared<req::Definition>(
        req::Definition{.id="gate",.type=1}));
    requirements.AddRequirementSetDefinition(std::make_shared<req::SetDefinition>(
        req::SetDefinition{{"gate"},"eligible",2}));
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
        selection();
        governor_bonuses();
        attachment();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Objects::Governor
// XP2 test 0x23ebc00
void test_0x23ebc00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ebc00";
}
// XP2 test 0x23ebeb0
void test_0x23ebeb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ebeb0";
}
// XP2 test 0x23ebc40
void test_0x23ebc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ebc40";
}
// XP2 test 0x23ebc80
void test_0x23ebc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ebc80";
}
#endif // XP2 scaffold
