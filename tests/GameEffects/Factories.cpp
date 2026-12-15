#include "Localization/String.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/AutoRegister.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Factories/CollectionFactory.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Factories/RequirementFactory.hpp"
#include "GameEffects/Factories/RequirementSetFactory.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IRequirement.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSetParameters.hpp"
#include "GameEffects/Instance.hpp"

#include <stdexcept>
#include <string_view>
#include <type_traits>

namespace {
using namespace GameEffects;
using namespace GameEffects::Factories;
using namespace std::literals;
using GameCore::Utilities::MakeHash;
using Result = ValidateDefinitionResult;

void Check(bool valid, const char* message) {
    if (!valid) throw std::runtime_error(message);
}

struct Owner final : Simulation::Requirements::ModifierObject {
    explicit Owner(int id) : id(id) {}
    int GetInstanceId() const override {
        ++reads;
        collectionOwners = initialized.use_count();
        return id;
    }
    std::weak_ptr<IModifierCollection> initialized;
    mutable long collectionOwners = 0;
    int id;
    mutable int reads = 0;
};

struct Effect final : IModifierEffect {
    static inline int live = 0;
    static inline const char* name = "EFFECT_FIRST";
    static const char* GetTypeName() { return name; }
    static void GetTypeInfo(TypeInfo& info) { info.CommonName("effect"); }
    Effect() { ++live; }
    ~Effect() { --live; }
    bool Initialize(const EffectParameters& params) override {
        if (!params.Definition) throw std::invalid_argument("missing definition");
        return params.Owner != nullptr;
    }
    void AttachModifier(int id) override { attached = id; }
    void DetachModifier(int id) override { if (attached == id) attached = -1; }
    void BeforeUpdate(int id) override { updating = id; }
    void AfterUpdate(int id) override { if (updating == id) updating = -1; }
    bool Apply(const ModifierObjectReference& object, int id) override {
        return object && attached == id && updating == id;
    }
    bool Remove(const ModifierObjectReference& object, int id) override {
        return object && attached == id && updating == -1;
    }
    bool SupportsRemove() const override { return attached != -1; }
    void PushTextArguments(LocalizedString&, int id, ModifierObjectReference object) const override {
        Check(object && attached == id, "text subject and modifier id");
    }
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int,
                          GameCore::FixedPoint&) const override { return false; }
    bool GetMetaDataValue(const std::string& name, ModifierObjectReference object, int id,
                          std::string& value) const override {
        if (!object || id != attached) return false;
        value = name;
        return true;
    }
    int attached = -1;
    int updating = -1;
};

void CheckEffectDispatch(IModifierEffect& effect, const ModifierObjectReference& owner) {
    static_assert(sizeof(IModifierEffect) == 8 && !std::has_virtual_destructor_v<IModifierEffect>);
    Check(!effect.SupportsRemove(), "unattached effect");
    effect.AttachModifier(17);
    effect.BeforeUpdate(17);
    Check(effect.Apply(owner, 17) && !effect.Apply(owner, 16), "subject and id through interface");
    effect.AfterUpdate(17);
    Check(effect.SupportsRemove() && effect.Remove(owner, 17), "remove after update");
    LocalizedString text;
    effect.PushTextArguments(text, 17, owner);
    GameCore::FixedPoint number;
    std::string value;
    Check(!effect.GetMetaDataValue("field", owner, 17, number) &&
          effect.GetMetaDataValue("field", owner, 17, value) && value == "field", "metadata overloads");
    effect.DetachModifier(17);
    Check(!effect.SupportsRemove(), "detach through interface");
}

