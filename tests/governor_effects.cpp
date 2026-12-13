#include "c6/governor_effects.hpp"
#include "c6/requirement_system.hpp"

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
    check(obj.GetGovernorComponentId() == g.GetComponentID() && obj.GetPlayerId() == 0 &&
          obj.GetGovernorSubType() == 1 && obj.GetGovernorSubValue() == -2 &&
          obj.GetGovernorType() == 0 && !obj.IsFixedLocation() && !obj.IsTemporary(), "owner properties");
    check(obj.Equal(same) && !obj.Less(same) && !obj.Equal(variant) &&
          before.Less(obj) && obj.Less(variant) && !variant.Less(obj), "signed object comparison");
    check(obj.GetGovernor() == &g && obj.EditGovernor() == &g && !obj.GetCity() &&
          !obj.EditCity() && obj.GetCityComponentId() == unassigned && !obj.GetPlot() &&
          obj.GetPlotIndex() == -1, "unassigned owner");
    g.assigned = f.site.key();
    check(m.GetAssignedCity(&g) == &f.site && m.EditAssignedCity(&g) == &f.site &&
          obj.GetCity() == &f.site && obj.EditCity() == &f.site && obj.GetCityComponentId() == f.site.key() &&
          obj.GetPlot() == f.map.GetPlot(4,5) && obj.GetPlotIndex() == f.map.GetPlotIndex(4,5),
          "resolve at read time");
    m.instances.clear();
    check(!obj.GetGovernor() && !obj.EditGovernor() && obj.GetGovernorType() == -1 && !obj.GetCity(),
          "expired component");
}

struct Gate : req::SimpleRequirement {
    req::State Test() override { return req::NotMet; }
};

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
    mods::RequirementSystem requirements;
    requirements.leaf_types[1].create = [] { return std::make_shared<Gate>(); };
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
    check(gate != nullptr, "cached gate");
    gate->SetState(req::Met,true);
    check(g.domestic == 4 && effects.system.GetModifiersAffecting(owner).size() == 1, "gate met");
    gate->SetState(req::NotMet,true);
    check(!g.domestic, "gate reversed");
    gate->SetState(req::Met,true);
    g.SetPromotion(1);
    m.OnGovernorPromoted(g,1);
    check(g.per_title == 2 && g.domestic == 4 && owner->GetOwnedModifiers().size() == 2,
          "live promoted row");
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
        attachment();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
