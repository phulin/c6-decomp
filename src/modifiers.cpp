#include "c6/modifiers.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x233b500
const std::string& SimpleModifierDefinition::GetId() const { return id; }
// Linux XP2 RVA 0x233b520
bool SimpleModifierDefinition::IsPermanent() const { return permanent; }
// Linux XP2 RVA 0x233b530
bool SimpleModifierDefinition::IsRunOnce() const { return run_once; }
// Linux XP2 RVA 0x233b540
bool SimpleModifierDefinition::IsNewOnly() const { return new_only; }
// Linux XP2 RVA 0x233b550
bool SimpleModifierDefinition::IsRepeatable() const { return permanent && repeatable; }
// Linux XP2 RVA 0x233b560
std::uint16_t SimpleModifierDefinition::GetOwnerStackLimit() const { return owner_limit; }
// Linux XP2 RVA 0x233b570
std::uint16_t SimpleModifierDefinition::GetSubjectStackLimit() const { return subject_limit; }
// Linux XP2 RVA 0x233b5a0
const std::string& SimpleModifierDefinition::GetOwnerRequirementSetId() const { return owner_set; }
// Linux XP2 RVA 0x233b5b0
const std::string& SimpleModifierDefinition::GetSubjectRequirementSetId() const { return subject_set; }

// Linux XP2 RVA 0x2335920
Object ModifierObject::GetPrimaryObject() { return weak_from_this().lock(); }
// Linux XP2 RVA 0x2335940
Id ModifierObject::GetInstanceId() const { return instance_id; }
// Linux XP2 RVA 0x2335950
void ModifierObject::SetInstanceId(Id id) { instance_id = id; }

// Linux XP2 RVA 0x2335970
void ModifierObject::MarkAsOwner(Id id) {
    const auto pos = std::lower_bound(owned_.begin(), owned_.end(), id);
    if (pos == owned_.end() || *pos != id) owned_.insert(pos, id);
}

// Linux XP2 RVA 0x23359c0
void ModifierObject::ClearOwner(Id id) {
    const auto pos = std::lower_bound(owned_.begin(), owned_.end(), id);
    if (pos != owned_.end() && *pos == id) owned_.erase(pos);
}

// Linux XP2 RVA 0x2335a20
const std::vector<Id>& ModifierObject::GetOwnedModifiers() const { return owned_; }

// Linux XP2 RVA 0x2335a30
void ModifierObject::MarkAsAffected(const std::string& name, Id id) {
    const auto first = std::lower_bound(affected_.begin(), affected_.end(), name,
        // Linux XP2 RVA 0x23f9580
        [](const auto& item, const std::string& key) { return item.first < key; });
    const auto last = std::upper_bound(first, affected_.end(), name,
        // Linux XP2 RVA 0x23f9660
        [](const std::string& key, const auto& item) { return key < item.first; });
    if (std::none_of(first, last, [id](const auto& item) { return item.second == id; }))
        affected_.emplace(first, name, id);
}

// Linux XP2 RVA 0x2335ac0
void ModifierObject::ClearAffected(Id id) {
    std::erase_if(affected_,
        // Linux XP2 RVA 0x23f96c0
        [id](const auto& item) { return item.second == id; });
}

// Linux XP2 RVA 0x2335c10
void ModifierObject::GetModifiersAffecting(const std::string& name, std::vector<Id>& out) const {
    const auto first = std::lower_bound(affected_.begin(), affected_.end(), name,
        // Linux XP2 RVA 0x23f9760
        [](const auto& item, const std::string& key) { return item.first < key; });
    const auto last = std::upper_bound(first, affected_.end(), name,
        // Linux XP2 RVA 0x23f9840
        [](const std::string& key, const auto& item) { return key < item.first; });
    out.reserve(last - first);
    for (auto it = first; it != last; ++it) out.push_back(it->second);
}

// Linux XP2 RVA 0x2335cd0
void ModifierObject::GetModifiersAffecting(std::vector<Id>& out) const {
    out.reserve(affected_.size());
    for (const auto& item : affected_) out.push_back(item.second);
}

// Linux XP2 RVA 0x2331890
bool DynamicModifierComparator::operator()(const Object& a, const Object& b) const {
    if (!a || !b) return !a && b;
    return a->Less(*b);
}