void CheckEffectFactory(Instance& game) {
    using Native = EffectFactory<Effects::GrantStrengthPerAdjacentUnitType>;
    static_assert(sizeof(Native) == 16);
    AutoRegister<IModifierEffectFactory, Native>{};
    auto& registered = Registry<IModifierEffectFactory>::GetTypes();
    auto& factory = *registered.at(0);
    TypeInfo info;
    info.CommonName("original");
    factory.GetTypeInfo(info);
    Check(factory.GetTypeName() == "EFFECT_GRANT_STRENGTH_PER_ADJACENT_UNIT_TYPE"sv &&
          factory.GetTypeId() == MakeHash(factory.GetTypeName()) && factory.GetSupportsRemove() &&
          info.GetCommonName() == "original"sv, "registered effect metadata");
    auto definition = std::make_shared<Simulation::Modifiers::DefinitionRef>(std::make_shared<SimpleModifierDefinition>());
    Check(factory.ValidateDefinition({}) == Result::MissingDefinition &&
          factory.ValidateDefinition(definition) == Result::Valid, "effect definition presence");
    registered.clear();

    EffectFactory<Effect> effects;
    Effect::name = "EFFECT_SECOND";
    effects.GetTypeInfo(info);
    Check(effects.GetTypeId() == MakeHash("EFFECT_FIRST") &&
          effects.GetTypeName() == "EFFECT_SECOND"sv && info.GetCommonName() == "effect"sv,
          "effect id captured at construction");
    Check(!effects.Create({game, definition, {}}) && Effect::live == 0, "rejected effect released");
    try {
        effects.Create({game, {}, {}});
        throw std::logic_error("initialization exception swallowed");
    } catch (const std::invalid_argument&) {
        Check(Effect::live == 0, "throwing effect released");
    }
    auto owner = std::make_shared<Owner>(1);
    EffectParameters params(game, definition, owner);
    Check(&params.GameEffects == &game && params.Definition == definition && params.Owner == owner,
          "effect parameter references");
    auto a = effects.Create(params);
    auto b = effects.Create(params);
    Check(a && b && a != b && Effect::live == 2, "fresh effect instances");
    CheckEffectDispatch(*a, owner);
    a.reset();
    b.reset();
    Check(Effect::live == 0, "derived effect destroyed through shared base reference");
}

struct Collection final : IModifierCollection {
    static inline int attempts = 0;
    static inline bool accept = false;
    static const char* GetTypeName() { return "COLLECTION_TEST"; }
    static void GetTypeInfo(TypeInfo& info) { info.Tag("test"); }
    bool Initialize(const CollectionParameters& params) override {
        ++attempts;
        Check(shared_from_this().get() == this, "collection owner bound before initialization");
        auto& owner = static_cast<Owner&>(*params.Owner);
        owner.initialized = weak_from_this();
        if (accept) ++owner.id;
        return accept;
    }
};

void CheckCollectionFactory(Instance& game) {
    static_assert(sizeof(CollectionFactory<Collection>) == 40);
    auto factory = std::make_unique<CollectionFactory<Collection>>();
    TypeInfo info;
    factory->GetTypeInfo(info);
    Check(factory->GetTypeName() == "COLLECTION_TEST"sv &&
          factory->GetTypeId() == MakeHash("COLLECTION_TEST") && info.HasTags(),
          "collection metadata");
    Check(!factory->Create({game, {}}) && Collection::attempts == 0, "owner required");
    auto owner = std::make_shared<Owner>(41);
    CollectionParameters params(game, owner);
    Check(&params.GameEffects == &game && params.Owner == owner, "collection parameter references");
    Check(!factory->Create(params) && owner->reads == 1 && owner->initialized.expired(),
          "failed initialization skips registration");
    Collection::accept = true;
    auto first = factory->Create(params);
    Check(first && owner->reads == 3 && owner->id == 42, "registration reads owner id again");
    Check(owner->collectionOwners == 2 && first.use_count() == 1, "registration copy lifetime");
    auto same = std::make_shared<Owner>(42);
    Check(first == factory->Create({game, same}) && same->reads == 1 && Collection::attempts == 2,
          "cache keyed by instance id across distinct owners");
    auto second = factory->Create({game, std::make_shared<Owner>(-8)});
    Check(second && second != first, "independent signed owner ids");
    std::weak_ptr<IModifierCollection> expired = first;
    first.reset();
    Check(expired.expired(), "cache retains no strong reference");
    // The new owner changes to -7 during Initialize. Both slots will match.
    owner->id = -8;
    auto replacement = factory->Create(params);
    Check(replacement && Collection::attempts == 4 &&
          replacement == factory->Create(params), "first expired slot reused ahead of a live match");
    replacement.reset();
    Check(factory->Create(params) == second, "lookup continues past an expired matching id");
    factory.reset();
    Check(second.use_count() == 1, "products outlive factory");
}

