#pragma once

#include "FAutoArchive.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierFactory.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <tuple>
#include <utility>

namespace Simulation::Modifiers {

using Id = std::int32_t;
using Set = std::shared_ptr<GameEffects::RequirementSets::SimpleRequirementSet>;
using Unsubscribe = Requirements::Unsubscribe;

struct ModifierFlags {
    bool permanent, run_once, new_only, repeatable;
    ModifierFlags();

};

}

namespace GameEffects {

struct SimpleModifierDefinition {
    std::string id;
    bool permanent = false, run_once = false, new_only = false, repeatable = false;
    std::uint16_t owner_limit = 0, subject_limit = 0;
    std::string owner_set, subject_set;
    std::uint32_t type = 0;

    Simulation::Modifiers::ModifierArguments arguments{};

    static SimpleModifierDefinition Create(std::string id, std::uint32_t type, const Simulation::Modifiers::ModifierFlags&,
        Simulation::Modifiers::ModifierArguments, std::string owner_set, std::string subject_set,
        std::uint16_t owner_limit, std::uint16_t subject_limit);
    static SimpleModifierDefinition WithArguments(const SimpleModifierDefinition&, Simulation::Modifiers::ModifierArguments);
    const Simulation::Modifiers::ModifierArguments& GetArguments() const;
    Simulation::Modifiers::ModifierArguments& EditArguments();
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

public:
    // XP2 declaration 0x2430c20
    // XP2 declaration 0x2430c60
    void Destruct();
};

} // namespace GameEffects

namespace Simulation::Modifiers {

// GUID bytes in the order stored by the Linux module.
struct ObjectTypeId {
    std::array<std::uint8_t, 16> bytes{};
    // Linux XP2 RVA 0x24249a0
    bool operator==(const ObjectTypeId& other) const { return bytes == other.bytes; }
    // Linux XP2 RVA 0x24249f0
    bool operator<(const ObjectTypeId& other) const { return bytes < other.bytes; }
};

}

namespace GameEffects::Objects { struct ModifierObject; }

namespace Simulation::Modifiers {
using Object = std::shared_ptr<GameEffects::Objects::ModifierObject>;
using Objects = std::vector<Object>;

}

namespace GameEffects::Objects {

struct ModifierObject : Simulation::Requirements::ModifierObject {
    // Linux XP2 RVA 0x23357f0
    ModifierObject() : Simulation::Requirements::ModifierObject{0} {}
    // Linux XP2 RVA 0x2335960
    bool Equals(const ModifierObject& other) const { return Equal(other); }
    explicit ModifierObject(Simulation::Modifiers::Id id) : Simulation::Requirements::ModifierObject{id} {}
    virtual ~ModifierObject() = default;
    virtual Simulation::Modifiers::ObjectTypeId GetTypeId() const { return {}; }
    virtual bool Equal(const ModifierObject& other) const {
        return GetTypeId() == other.GetTypeId() && instance_id == other.instance_id;
    }
    virtual bool Less(const ModifierObject& other) const {
        if (GetTypeId() != other.GetTypeId()) return other.GetTypeId() < GetTypeId();
        return instance_id < other.instance_id;
    }
    virtual Simulation::Modifiers::Object GetPrimaryObject();
    Simulation::Modifiers::Id GetInstanceId() const override;
    void SetInstanceId(Simulation::Modifiers::Id id);
    void CacheRequirement(const Simulation::Requirements::Leaf& leaf);
    void CacheRequirementSet(const Simulation::Modifiers::Set& set);
    Simulation::Requirements::Leaf GetRequirement(const std::string& name, Simulation::Modifiers::Id context) const;
    Simulation::Modifiers::Set GetRequirementSet(const std::string& name, Simulation::Modifiers::Id context) const;
    void MarkAsOwner(Simulation::Modifiers::Id id);
    void ClearOwner(Simulation::Modifiers::Id id);
    const std::vector<Simulation::Modifiers::Id>& GetOwnedModifiers() const;
    void MarkAsAffected(const std::string& name, Simulation::Modifiers::Id id);
    void ClearAffected(Simulation::Modifiers::Id id);
    void GetModifiersAffecting(const std::string& name, std::vector<Simulation::Modifiers::Id>& out) const;
    void GetModifiersAffecting(std::vector<Simulation::Modifiers::Id>& out) const;