// Linux XP2 RVA 0x2331500
Id ModifierSystem::GetModifierAffectedByCount(const std::string& name, const Object& subject) {
    std::vector<Id> matches;
    if (subject) subject->GetModifiersAffecting(name, matches);
    return static_cast<Id>(matches.size());
}

// Linux XP2 RVA 0x2430a90
requirements::Signal<const Object&>& ModifierObject::GetOnDestroyed() { return destroyed_; }

// Linux XP2 RVA 0x2327030
SimpleCollection::SimpleCollection() = default;

// Linux XP2 RVA 0x23270e0
bool SimpleCollection::Initialize(Object owner) {
    owner_ = std::move(owner);
    return OnInitialize();
}

// Linux XP2 RVA 0x2327020
const Object& SimpleCollection::GetOwner() const { return owner_; }

// Linux XP2 RVA 0x23273b0
bool SimpleCollection::OnInitialize() { return true; }

// Linux XP2 RVA 0x2327150
bool SimpleCollection::IsStreamingCollection() const { return false; }

// Linux XP2 RVA 0x2327160
bool SimpleCollection::Items(Objects& out) {
    out.clear();
    if (GetItems(out)) return true;
    out.clear();
    return false;
}

// Linux XP2 RVA 0x2326fc0
bool Owner::GetItems(Objects& out) {
    out.reserve(1);
    out.push_back(GetOwner());
    return true;
}

// Linux XP2 RVA 0x2327240
bool SimpleCollection::References(const Object& object) const {
    return object->GetInstanceId() == owner_->GetInstanceId();
}

// Linux XP2 RVA 0x2327270
void SimpleCollection::ObjectDestroyed(const Object&) {}

// Linux XP2 RVA 0x2327280
requirements::Signal<>& SimpleCollection::GetOnChanged() { return changed_; }

// Linux XP2 RVA 0x2327290
requirements::Signal<const Object&, bool>& SimpleCollection::GetOnItemsAddedOrRemoved() { return item_; }

// Linux XP2 RVA 0x23272a0
void SimpleCollection::AddItem(Object object) {
    const auto keep_alive = weak_from_this().lock();
    item_.Emit(object, true);
}

// Linux XP2 RVA 0x2327300
void SimpleCollection::RemoveItem(Object object) {
    const auto keep_alive = weak_from_this().lock();
    item_.Emit(object, false);
}

// Linux XP2 RVA 0x2327360
void SimpleCollection::Invalidate() {
    const auto keep_alive = weak_from_this().lock();
    changed_.Emit();
}

// Linux XP2 RVA 0x23315c0
TrackedSubject::TrackedSubject(DynamicModifier* modifier, Object object) : subject(std::move(object)) {
    if (subject) {
        destroyed = subject->GetOnDestroyed().Subscribe(
            // Linux XP2 RVA 0x23f9300
            [modifier](const Object& target) { modifier->ObjectDestroyed(target); });
    }
}

// Linux XP2 RVA 0x2331780
TrackedSubject::~TrackedSubject() {
    if (destroyed) destroyed();
    if (changed) changed();
    requirements.reset();
}

// Linux XP2 RVA 0x2331e30
DynamicModifier::DynamicModifier(Object owner, Definition definition, Effect effect, Set owner_set,
                                 Resolve resolve, std::shared_ptr<SimpleCollection> collection,
                                 std::function<void(Id)> clear_modifier)
    : owner_(std::move(owner)), definition_(std::move(definition)), effect_(std::move(effect)),
      owner_set_(std::move(owner_set)), resolve_(std::move(resolve)), collection_(std::move(collection)) {
    const auto& key = definition_->GetOwnerRequirementSetId();
    if (!owner_set_ && !key.empty() && resolve_) {
        auto primary = owner_->GetPrimaryObject();
        owner_set_ = resolve_(primary, primary, key);
    }
    if (owner_set_) owner_changed_ = owner_set_->Subscribe(
        [this](const auto*) { OnOwnerRequirementSetStateChanged(); });
    if (collection_ && !definition_->IsRunOnce()) {
        collection_changed_ = collection_->GetOnChanged().Subscribe([this] { OnCollectionChanged(); });
        item_changed_ = collection_->GetOnItemsAddedOrRemoved().Subscribe(
            [this](const Object& item, bool added) { OnCollectionItemAddedOrRemoved(item, added); });
    }
    if (owner_ && clear_modifier) {
        owner_destroyed_ = owner_->GetOnDestroyed().Subscribe(
            // Linux XP2 RVA 0x23f93e0
            [this, clear = std::move(clear_modifier)](const Object&) { clear(GetInstanceId()); });
    }
}

