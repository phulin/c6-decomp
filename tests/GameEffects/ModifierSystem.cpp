#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Modifiers;
void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Alias : GameEffects::Objects::ModifierObject {
    Object primary;
    Alias(Id id, Object primary) : GameEffects::Objects::ModifierObject(id), primary(std::move(primary)) {}
    Object GetPrimaryObject() override { return primary; }
};

struct Fixture {
    Object city = std::make_shared<GameEffects::Objects::ModifierObject>(3);
    Object governor = std::make_shared<Alias>(7,city);
    std::shared_ptr<GameEffects::SimpleModifierDefinition> d = std::make_shared<GameEffects::SimpleModifierDefinition>();
    std::shared_ptr<EffectFactory> effect = std::make_shared<EffectFactory>();
    std::shared_ptr<CollectionFactory> collection = std::make_shared<CollectionFactory>();
    std::shared_ptr<GameEffects::Factories::DynamicModifierFactory> factory =
        std::make_shared<GameEffects::Factories::DynamicModifierFactory>(Resolve{},collection,effect);
    std::vector<Id> log;
    int extended = 0;
    GameEffects::ModifierSystem system;

    Fixture() {
        d->type = 20;
        d->id = "science";
        collection->type = 21;
        collection->create = [&](const Object& primary) {
            check(primary == city, "collection context");
            auto owner = std::make_shared<GameEffects::Collections::Owner>();
            owner->Initialize(primary);
            return owner;
        };
        effect->type = 22;
        effect->create = [&](const Definition& def,const Object& primary) {
            check(primary == city && def == d,"effect parameters");
            Effect e;
            e.apply = [&](const Object& obj,Id id) {
                check(obj == city && system.GetModifier(id), "registered before activation");
                log.push_back(id);
                return true;
            };
            e.remove = [&](const Object&,Id id) {
                log.push_back(-id);
                return true;
            };
            return e;
        };
        effect->validate = [](const Definition&) { return 2; };
        factory->extend_arguments = [&](const Definition&) { ++extended; };
        system.GetLibrary().owner_type = 99;
        system.GetLibrary().factories.emplace(20,factory);
        system.AddModifierDefinition(d);
    }
};

void restore() {
    Fixture f;
    auto& s = f.system;
    auto extra = std::make_shared<GameEffects::Objects::ModifierObject>(8);
    auto before = f.extended;
    auto restored = s.AttachModifierWithState(f.governor, f.d, {nullptr, f.city}, {nullptr},
                                               {nullptr, extra}, true, false, 74);
    auto m = restored.modifier;
    check(restored.code == 0 && m && s.GetModifier(74) == m && s.GetNextModifierId() == 1 &&
          f.extended == before + 1 && f.log.empty(), "restore keeps saved ID without replaying applied effect");
    check(m->IsActivated() && !m->WasActivated() && m->GetSubjects() == Objects{f.city} &&
          m->GetTrackedObjects() == Objects{f.city} && m->GetIgnoredObjects() == Objects{extra} &&
          s.GetModifierAffectedByCount("science", f.city) == 1, "rebuild affected and ignored lists");
    f.d->owner_limit = 1;
    check(s.AttachModifierWithState(f.governor, f.d, {}, {}, {}, false, false, 75).code == 4 &&
          s.AttachModifierWithState({}, f.d, {}, {}, {}, false, false, 75).code == 3 &&
          !s.GetModifier(75), "restore rejects owner limits and null owners before insertion");
    auto fresh = s.AttachModifier(f.governor, f.d, false);
    check(fresh.code == 4, "saved owner consumes stack");
    f.d->owner_limit = 0;
    fresh = s.AttachModifier(f.governor, f.d, false);
    check(fresh.modifier->LoadState({}, {}, {}, false, false) && fresh.modifier->WasActivated() &&
          f.log == std::vector<Id>{1}, "inactive save reconciles against current owner requirements");
}

