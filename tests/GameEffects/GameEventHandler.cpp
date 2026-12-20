#include "GameCore/City/Districts/Production.hpp"
#include "EffectOwnerFixture.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Functions.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Requirements/Plot.hpp"

void test_game_effects_functions();

namespace {
using namespace Simulation::Modifiers;
using ev::Source;

struct CitySubject final : GameEffects::Objects::ModifierObject, ev::CityInterface {
    explicit CitySubject(ev::Component component) : GameEffects::Objects::ModifierObject{0}, component{component} {}
    ev::Component GetCityComponentId() const override { return component; }
    ev::City* EditCity() override { return nullptr; }
    ev::City* GetCity() const override { return nullptr; }
    ev::Component component;
};

struct UnitSubject final : GameEffects::Objects::ModifierObject, ev::UnitInterface {
    explicit UnitSubject(ev::Component component) : GameEffects::Objects::ModifierObject{0}, component{component} {}
    ev::Unit* EditUnit() override { return nullptr; }
    const ev::Unit* GetUnit() const override { return nullptr; }
    ev::Component GetUnitComponentId() const override { return component; }
    ev::Component component;
};

struct EventFixture : OwnerFixture {
    GameCore::Player::Districts districts{{}, {}};
    GameCore::City::Districts production{districts, yields, {&district}};
    Requirements::PlotConditions plot_events{b, {}};
    std::string applications;
    GameEffects::ModifierSystem system;
    ev::GameplayEvents events{objects, system};

    EventFixture() {
        city.queue.effects.districts = &production;
        city.buildings.entries = {{static_cast<std::int16_t>(p.index)}};
        auto collection = std::make_shared<CollectionFactory>();
        collection->type = 10;
        collection->create = [](const Object& object) {
            auto owner = std::make_shared<GameEffects::Collections::Owner>();
            owner->Initialize(object);
            return owner;
        };
        auto effect = std::make_shared<EffectFactory>();
        effect->type = 11;
        effect->create = [this](const Definition& def, const Object& target) {
            Effect e;
            e.apply = [this, target, def](const Object& subject, Id) {
                check(subject == target, "primary subject");
                applications += def->id;
                return true;
            };
            e.remove = [](const Object&, Id) { return true; };
            return e;
        };
        system.GetLibrary().factories[12] =
            std::make_shared<GameEffects::Factories::DynamicModifierFactory>(Resolve{}, collection, effect);
        for (auto name : {"A", "B", "C"}) {
            auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
            def->id = name;
            def->type = name[0] == 'B' ? 99 : 12;
            def->run_once = name[0] == 'C';
            system.AddModifierDefinition(def);
        }
        std::uint32_t hash = 50;
        for (auto source : {Source::ability, Source::promotion, Source::policy, Source::government,
                            Source::technology, Source::civic, Source::project, Source::belief,
                            Source::building, Source::district, Source::improvement}) {
            objects.rules[{source, source == Source::district ? 5 : 0}] = {++hash, {"A"}};
        }
        objects.rules.at({Source::building, 0}).modifiers = {"C", "missing", "B", "A"};
        events.BindPlots(plot_events);
    }

