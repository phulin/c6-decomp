#include "c6/modifiers/modifiers.hpp"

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

// Linux XP2 RVA 0x23316e0
TrackedSubject::TrackedSubject(TrackedSubject&& other) noexcept
    : subject(std::move(other.subject)), destroyed(std::exchange(other.destroyed, {})),
      requirements(std::move(other.requirements)), changed(std::exchange(other.changed, {})),
      applied(other.applied), ignored(other.ignored) {}

// Linux XP2 RVA 0x2331da0
void DynamicModifier::SubscribeToDesyncCallbacks(DesyncHandler handler) {
    desync_.fill(handler);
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

// Linux XP2 RVA 0x2333620
bool DynamicModifier::LoadState(Objects subjects, Objects tracked, const Objects& ignored,
                                bool active, bool was_active) {
    const DynamicModifierComparator less;
    for (auto* list : {&subjects, &tracked}) {
        std::erase(*list, Object{});
        std::sort(list->begin(), list->end(), less);
    }
    for (const auto& object : ignored) if (object) Track(object, true);
    for (const auto& subject : subjects) {
        subject->MarkAsAffected(definition_->GetId(), GetInstanceId());
        auto [it, inserted] = tracked_.try_emplace(subject, this, subject);
        if (inserted) it->second.applied = !definition_->IsRepeatable();
        auto [first, last] = std::equal_range(tracked.begin(), tracked.end(), subject, less);
        if (first == last) tracked.insert(first, subject);
    }
    subjects_ = std::move(subjects);
    active_ = active;
    was_active_ = was_active;
    if (active_ != OwnerRequirementsMet()) {
        if (active_) Deactivate();
        else Activate();
    } else if (active_) {
        if (effect_.before_update) effect_.before_update(GetInstanceId());
        UpdateTrackedSubjects(tracked);
        if (active_ && !definition_->IsRunOnce()) TrackSubjectsFromCollection();
        if (effect_.after_update) effect_.after_update(GetInstanceId());
    }
    return true;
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