// Linux XP2 RVA 0x2332d70
DynamicModifier::~DynamicModifier() {
    if (owner_destroyed_) owner_destroyed_();
    if (owner_changed_) owner_changed_();
    if (collection_changed_) collection_changed_();
    if (item_changed_) item_changed_();
    Deactivate();
    tracked_.clear();
    if (owner_ && id_ != 0) owner_->ClearOwner(id_);
}

// Linux XP2 RVA 0x2330410
const Object& DynamicModifier::GetOwner() const { return owner_; }
// Linux XP2 RVA 0x2330420
const Definition& DynamicModifier::GetDefinition() const { return definition_; }
// Linux XP2 RVA 0x2330430
Objects DynamicModifier::GetSubjects() const { return subjects_; }

// Linux XP2 RVA 0x2330450
Objects DynamicModifier::GetTrackedObjects() const {
    Objects out;
    for (const auto& [key, entry] : tracked_) if (!entry.ignored) out.push_back(key);
    return out;
}

// Linux XP2 RVA 0x2330560
Objects DynamicModifier::GetIgnoredObjects() const {
    Objects out;
    for (const auto& [key, entry] : tracked_) if (entry.ignored) out.push_back(entry.subject);
    return out;
}

// Linux XP2 RVA 0x2330670
bool DynamicModifier::IsActivated() const { return active_; }
// Linux XP2 RVA 0x2330680
bool DynamicModifier::WasActivated() const { return was_active_; }
// Linux XP2 RVA 0x2330690
Id DynamicModifier::GetInstanceId() const { return id_; }

// Linux XP2 RVA 0x23334f0
void DynamicModifier::SetInstanceId(Id id) {
    id_ = id;
    owner_->MarkAsOwner(id_);
}

// Linux XP2 RVA 0x2333590
bool DynamicModifier::References(const Object& object) const {
    if (!object) return false;
    return object->GetInstanceId() == owner_->GetInstanceId() || tracked_.contains(object) ||
        std::binary_search(subjects_.begin(), subjects_.end(), object, DynamicModifierComparator{});
}

// Linux XP2 RVA 0x2334200
const Set& DynamicModifier::GetOwnerRequirementSet() const { return owner_set_; }

// Linux XP2 RVA 0x2334210
Set DynamicModifier::GetTrackedObjectRequirementSet(const Object& object) const {
    const auto it = tracked_.find(object);
    return it == tracked_.end() ? nullptr : it->second.requirements;
}

// Linux XP2 RVA 0x2333b20
bool DynamicModifier::OwnerRequirementsMet() const {
    return !owner_set_ || owner_set_->IsMet() || owner_set_->IsTriggered();
}

// Linux XP2 RVA 0x23345f0
void DynamicModifier::Disable() { disabled_ = true; }

void DynamicModifier::Refresh() {
    if (effect_.before_update) effect_.before_update(GetInstanceId());
    TrackSubjectsFromCollection();
    if (effect_.after_update) effect_.after_update(GetInstanceId());
}

// Linux XP2 RVA 0x2332b90
void DynamicModifier::OnOwnerRequirementSetStateChanged() {
    if (disabled_) return;
    if (!OwnerRequirementsMet()) Deactivate();
    else if (!IsActivated()) Activate();
    else Refresh();
}

// Linux XP2 RVA 0x2332c30
void DynamicModifier::OnCollectionChanged() {
    if (disabled_ || !OwnerRequirementsMet() || !IsActivated() || definition_->IsRunOnce()) return;
    Refresh();
}