    std::size_t count(const Object& object) { return system.GetModifiersOwnedBy(object).size(); }
};

void player_events() {
    EventFixture f;
    auto& e = f.events;
    auto* player = &f.game.players[0];
    e.OnCivicCulturevated_AttachGameEffects(nullptr, 0);
    e.OnTechnologyResearched_AttachGameEffects(player, 4);
    e.OnPolicyEnacted_AttachGameEffects(player, -1);
    e.OnGovernmentEnacted_AttachGameEffects(player, -1);
    check(f.applications.empty() && !player->GetModifierObject(), "missing definitions do not make owners");
    e.OnCivicCulturevated_AttachGameEffects(player, 0);
    e.OnTechnologyResearched_AttachGameEffects(player, 0);
    e.OnPolicyEnacted_AttachGameEffects(player, 0);
    e.OnGovernmentEnacted_AttachGameEffects(player, 0);
    auto& o = f.objects;
    auto policy = o.MakePolicy(player, 0);
    auto government = o.MakeGovernment(player, 0);
    check(f.applications == "AAAA" && f.count(policy) == 1 && f.count(government) == 1 &&
          f.count(o.MakeTechnology(player, 0)) == 1 && f.count(o.MakeCivic(player, 0)) == 1, "owner categories");
    Id notices = 0;
    policy->GetOnDestroyed().Subscribe([&](const Object& obj) {
        check(!f.count(obj), "cleared before destruction");
        ++notices;
    });
    e.OnPolicyRetracted_DetachGameEffects(player, 0);
    check(notices == 1 && !f.count(policy) && f.count(government) == 1, "only matching policy");
    e.OnGovernmentRetracted_DetachGameEffects(player, 0);
    check(!f.count(government) && f.system.GetAllModifiers().size() == 2, "government cleared");
    e.OnBeliefChosenForPantheon_AttachGameEffects(GameEffects::MakeBeliefReference(GameCore::PlayerTypes(-1), GameCore::ReligionTypes(3), GameCore::BeliefTypes(0)));
    e.OnBeliefChosenForPantheon_AttachGameEffects(GameEffects::MakeBeliefReference(GameCore::PlayerTypes(0), GameCore::ReligionTypes(-1), GameCore::BeliefTypes(0)));
    e.OnBeliefAddedToReligion_AttachGameEffects(GameEffects::MakeBeliefReference(GameCore::PlayerTypes(0), GameCore::ReligionTypes(3), GameCore::BeliefTypes(-1)));
    check(f.applications == "AAAA", "invalid belief triple");
    e.OnBeliefChosenForPantheon_AttachGameEffects(GameEffects::MakeBeliefReference(GameCore::PlayerTypes(0), GameCore::ReligionTypes(3), GameCore::BeliefTypes(0)));
    e.OnBeliefAddedToReligion_AttachGameEffects(GameEffects::MakeBeliefReference(GameCore::PlayerTypes(0), GameCore::ReligionTypes(2), GameCore::BeliefTypes(0)));
    check(f.count(o.MakeObject(0, 0, 3)) == 1 && f.count(o.MakeObject(0, 0, 2)) == 1, "separate religions");
}

void births() {
    EventFixture f;
    using Ref = GameEffects::GreatPersonIndividualReference;
    auto& unit = f.unit;
    GameCore::Unit::Instance other{0, 0, 43}, alias{0, 0, 42};
    const Ref empty, first{&unit, 1};
    check(!empty.unit && empty.person == -1 && first == Ref::Create(&unit, 1) &&
          first != Ref{&unit, 2} && first != Ref{&alias, 1}, "pointer and person equality");
    check(ev::UnitComponentLess(nullptr, &unit) && !ev::UnitComponentLess(nullptr, nullptr) &&
          !ev::UnitComponentLess(&unit, nullptr) && !ev::UnitComponentLess(&unit, &alias) &&
          ev::UnitComponentLess(&unit, &other) && first < Ref{&other, 2} &&
          !(first < Ref{&other, 0}) && !(first < Ref{&unit, 2}), "strict comparison on both fields");

    GameCore::Game::GreatPeople people;
    people.classes = {{.unit = 0}};
    people.individuals = {{0, 0}, {0, 0, 3, true}};
    people.eras = {{0, 10}};
    Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    GreatPeople::GreatGrants grants{f.grants, eras, f.defs};
    people.grants = &grants;
    f.grants.types = {{.hash = 0x1234, .base_moves = 2}};
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
    f.objects.rules[{Source::great_person_birth, 1}] = {12, {"C", "missing", "B", "A"}};
    f.objects.rules[{Source::great_person_birth, 5}] = {13, {"A"}};
    auto& e = f.events;
    e.OnGreatPersonCreated_AttachGameEffects(people, nullptr, 1, -1, 0);
    e.OnGreatPersonCreated_AttachGameEffects(people, &unit, -1, -1, 0);
    e.OnGreatPersonCreated_AttachGameEffects(people, &unit, 5, -1, 0);
    e.OnGreatPersonCreated_AttachGameEffects(people, &unit, 0, -1, 0);
    check(f.applications.empty() && !unit.GetModifierObject(), "no birth owner for rejected or empty selections");
    e.OnGreatPersonCreated_AttachGameEffects(people, &unit, 1, 2, 75);
    check(f.applications == "AC" && f.count(unit.GetModifierObject()) == 2,
          "signal individual selects ordered birth rows, including run-once");
    e.OnUnitDestroyed_DetachGameEffects(&unit);
    check(!f.count(unit.GetModifierObject()), "birth effects belong to the primary unit");
    e.BindGreatPeople(people);
    check(people.CreatePerson(0, 1, f.p.location) && f.applications == "ACAC" && !f.gameplay.calls,
          "direct creation attaches modifiers synchronously");
}

void unit_events() {
    EventFixture f;
    auto& e = f.events;
    auto& u = f.unit;
    auto ability = f.objects.MakeAbility(&u, 0);
    auto promotion = f.objects.MakePromotion(&u, 0);
    e.OnUnitAbilityEarned_AttachGameEffects(&u, 0);
    e.OnUnitPromotionEarned_AttachGameEffects(&u, 0);
    check(f.count(ability) == 1 && f.count(promotion) == 1, "two unit sources");
    e.OnUnitAbilityRevoked_DetachGameEffects(&u, 0);
    check(!f.count(ability) && f.count(promotion) == 1, "ability revoked");
    e.OnUnitPromotionRevoked_DetachGameEffects(&u, 0);
    check(!f.count(promotion), "promotion revoked");
    e.OnUnitAbilityEarned_AttachGameEffects(&u, 0);
    e.OnUnitPromotionEarned_AttachGameEffects(&u, 0);
    auto primary = f.objects.MakeObject(&u);
    auto generic = f.objects.pool.Share(std::make_shared<UnitSubject>(UnitLifetime::GetComponentID(u)));
    f.system.AttachModifier(generic, "A", true);
    std::string trace;
    ability->GetOnDestroyed().Subscribe([&](const Object&) {
        trace += 'A';
        f.objects.MakeObject(&f.city)->GetOnDestroyed().Subscribe([&](const Object&) { trace += 'C'; });
    });
    promotion->GetOnDestroyed().Subscribe([&](const Object&) { trace += 'P'; });
    primary->GetOnDestroyed().Subscribe([&](const Object&) { trace += 'U'; });
    e.OnUnitDestroyed_DetachGameEffects(nullptr);
    check(trace.empty(), "null unit ignored");
    e.OnUnitDestroyed_DetachGameEffects(&u);
    check(trace == "APU" && f.unit.GetModifierObject() == primary && f.system.GetAllModifiers().empty() &&
          !f.count(generic),
          "unit destruction snapshots the pool and preserves the live unit cache");
}

void buildings() {
    EventFixture f;
    auto& e = f.events;
    auto building = f.objects.MakeBuilding(f.district.native, 0);
    Id notices = 0;
    building->GetOnDestroyed().Subscribe([&](const Object&) { ++notices; });
    e.OnBuildingConstructed_AttachGameEffects(&f.city, 0, 77, true);
    check(f.applications == "AC" && f.count(building) == 2, "ordered rows continue past missing factory");
    e.OnBuildingPillageChanged_UpdateGameEffects(&f.city, 0, true);
    check(!f.count(building) && !notices, "pillaging does not destroy");
    e.OnBuildingPillageChanged_UpdateGameEffects(&f.city, 0, false);
    check(f.count(building) == 1 && f.applications == "ACA", "repair skips run-once");
    e.OnBuildingDestroyed_DetachGameEffects(&f.city, 0, 0, false);
    check(notices == 1 && !f.count(building), "destroy signals");
    e.OnBuildingConstructed_AttachGameEffects(&f.city, 0, -1, false);
    check(f.count(building) == 1 && f.applications == "ACAA", "reconstruction skips run-once");
    f.plot_events.district_constructed.Emit(f.district);
    auto district = f.objects.MakeObject(f.district.native);
    check(f.count(district) == 1, "district constructed");
    f.plot_events.district_pillaged.Emit(f.district);
    check(!f.count(district) && f.count(building) == 1, "district pillage clears only direct modifiers");
    f.plot_events.district_repaired.Emit(f.district);
    check(f.count(district) == 1, "district repair");
    f.plot_events.district_destroyed.Emit(f.district);
    check(!f.count(building) && !f.count(district) && notices == 2, "primary object match");
}

void city_events() {
    EventFixture f;
    auto& e = f.events;
    f.plot_events.constructed.Emit(&f.p, 0);
    check(f.applications == "A", "construct via plot listener");
    auto improvement = f.system.GetAllModifiers().at(0)->GetOwner();
    Id destroyed = 0;
    improvement->GetOnDestroyed().Subscribe([&](const Object&) { ++destroyed; });
    f.plot_events.pillaged.Emit(&f.p, 0);
    check(!destroyed && !f.count(improvement), "clear without destruction");
    f.plot_events.repaired.Emit(&f.p, 0);
    check(f.count(improvement) == 1, "repaired");
    f.cities.plots[f.p.index].improvement_owner = 4;
    f.plot_events.destroyed.Emit(&f.p, 3, 0);
    check(destroyed == 1 && !f.count(improvement), "explicit previous improvement owner");
    f.plot_events.constructed.Emit(&f.p, 0);
    f.plot_events.district_constructed.Emit(f.district);
    e.OnBuildingConstructed_AttachGameEffects(&f.city, 0, 0, false);
    e.OnProjectCompleted_AttachGameEffects(&f.city, 0);
    e.OnUnitAbilityEarned_AttachGameEffects(&f.unit, 0);
    check(f.system.GetAllModifiers().size() == 5 && f.count(f.objects.MakeObject(&f.city)) == 1, "project uses city");
    auto generic = f.objects.pool.Share(std::make_shared<CitySubject>(f.city.GetComponentID()));
    f.system.AttachModifier(generic, "A", true);
    auto* city = GameEffects::MakeCityReference(&f.city);
    check(city == &f.city && !GameEffects::MakeCityReference(nullptr), "city event conversion preserves identity and null");
    e.OnCityDestroyed_DetachGameEffects(city);
    check(f.system.GetAllModifiers().size() == 1 && f.count(f.objects.MakeAbility(&f.unit, 0)) == 1 &&
          !f.count(generic),
          "city cleanup includes districts, buildings, improvements and projects");
}
} // namespace

int main() {
    player_events();
    unit_events();
    births();
    buildings();
    city_events();
    test_game_effects_functions();
}
