#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementSetFactory.parts/RequirementSetFactory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include <stdexcept>
#include <string_view>

namespace {
using namespace GameEffects;
using namespace GameEffects::Factories;
using namespace std::literals;
using GameCore::Utilities::MakeHash;
using Result = ValidateDefinitionResult;

void Check(bool valid, const char* message) {
    if (!valid) throw std::runtime_error(message);
}

// Only metadata and definition calls are expected during these checks.
[[noreturn]] void Unexpected() { throw std::logic_error("unexpected virtual call"); }

struct Collection final : IModifierCollection {
    static inline const char* name = "Collection";
    static const char* GetTypeName() { return name; }
    static void GetTypeInfo(TypeInfo& info) {
        info.CommonName(name);
    }
    bool Initialize(const CollectionParameters&) override { Unexpected(); }
    bool IsStreamingCollection() const override { Unexpected(); }
    bool Items(ModifierObjectReferenceList&) override { Unexpected(); }
    Signal& GetOnChanged() override { Unexpected(); }
    using ItemsSignal = GameCore::Message::Signal<void (ModifierObjectReference&, bool),
        GameCore::Message::SignalBase::CollectorDefault<void>>;
    ItemsSignal& GetOnItemsAddedOrRemoved() override { Unexpected(); }
    void PushTextArguments(LocalizedString&) const override { Unexpected(); }
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override { Unexpected(); }
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override { Unexpected(); }
    bool References(const ModifierObjectReference&) const override { Unexpected(); }
    void ObjectDestroyed(const ModifierObjectReference&) override { Unexpected(); }
};

struct Effect final : IModifierEffect {
    static inline const char* name = "Effect";
    static const char* GetTypeName() { return name; }
    static void GetTypeInfo(TypeInfo& info) {
        info.CommonName(name);
    }
    bool Initialize(const EffectParameters&) override { Unexpected(); }
    void AttachModifier(int) override { Unexpected(); }
    void DetachModifier(int) override { Unexpected(); }
    void BeforeUpdate(int) override { Unexpected(); }
    void AfterUpdate(int) override { Unexpected(); }
    bool Apply(const ModifierObjectReference&, int) override { Unexpected(); }
    bool Remove(const ModifierObjectReference&, int) override { Unexpected(); }
    bool SupportsRemove() const override { Unexpected(); }
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override { Unexpected(); }
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override { Unexpected(); }
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override { Unexpected(); }
};

struct Leaf final : IRequirement {
    static inline const char* name = "Leaf";
    static const char* GetTypeName() { return name; }
    static void GetTypeInfo(TypeInfo& info) {
        info.CommonName(name);
        info.Argument("Explicit").DefaultValue("ignored");
        info.Argument("Missing");
        info.Argument("Amount").DefaultValue("0");
        info.Argument("AnotherArgumentWithALongName").DefaultValue("last");
    }
    bool Initialize(const RequirementParameters&) override { Unexpected(); }
    int GetInstanceId() const override { Unexpected(); }
    void SetInstanceId(int) override { Unexpected(); }
    const RequirementDefinitionReference& GetDefinition() const override { Unexpected(); }
    const ModifierObjectReference& GetContext() const override { Unexpected(); }
    const ModifierObjectReference& GetSubject() const override { Unexpected(); }
    RequirementState GetState() override { Unexpected(); }
    void ForceState(RequirementState) override { Unexpected(); }
    bool IsMet() const override { Unexpected(); }
    bool GetProgress(int&, int&) const override { Unexpected(); }
    void Activate() override { Unexpected(); }
    void Deactivate() override { Unexpected(); }
    bool IsActive() const override { Unexpected(); }
    bool IsEphemeral() const override { Unexpected(); }
    IRequirement::OnStateChangedEvent& GetOnStateChanged() override { Unexpected(); }
    RequirementReferenceList GetInnerRequirements() const override { Unexpected(); }
    RequirementSetReferenceList GetInnerRequirementSets() const override { Unexpected(); }
    bool References(const ModifierObjectReference&) const override { Unexpected(); }
    const std::string& ToString() const override { Unexpected(); }
    void PushTextArguments(LocalizedString&) const override { Unexpected(); }
};

struct Set final : IRequirementSet {
    static inline const char* name = "Set";
    static const char* GetTypeName() { return name; }
    static void GetTypeInfo(TypeInfo& info) {
        info.CommonName(name);
    }
    bool Initialize(const RequirementSetParameters&) override { Unexpected(); }
    void Attach() override { Unexpected(); }
    void Detach() override { Unexpected(); }
    int GetInstanceId() const override { Unexpected(); }
    void SetInstanceId(int) override { Unexpected(); }
    const RequirementSetDefinitionReference& GetDefinition() const override { Unexpected(); }
    const ModifierObjectReference& GetContext() const override { Unexpected(); }
    const ModifierObjectReference& GetSubject() const override { Unexpected(); }
    RequirementState GetState() override { Unexpected(); }
    bool IsMet() const override { Unexpected(); }
    bool GetProgress(int&, int&) const override { Unexpected(); }
    bool IsTriggered() const override { Unexpected(); }
    void ResetTrigger() override { Unexpected(); }
    IRequirementSet::OnStateChangedEvent& GetOnStateChanged() override { Unexpected(); }
    const RequirementReferenceList& GetRequirements() const override { Unexpected(); }
    bool Has(RequirementReference) const override { Unexpected(); }
    bool References(const ModifierObjectReference&) const override { Unexpected(); }
    const std::string& ToString() const override { Unexpected(); }
    void PushTextArguments(LocalizedString&) const override { Unexpected(); }
};

struct LeafDefinition final : IRequirementDefinition {
    TypeId type = 0;
    ArgumentList arguments;
    const RequirementId& GetId() const override { Unexpected(); }
    RequirementTypeId GetTypeId() const override { return type; }
    const ArgumentList& GetArguments() const override { return arguments; }
    ArgumentList& EditArguments() override { return arguments; }
    int GetImpact() const override { Unexpected(); }
    int GetLikeliness() const override { Unexpected(); }
    int GetProgressWeight() const override { Unexpected(); }
    bool IsInverse() const override { Unexpected(); }
    bool IsPersistent() const override { Unexpected(); }
    bool IsReverse() const override { Unexpected(); }
    bool IsTriggered() const override { Unexpected(); }
    bool Matches(IRequirementDefinition*) const override { Unexpected(); }
};

struct SetDefinition final : IRequirementSetDefinition {
    TypeId type = 0;
    const RequirementSetId& GetId() const override { Unexpected(); }
    RequirementSetTypeId GetTypeId() const override { return type; }
    const std::vector<std::string, Memory::Allocator<std::string>>& GetRequirements() const override { Unexpected(); }
};

struct ModifierDefinition final : IModifierDefinition {
    const ModifierId& GetId() const override { Unexpected(); }
    ModifierTypeId GetTypeId() const override { Unexpected(); }
    bool IsPermanent() const override { Unexpected(); }
    bool IsRunOnce() const override { Unexpected(); }
    bool IsNewOnly() const override { Unexpected(); }
    bool IsRepeatable() const override { Unexpected(); }
    uint16_t GetOwnerStackLimit() const override { Unexpected(); }
    uint16_t GetSubjectStackLimit() const override { Unexpected(); }
    const ArgumentList& GetArguments() const override { Unexpected(); }
    ArgumentList& EditArguments() override { Unexpected(); }
    const RequirementSetId& GetOwnerRequirementSetId() const override { Unexpected(); }
    const RequirementSetId& GetSubjectRequirementSetId() const override { Unexpected(); }
};

void CheckMetadata() {
    static_assert(sizeof(CollectionFactory<Collection>) == 40);
    static_assert(sizeof(EffectFactory<Effect>) == 16);
    CollectionFactory<Collection> collections;
    EffectFactory<Effect> effects;
    TypeInfo info;
    Collection::name = "Renamed collection";
    collections.GetTypeInfo(info);
    Check(collections.GetTypeId() == MakeHash("Collection") &&
          collections.GetTypeName() == "Renamed collection"sv &&
          info.GetCommonName() == "Renamed collection"sv, "collection captures id only");
    Effect::name = "Renamed effect";
    effects.GetTypeInfo(info);
    Check(effects.GetTypeId() == MakeHash("Effect") &&
          effects.GetTypeName() == "Renamed effect"sv && effects.GetSupportsRemove() &&
          info.GetCommonName() == "Renamed effect"sv, "effect captures id only");
    Check(effects.ValidateDefinition({}) == Result::MissingDefinition &&
          effects.ValidateDefinition(std::make_shared<ModifierDefinition>()) == Result::Valid,
          "effect checks presence only");
}

void CheckRequirements() {
    static_assert(sizeof(RequirementFactory<Leaf>) == 8);
    static_assert(sizeof(RequirementSetFactory<Set>) == 8);
    std::unique_ptr<IRequirementFactory> factory = std::make_unique<RequirementFactory<Leaf>>();
    std::unique_ptr<IRequirementSetFactory> sets = std::make_unique<RequirementSetFactory<Set>>();
    TypeInfo info;
    sets->GetTypeInfo(info);
    Check(sets->GetTypeName() == "Set"sv && info.GetCommonName() == "Set"sv, "set metadata");
    factory->GetTypeInfo(info);
    Check(factory->GetTypeName() == "Leaf"sv && info.GetArguments().size() == 4, "leaf metadata");
    auto leaf = std::make_shared<LeafDefinition>();
    auto group = std::make_shared<SetDefinition>();
    RequirementDefinitionReference definition = leaf;
    Check(factory->ValidateDefinition({}) == Result::UnknownError &&
          sets->ValidateDefinition({}) == Result::UnknownError, "missing definitions");
    leaf->type = MakeHash("Leaf");
    group->type = MakeHash("Set");
    Check(factory->ValidateDefinition(definition) == Result::Valid &&
          sets->ValidateDefinition(group) == Result::Valid, "matching definitions");
    Leaf::name = "Other leaf";
    Set::name = "Other set";
    Check(factory->ValidateDefinition(definition) == Result::UnknownError &&
          sets->ValidateDefinition(group) == Result::UnknownError, "validation rehashes current names");

    auto& args = leaf->arguments;
    args.emplace_back("amount", "9");
    args.emplace_back("Explicit", "");
    Check(factory->ExtendArguments(definition), "insert missing defaults");
    Check(args.size() == 4 && args[0].Name == "amount" && args[0].Value == "9" &&
          args[1].Name == "Explicit" && args[1].Value.empty() &&
          args[2].Name == "Amount" && args[2].Value == "0" &&
          args[3].Name == "AnotherArgumentWithALongName" && args[3].Value == "last",
          "preserve explicit values, compare exact names and append in metadata order");
    Check(!factory->ExtendArguments(definition) && args.size() == 4, "defaults are idempotent");
}

// Create requires a live GameEffects::Instance with a database. Check the
// production allocator and shared ownership during initialization separately.
struct Product : std::enable_shared_from_this<Product> {
    static inline int live = 0;
    Product() { ++live; }
    ~Product() { --live; }
    bool Initialize(int value) {
        Check(shared_from_this().get() == this, "shared ownership before Initialize");
        if (value < 0) throw std::invalid_argument("negative");
        return value > 0;
    }
};

void CheckProductOwnership() {
    Memory::Allocator<Product> alloc;
    Check(!std::allocate_shared<Product>(alloc)->Initialize(0), "reject product");
    Check(Product::live == 0, "release rejected product");
    try {
        std::allocate_shared<Product>(alloc)->Initialize(-1);
        Unexpected();
    } catch (const std::invalid_argument&) {
        Check(Product::live == 0, "release throwing product");
    }
    auto first = std::allocate_shared<Product>(alloc);
    auto second = std::allocate_shared<Product>(alloc);
    Check(first->Initialize(1) && second->Initialize(1), "initialize owned products");
    Check(first && second && first != second && Product::live == 2, "fresh successful products");
}
} // namespace

int main() {
    CheckMetadata();
    CheckRequirements();
    CheckProductOwnership();
    Check(Product::live == 0, "last product released");
}