// Linux XP2 RVA 0x2332cc0
void DynamicModifier::OnCollectionItemAddedOrRemoved(const Object& object, bool added) {
    if (disabled_ || !IsActivated() || !OwnerRequirementsMet()) return;
    const auto id = GetInstanceId();
    if (effect_.before_update) effect_.before_update(id);
    if (added) AddTrackedSubject(object);
    else RemoveTrackedSubject(object);
    if (effect_.after_update) effect_.after_update(id);
}

TrackedSubject& DynamicModifier::Track(const Object& object, bool ignore) {
    auto [it, inserted] = tracked_.try_emplace(object, this, object);
    if (inserted) it->second.ignored = ignore;
    return it->second;
}

// Linux XP2 RVA 0x2333b50
void DynamicModifier::Activate() {
    if (disabled_ || active_ || !OwnerRequirementsMet()) return;
    active_ = true;
    if (effect_.activate) effect_.activate(GetInstanceId());
    if (!was_active_ && definition_->IsNewOnly()) {
        if (collection_) {
            Objects items;
            if (collection_->Items(items)) {
                for (const auto& item : items) if (item) Track(item, true);
            }
        } else {
            Track(owner_, true);
        }
    }
    Refresh();
    was_active_ = true;
}

void DynamicModifier::DrainSubjects() {
    auto snapshot = std::exchange(subjects_, {});
    for (const auto& object : snapshot) if (object) RemoveEffect(object);
}

// Linux XP2 RVA 0x23332b0
void DynamicModifier::Deactivate() {
    if (disabled_ || !active_) return;
    active_ = false;
    const bool permanent = definition_->IsPermanent();
    std::erase_if(tracked_, [permanent](const auto& pair) {
        const auto& entry = pair.second;
        return !entry.ignored && !(permanent && entry.applied);
    });
    if (!permanent) DrainSubjects();
    if (effect_.deactivate) effect_.deactivate(GetInstanceId());
}

// Linux XP2 RVA 0x2333f20
void DynamicModifier::TrackSubjectsFromCollection() {
    if (!collection_) {
        UpdateTrackedSubjects({owner_});
        return;
    }
    if (collection_->IsStreamingCollection() || pending_++ != 0) return;
    do {
        Objects items;
        if (collection_->Items(items)) {
            std::sort(items.begin(), items.end(), DynamicModifierComparator{});
            UpdateTrackedSubjects(items);
        }
    } while (--pending_ > 0);
}

// Linux XP2 RVA 0x2333df0
void DynamicModifier::UpdateTrackedSubjects(const Objects& items) {
    const bool permanent = definition_->IsPermanent();
    for (auto it = tracked_.begin(); it != tracked_.end();) {
        auto& entry = it->second;
        if (entry.ignored || (permanent && entry.applied) ||
            std::binary_search(items.begin(), items.end(), it->first, DynamicModifierComparator{})) {
            ++it;
        } else {
            RemoveEffects(entry);
            it = tracked_.erase(it);
        }
    }
    for (const auto& item : items) AddTrackedSubject(item);
}

// Linux XP2 RVA 0x2334d40
void DynamicModifier::AddTrackedSubject(const Object& object) {
    auto& entry = Track(object, false);
    const auto& name = definition_->GetSubjectRequirementSetId();
    if (!entry.ignored && !entry.requirements && !name.empty()) {
        if (resolve_) entry.requirements = resolve_(owner_->GetPrimaryObject(), object, name);
        if (entry.requirements) {
            entry.changed = entry.requirements->GetOnStateChanged().Subscribe(
                [this](const auto* source, auto, auto) { OnSubjectRequirementSetStateChanged(source); });
        } else {
            entry.ignored = true;
        }
    }
    CheckApplyEffects(entry);
}

// Linux XP2 RVA 0x2334f70
void DynamicModifier::OnSubjectRequirementSetStateChanged(const requirements::SimpleRequirementSet* source) {
    if (!source) return;
    const auto& subject = source->GetSubject();
    const auto it = std::find_if(tracked_.begin(), tracked_.end(), [&](const auto& pair) {
        return pair.first == subject;
    });
    if (it != tracked_.end()) CheckApplyEffects(it->second);
}

// Linux XP2 RVA 0x2334fb0
void DynamicModifier::RemoveTrackedSubject(const Object& object) {
    const auto it = tracked_.find(object);
    if (it != tracked_.end()) {
        RemoveEffects(it->second);
        tracked_.erase(it);
    }
}