    bool temporary = false;
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&>& GetOnDestroyed();
private:
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&> destroyed_;
    using LookupKey = std::tuple<int, unsigned int, std::string>;
    using CacheKey = std::pair<Simulation::Modifiers::Id, std::string>;
    std::map<CacheKey, std::weak_ptr<GameEffects::IRequirement>> leaves_;
    std::map<CacheKey, std::weak_ptr<GameEffects::RequirementSets::SimpleRequirementSet>> sets_;
    std::vector<Simulation::Modifiers::Id> owned_;
    std::vector<std::pair<std::string, Simulation::Modifiers::Id>> affected_;

public:
    class LookupKeyHasher;
    // XP2 declaration 0x23358c0
    // XP2 declaration 0x2335910
    void Destruct();
};

} // namespace GameEffects::Objects

namespace GameEffects::Modifiers {

struct DynamicModifierComparator {
    bool operator()(const Simulation::Modifiers::Object& a, const Simulation::Modifiers::Object& b) const;

public:
    // XP2 declaration 0x23318c0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318d0
    bool operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318e0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x23318f0
    // DWARF: bool operator()(const GameEffects::ModifierObjectReference & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    bool operator()(const GameEffects::ModifierObjectReference & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    // XP2 declaration 0x2331900
    // DWARF: bool operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const;
    bool operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x2331910
    // DWARF: bool operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    bool operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
};

} // namespace GameEffects::Modifiers

namespace GameEffects::Collections {

class SimpleCollection : public std::enable_shared_from_this<SimpleCollection> {
public:
    SimpleCollection();
    virtual ~SimpleCollection() = default;
    bool Initialize(Simulation::Modifiers::Object owner);
    const Simulation::Modifiers::Object& GetOwner() const;
    virtual bool OnInitialize();
    virtual bool IsStreamingCollection() const;
    virtual bool GetItems(Simulation::Modifiers::Objects& out) = 0;
    bool Items(Simulation::Modifiers::Objects& out);
    bool References(const Simulation::Modifiers::Object& object) const;
    void ObjectDestroyed(const Simulation::Modifiers::Object& object);
    Simulation::Requirements::Signal<>& GetOnChanged();
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&, bool>& GetOnItemsAddedOrRemoved();
    void AddItem(Simulation::Modifiers::Object object);
    void RemoveItem(Simulation::Modifiers::Object object);
    void Invalidate();
private:
    Simulation::Modifiers::Object owner_;
    Simulation::Requirements::Signal<> changed_;
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&, bool> item_;

public:
    // XP2 declaration 0x2327210
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x24309e0
    // XP2 declaration 0x2430a20
    void Destruct();
};

struct Owner final : SimpleCollection {
    bool GetItems(Simulation::Modifiers::Objects& out) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24309c0
    void Destruct();
    // XP2 declaration 0x243e8c0
    static void Construct();
};

} // namespace GameEffects::Collections

namespace Simulation::Modifiers {

// Virtual calls into the concrete gameplay effect.
struct Effect {
    std::function<void(Id)> activate, deactivate, before_update, after_update;
    std::function<bool(const Object&, Id)> apply, remove;
};
using Resolve = std::function<Set(const Object&, const Object&, const std::string&)>;
using Definition = std::shared_ptr<const GameEffects::SimpleModifierDefinition>;

}

namespace GameEffects::Modifiers { class DynamicModifier; }

namespace Simulation::Modifiers {
struct TrackedSubject {
    TrackedSubject(GameEffects::Modifiers::DynamicModifier* modifier, Object object);
    TrackedSubject(const TrackedSubject&) = delete;
    TrackedSubject(TrackedSubject&&) noexcept;
    ~TrackedSubject();
    Object subject;
    Unsubscribe destroyed;
    Set requirements;
    Unsubscribe changed;
    bool applied = false, ignored = false;

};

}