using LeafDefinition = GameEffects::SimpleRequirementDefinition;

struct Leaf final : GameEffects::Requirements::ConstRequirement {
    static const char* GetTypeName() { return "REQUIREMENT_TEST"; }
    static void GetTypeInfo(TypeInfo& info) {
        info.Argument("Explicit").DefaultValue("ignored");
        info.Argument("Missing");
        info.Argument("Amount").DefaultValue("0");
        info.Argument("AnotherArgumentWithALongName").DefaultValue("last");
    }
    bool OnInitialize(const Simulation::Requirements::Parameters& params) override {
        return params.context && params.subject != params.context;
    }
};

void CheckRequirementFactory(Instance& game) {
    static_assert(sizeof(RequirementFactory<Leaf>) == 8);
    const std::unique_ptr<IRequirementFactory> factory = std::make_unique<RequirementFactory<Leaf>>();
    auto leaf = std::make_shared<LeafDefinition>();
    RequirementDefinitionReference definition = leaf;
    TypeInfo info;
    factory->GetTypeInfo(info);
    Check(factory->GetTypeName() == "REQUIREMENT_TEST"sv && info.GetArguments().size() == 4,
          "requirement metadata");
    Check(factory->ValidateDefinition({}) == Result::UnknownError &&
          factory->ValidateDefinition(definition) == Result::UnknownError, "invalid requirement");
    leaf->type = MakeHash("REQUIREMENT_TEST");
    Check(factory->ValidateDefinition(definition) == Result::Valid, "requirement type hash");

    leaf->arguments.emplace_back("amount", "9");
    leaf->arguments.emplace_back("Explicit", "");
    Check(factory->ExtendArguments(definition), "insert defaults");
    Check(leaf->arguments == ArgumentList{{"amount", "9"}, {"Explicit", ""}, {"Amount", "0"},
                                     {"AnotherArgumentWithALongName", "last"}},
          "preserve explicit values, compare exact names and append in metadata order");
    Check(!factory->ExtendArguments(definition) && leaf->arguments.size() == 4, "defaults are idempotent");
    auto context = std::make_shared<Owner>(8);
    Check(!factory->Create({game, definition, context, context}), "requirement initialization failure");
    auto subject = std::make_shared<Owner>(9);
    RequirementParameters params(game, definition, context, subject);
    auto product = factory->Create(params);
    Check(product && product->shared_from_this() == product && &params.GameEffects == &game &&
          params.Definition == definition && params.Context == context && params.Subject == subject,
          "requirement product and parameters");
    Check(product->GetContext() == context && product->GetSubject() == subject &&
          product->GetDefinition() == definition && product->References(context),
          "factory binds the original interface references");
    auto weak = product->weak_from_this();
    product.reset();
    Check(weak.expired() && context.use_count() == 2 && subject.use_count() == 2,
          "last factory product releases both object references");
}

using SetDefinition = GameEffects::SimpleRequirementSetDefinition;

struct Set final : IRequirementSet {
    static const char* GetTypeName() { return "REQUIREMENTSET_TEST_ALL"; }
    static void GetTypeInfo(TypeInfo& info) { info.CommonName("all"); }
    bool Initialize(const RequirementSetParameters& params) override {
        Check(params.Definition != nullptr, "set initialization receives definition");
        return true;
    }
};