void registry() {
    Fixture f;
    auto& s = f.system;
    const auto owner = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
    auto second = std::make_shared<EffectFactory>();
    second->type = 22;
    ModifierRegistry types{{}, {f.collection}, {f.effect, second},
        {{21, 22, 31}, {owner, 22, 32}, {99, 22, 33}, {21, 99, 34}, {owner, 22, 31}, {21, 22, 20}}};
    s.Initialize(types);
    auto& lib = s.GetLibrary();
    auto first = lib.GetModifierFactoryByType(31);
    auto self = lib.GetModifierFactoryByType(32);
    check(first && first->collection == f.collection && first->effect == f.effect &&
          self && !self->collection && self->effect == f.effect, "first match and owner reset per row");
    std::uint32_t collection = 0, effect = 0;
    check(s.GetDynamicModifierDetails(32, collection, effect) && collection == owner && effect == 22 &&
          lib.owner_type == owner && lib.factories.size() == 3, "owner hash and missing rows");
    check(!lib.Register(100, {}) && !lib.Register(31, f.factory) && lib.Register(35, f.factory),
          "no null or duplicate registration");
    lib.Initialize(types);
    check(lib.GetModifierFactoryByType(31) == first && lib.GetModifierFactoryByType(20) == f.factory,
          "repeat registration preserves first factory");
    auto extra = std::make_shared<GameEffects::SimpleModifierDefinition>();
    extra->id = "second";
    s.AddModifierDefinition(extra);
    auto all = s.GetModifierDefinitions();
    s.ClearAllModifierDefinitions();
    check(all.size() == 2 && std::ranges::find(all, extra) != all.end() &&
          std::ranges::find(all, f.d) != all.end() && s.GetModifierDefinitions().empty(), "retained snapshot");
}

void enumeration() {
    check(HashSequence("") == 0x811c9dc5 && HashSequence("a") == 0xe40c292c &&
          HashSequence("i") == 0xec0c35c4, "FNV-1a and initial bucket collision");
    GameEffects::ModifierSystem system;
    const auto add = [&](char c) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = c;
        system.AddModifierDefinition(def);
    };
    const auto names = [&] {
        std::string result;
        for (const auto& d : system.GetModifierDefinitions()) result += d->id;
        return result;
    };
    for (char c : std::string("aibqcyAI")) add(c);
    add('b');
    check(names() == "IAyqiabc", "initial buckets and duplicate suppression");
    add('Q');
    add('!');
    check(names() == "QIAyqi!abc", "rehash at nine and collision in new bucket");
    system.ClearAllModifierDefinitions();
    for (char c : std::string("abi")) add(c);
    check(names() == "iab", "clear restores eight buckets");
}

void factories() {
    Fixture f;
    auto& s = f.system;
    check(f.d->GetTypeId() == 20 && s.GetLibrary().GetModifierFactoryByType(20) == f.factory &&
          !s.GetLibrary().GetModifierFactoryByType(1), "registry");
    s.AddModifierDefinition(std::make_shared<GameEffects::SimpleModifierDefinition>(*f.d));
    check(f.extended == 2 && s.GetModifierDefinition("science") == f.d &&
          !s.GetModifierDefinition("culture"), "extend before unique insertion");
    std::uint32_t collection = 0, effect = 0;
    check(f.factory->GetCollectionTypeId() == 21 && f.factory->GetEffectTypeId() == 22 &&
          s.GetDynamicModifierDetails(20,collection,effect) && collection == 21 && effect == 22,
          "dynamic type IDs");
    check(!s.GetDynamicModifierDetails(0,collection,effect) && collection == 21 && effect == 22,
          "missing lookup preserves outputs");
    auto created = f.factory->Create(f.governor, f.d, {});
    check(created && created->GetOwner() == f.governor && !created->IsActivated() &&
          created->GetInstanceId() == 0, "primary only for factory inputs");
    f.factory->collection.reset();
    check(f.factory->GetCollectionTypeId() == 0 && s.GetDynamicModifierDetails(20,collection,effect) &&
          collection == 99 && effect == 22, "default collection ID");
    f.factory->effect.reset();
    check(f.factory->ValidateDefinition(f.d) == 1 && f.factory->GetEffectTypeId() == 0 &&
          !f.factory->Create(f.governor,f.d,{}), "absent effect");
    s.ClearAllModifierDefinitions();
    check(!s.GetModifierDefinition("science"), "definition clear");
}