namespace GameEffects::Modifiers {

class DynamicModifier : public GameEffects::IModifier {
public:
    DynamicModifier(GameEffects::Instance& gameEffects, DynamicModifierDummy_t dummy);
    DynamicModifier(Simulation::Modifiers::Object owner, Simulation::Modifiers::Definition definition, Simulation::Modifiers::Effect effect, Simulation::Modifiers::Set owner_set = {},
                    Simulation::Modifiers::Resolve resolve = {}, std::shared_ptr<GameEffects::Collections::SimpleCollection> collection = {},
                    std::function<void(Simulation::Modifiers::Id)> clear_modifier = {}, GameEffects::Instance* gameEffects = nullptr);
    ~DynamicModifier() override;
    FAutoArchive& GetAutoArchive() override;
    DynamicModifier(const DynamicModifier&) = delete;
    DynamicModifier& operator=(const DynamicModifier&) = delete;
    const Simulation::Modifiers::Object& GetOwner() const;
    const Simulation::Modifiers::Definition& GetDefinition() const;
    Simulation::Modifiers::Id GetInstanceId() const override;
    void SetInstanceId(Simulation::Modifiers::Id id) override;
    bool IsActivated() const override;
    bool WasActivated() const override;
    Simulation::Modifiers::Objects GetSubjects() const;
    Simulation::Modifiers::Objects GetTrackedObjects() const;
    Simulation::Modifiers::Objects GetIgnoredObjects() const;
    const Simulation::Modifiers::Set& GetOwnerRequirementSet() const;
    Simulation::Modifiers::Set GetTrackedObjectRequirementSet(const Simulation::Modifiers::Object& object) const;
    bool References(const Simulation::Modifiers::Object& object) const;
    bool OwnerRequirementsMet() const;
    void Activate() override;
    void Deactivate() override;
    void Disable() override;
    void OnOwnerRequirementSetStateChanged();
    void OnCollectionChanged();
    void OnCollectionItemAddedOrRemoved(const Simulation::Modifiers::Object& object, bool added);
    void OnSubjectRequirementSetStateChanged(const GameEffects::RequirementSets::SimpleRequirementSet* source);
    bool LoadState(Simulation::Modifiers::Objects subjects, Simulation::Modifiers::Objects tracked, const Simulation::Modifiers::Objects& ignored, bool active, bool was_active);
    void TrackSubjectsFromCollection();
    void UpdateTrackedSubjects(const Simulation::Modifiers::Objects& items);
    void AddTrackedSubject(const Simulation::Modifiers::Object& object);
    void RemoveTrackedSubject(const Simulation::Modifiers::Object& object);
    void ObjectDestroyed(const Simulation::Modifiers::Object& object);
    bool CheckApplyEffects(Simulation::Modifiers::TrackedSubject& entry);
    void ApplyEffect(const Simulation::Modifiers::Object& subject);
    void RemoveEffect(const Simulation::Modifiers::Object& subject);
    void RemoveEffects(Simulation::Modifiers::TrackedSubject& entry);
    void RemoveAllEffects();

private:
    void SubscribeToDesyncCallbacks();
    void Refresh();
    Simulation::Modifiers::TrackedSubject& Track(const Simulation::Modifiers::Object& object, bool ignore);
    void DrainSubjects();
    GameCore::Message::Handle collection_changed_, item_changed_, owner_changed_;
    FAutoArchiveClassContainer<DynamicModifier> m_syncArchive{*this, "DynamicModifier"};
    FAutoVariable<int, DynamicModifier> m_id{"m_id", m_syncArchive, 0};
    FAutoVariable<bool, DynamicModifier> m_IsActivated{"m_IsActivated", m_syncArchive, false};
    FAutoVariable<bool, DynamicModifier> m_WasActivated{"m_WasActivated", m_syncArchive, false};
    FAutoVariable<bool, DynamicModifier> m_IsDisabled{"m_IsDisabled", m_syncArchive, false};
    FAutoVariable<Simulation::Modifiers::Object, DynamicModifier> m_Owner{"m_Owner", m_syncArchive};
    FAutoVariable<Simulation::Modifiers::Definition, DynamicModifier> m_Definition{"m_Definition", m_syncArchive};
    FAutoVariable<Simulation::Modifiers::Objects, DynamicModifier> m_Subjects{"m_Subjects", m_syncArchive};

