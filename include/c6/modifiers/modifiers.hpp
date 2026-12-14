#pragma once

#include "c6/requirements/requirements.hpp"

#include <array>
#include <map>
#include <optional>

namespace c6::modifiers {

using Id = std::int32_t;
using Set = std::shared_ptr<requirements::SimpleRequirementSet>;
using Unsubscribe = requirements::Unsubscribe;

struct ModifierFlags {
    bool permanent, run_once, new_only, repeatable;
    ModifierFlags();

};

struct SimpleModifierDefinition {
    std::string id;
    bool permanent = false, run_once = false, new_only = false, repeatable = false;
    std::uint16_t owner_limit = 0, subject_limit = 0;
    std::string owner_set, subject_set;
    std::uint32_t type = 0;

    ModifierArguments arguments{};

    static SimpleModifierDefinition Create(std::string id, std::uint32_t type, const ModifierFlags&,
        ModifierArguments, std::string owner_set, std::string subject_set,
        std::uint16_t owner_limit, std::uint16_t subject_limit);
    static SimpleModifierDefinition WithArguments(const SimpleModifierDefinition&, ModifierArguments);
    const ModifierArguments& GetArguments() const;
    ModifierArguments& EditArguments();
    const std::string& GetId() const;
    std::uint32_t GetTypeId() const;
    bool IsPermanent() const;
    bool IsRunOnce() const;
    bool IsNewOnly() const;
    bool IsRepeatable() const;
    std::uint16_t GetOwnerStackLimit() const;
    std::uint16_t GetSubjectStackLimit() const;
    const std::string& GetOwnerRequirementSetId() const;
    const std::string& GetSubjectRequirementSetId() const;

};

// GUID bytes in the order stored by the Linux module.
struct ObjectTypeId {
    std::array<std::uint8_t, 16> bytes{};
    // Linux XP2 RVA 0x24249a0
    bool operator==(const ObjectTypeId& other) const { return bytes == other.bytes; }
    // Linux XP2 RVA 0x24249f0
    bool operator<(const ObjectTypeId& other) const { return bytes < other.bytes; }
};

struct ModifierObject;
using Object = std::shared_ptr<ModifierObject>;
using Objects = std::vector<Object>;

struct ModifierObject : requirements::ModifierObject,
                        std::enable_shared_from_this<ModifierObject> {
    // Linux XP2 RVA 0x23357f0
    ModifierObject() : requirements::ModifierObject{0} {}
    // Linux XP2 RVA 0x2335960
    bool Equals(const ModifierObject& other) const { return Equal(other); }
    explicit ModifierObject(Id id) : requirements::ModifierObject{id} {}
    virtual ~ModifierObject() = default;
    virtual ObjectTypeId GetTypeId() const { return {}; }
    virtual bool Equal(const ModifierObject& other) const {
        return GetTypeId() == other.GetTypeId() && instance_id == other.instance_id;
    }
    virtual bool Less(const ModifierObject& other) const {
        if (GetTypeId() != other.GetTypeId()) return other.GetTypeId() < GetTypeId();
        return instance_id < other.instance_id;
    }
    virtual Object GetPrimaryObject();
    Id GetInstanceId() const;
    void SetInstanceId(Id id);
    void CacheRequirement(const requirements::Leaf& leaf);
    void CacheRequirementSet(const Set& set);
    requirements::Leaf GetRequirement(const std::string& name, Id context) const;
    Set GetRequirementSet(const std::string& name, Id context) const;
    void MarkAsOwner(Id id);
    void ClearOwner(Id id);
    const std::vector<Id>& GetOwnedModifiers() const;
    void MarkAsAffected(const std::string& name, Id id);
    void ClearAffected(Id id);
    void GetModifiersAffecting(const std::string& name, std::vector<Id>& out) const;
    void GetModifiersAffecting(std::vector<Id>& out) const;

    bool temporary = false;
    requirements::Signal<const Object&>& GetOnDestroyed();
private:
    requirements::Signal<const Object&> destroyed_;
    using CacheKey = std::pair<Id, std::string>;
    std::map<CacheKey, std::weak_ptr<requirements::SimpleRequirement>> leaves_;
    std::map<CacheKey, std::weak_ptr<requirements::SimpleRequirementSet>> sets_;
    std::vector<Id> owned_;
    std::vector<std::pair<std::string, Id>> affected_;

};

struct DynamicModifierComparator {
    bool operator()(const Object& a, const Object& b) const;

};

class SimpleCollection : public std::enable_shared_from_this<SimpleCollection> {
public:
    SimpleCollection();
    virtual ~SimpleCollection() = default;
    bool Initialize(Object owner);
    const Object& GetOwner() const;
    virtual bool OnInitialize();
    virtual bool IsStreamingCollection() const;
    virtual bool GetItems(Objects& out) = 0;
    bool Items(Objects& out);
    bool References(const Object& object) const;
    void ObjectDestroyed(const Object& object);
    requirements::Signal<>& GetOnChanged();
    requirements::Signal<const Object&, bool>& GetOnItemsAddedOrRemoved();
    void AddItem(Object object);
    void RemoveItem(Object object);
    void Invalidate();
private:
    Object owner_;
    requirements::Signal<> changed_;
    requirements::Signal<const Object&, bool> item_;

};

struct Owner final : SimpleCollection {
    bool GetItems(Objects& out) override;

};

// Virtual calls into the concrete gameplay effect.
struct Effect {
    std::function<void(Id)> activate, deactivate, before_update, after_update;
    std::function<bool(const Object&, Id)> apply, remove;
};
using Resolve = std::function<Set(const Object&, const Object&, const std::string&)>;
using Definition = std::shared_ptr<const SimpleModifierDefinition>;

class DynamicModifier;
struct TrackedSubject {
    TrackedSubject(DynamicModifier* modifier, Object object);
    TrackedSubject(const TrackedSubject&) = delete;
    TrackedSubject(TrackedSubject&&) noexcept;
    ~TrackedSubject();
    Object subject;
    Unsubscribe destroyed;
    Set requirements;
    Unsubscribe changed;
    bool applied = false, ignored = false;

};

class DynamicModifier {
public:
    DynamicModifier(Object owner, Definition definition, Effect effect, Set owner_set = {},
                    Resolve resolve = {}, std::shared_ptr<SimpleCollection> collection = {},
                    std::function<void(Id)> clear_modifier = {});
    ~DynamicModifier();
    enum class ArchiveField : std::size_t { owner, definition, subjects };
    using DesyncHandler = void (*)(const DynamicModifier&, ArchiveField);
    void SubscribeToDesyncCallbacks(DesyncHandler);
    void ReportDesync(ArchiveField field) const {
        if (auto handler = desync_.at(static_cast<std::size_t>(field))) handler(*this, field);
    }
    DynamicModifier(const DynamicModifier&) = delete;
    DynamicModifier& operator=(const DynamicModifier&) = delete;
    const Object& GetOwner() const;
    const Definition& GetDefinition() const;
    Id GetInstanceId() const;
    void SetInstanceId(Id id);
    bool IsActivated() const;
    bool WasActivated() const;
    Objects GetSubjects() const;
    Objects GetTrackedObjects() const;
    Objects GetIgnoredObjects() const;
    const Set& GetOwnerRequirementSet() const;
    Set GetTrackedObjectRequirementSet(const Object& object) const;
    bool References(const Object& object) const;
    bool OwnerRequirementsMet() const;
    void Activate();
    void Deactivate();
    void Disable();
    void OnOwnerRequirementSetStateChanged();
    void OnCollectionChanged();
    void OnCollectionItemAddedOrRemoved(const Object& object, bool added);
    void OnSubjectRequirementSetStateChanged(const requirements::SimpleRequirementSet* source);
    bool LoadState(Objects subjects, Objects tracked, const Objects& ignored, bool active, bool was_active);
    void TrackSubjectsFromCollection();
    void UpdateTrackedSubjects(const Objects& items);
    void AddTrackedSubject(const Object& object);
    void RemoveTrackedSubject(const Object& object);
    void ObjectDestroyed(const Object& object);
    bool CheckApplyEffects(TrackedSubject& entry);
    void ApplyEffect(const Object& subject);
    void RemoveEffect(const Object& subject);
    void RemoveEffects(TrackedSubject& entry);
    void RemoveAllEffects();

private:
    std::array<DesyncHandler, 3> desync_{};
    void Refresh();
    TrackedSubject& Track(const Object& object, bool ignore);
    void DrainSubjects();
    Id id_ = 0;
    bool active_ = false, was_active_ = false, disabled_ = false;
    Object owner_;
    Definition definition_;
    Effect effect_;
    Set owner_set_;
    Unsubscribe owner_changed_, collection_changed_, item_changed_, owner_destroyed_;
    Resolve resolve_;
    std::shared_ptr<SimpleCollection> collection_;
    Id pending_ = 0;
    std::map<Object, TrackedSubject, DynamicModifierComparator> tracked_;
    Objects subjects_;

};

using Modifier = std::shared_ptr<DynamicModifier>;
using Modifiers = std::vector<Modifier>;

struct AttachModifierResult {
    Id code;
    Modifier modifier;
    explicit AttachModifierResult(Id code);
    AttachModifierResult(Id code, Modifier modifier);

};

struct CollectionFactory {
    std::uint32_t type;
    std::function<std::shared_ptr<SimpleCollection>(const Object&)> create;
};
struct EffectFactory {
    std::uint32_t type;
    std::function<std::optional<Effect>(const Definition&, const Object&)> create;
    std::function<Id(const Definition&)> validate;
};

struct DynamicModifierFactory {
    DynamicModifierFactory(Resolve resolve, std::shared_ptr<CollectionFactory> collection,
                           std::shared_ptr<EffectFactory> effect);
    Modifier Create(const Object& object, const Definition& definition, std::function<void(Id)> clear) const;
    Id ValidateDefinition(const Definition& definition) const;
    std::uint32_t GetCollectionTypeId() const;
    std::uint32_t GetEffectTypeId() const;

