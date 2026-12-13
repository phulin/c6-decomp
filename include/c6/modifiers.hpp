#pragma once

#include "c6/requirements.hpp"

#include <map>

namespace c6::modifiers {

using Id = std::int32_t;
using Set = std::shared_ptr<requirements::SimpleRequirementSet>;
using Unsubscribe = requirements::Unsubscribe;

struct SimpleModifierDefinition {
    std::string id;
    bool permanent = false, run_once = false, new_only = false, repeatable = false;
    std::uint16_t owner_limit = 0, subject_limit = 0;
    std::string owner_set, subject_set;

    const std::string& GetId() const;
    bool IsPermanent() const;
    bool IsRunOnce() const;
    bool IsNewOnly() const;
    bool IsRepeatable() const;
    std::uint16_t GetOwnerStackLimit() const;
    std::uint16_t GetSubjectStackLimit() const;
    const std::string& GetOwnerRequirementSetId() const;
    const std::string& GetSubjectRequirementSetId() const;
};

struct ModifierObject;
using Object = std::shared_ptr<ModifierObject>;
using Objects = std::vector<Object>;

struct ModifierObject : requirements::ModifierObject,
                        std::enable_shared_from_this<ModifierObject> {
    explicit ModifierObject(Id id) : requirements::ModifierObject{id} {}
    virtual ~ModifierObject() = default;
    virtual bool Less(const ModifierObject& other) const { return instance_id < other.instance_id; }
    virtual Object GetPrimaryObject();
    Id GetInstanceId() const;
    void SetInstanceId(Id id);
    void MarkAsOwner(Id id);
    void ClearOwner(Id id);
    const std::vector<Id>& GetOwnedModifiers() const;
    void MarkAsAffected(const std::string& name, Id id);
    void ClearAffected(Id id);
    void GetModifiersAffecting(const std::string& name, std::vector<Id>& out) const;
    void GetModifiersAffecting(std::vector<Id>& out) const;

    bool temporary = false;
    std::function<Unsubscribe(std::function<void()>)> on_destroyed;
private:
    std::vector<Id> owned_;
    std::vector<std::pair<std::string, Id>> affected_;
};

struct DynamicModifierComparator {
    bool operator()(const Object& a, const Object& b) const;
};

struct ModifierSystem {
    static Id GetModifierAffectedByCount(const std::string& name, const Object& subject);
};

// Bound virtual calls. The caller supplies live collection and effect implementations.
struct Collection {
    bool streaming = false;
    std::function<bool(Objects&)> items;
};
struct Effect {
    std::function<void(Id)> activate, deactivate, before_update, after_update;
    std::function<bool(const Object&, Id)> apply, remove;
};
using Resolve = std::function<Set(const Object&, const Object&, const std::string&)>;
using Definition = std::shared_ptr<const SimpleModifierDefinition>;

struct TrackedSubject {
    explicit TrackedSubject(Object object) : subject(std::move(object)) {}
    TrackedSubject(const TrackedSubject&) = delete;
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
                    Resolve resolve = {}, std::shared_ptr<Collection> collection = {});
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
    Id id_ = -1;
    bool active_ = false, was_active_ = false, disabled_ = false;
    Object owner_;
    Definition definition_;
    Effect effect_;
    Set owner_set_;
    Unsubscribe owner_changed_;
    Resolve resolve_;
    std::shared_ptr<Collection> collection_;
    Id pending_ = 0;
    std::map<Object, TrackedSubject, DynamicModifierComparator> tracked_;
    Objects subjects_;
};

} // namespace c6::modifiers