    // Standalone gameplay modifiers receive the resolver and removal callback directly.
    GameEffects::Instance* m_GameEffects = nullptr;
    std::shared_ptr<GameEffects::Collections::SimpleCollection> collection_;
    std::optional<Simulation::Modifiers::Effect> effect_;
    Simulation::Modifiers::Set owner_set_;
    Simulation::Modifiers::Id pending_ = 0;
    std::string m_String;
    Simulation::Modifiers::Resolve resolve_;
    std::map<Simulation::Modifiers::Object, Simulation::Modifiers::TrackedSubject, DynamicModifierComparator> tracked_;
    GameCore::Message::Handle owner_destroyed_;

public:
    // XP2 declaration 0x2333060
    // DWARF: virtual const std::__1::string & ToString() const;
    const std::string & ToString() const;
    void CheckIntegrity() const;
    // XP2 declaration 0x2334270
    void PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23343d0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23344e0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, std::__1::string & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, std::string & value) const;
};

} // namespace GameEffects::Modifiers

namespace Simulation::Modifiers {

using Modifier = std::shared_ptr<GameEffects::Modifiers::DynamicModifier>;
using Modifiers = std::vector<Modifier>;

}

namespace GameEffects {

// Linux XP2 RVA 0x241bd50
struct AttachModifierResult {
    Simulation::Modifiers::Id code;
    Simulation::Modifiers::Modifier modifier;
    explicit AttachModifierResult(Simulation::Modifiers::Id code);
    AttachModifierResult(Simulation::Modifiers::Id code, Simulation::Modifiers::Modifier modifier);
};

} // namespace GameEffects

namespace Simulation::Modifiers {

struct CollectionFactory {
    std::uint32_t type;
    std::function<std::shared_ptr<GameEffects::Collections::SimpleCollection>(const Object&)> create;
};
struct EffectFactory {
    std::uint32_t type;
    std::function<std::optional<Effect>(const Definition&, const Object&)> create;
    std::function<Id(const Definition&)> validate;
};

}

namespace GameEffects::Factories {

struct DynamicModifierFactory : GameEffects::IModifierFactory {
    DynamicModifierFactory(Simulation::Modifiers::Resolve resolve, std::shared_ptr<Simulation::Modifiers::CollectionFactory> collection,
                           std::shared_ptr<Simulation::Modifiers::EffectFactory> effect, GameEffects::Instance* gameEffects = nullptr);
    ~DynamicModifierFactory() override;
    Simulation::Modifiers::Modifier Create(const Simulation::Modifiers::Object& object, const Simulation::Modifiers::Definition& definition, std::function<void(Simulation::Modifiers::Id)> clear) const;
    Simulation::Modifiers::Id ValidateDefinition(const Simulation::Modifiers::Definition& definition) const;
    GameEffects::CollectionTypeId GetCollectionTypeId() const override;
    GameEffects::EffectTypeId GetEffectTypeId() const override;

    GameEffects::Instance* m_GameEffects;

    Simulation::Modifiers::Resolve resolve;
    std::shared_ptr<Simulation::Modifiers::CollectionFactory> collection;
    std::shared_ptr<Simulation::Modifiers::EffectFactory> effect;
    std::function<void(const Simulation::Modifiers::Definition&)> extend_arguments;

public:
    // XP2 declaration 0x23280c0
    bool ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const;
};

} // namespace GameEffects::Factories

namespace Simulation::Modifiers {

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

}

namespace GameEffects {

struct ModifierLibrary {
    ModifierLibrary() = default;
    explicit ModifierLibrary(Instance& gameEffects);
    virtual ~ModifierLibrary();
    Instance* m_GameEffects = nullptr;
    void Initialize(const Simulation::Modifiers::ModifierRegistry&);
    bool Register(std::uint32_t type, const std::shared_ptr<GameEffects::Factories::DynamicModifierFactory>&);
    std::map<std::uint32_t, std::shared_ptr<GameEffects::Factories::DynamicModifierFactory>> factories;
    std::uint32_t owner_type = 0;
    std::shared_ptr<GameEffects::Factories::DynamicModifierFactory> GetModifierFactoryByType(std::uint32_t type) const;
};

} // namespace GameEffects

namespace Simulation::Modifiers {

std::uint32_t HashSequence(std::string_view key);

}

