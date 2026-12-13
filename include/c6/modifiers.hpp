#pragma once

#include "c6/requirements.hpp"

#include <array>
#include <map>
#include <optional>

namespace c6::modifiers {

using Id = std::int32_t;
using Set = std::shared_ptr<requirements::SimpleRequirementSet>;
using Unsubscribe = requirements::Unsubscribe;

struct ArgumentDefinition {
    std::string name, value, type, extra, second_extra;
    ArgumentDefinition();
    ArgumentDefinition(std::string name, std::string value);
    ArgumentDefinition(std::string name, std::string value, std::string type,
                       std::string extra, std::string second_extra);
    bool operator==(const ArgumentDefinition&) const;

#if 0 // XP2 scaffold
// GameEffects::ArgumentDefinition
public:
    // XP2 declaration 0x2439be0
    ~ArgumentDefinition();
    // XP2 declaration 0x24404b0  stock constructor
    ArgumentDefinition(GameEffects::ArgumentDefinition &&);
    // XP2 declaration 0x2442100  stock constructor
    ArgumentDefinition(const GameEffects::ArgumentDefinition &);
    // XP2 declaration 0x2456060
    GameEffects::ArgumentDefinition & operator=(GameEffects::ArgumentDefinition &&);
    // XP2 declaration 0x24d0f70
    GameEffects::ArgumentDefinition & operator=(const GameEffects::ArgumentDefinition &);
#endif // XP2 scaffold
};
using ModifierArguments = std::vector<ArgumentDefinition>;

struct ModifierFlags {
    bool permanent, run_once, new_only, repeatable;
    ModifierFlags();

#if 0 // XP2 scaffold
// GameEffects::ModifierFlags
public:
    // No separate body
    ~ModifierFlags();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::SimpleModifierDefinition
public:
    // No separate body
    SimpleModifierDefinition(const GameEffects::SimpleModifierDefinition &);
    // No separate body
    SimpleModifierDefinition(GameEffects::SimpleModifierDefinition &&);
    // No separate body
    GameEffects::SimpleModifierDefinition & operator=(const GameEffects::SimpleModifierDefinition &);
    // No separate body
    GameEffects::SimpleModifierDefinition & operator=(GameEffects::SimpleModifierDefinition &&);
    // XP2 declaration 0x2430c20
    // XP2 declaration 0x2430c60
    virtual ~SimpleModifierDefinition();  // virtual slot 0
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject
public:
    // XP2 declaration 0x23357f0  stock constructor
    ModifierObject();
    // XP2 declaration 0x23358c0
    // XP2 declaration 0x2335910
    virtual ~ModifierObject();  // virtual slot 0
    // XP2 declaration 0x2335960
    virtual bool Equals(const GameEffects::IModifierObject & rhs) const;  // virtual slot 22
#endif // XP2 scaffold
};

struct DynamicModifierComparator {
    bool operator()(const Object& a, const Object& b) const;

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifierComparator
public:
    // XP2 declaration 0x23318c0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318d0
    bool operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318e0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x23318f0
    bool operator()(const GameEffects::ModifierObjectReference & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    // XP2 declaration 0x2331900
    bool operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x2331910
    bool operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Collections::SimpleCollection
public:
    // XP2 declaration 0x24309e0
    // XP2 declaration 0x2430a20
    virtual ~SimpleCollection();  // virtual slot 0
    // No separate body
    SimpleCollection(const GameEffects::Collections::SimpleCollection &);
    // No separate body
    SimpleCollection(GameEffects::Collections::SimpleCollection &&);
    // No separate body
    GameEffects::Collections::SimpleCollection & operator=(const GameEffects::Collections::SimpleCollection &);
    // No separate body
    GameEffects::Collections::SimpleCollection & operator=(GameEffects::Collections::SimpleCollection &&);
    // XP2 declaration 0x2327210
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 5
    // XP2 declaration 0x2327220
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 6
    // XP2 declaration 0x2327230
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 7
protected:
    // No separate body
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList &) = 0;  // virtual slot 12
#endif // XP2 scaffold
};

struct Owner final : SimpleCollection {
    bool GetItems(Objects& out) override;

#if 0 // XP2 scaffold
// GameEffects::Collections::Owner
public:
    // XP2 declaration 0x24309c0
    virtual ~Owner();  // virtual slot 0
    // XP2 declaration 0x243e8c0
    Owner();
    // XP2 declaration 0x2326fa0
    static const char * GetTypeName();
    // XP2 declaration 0x2326fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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
    ~TrackedSubject();
    Object subject;
    Unsubscribe destroyed;
    Set requirements;
    Unsubscribe changed;
    bool applied = false, ignored = false;

#if 0 // XP2 scaffold
// GameEffects::Modifiers::TrackedSubject
public:
    // XP2 declaration 0x23316e0  stock constructor
    TrackedSubject(GameEffects::Modifiers::TrackedSubject && rhs);
    // No separate body
    TrackedSubject(const GameEffects::Modifiers::TrackedSubject &);
#endif // XP2 scaffold
};

class DynamicModifier {
public:
    DynamicModifier(Object owner, Definition definition, Effect effect, Set owner_set = {},
                    Resolve resolve = {}, std::shared_ptr<SimpleCollection> collection = {},
                    std::function<void(Id)> clear_modifier = {});
    ~DynamicModifier();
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

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifier
public:
    // XP2 declaration 0x2331920
    DynamicModifier(GameEffects::Instance & gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t dummy);
    // No separate body
    DynamicModifier(const GameEffects::Modifiers::DynamicModifier &);
    // No separate body
    DynamicModifier(GameEffects::Modifiers::DynamicModifier &&);
    // No separate body
    GameEffects::Modifiers::DynamicModifier & operator=(const GameEffects::Modifiers::DynamicModifier &);
    // No separate body
    GameEffects::Modifiers::DynamicModifier & operator=(GameEffects::Modifiers::DynamicModifier &&);
    // XP2 declaration 0x23334d0
    virtual ~DynamicModifier();  // virtual slot 0
    // XP2 declaration 0x2333620
    virtual bool LoadState(GameEffects::ModifierObjectReferenceList subjects, GameEffects::ModifierObjectReferenceList trackedObjects, GameEffects::ModifierObjectReferenceList ignoredObjects, bool activated, bool wasActivated);  // virtual slot 17
    // XP2 declaration 0x2333060
    virtual const std::__1::string & ToString() const;  // virtual slot 16
    // XP2 declaration 0x2334270
    virtual void PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const;  // virtual slot 18
    // XP2 declaration 0x23343d0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const;  // virtual slot 19
    // XP2 declaration 0x23344e0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, std::__1::string & value) const;  // virtual slot 20
    // XP2 declaration 0x241bd40
    virtual FAutoArchive & GetAutoArchive();  // virtual slot 23
private:
    // XP2 declaration 0x2331da0  stock effect-adapter
    void SubscribeToDesyncCallbacks();
    // XP2 declaration 0x2333610
    void CheckIntegrity() const;
#endif // XP2 scaffold
};

using Modifier = std::shared_ptr<DynamicModifier>;
using Modifiers = std::vector<Modifier>;

struct AttachModifierResult {
    Id code;
    Modifier modifier;
    explicit AttachModifierResult(Id code);
    AttachModifierResult(Id code, Modifier modifier);

#if 0 // XP2 scaffold
// GameEffects::AttachModifierResult
public:
    // XP2 declaration 0x241bd50
    ~AttachModifierResult();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Factories::DynamicModifierFactory
public:
    // No separate body
    DynamicModifierFactory(const GameEffects::Factories::DynamicModifierFactory &);
    // No separate body
    DynamicModifierFactory(GameEffects::Factories::DynamicModifierFactory &&);
    // No separate body
    GameEffects::Factories::DynamicModifierFactory & operator=(const GameEffects::Factories::DynamicModifierFactory &);
    // No separate body
    GameEffects::Factories::DynamicModifierFactory & operator=(GameEffects::Factories::DynamicModifierFactory &&);
    // XP2 declaration 0x2430a70
    virtual ~DynamicModifierFactory();  // virtual slot 0
    // XP2 declaration 0x23280c0
    virtual bool ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const;  // virtual slot 3
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::ModifierLibrary
public:
    // XP2 declaration 0x232ec40
    ModifierLibrary(GameEffects::Instance & gameEffects);
    // No separate body
    ModifierLibrary(const GameEffects::ModifierLibrary &);
    // No separate body
    ModifierLibrary(GameEffects::ModifierLibrary &&);
    // No separate body
    GameEffects::ModifierLibrary & operator=(const GameEffects::ModifierLibrary &);
    // No separate body
    GameEffects::ModifierLibrary & operator=(GameEffects::ModifierLibrary &&);
    // XP2 declaration 0x232ec60
    // XP2 declaration 0x232ec80
    virtual ~ModifierLibrary();  // virtual slot 0
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::ModifierSystem
public:
    // XP2 declaration 0x232f040
    ~ModifierSystem();
    // No separate body
    ModifierSystem(const GameEffects::ModifierSystem &);
    // No separate body
    ModifierSystem(GameEffects::ModifierSystem &&);
    // XP2 declaration 0x232fa90
    GameEffects::AttachModifierResult AttachModifierWithState(const GameEffects::ModifierObjectReference & owner, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReferenceList subjects, GameEffects::ModifierObjectReferenceList trackedObjects, GameEffects::ModifierObjectReferenceList ignoredObjects, bool bActivate, bool bWasActivated, int instanceId);
    // XP2 declaration 0x232ffd0
    static FAutoArchive * CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x23306a0
    static bool DestroyDynamicModifier(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x23307d0
    static void DynamicModifierDesynced(FAutoVariableBase * desyncedVariable);
#endif // XP2 scaffold
};

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject::LookupKeyHasher
namespace GameEffects::Objects {
struct ModifierObject::LookupKeyHasher {
public:
    // XP2 declaration 0x2336110
    size_t operator()(const GameEffects::Objects::ModifierObject::LookupKey & k) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >
namespace GameEffects {
class FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > {
private:
    /* template argument TypeId = unsigned int */
    /* template argument FactoryReference = std::__1::shared_ptr<GameEffects::IModifierFactory> */
public:
    // XP2 declaration 0x241b8a0
    FactoryRepository();
    // No separate body
    FactoryRepository(const GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > &);
    // No separate body
    FactoryRepository(GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > &&);
    // No separate body
    GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > & operator=(const GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > &);
    // No separate body
    GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > & operator=(GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > &&);
    // XP2 declaration 0x241b8b0
    ~FactoryRepository();
    // No separate body
    void Clear(unsigned int);
    // No separate body
    void ClearAll();
    // No separate body
    bool Contains(unsigned int) const;
    // XP2 declaration 0x24399c0
    std::__1::shared_ptr<GameEffects::IModifierFactory> Find(unsigned int typeId) const;
private:
    std::MSVC2012::unordered_map<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> > > > m_Factories;  // offset 0x0
};
}
#endif // XP2 scaffold