// Linux XP2 RVA 0x2334610
void DynamicModifier::ObjectDestroyed(const Object& object) {
    if (!object) return;
    const auto it = tracked_.find(object);
    if (it != tracked_.end()) {
        if (!disabled_ && active_ && !object->temporary) RemoveEffects(it->second);
        tracked_.erase(it);
    }
    const auto [first, last] = std::equal_range(
        subjects_.begin(), subjects_.end(), object, DynamicModifierComparator{});
    if (first != last) subjects_.erase(first);
}

// Linux XP2 RVA 0x2334a90
bool DynamicModifier::CheckApplyEffects(TrackedSubject& entry) {
    if (disabled_ || !active_ || entry.ignored) return false;
    const bool owner_trigger = owner_set_ && owner_set_->IsTriggered();
    const bool met = !entry.requirements || entry.requirements->IsMet();
    const bool subject_trigger = entry.requirements && entry.requirements->IsTriggered();
    if (!met && !subject_trigger) {
        if (entry.requirements->GetState() == requirements::NeverMet) {
            if (auto unsubscribe = std::exchange(entry.changed, {})) unsubscribe();
            entry.requirements.reset();
            entry.ignored = true;
        }
        RemoveEffects(entry);
        return false;
    }
    if (entry.applied && !owner_trigger && !subject_trigger) return false;
    const auto [first, last] = std::equal_range(
        subjects_.begin(), subjects_.end(), entry.subject, DynamicModifierComparator{});
    if (first == last) subjects_.insert(first, entry.subject);
    if (!definition_->IsRepeatable()) entry.applied = true;
    ApplyEffect(entry.subject);
    return true;
}

// Linux XP2 RVA 0x23348b0
void DynamicModifier::ApplyEffect(const Object& subject) {
    const auto& name = GetDefinition()->GetId();
    subject->MarkAsAffected(name, GetInstanceId());
    if (disabled_) return;
    const auto limit = definition_->GetSubjectStackLimit();
    if (limit && ModifierSystem::GetModifierAffectedByCount(name, subject) > limit) return;
    effect_.apply(subject, GetInstanceId());
}

// Linux XP2 RVA 0x2334060
void DynamicModifier::RemoveEffect(const Object& subject) {
    subject->ClearAffected(GetInstanceId());
    const auto limit = definition_->GetSubjectStackLimit();
    if (limit && ModifierSystem::GetModifierAffectedByCount(definition_->GetId(), subject) >= limit) return;
    effect_.remove(subject, GetInstanceId());
}

// Linux XP2 RVA 0x2334770
void DynamicModifier::RemoveEffects(TrackedSubject& entry) {
    if (disabled_ || definition_->IsPermanent() || !entry.subject || !entry.applied) return;
    entry.applied = false;
    const auto [first, last] = std::equal_range(
        subjects_.begin(), subjects_.end(), entry.subject, DynamicModifierComparator{});
    if (first != last) subjects_.erase(first);
    RemoveEffect(entry.subject);
}