namespace GameEffects {

class ModifierSystem {
public:
    ModifierSystem() = default;
    explicit ModifierSystem(Instance& gameEffects);
    ~ModifierSystem();
    void Initialize(const Simulation::Modifiers::ModifierRegistry&);
    std::vector<Simulation::Modifiers::Definition> GetModifierDefinitions() const;
    ModifierSystem(const ModifierSystem&) = delete;
    ModifierSystem& operator=(const ModifierSystem&) = delete;
    Simulation::Modifiers::Id GetNextModifierId() const;
    void SetNextModifierId(Simulation::Modifiers::Id id);
    ModifierLibrary& GetLibrary();
    void AddModifierDefinition(const Simulation::Modifiers::Definition& definition);
    Simulation::Modifiers::Definition GetModifierDefinition(const std::string& name) const;
    bool GetDynamicModifierDetails(std::uint32_t type, std::uint32_t& collection, std::uint32_t& effect) const;
    void ClearAllModifierDefinitions();
    AttachModifierResult AttachModifier(const Simulation::Modifiers::Object& owner, const std::string& name, bool activate);
    AttachModifierResult AttachModifier(const Simulation::Modifiers::Object& owner, const Simulation::Modifiers::Definition& definition, bool activate);
    AttachModifierResult AttachModifier(const Simulation::Modifiers::Object& owner, const std::string& name,
                                        Simulation::Modifiers::ModifierArguments arguments, bool activate);
    AttachModifierResult AttachModifier(const Simulation::Modifiers::Object& owner, const Simulation::Modifiers::Definition& definition,
                                        Simulation::Modifiers::ModifierArguments arguments, bool activate);
    AttachModifierResult AttachModifierWithState(const Simulation::Modifiers::Object& owner, Simulation::Modifiers::Definition definition,
        Simulation::Modifiers::Objects subjects, Simulation::Modifiers::Objects tracked, const Simulation::Modifiers::Objects& ignored, bool active, bool was_active, Simulation::Modifiers::Id id);
    Simulation::Modifiers::Modifier GetModifier(Simulation::Modifiers::Id id) const;
    Simulation::Modifiers::Modifiers GetAllModifiers() const;
    Simulation::Modifiers::Modifiers GetModifiersOwnedBy(const Simulation::Modifiers::Object& object) const;
    Simulation::Modifiers::Modifiers GetModifiersAffecting(const Simulation::Modifiers::Object& object) const;
    Simulation::Modifiers::Modifiers GetModifiersReferencing(const Simulation::Modifiers::Object& object) const;
    Simulation::Modifiers::Id GetModifierOwnedByCount(const std::string& name, const Simulation::Modifiers::Object& object) const;
    static Simulation::Modifiers::Id GetModifierAffectedByCount(const std::string& name, const Simulation::Modifiers::Object& subject);
    void ClearModifier(const Simulation::Modifiers::Modifier& modifier);
    bool ClearModifier(Simulation::Modifiers::Id id);
    void ClearModifiers(const Simulation::Modifiers::Object& owner);
    void ClearAllModifiers();
    void DisableAllModifiers();
    void ObjectDestroyed(const Simulation::Modifiers::Object& object);

private:
    Instance* m_GameEffects = nullptr;
    ModifierLibrary library_;
    // Instances returned by AttachModifier can outlive this manager.
    std::shared_ptr<int> lifetime_ = std::make_shared<int>();
    std::map<Simulation::Modifiers::Id, Simulation::Modifiers::Modifier> instances_;
    std::map<std::string, Simulation::Modifiers::Definition> definitions_;
    std::vector<Simulation::Modifiers::Definition> definition_insertion_;
    Simulation::Modifiers::Id next_ = 1;

public:
    // XP2 declaration 0x232ffd0
    // DWARF: static FAutoArchive * CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static FAutoArchive * CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static bool DestroyDynamicModifier(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x23307d0
    // DWARF: static void DynamicModifierDesynced(FAutoVariableBase * desyncedVariable);
    static void DynamicModifierDesynced(FAutoVariableBase * desyncedVariable);
};

} // namespace GameEffects

namespace GameEffects::Objects {

class ModifierObject::LookupKeyHasher {
public:
    // XP2 declaration 0x2336110
    size_t operator()(const LookupKey& k) const;
};

} // namespace GameEffects::Objects