void CheckRequirementSetFactory(Instance& game) {
    static_assert(sizeof(RequirementSetFactory<Set>) == 8);
    std::unique_ptr<IRequirementSetFactory> factory = std::make_unique<RequirementSetFactory<Set>>();
    TypeInfo info;
    factory->GetTypeInfo(info);
    Check(factory->GetTypeName() == "REQUIREMENTSET_TEST_ALL"sv && info.GetCommonName() == "all"sv,
          "set metadata");
    auto definition = std::make_shared<SetDefinition>();
    Check(factory->ValidateDefinition({}) == Result::UnknownError &&
          factory->ValidateDefinition(definition) == Result::UnknownError, "invalid set");
    definition->type = MakeHash("REQUIREMENTSET_TEST_ALL");
    Check(factory->ValidateDefinition(definition) == Result::Valid, "set type hash");
    auto context = std::make_shared<Owner>(1);
    auto subject = std::make_shared<Owner>(2);
    RequirementSetParameters params(game, definition, context, subject);
    auto set = factory->Create(params);
    Check(set && set != factory->Create(params) && set->shared_from_this() == set &&
          &params.GameEffects == &game && params.Definition == definition &&
          params.Context == context && params.Subject == subject, "fresh sets and parameters");
}
template<class Factory>
struct TracedFactory final : Factory {
    std::vector<int>& order;
    int id;
    TracedFactory(std::vector<int>& order, int id) : order(order), id(id) {}
    ~TracedFactory() override { order.push_back(id); }
};

void CheckLibrary() {
    using LeafFactory = TracedFactory<RequirementFactory<Leaf>>;
    using SetFactory = TracedFactory<RequirementSetFactory<Set>>;
    auto& leaves = Registry<IRequirementFactory>::GetTypes();
    auto& sets = Registry<IRequirementSetFactory>::GetTypes();
    std::vector<int> order;
    leaves.push_back(std::make_unique<LeafFactory>(order, 1));
    sets.push_back(std::make_unique<SetFactory>(order, 2));
    const auto leaf = MakeHash(Leaf::GetTypeName());
    const auto set = MakeHash(Set::GetTypeName());
    {
        RequirementSystem system;
        auto& library = system.library;
        library.Register(leaf, std::make_unique<LeafFactory>(order, 3));
        library.Register(set, std::make_unique<SetFactory>(order, 4));
        auto first = std::make_unique<LeafFactory>(order, 5);
        auto* match = first.get();
        library.Register(7, std::move(first));
        library.Register(7, std::make_unique<LeafFactory>(order, 6));
        library.Register(8, std::make_unique<SetFactory>(order, 7));
        library.Initialize();
        Check(library.GetRequirementFactoryByType(leaf) == leaves.front().get() &&
              library.GetRequirementSetFactoryByType(set) == sets.front().get() &&
              library.GetRequirementFactoryByType(7) == match &&
              library.GetRequirementSetFactoryByType(8) &&
              !library.GetRequirementSetFactoryByType(7) && !library.GetRequirementFactoryByType(8),
              "registry precedes owned factories, first match wins");
    }
    Check(order == std::vector<int>{7, 4, 6, 5, 3}, "reverse set then leaf release");
    sets.clear();
    leaves.clear();
    Check(order == std::vector<int>{7, 4, 6, 5, 3, 2, 1}, "registry retains its own factories");
    std::unique_ptr<IRequirementDefinition> definition(new LeafDefinition("leaf", 7));
    std::unique_ptr<IRequirementSetDefinition> group(new SetDefinition({"leaf"}, "set", 8));
    Check(group->GetRequirements().front() == definition->GetId() && definition->GetProgressWeight() == 1,
          "definition interface dispatch");
}
} // namespace

int main() {
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool);
    CheckEffectFactory(game);
    CheckCollectionFactory(game);
    CheckRequirementFactory(game);
    CheckRequirementSetFactory(game);
    CheckLibrary();
}