// Linux XP2 RVA 0x2334c00
void DynamicModifier::RemoveAllEffects() {
    if (disabled_ || definition_->IsPermanent()) return;
    auto snapshot = std::exchange(subjects_, {});
    for (auto& [_, entry] : tracked_) entry.applied = false;
    for (const auto& object : snapshot) if (object) RemoveEffect(object);
}

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::ArgumentDefinition
// XP2 pending 0x2439be0
c6::modifiers::ArgumentDefinition::~ArgumentDefinition() {
    throw "TODO: reconstruct 0x2439be0";
}
// XP2 pending 0x24404b0
c6::modifiers::ArgumentDefinition::ArgumentDefinition(GameEffects::ArgumentDefinition &&) {
    throw "TODO: reconstruct 0x24404b0";
}
// XP2 pending 0x2442100
c6::modifiers::ArgumentDefinition::ArgumentDefinition(const GameEffects::ArgumentDefinition &) {
    throw "TODO: reconstruct 0x2442100";
}
// XP2 pending 0x2456060
GameEffects::ArgumentDefinition & c6::modifiers::ArgumentDefinition::operator=(GameEffects::ArgumentDefinition &&) {
    throw "TODO: reconstruct 0x2456060";
}
// XP2 pending 0x24d0f70
GameEffects::ArgumentDefinition & c6::modifiers::ArgumentDefinition::operator=(const GameEffects::ArgumentDefinition &) {
    throw "TODO: reconstruct 0x24d0f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::AttachModifierResult
// XP2 pending 0x241bd50
c6::modifiers::AttachModifierResult::~AttachModifierResult() {
    throw "TODO: reconstruct 0x241bd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::Owner
// XP2 pending 0x24309c0
c6::modifiers::Owner::~Owner() {
    throw "TODO: reconstruct 0x24309c0";
}
// XP2 pending 0x243e8c0
c6::modifiers::Owner::Owner() {
    throw "TODO: reconstruct 0x243e8c0";
}
// XP2 pending 0x2326fa0
const char * c6::modifiers::Owner::GetTypeName() {
    throw "TODO: reconstruct 0x2326fa0";
}
// XP2 pending 0x2326fb0
void c6::modifiers::Owner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2326fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::SimpleCollection
// XP2 pending 0x24309e0
c6::modifiers::SimpleCollection::~SimpleCollection() {
    throw "TODO: reconstruct 0x24309e0";
}
// XP2 pending 0x2430a20
c6::modifiers::SimpleCollection::~SimpleCollection() {
    throw "TODO: reconstruct 0x2430a20";
}
// XP2 pending 0x2327210
void c6::modifiers::SimpleCollection::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x2327210";
}
// XP2 pending 0x2327220
bool c6::modifiers::SimpleCollection::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x2327220";
}
// XP2 pending 0x2327230
bool c6::modifiers::SimpleCollection::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x2327230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::DynamicModifierFactory
// XP2 pending 0x2430a70
c6::modifiers::DynamicModifierFactory::~DynamicModifierFactory() {
    throw "TODO: reconstruct 0x2430a70";
}
// XP2 pending 0x23280c0
bool c6::modifiers::DynamicModifierFactory::ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const {
    throw "TODO: reconstruct 0x23280c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >
// XP2 pending 0x241b8a0
GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::FactoryRepository() {
    throw "TODO: reconstruct 0x241b8a0";
}
// XP2 pending 0x241b8b0
GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::~FactoryRepository() {
    throw "TODO: reconstruct 0x241b8b0";
}
// XP2 pending 0x24399c0
std::__1::shared_ptr<GameEffects::IModifierFactory> GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::Find(unsigned int typeId) const {
    throw "TODO: reconstruct 0x24399c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ModifierLibrary
// XP2 pending 0x232ec40
c6::modifiers::ModifierLibrary::ModifierLibrary(GameEffects::Instance & gameEffects) {
    throw "TODO: reconstruct 0x232ec40";
}
// XP2 pending 0x232ec60
c6::modifiers::ModifierLibrary::~ModifierLibrary() {
    throw "TODO: reconstruct 0x232ec60";
}
// XP2 pending 0x232ec80
c6::modifiers::ModifierLibrary::~ModifierLibrary() {
    throw "TODO: reconstruct 0x232ec80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ModifierSystem
// XP2 pending 0x232f040
c6::modifiers::ModifierSystem::~ModifierSystem() {
    throw "TODO: reconstruct 0x232f040";
}
// XP2 pending 0x232fa90
GameEffects::AttachModifierResult c6::modifiers::ModifierSystem::AttachModifierWithState(const GameEffects::ModifierObjectReference & owner, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReferenceList subjects, GameEffects::ModifierObjectReferenceList trackedObjects, GameEffects::ModifierObjectReferenceList ignoredObjects, bool bActivate, bool bWasActivated, int instanceId) {
    throw "TODO: reconstruct 0x232fa90";
}
// XP2 pending 0x232ffd0
FAutoArchive * c6::modifiers::ModifierSystem::CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    throw "TODO: reconstruct 0x232ffd0";
}
// XP2 pending 0x23306a0
bool c6::modifiers::ModifierSystem::DestroyDynamicModifier(FAutoArchiveHeader & destroyArchive) {
    throw "TODO: reconstruct 0x23306a0";
}
// XP2 pending 0x23307d0
void c6::modifiers::ModifierSystem::DynamicModifierDesynced(FAutoVariableBase * desyncedVariable) {
    throw "TODO: reconstruct 0x23307d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifier
// XP2 pending 0x2331920
c6::modifiers::DynamicModifier::DynamicModifier(GameEffects::Instance & gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t dummy) {
    throw "TODO: reconstruct 0x2331920";
}
// XP2 pending 0x23334d0
c6::modifiers::DynamicModifier::~DynamicModifier() {
    throw "TODO: reconstruct 0x23334d0";
}
// XP2 pending 0x2333620
bool c6::modifiers::DynamicModifier::LoadState(GameEffects::ModifierObjectReferenceList subjects, GameEffects::ModifierObjectReferenceList trackedObjects, GameEffects::ModifierObjectReferenceList ignoredObjects, bool activated, bool wasActivated) {
    throw "TODO: reconstruct 0x2333620";
}
// XP2 pending 0x2333060
const std::__1::string & c6::modifiers::DynamicModifier::ToString() const {
    throw "TODO: reconstruct 0x2333060";
}
// XP2 pending 0x2334270
void c6::modifiers::DynamicModifier::PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2334270";
}
// XP2 pending 0x23343d0
bool c6::modifiers::DynamicModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x23343d0";
}
// XP2 pending 0x23344e0
bool c6::modifiers::DynamicModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, std::__1::string & value) const {
    throw "TODO: reconstruct 0x23344e0";
}
// XP2 pending 0x241bd40
FAutoArchive & c6::modifiers::DynamicModifier::GetAutoArchive() {
    throw "TODO: reconstruct 0x241bd40";
}
// XP2 pending 0x2331da0
void c6::modifiers::DynamicModifier::SubscribeToDesyncCallbacks() {
    throw "TODO: reconstruct 0x2331da0";
}
// XP2 pending 0x2333610
void c6::modifiers::DynamicModifier::CheckIntegrity() const {
    throw "TODO: reconstruct 0x2333610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifierComparator
// XP2 pending 0x23318c0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    throw "TODO: reconstruct 0x23318c0";
}
// XP2 pending 0x23318d0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    throw "TODO: reconstruct 0x23318d0";
}
// XP2 pending 0x23318e0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const {
    throw "TODO: reconstruct 0x23318e0";
}
// XP2 pending 0x23318f0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const {
    throw "TODO: reconstruct 0x23318f0";
}
// XP2 pending 0x2331900
bool c6::modifiers::DynamicModifierComparator::operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const {
    throw "TODO: reconstruct 0x2331900";
}
// XP2 pending 0x2331910
bool c6::modifiers::DynamicModifierComparator::operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const {
    throw "TODO: reconstruct 0x2331910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::TrackedSubject
// XP2 pending 0x23316e0
c6::modifiers::TrackedSubject::TrackedSubject(GameEffects::Modifiers::TrackedSubject && rhs) {
    throw "TODO: reconstruct 0x23316e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject
// XP2 pending 0x23357f0
c6::modifiers::ModifierObject::ModifierObject() {
    throw "TODO: reconstruct 0x23357f0";
}
// XP2 pending 0x23358c0
c6::modifiers::ModifierObject::~ModifierObject() {
    throw "TODO: reconstruct 0x23358c0";
}
// XP2 pending 0x2335910
c6::modifiers::ModifierObject::~ModifierObject() {
    throw "TODO: reconstruct 0x2335910";
}
// XP2 pending 0x2335960
bool c6::modifiers::ModifierObject::Equals(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x2335960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject::LookupKeyHasher
// XP2 pending 0x2336110
size_t GameEffects::Objects::ModifierObject::LookupKeyHasher::operator()(const GameEffects::Objects::ModifierObject::LookupKey & k) const {
    throw "TODO: reconstruct 0x2336110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleModifierDefinition
// XP2 pending 0x2430c20
c6::modifiers::SimpleModifierDefinition::~SimpleModifierDefinition() {
    throw "TODO: reconstruct 0x2430c20";
}
// XP2 pending 0x2430c60
c6::modifiers::SimpleModifierDefinition::~SimpleModifierDefinition() {
    throw "TODO: reconstruct 0x2430c60";
}
#endif // XP2 scaffold
