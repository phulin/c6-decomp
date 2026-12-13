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
bool SimpleModifierDefinition::IsRepeatable() const { return repeatable; }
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
    const auto [first, last] = std::ranges::equal_range(
        affected_, name, {}, &std::pair<std::string, Id>::first);
    if (std::none_of(first, last, [id](const auto& item) { return item.second == id; }))
        affected_.emplace(first, name, id);
}

// Linux XP2 RVA 0x2335ac0
void ModifierObject::ClearAffected(Id id) {
    std::erase_if(affected_, [id](const auto& item) { return item.second == id; });
}

// Linux XP2 RVA 0x2335c10
void ModifierObject::GetModifiersAffecting(const std::string& name, std::vector<Id>& out) const {
    const auto matches = std::ranges::equal_range(
        affected_, name, {}, &std::pair<std::string, Id>::first);
    out.reserve(matches.size());
    for (const auto& item : matches) out.push_back(item.second);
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

// Local bindings for an initialized dynamic modifier and its notification handles.
TrackedSubject::~TrackedSubject() {
    if (changed) changed();
    if (destroyed) destroyed();
}

DynamicModifier::DynamicModifier(Object owner, Definition definition, Effect effect, Set owner_set,
                                 Resolve resolve, std::shared_ptr<Collection> collection)
    : owner_(std::move(owner)), definition_(std::move(definition)), effect_(std::move(effect)),
      owner_set_(std::move(owner_set)), resolve_(std::move(resolve)), collection_(std::move(collection)) {
    if (owner_set_) owner_changed_ = owner_set_->Subscribe(
        [this](const auto*) { OnOwnerRequirementSetStateChanged(); });
}

DynamicModifier::~DynamicModifier() {
    if (owner_changed_) owner_changed_();
    owner_->ClearOwner(id_);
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
    auto [it, inserted] = tracked_.try_emplace(object, object);
    auto& entry = it->second;
    if (inserted) {
        entry.ignored = ignore;
        if (object && object->on_destroyed) {
            entry.destroyed = object->on_destroyed([this, weak = std::weak_ptr(object)] {
                ObjectDestroyed(weak.lock());
            });
        }
    }
    return entry;
}

// Linux XP2 RVA 0x2333b50
void DynamicModifier::Activate() {
    if (disabled_ || active_ || !OwnerRequirementsMet()) return;
    active_ = true;
    if (effect_.activate) effect_.activate(GetInstanceId());
    if (!was_active_ && definition_->IsNewOnly()) {
        if (collection_) {
            Objects items;
            if (collection_->items(items)) {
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
    if (collection_->streaming || pending_++ != 0) return;
    do {
        Objects items;
        if (collection_->items(items)) {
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