void rejected() {
    Fixture f;
    auto& s = f.system;
    check(s.GetNextModifierId() == 1, "initial ID");
    check(s.AttachModifier({},"science",true).code == 2 &&
          s.AttachModifier(f.governor,"",true).code == 2 &&
          s.AttachModifier(f.governor,"unknown",true).code == 1 &&
          s.AttachModifier({},f.d,true).code == 3 &&
          s.AttachModifier(f.governor,Definition{},true).code == 3, "invalid arguments");
    auto restore_failed = [&] {
        return s.AttachModifierWithState(f.governor, f.d, {}, {}, {}, true, false, 9).code;
    };
    f.collection->create = [](const Object&){ return nullptr; };
    check(restore_failed() == 2, "restore rejected by collection validation");
    check(!f.factory->Create(f.governor,f.d,{}) && f.factory->ValidateDefinition(f.d) == 2 &&
          s.AttachModifier(f.governor,f.d,true).code == 2, "collection failure with validation code 2");
    f.factory->collection.reset();
    f.effect->create = [](const Definition&,const Object&) { return std::optional<Effect>{}; };
    f.effect->validate = [](const Definition&) { return 0; };
    check(s.AttachModifier(f.governor,f.d,true).code == 3, "effect creation failure");
    check(restore_failed() == 3, "restore rejected by effect");
    s.GetLibrary().factories.clear();
    check(restore_failed() == 1, "missing restore factory");
    auto fail = s.AttachModifier(f.governor,f.d,true);
    check(fail.code == 1 && !fail.modifier && s.GetNextModifierId() == 1 && s.GetAllModifiers().empty(),
          "missing factory consumes no ID");
    GameEffects::AttachModifierResult error(4);
    check(error.code == 4 && !error.modifier, "failure result");
}

void attachment() {
    Fixture f;
    auto& s = f.system;
    f.d->owner_limit = 1;
    s.SetNextModifierId(10);
    auto result = s.AttachModifier(f.governor,"science",false);
    check(result.code == 0 && result.modifier == s.GetModifier(10) && !result.modifier->IsActivated() &&
          s.GetNextModifierId() == 11, "deferred activation");
    auto other = std::make_shared<Alias>(7,f.city);
    check(s.GetModifierOwnedByCount("science",other) == 1 &&
          s.GetModifierOwnedByCount("other",other) == 0 && s.GetModifiersOwnedBy(other).empty() &&
          s.AttachModifier(other,f.d,true).code == 4 && s.GetNextModifierId() == 11,
          "equal owners share limit but store separate ID lists");
    result.modifier->Activate();
    f.d->owner_limit = 0;
    auto second = s.AttachModifier(f.governor,f.d,true);
    check(second.code == 0 && f.log == std::vector<Id>{10,11}, "immediate activation");
    {
        GameEffects::AttachModifierResult copy(0,result.modifier);
        Modifiers both{copy.modifier,second.modifier};
        check(s.GetAllModifiers() == both && s.GetModifiersOwnedBy(f.governor) == both &&
              s.GetModifiersReferencing(f.city) == both && s.GetModifiersReferencing(f.governor) == both &&
              s.GetModifiersAffecting(f.city) == Modifiers{second.modifier,result.modifier},
              "manager order vs affected order");
    }
    s.ClearModifier(result.modifier);
    check(!s.GetModifier(10) && !s.ClearModifier(10) && s.GetModifiersOwnedBy(f.governor) == Modifiers{second.modifier}
          && s.GetModifiersAffecting(f.city) == Modifiers{second.modifier,nullptr} && f.log.size() == 2,
          "external reference postpones cleanup");
    result.modifier.reset();
    second.modifier.reset();
    check(s.ClearModifier(11) && f.log == std::vector<Id>{10,11,-10,-11} &&
          f.governor->GetOwnedModifiers().empty(), "final release removes effects");
}

void cleanup() {
    Fixture f;
    auto& s = f.system;
    s.AttachModifier(f.governor,f.d,true);
    s.AttachModifier(f.governor,f.d,true);
    s.ClearModifiers(f.governor);
    check(f.log == std::vector<Id>{1,2,-1,-2} && s.GetAllModifiers().empty(), "clear owner snapshot");
    s.AttachModifier(f.governor,f.d,true);
    s.ObjectDestroyed(f.city);
    check(f.log.back() == -3 && s.GetModifier(3) && s.GetModifiersAffecting(f.city).empty(),
          "subject destroyed");
    bool delivered = false;
    auto stop = f.governor->GetOnDestroyed().Subscribe([&](const auto&) {
        delivered = s.GetAllModifiers().empty();
    });
    s.ObjectDestroyed(f.governor);
    stop();
    check(delivered && f.governor->GetOwnedModifiers().empty(), "owner cleared before destruction signal");
    s.AttachModifier(f.governor,f.d,true);
    s.ClearAllModifiers();
    check(f.log.back() == -4 && s.GetAllModifiers().empty() && s.GetModifierDefinition("science"),
          "clear all retains definitions");
    s.AttachModifier(f.governor,f.d,true);
    s.DisableAllModifiers();
    s.ClearAllModifiers();
    check(f.log.back() == 5 && s.GetAllModifiers().empty() && f.governor->GetOwnedModifiers().empty(),
          "disable suppresses deactivation");
}
} // namespace

int main() {
    try {
        restore();
        registry();
        enumeration();
        factories();
        rejected();
        attachment();
        cleanup();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