    Resolve resolve;
    std::shared_ptr<CollectionFactory> collection;
    std::shared_ptr<EffectFactory> effect;
    std::function<void(const Definition&)> extend_arguments;

};

// Collection, effect and modifier type hashes in database iteration order.
struct DynamicModifierType {
    std::uint32_t collection, effect, type;
};

struct ModifierRegistry {
    Resolve resolve{};
    std::vector<std::shared_ptr<CollectionFactory>> collections{};
    std::vector<std::shared_ptr<EffectFactory>> effects{};
    std::vector<DynamicModifierType> rows{};
};

struct ModifierLibrary {
    void Initialize(const ModifierRegistry&);
    bool Register(std::uint32_t type, const std::shared_ptr<DynamicModifierFactory>&);
    std::map<std::uint32_t, std::shared_ptr<DynamicModifierFactory>> factories;
    std::uint32_t owner_type = 0;
    std::shared_ptr<DynamicModifierFactory> GetModifierFactoryByType(std::uint32_t type) const;

};

std::uint32_t HashSequence(std::string_view key);

class ModifierSystem {
public:
    ModifierSystem();
    void Initialize(const ModifierRegistry&);
    std::vector<Definition> GetModifierDefinitions() const;
    ModifierSystem(const ModifierSystem&) = delete;
    ModifierSystem& operator=(const ModifierSystem&) = delete;
    Id GetNextModifierId() const;
    void SetNextModifierId(Id id);
    ModifierLibrary& GetLibrary();
    void AddModifierDefinition(const Definition& definition);
    Definition GetModifierDefinition(const std::string& name) const;
    bool GetDynamicModifierDetails(std::uint32_t type, std::uint32_t& collection, std::uint32_t& effect) const;
    void ClearAllModifierDefinitions();
    AttachModifierResult AttachModifier(const Object& owner, const std::string& name, bool activate);
    AttachModifierResult AttachModifier(const Object& owner, const Definition& definition, bool activate);
    AttachModifierResult AttachModifier(const Object& owner, const std::string& name,
                                        ModifierArguments arguments, bool activate);
    AttachModifierResult AttachModifier(const Object& owner, const Definition& definition,
                                        ModifierArguments arguments, bool activate);
    AttachModifierResult AttachModifierWithState(const Object& owner, Definition definition,
        Objects subjects, Objects tracked, const Objects& ignored, bool active, bool was_active, Id id);
    Modifier GetModifier(Id id) const;
    Modifiers GetAllModifiers() const;
    Modifiers GetModifiersOwnedBy(const Object& object) const;
    Modifiers GetModifiersAffecting(const Object& object) const;
    Modifiers GetModifiersReferencing(const Object& object) const;
    Id GetModifierOwnedByCount(const std::string& name, const Object& object) const;
    static Id GetModifierAffectedByCount(const std::string& name, const Object& subject);
    void ClearModifier(const Modifier& modifier);
    bool ClearModifier(Id id);
    void ClearModifiers(const Object& owner);
    void ClearAllModifiers();
    void DisableAllModifiers();
    void ObjectDestroyed(const Object& object);

private:
    ModifierLibrary library_;
    std::map<std::string, Definition> definitions_;
    std::vector<Definition> definition_insertion_;
    Id next_ = 1;
    // Instances returned by AttachModifier can outlive this manager.
    std::shared_ptr<int> lifetime_ = std::make_shared<int>();
    std::map<Id, Modifier> instances_;

};

} // namespace c6::modifiers
