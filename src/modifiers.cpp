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


#if 0 // XP2 scaffold
// GameEffects::AttachModifierResult
// XP2 pending 0x241bd50
c6::modifiers::AttachModifierResult::~AttachModifierResult() {
    /* XP2 assembly
    0x241bd50: add    rdi,0x8
    0x241bd54: jmp    1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x241bd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::Owner
// XP2 pending 0x24309c0
c6::modifiers::Owner::~Owner() {
    /* XP2 assembly
    0x24309c0: push   rbx
    0x24309c1: mov    rbx,rdi
    0x24309c4: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24309c9: mov    rdi,rbx
    0x24309cc: pop    rbx
    0x24309cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24309c0";
}
// XP2 pending 0x243e8c0
c6::modifiers::Owner::Owner() {
    /* XP2 assembly
    0x243e8c0: push   rbx
    0x243e8c1: mov    rbx,rdi
    0x243e8c4: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x243e8c9: mov    rax,QWORD PTR [rip+0x16ccd08]        # 3b0b5d8 <vtable for GameEffects::Collections::Owner+0xd3018>
    0x243e8d0: add    rax,0x10
    0x243e8d4: mov    QWORD PTR [rbx],rax
    0x243e8d7: pop    rbx
    0x243e8d8: ret
    */
    throw "TODO: reconstruct 0x243e8c0";
}
// XP2 pending 0x2326fa0
const char * c6::modifiers::Owner::GetTypeName() {
    /* XP2 assembly
    0x2326fa0: lea    rax,[rip+0xaecdaa]        # 2e13d51 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22a1>
    0x2326fa7: ret
    */
    throw "TODO: reconstruct 0x2326fa0";
}
// XP2 pending 0x2326fb0
void c6::modifiers::Owner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2326fb0: ret
    */
    throw "TODO: reconstruct 0x2326fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::SimpleCollection
// XP2 pending 0x24309e0
c6::modifiers::SimpleCollection::~SimpleCollection() {
    /* XP2 assembly
    0x24309e0: push   rbx
    0x24309e1: mov    rbx,rdi
    0x24309e4: mov    rax,QWORD PTR [rip+0x16e18b5]        # 3b122a0 <vtable for GameEffects::Collections::SimpleCollection+0xe9d88>
    0x24309eb: add    rax,0x10
    0x24309ef: mov    QWORD PTR [rbx],rax
    0x24309f2: lea    rdi,[rbx+0x40]
    0x24309f6: call   1f4a410 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x24309fb: lea    rdi,[rbx+0x28]
    0x24309ff: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2430a04: lea    rdi,[rbx+0x18]
    0x2430a08: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2430a0d: mov    rdi,rbx
    0x2430a10: pop    rbx
    0x2430a11: jmp    1f7d710 <GameEffects::IModifierCollection::~IModifierCollection()@plt>
    */
    throw "TODO: reconstruct 0x24309e0";
}
// XP2 pending 0x2430a20
c6::modifiers::SimpleCollection::~SimpleCollection() {
    /* XP2 assembly
    0x2430a20: ud2
    */
    throw "TODO: reconstruct 0x2430a20";
}
// XP2 pending 0x2327210
void c6::modifiers::SimpleCollection::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2327210: ret
    */
    throw "TODO: reconstruct 0x2327210";
}
// XP2 pending 0x2327220
bool c6::modifiers::SimpleCollection::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2327220: xor    eax,eax
    0x2327222: ret
    */
    throw "TODO: reconstruct 0x2327220";
}
// XP2 pending 0x2327230
bool c6::modifiers::SimpleCollection::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x2327230: xor    eax,eax
    0x2327232: ret
    */
    throw "TODO: reconstruct 0x2327230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::DynamicModifierFactory
// XP2 pending 0x2430a70
c6::modifiers::DynamicModifierFactory::~DynamicModifierFactory() {
    /* XP2 assembly
    0x2430a70: push   rbx
    0x2430a71: mov    rbx,rdi
    0x2430a74: call   1f81bd0 <GameEffects::IModifierFactory::~IModifierFactory()@plt>
    0x2430a79: mov    rdi,rbx
    0x2430a7c: pop    rbx
    0x2430a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430a70";
}
// XP2 pending 0x23280c0
bool c6::modifiers::DynamicModifierFactory::ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const {
    /* XP2 assembly
    0x23280c0: push   rbp
    0x23280c1: push   r15
    0x23280c3: push   r14
    0x23280c5: push   r13
    0x23280c7: push   r12
    0x23280c9: push   rbx
    0x23280ca: sub    rsp,0xc8
    0x23280d1: mov    rbx,rsi
    0x23280d4: mov    rbp,rdi
    0x23280d7: cmp    QWORD PTR [rbp+0x18],0x0
    0x23280dc: je     2328202
    0x23280e2: lea    r14,[rsp+0x20]
    0x23280e7: mov    rdi,r14
    0x23280ea: call   1e11e60 <GameEffects::TypeInfo::TypeInfo()@plt>
    0x23280ef: mov    rdi,QWORD PTR [rbp+0x18]
    0x23280f3: mov    rax,QWORD PTR [rdi]
    0x23280f6: mov    rsi,r14
    0x23280f9: call   QWORD PTR [rax+0x20]
    0x23280fc: mov    rdi,QWORD PTR [rbx]
    0x23280ff: mov    rax,QWORD PTR [rdi]
    0x2328102: call   QWORD PTR [rax+0x58]
    0x2328105: mov    r13,rax
    0x2328108: lea    rdi,[rsp+0x20]
    0x232810d: call   1f80930 <GameEffects::TypeInfo::GetArguments() const@plt>
    0x2328112: mov    rbx,QWORD PTR [rax]
    0x2328115: mov    r14,QWORD PTR [rax+0x8]
    0x2328119: cmp    rbx,r14
    0x232811c: je     2328206
    0x2328122: mov    rax,r13
    0x2328125: add    rax,0x10
    0x2328129: mov    QWORD PTR [rsp+0x18],rax
    0x232812e: mov    DWORD PTR [rsp+0x4],0x0
    0x2328136: lea    r12,[rsp+0x10]
    0x232813b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2328140: mov    rdi,rbx
    0x2328143: call   1e590c0 <GameEffects::TypeInfoArgument::HasDefaultValue() const@plt>
    0x2328148: test   al,al
    0x232814a: je     23281f0
    0x2328150: mov    rax,r13
    0x2328153: mov    r13,QWORD PTR [rax]
    0x2328156: mov    r15,rax
    0x2328159: mov    rbp,QWORD PTR [rax+0x8]
    0x232815d: mov    QWORD PTR [rsp+0x10],rbx
    0x2328162: cmp    r13,rbp
    0x2328165: je     2328188
    0x2328167: nop    WORD PTR [rax+rax*1+0x0]
    0x2328170: mov    rdi,r12
    0x2328173: mov    rsi,r13
    0x2328176: call   23f9180 <GameEffects::Factories::DynamicModifierFactory::ExtendArguments(std::__1::shared_ptr<GameEffects::IModifierDefinition>&) const::$_2::operator()(GameEffects::ArgumentDefinition const&) const>
    0x232817b: test   al,al
    0x232817d: jne    2328188
    0x232817f: add    r13,0x78
    0x2328183: cmp    rbp,r13
    0x2328186: jne    2328170
    0x2328188: mov    rax,r15
    0x232818b: mov    r15,QWORD PTR [rax+0x8]
    0x232818f: cmp    r13,r15
    0x2328192: mov    r13,rax
    0x2328195: jne    23281f0
    0x2328197: mov    rdi,rbx
    0x232819a: call   1f00e20 <GameEffects::TypeInfoArgument::GetName() const@plt>
    0x232819f: mov    QWORD PTR [rsp+0x10],rax
    0x23281a4: mov    rdi,rbx
    0x23281a7: call   1f8d010 <GameEffects::TypeInfoArgument::GetDefaultValue() const@plt>
    0x23281ac: mov    QWORD PTR [rsp+0x8],rax
    0x23281b1: cmp    r15,QWORD PTR [r13+0x10]
    0x23281b5: jae    23281d3
    0x23281b7: mov    rdi,QWORD PTR [rsp+0x18]
    0x23281bc: mov    rsi,r15
    0x23281bf: mov    rdx,r12
    0x23281c2: lea    rcx,[rsp+0x8]
    0x23281c7: call   1e77cb0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const*, char const*>(GameEffects::ArgumentDefinition*, char const*&&, char const*&&)@plt>
    0x23281cc: add    QWORD PTR [r13+0x8],0x78
    0x23281d1: jmp    23281e3
    0x23281d3: mov    rdi,r13
    0x23281d6: mov    rsi,r12
    0x23281d9: lea    rdx,[rsp+0x8]
    0x23281de: call   1ebb860 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<char const*, char const*>(char const*&&, char const*&&)@plt>
    0x23281e3: mov    al,0x1
    0x23281e5: mov    DWORD PTR [rsp+0x4],eax
    0x23281e9: nop    DWORD PTR [rax+0x0]
    0x23281f0: add    rbx,0xd0
    0x23281f7: cmp    rbx,r14
    0x23281fa: jne    2328140
    0x2328200: jmp    232820e
    0x2328202: xor    eax,eax
    0x2328204: jmp    232821c
    0x2328206: mov    DWORD PTR [rsp+0x4],0x0
    0x232820e: lea    rdi,[rsp+0x20]
    0x2328213: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2328218: mov    eax,DWORD PTR [rsp+0x4]
    0x232821c: and    al,0x1
    0x232821e: add    rsp,0xc8
    0x2328225: pop    rbx
    0x2328226: pop    r12
    0x2328228: pop    r13
    0x232822a: pop    r14
    0x232822c: pop    r15
    0x232822e: pop    rbp
    0x232822f: ret
    0x2328230: jmp    2328234
    0x2328232: jmp    2328234
    0x2328234: mov    rbx,rax
    0x2328237: lea    rdi,[rsp+0x20]
    0x232823c: call   1f58080 <GameEffects::TypeInfo::~TypeInfo()@plt>
    0x2328241: mov    rdi,rbx
    0x2328244: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23280c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >
// XP2 pending 0x241b8a0
GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::FactoryRepository() {
    /* XP2 assembly
    0x241b8a0: jmp    1e83c00 <std::MSVC2012::unordered_map<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > > >::unordered_map()@plt>
    */
    throw "TODO: reconstruct 0x241b8a0";
}
// XP2 pending 0x241b8b0
GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::~FactoryRepository() {
    /* XP2 assembly
    0x241b8b0: jmp    1e0c170 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > >, false> >::~_Hash()@plt>
    */
    throw "TODO: reconstruct 0x241b8b0";
}
// XP2 pending 0x24399c0
std::__1::shared_ptr<GameEffects::IModifierFactory> GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::Find(unsigned int typeId) const {
    /* XP2 assembly
    0x24399c0: push   r15
    0x24399c2: push   r14
    0x24399c4: push   rbx
    0x24399c5: sub    rsp,0x10
    0x24399c9: mov    r15,rsi
    0x24399cc: mov    r14,rdi
    0x24399cf: mov    DWORD PTR [rsp+0xc],edx
    0x24399d3: lea    rsi,[rsp+0xc]
    0x24399d8: mov    rdi,r15
    0x24399db: call   1e12650 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > >, false> >::find(unsigned int const&) const@plt>
    0x24399e0: mov    rbx,rax
    0x24399e3: mov    rdi,r15
    0x24399e6: call   1f88610 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > >, false> >::end() const@plt>
    0x24399eb: cmp    rbx,rax
    0x24399ee: je     2439a0f
    0x24399f0: mov    rax,QWORD PTR [rbx+0x18]
    0x24399f4: mov    QWORD PTR [r14],rax
    0x24399f7: mov    rax,QWORD PTR [rbx+0x20]
    0x24399fb: mov    QWORD PTR [r14+0x8],rax
    0x24399ff: test   rax,rax
    0x2439a02: je     2439a16
    0x2439a04: lock add QWORD PTR [rax+0x8],0x1
    0x2439a0d: jmp    2439a16
    0x2439a0f: xorps  xmm0,xmm0
    0x2439a12: movups XMMWORD PTR [r14],xmm0
    0x2439a16: mov    rax,r14
    0x2439a19: add    rsp,0x10
    0x2439a1d: pop    rbx
    0x2439a1e: pop    r14
    0x2439a20: pop    r15
    0x2439a22: ret
    */
    throw "TODO: reconstruct 0x24399c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ModifierLibrary
// XP2 pending 0x232ec40
c6::modifiers::ModifierLibrary::ModifierLibrary(GameEffects::Instance & gameEffects) {
    /* XP2 assembly
    0x232ec40: mov    rax,QWORD PTR [rip+0x17e8ce9]        # 3b17930 <vtable for GameEffects::ModifierLibrary+0xef340>
    0x232ec47: add    rax,0x10
    0x232ec4b: mov    QWORD PTR [rdi],rax
    0x232ec4e: mov    QWORD PTR [rdi+0x8],rsi
    0x232ec52: add    rdi,0x10
    0x232ec56: jmp    1e8bb70 <GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::FactoryRepository()@plt>
    */
    throw "TODO: reconstruct 0x232ec40";
}
// XP2 pending 0x232ec60
c6::modifiers::ModifierLibrary::~ModifierLibrary() {
    /* XP2 assembly
    0x232ec60: mov    rax,QWORD PTR [rip+0x17e8cc9]        # 3b17930 <vtable for GameEffects::ModifierLibrary+0xef340>
    0x232ec67: add    rax,0x10
    0x232ec6b: mov    QWORD PTR [rdi],rax
    0x232ec6e: add    rdi,0x10
    0x232ec72: jmp    1ed9150 <GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::~FactoryRepository()@plt>
    */
    throw "TODO: reconstruct 0x232ec60";
}
// XP2 pending 0x232ec80
c6::modifiers::ModifierLibrary::~ModifierLibrary() {
    /* XP2 assembly
    0x232ec80: push   rbx
    0x232ec81: mov    rbx,rdi
    0x232ec84: call   1e03280 <GameEffects::ModifierLibrary::~ModifierLibrary()@plt>
    0x232ec89: mov    rdi,rbx
    0x232ec8c: pop    rbx
    0x232ec8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x232ec80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ModifierSystem
// XP2 pending 0x232f040
c6::modifiers::ModifierSystem::~ModifierSystem() {
    /* XP2 assembly
    0x232f040: push   rbx
    0x232f041: mov    rbx,rdi
    0x232f044: sub    rdi,0xffffffffffffff80
    0x232f048: call   1e22880 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::shared_ptr<GameEffects::IModifierDefinition> > >, false> >::~_Hash()@plt>
    0x232f04d: lea    rdi,[rbx+0x68]
    0x232f051: call   1f780a0 <std::__1::map<int, std::__1::shared_ptr<GameEffects::IModifier>, std::__1::less<int>, std::__1::allocator<std::__1::pair<int const, std::__1::shared_ptr<GameEffects::IModifier> > > >::~map()@plt>
    0x232f056: add    rbx,0x8
    0x232f05a: mov    rdi,rbx
    0x232f05d: pop    rbx
    0x232f05e: jmp    1e03280 <GameEffects::ModifierLibrary::~ModifierLibrary()@plt>
    */
    throw "TODO: reconstruct 0x232f040";
}
// XP2 pending 0x232ffd0
FAutoArchive * c6::modifiers::ModifierSystem::CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x232ffd0: push   rbp
    0x232ffd1: push   r15
    0x232ffd3: push   r14
    0x232ffd5: push   r13
    0x232ffd7: push   r12
    0x232ffd9: push   rbx
    0x232ffda: sub    rsp,0x4e8
    0x232ffe1: mov    rbx,rsi
    0x232ffe4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x232ffe9: mov    rdi,rax
    0x232ffec: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x232fff1: lea    rbp,[rsp+0x1b8]
    0x232fff9: mov    rdi,rbp
    0x232fffc: mov    rsi,rax
    0x232ffff: call   1f0e7c0 <GameEffects::Modifiers::DynamicModifier::DynamicModifier(GameEffects::Instance&, GameEffects::Modifiers::DynamicModifierDummy_t)@plt>
    0x2330004: mov    rdi,rbp
    0x2330007: call   1e03400 <GameEffects::Modifiers::DynamicModifier::GetAutoArchive()@plt>
    0x233000c: mov    rdi,rax
    0x233000f: mov    rsi,rbx
    0x2330012: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x2330017: lea    rdi,[rsp+0x1b8]
    0x233001f: call   1e03400 <GameEffects::Modifiers::DynamicModifier::GetAutoArchive()@plt>
    0x2330024: mov    esi,0xffffffff
    0x2330029: mov    rdi,rax
    0x233002c: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2330031: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330036: mov    rdi,rax
    0x2330039: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x233003e: mov    rdi,rax
    0x2330041: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330046: mov    r14,rax
    0x2330049: lea    rbx,[rsp+0x1b8]
    0x2330051: mov    rdi,rbx
    0x2330054: call   1eb4c90 <GameEffects::Modifiers::DynamicModifier::GetOwner() const@plt>
    0x2330059: mov    r15,rax
    0x233005c: mov    rdi,rbx
    0x233005f: call   1e60910 <GameEffects::Modifiers::DynamicModifier::GetDefinition() const@plt>
    0x2330064: mov    rcx,QWORD PTR [rax]
    0x2330067: mov    QWORD PTR [rsp+0x28],rcx
    0x233006c: mov    rax,QWORD PTR [rax+0x8]
    0x2330070: mov    QWORD PTR [rsp+0x30],rax
    0x2330075: test   rax,rax
    0x2330078: je     2330083
    0x233007a: lock add QWORD PTR [rax+0x8],0x1
    0x2330083: lea    rdi,[rsp+0x70]
    0x2330088: lea    rsi,[rsp+0x1b8]
    0x2330090: call   1f24c80 <GameEffects::Modifiers::DynamicModifier::GetSubjects() const@plt>
    0x2330095: lea    rdi,[rsp+0x58]
    0x233009a: lea    rsi,[rsp+0x1b8]
    0x23300a2: call   1e39ce0 <GameEffects::Modifiers::DynamicModifier::GetTrackedObjects() const@plt>
    0x23300a7: lea    r12,[rsp+0x88]
    0x23300af: lea    rsi,[rsp+0x1b8]
    0x23300b7: mov    rdi,r12
    0x23300ba: call   1e40af0 <GameEffects::Modifiers::DynamicModifier::GetIgnoredObjects() const@plt>
    0x23300bf: lea    rbp,[rsp+0x1b8]
    0x23300c7: mov    rdi,rbp
    0x23300ca: call   1f22f00 <GameEffects::Modifiers::DynamicModifier::IsActivated() const@plt>
    0x23300cf: mov    r13d,eax
    0x23300d2: mov    rdi,rbp
    0x23300d5: call   1e66910 <GameEffects::Modifiers::DynamicModifier::WasActivated() const@plt>
    0x23300da: mov    ebx,eax
    0x23300dc: mov    rdi,rbp
    0x23300df: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x23300e4: movzx  ebp,bl
    0x23300e7: movzx  ebx,r13b
    0x23300eb: lea    rdi,[rsp+0x8]
    0x23300f0: lea    rcx,[rsp+0x28]
    0x23300f5: lea    r8,[rsp+0x70]
    0x23300fa: lea    r9,[rsp+0x58]
    0x23300ff: mov    rsi,r14
    0x2330102: mov    rdx,r15
    0x2330105: push   rax
    0x2330106: push   rbp
    0x2330107: push   rbx
    0x2330108: push   r12
    0x233010a: call   1e5b7f0 <GameEffects::ModifierSystem::AttachModifierWithState(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, bool, bool, int)@plt>
    0x233010f: add    rsp,0x20
    0x2330113: lea    rdi,[rsp+0x88]
    0x233011b: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330120: lea    rdi,[rsp+0x58]
    0x2330125: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x233012a: lea    rdi,[rsp+0x70]
    0x233012f: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330134: lea    rdi,[rsp+0x28]
    0x2330139: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x233013e: cmp    DWORD PTR [rsp+0x8],0x0
    0x2330143: je     2330357
    0x2330149: mov    QWORD PTR [rsp+0x20],0x1
    0x2330152: mov    QWORD PTR [rsp+0x50],0x1
    0x233015b: lea    rdi,[rsp+0x20]
    0x2330160: lea    rsi,[rsp+0x50]
    0x2330165: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x233016a: cmp    QWORD PTR [rsp+0x20],0x0
    0x2330170: je     23302b4
    0x2330176: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x233017b: lea    rdi,[rsp+0x38]
    0x2330180: mov    rsi,rax
    0x2330183: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2330188: mov    esi,DWORD PTR [rsp+0x8]
    0x233018c: lea    rdi,[rip+0xb65f6c]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x2330193: xor    eax,eax
    0x2330195: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x233019a: mov    r12d,eax
    0x233019d: mov    ecx,DWORD PTR [rsp+0x38]
    0x23301a1: mov    r8d,DWORD PTR [rsp+0x3c]
    0x23301a6: mov    r9d,DWORD PTR [rsp+0x40]
    0x23301ab: mov    r10d,DWORD PTR [rsp+0x44]
    0x23301b0: mov    ebx,DWORD PTR [rsp+0x48]
    0x23301b4: mov    ebp,DWORD PTR [rsp+0x4c]
    0x23301b8: sub    rsp,0x8
    0x23301bc: lea    rdx,[rip+0xaccb6f]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x23301c3: lea    rdi,[rsp+0xa8]
    0x23301cb: mov    esi,0x17
    0x23301d0: mov    eax,0x0
    0x23301d5: push   rbp
    0x23301d6: push   rbx
    0x23301d7: push   r10
    0x23301d9: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23301de: add    rsp,0x20
    0x23301e2: mov    ebx,eax
    0x23301e4: add    r12d,ebx
    0x23301e7: cmp    r12d,0x118
    0x23301ee: jb     23302eb
    0x23301f4: lea    ebx,[r12+0x1]
    0x23301f9: lea    rsi,[rip+0xb65f40]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330200: mov    edx,0x13f
    0x2330205: mov    ecx,0x3
    0x233020a: xor    r8d,r8d
    0x233020d: mov    rdi,rbx
    0x2330210: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330215: mov    r14,rax
    0x2330218: lea    rsi,[rip+0xb65f21]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x233021f: mov    edx,0x13f
    0x2330224: mov    ecx,0x3
    0x2330229: xor    r8d,r8d
    0x233022c: mov    rdi,rbx
    0x233022f: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330234: mov    r15,rax
    0x2330237: xor    esi,esi
    0x2330239: mov    rdi,r14
    0x233023c: mov    rdx,rbx
    0x233023f: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330244: xor    esi,esi
    0x2330246: mov    rdi,r15
    0x2330249: mov    rdx,rbx
    0x233024c: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330251: mov    ebx,r12d
    0x2330254: mov    ecx,DWORD PTR [rsp+0x8]
    0x2330258: lea    rdx,[rip+0xb65ea0]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x233025f: xor    eax,eax
    0x2330261: mov    rdi,r14
    0x2330264: mov    rsi,rbx
    0x2330267: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x233026c: lea    rsi,[rsp+0xa0]
    0x2330274: mov    rdi,r15
    0x2330277: mov    rdx,rbx
    0x233027a: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233027f: mov    rdi,r15
    0x2330282: mov    rsi,r14
    0x2330285: mov    rdx,rbx
    0x2330288: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233028d: lea    rdi,[rip+0xaccb58]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330294: mov    rsi,r15
    0x2330297: mov    edx,r12d
    0x233029a: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x233029f: mov    rdi,r14
    0x23302a2: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23302a7: mov    rdi,r15
    0x23302aa: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23302af: jmp    233034c
    0x23302b4: mov    ecx,DWORD PTR [rsp+0x8]
    0x23302b8: lea    rdx,[rip+0xb65e40]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x23302bf: lea    rdi,[rsp+0xa0]
    0x23302c7: mov    esi,0x117
    0x23302cc: xor    eax,eax
    0x23302ce: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23302d3: lea    rdi,[rip+0xaccb12]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x23302da: lea    rsi,[rsp+0xa0]
    0x23302e2: mov    edx,eax
    0x23302e4: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x23302e9: jmp    233034c
    0x23302eb: mov    ecx,DWORD PTR [rsp+0x8]
    0x23302ef: lea    rdx,[rip+0xb65e09]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x23302f6: lea    rdi,[rsp+0x3e0]
    0x23302fe: mov    esi,0x100
    0x2330303: xor    eax,eax
    0x2330305: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x233030a: mov    ebp,0x117
    0x233030f: mov    edx,0x117
    0x2330314: sub    edx,ebx
    0x2330316: lea    rdi,[rsp+0xa0]
    0x233031e: lea    rsi,[rsp+0x3e0]
    0x2330326: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233032b: cmp    r12d,0x117
    0x2330332: cmovb  ebp,r12d
    0x2330336: lea    rdi,[rip+0xaccaaf]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x233033d: lea    rsi,[rsp+0xa0]
    0x2330345: mov    edx,ebp
    0x2330347: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x233034c: cmp    DWORD PTR [rsp+0x8],0x0
    0x2330351: je     2330357
    0x2330353: xor    ebx,ebx
    0x2330355: jmp    2330368
    0x2330357: mov    rdi,QWORD PTR [rsp+0x10]
    0x233035c: mov    rax,QWORD PTR [rdi]
    0x233035f: call   QWORD PTR [rax+0xb8]
    0x2330365: mov    rbx,rax
    0x2330368: lea    rdi,[rsp+0x8]
    0x233036d: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2330372: lea    rdi,[rsp+0x1b8]
    0x233037a: call   1efcbf0 <GameEffects::Modifiers::DynamicModifier::~DynamicModifier()@plt>
    0x233037f: mov    rax,rbx
    0x2330382: add    rsp,0x4e8
    0x2330389: pop    rbx
    0x233038a: pop    r12
    0x233038c: pop    r13
    0x233038e: pop    r14
    0x2330390: pop    r15
    0x2330392: pop    rbp
    0x2330393: ret
    0x2330394: jmp    23303e3
    0x2330396: jmp    23303e3
    0x2330398: jmp    23303e3
    0x233039a: jmp    23303e3
    0x233039c: jmp    23303e3
    0x233039e: jmp    23303e3
    0x23303a0: mov    rbx,rax
    0x23303a3: lea    rdi,[rsp+0x88]
    0x23303ab: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23303b0: jmp    23303b5
    0x23303b2: mov    rbx,rax
    0x23303b5: lea    rdi,[rsp+0x58]
    0x23303ba: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23303bf: jmp    23303c4
    0x23303c1: mov    rbx,rax
    0x23303c4: lea    rdi,[rsp+0x70]
    0x23303c9: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23303ce: jmp    23303d3
    0x23303d0: mov    rbx,rax
    0x23303d3: lea    rdi,[rsp+0x28]
    0x23303d8: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23303dd: jmp    23303f5
    0x23303df: jmp    23303f2
    0x23303e1: jmp    23303e3
    0x23303e3: mov    rbx,rax
    0x23303e6: lea    rdi,[rsp+0x8]
    0x23303eb: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x23303f0: jmp    23303f5
    0x23303f2: mov    rbx,rax
    0x23303f5: lea    rdi,[rsp+0x1b8]
    0x23303fd: call   1efcbf0 <GameEffects::Modifiers::DynamicModifier::~DynamicModifier()@plt>
    0x2330402: mov    rdi,rbx
    0x2330405: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x232ffd0";
}
// XP2 pending 0x23306a0
bool c6::modifiers::ModifierSystem::DestroyDynamicModifier(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x23306a0: push   r14
    0x23306a2: push   rbx
    0x23306a3: sub    rsp,0x18
    0x23306a7: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x23306ac: lea    r14,[rsp+0x10]
    0x23306b1: mov    rdi,r14
    0x23306b4: mov    rsi,rax
    0x23306b7: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x23306bc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23306c1: mov    rdi,rax
    0x23306c4: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x23306c9: mov    rdi,rax
    0x23306cc: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23306d1: mov    rbx,rax
    0x23306d4: mov    rdi,r14
    0x23306d7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23306dc: mov    rdi,rsp
    0x23306df: mov    rsi,rbx
    0x23306e2: mov    edx,eax
    0x23306e4: call   1f56720 <GameEffects::ModifierSystem::GetModifier(int) const@plt>
    0x23306e9: mov    rdi,QWORD PTR [rsp]
    0x23306ed: test   rdi,rdi
    0x23306f0: je     233071f
    0x23306f2: mov    rax,QWORD PTR [rdi]
    0x23306f5: call   QWORD PTR [rax+0xa8]
    0x23306fb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330700: mov    rdi,rax
    0x2330703: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330708: mov    rdi,rax
    0x233070b: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330710: mov    bl,0x1
    0x2330712: mov    rsi,rsp
    0x2330715: mov    rdi,rax
    0x2330718: call   1fb0d40 <GameEffects::ModifierSystem::ClearModifier(std::__1::shared_ptr<GameEffects::IModifier> const&)@plt>
    0x233071d: jmp    2330721
    0x233071f: xor    ebx,ebx
    0x2330721: mov    rdi,rsp
    0x2330724: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330729: mov    eax,ebx
    0x233072b: add    rsp,0x18
    0x233072f: pop    rbx
    0x2330730: pop    r14
    0x2330732: ret
    0x2330733: mov    rbx,rax
    0x2330736: mov    rdi,rsp
    0x2330739: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233073e: mov    rdi,rbx
    0x2330741: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23306a0";
}
// XP2 pending 0x23307d0
void c6::modifiers::ModifierSystem::DynamicModifierDesynced(FAutoVariableBase * desyncedVariable) {
    /* XP2 assembly
    0x23307d0: push   rbp
    0x23307d1: push   r15
    0x23307d3: push   r14
    0x23307d5: push   r13
    0x23307d7: push   r12
    0x23307d9: push   rbx
    0x23307da: sub    rsp,0x348
    0x23307e1: mov    rax,QWORD PTR [rdi]
    0x23307e4: call   QWORD PTR [rax+0x58]
    0x23307e7: lea    rbx,[rsp+0x18]
    0x23307ec: mov    rdi,rbx
    0x23307ef: mov    rsi,rax
    0x23307f2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x23307f7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23307fc: mov    rdi,rax
    0x23307ff: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330804: mov    rdi,rax
    0x2330807: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x233080c: mov    rbp,rax
    0x233080f: mov    rdi,rbx
    0x2330812: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330817: lea    rdi,[rsp+0x8]
    0x233081c: mov    rsi,rbp
    0x233081f: mov    edx,eax
    0x2330821: call   1f56720 <GameEffects::ModifierSystem::GetModifier(int) const@plt>
    0x2330826: mov    rdi,QWORD PTR [rsp+0x8]
    0x233082b: test   rdi,rdi
    0x233082e: jne    2330a76
    0x2330834: mov    QWORD PTR [rsp+0x88],0x1
    0x2330840: mov    QWORD PTR [rsp+0xa8],0x1
    0x233084c: lea    rdi,[rsp+0x88]
    0x2330854: lea    rsi,[rsp+0xa8]
    0x233085c: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2330861: cmp    QWORD PTR [rsp+0x88],0x0
    0x233086a: je     23309c0
    0x2330870: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2330875: lea    rdi,[rsp+0x20]
    0x233087a: mov    rsi,rax
    0x233087d: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2330882: lea    rdi,[rsp+0x18]
    0x2330887: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x233088c: mov    ecx,eax
    0x233088e: lea    rdi,[rip+0xb65925]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x2330895: xor    eax,eax
    0x2330897: mov    esi,ecx
    0x2330899: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x233089e: mov    r12d,eax
    0x23308a1: mov    ecx,DWORD PTR [rsp+0x20]
    0x23308a5: mov    r8d,DWORD PTR [rsp+0x24]
    0x23308aa: mov    r9d,DWORD PTR [rsp+0x28]
    0x23308af: mov    r10d,DWORD PTR [rsp+0x2c]
    0x23308b4: mov    ebx,DWORD PTR [rsp+0x30]
    0x23308b8: mov    ebp,DWORD PTR [rsp+0x34]
    0x23308bc: sub    rsp,0x8
    0x23308c0: lea    rdx,[rip+0xacc46b]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x23308c7: lea    rdi,[rsp+0x128]
    0x23308cf: mov    esi,0x17
    0x23308d4: mov    eax,0x0
    0x23308d9: push   rbp
    0x23308da: push   rbx
    0x23308db: push   r10
    0x23308dd: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23308e2: add    rsp,0x20
    0x23308e6: mov    ebp,eax
    0x23308e8: add    r12d,ebp
    0x23308eb: cmp    r12d,0x118
    0x23308f2: jb     23309ff
    0x23308f8: lea    ebp,[r12+0x1]
    0x23308fd: lea    rsi,[rip+0xb6583c]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330904: mov    edx,0x15a
    0x2330909: mov    ecx,0x3
    0x233090e: xor    r8d,r8d
    0x2330911: mov    rdi,rbp
    0x2330914: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330919: mov    r14,rax
    0x233091c: lea    rsi,[rip+0xb6581d]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330923: mov    edx,0x15a
    0x2330928: mov    ecx,0x3
    0x233092d: xor    r8d,r8d
    0x2330930: mov    rdi,rbp
    0x2330933: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330938: mov    r15,rax
    0x233093b: xor    esi,esi
    0x233093d: mov    rdi,r14
    0x2330940: mov    rdx,rbp
    0x2330943: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330948: xor    esi,esi
    0x233094a: mov    rdi,r15
    0x233094d: mov    rdx,rbp
    0x2330950: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330955: mov    ebp,r12d
    0x2330958: lea    rdi,[rsp+0x18]
    0x233095d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330962: mov    ecx,eax
    0x2330964: lea    rdx,[rip+0xb6584f]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x233096b: xor    eax,eax
    0x233096d: mov    rdi,r14
    0x2330970: mov    rsi,rbp
    0x2330973: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330978: lea    rsi,[rsp+0x120]
    0x2330980: mov    rdi,r15
    0x2330983: mov    rdx,rbp
    0x2330986: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233098b: mov    rdi,r15
    0x233098e: mov    rsi,r14
    0x2330991: mov    rdx,rbp
    0x2330994: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330999: lea    rdi,[rip+0xacc44c]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x23309a0: mov    rsi,r15
    0x23309a3: mov    edx,r12d
    0x23309a6: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x23309ab: mov    rdi,r14
    0x23309ae: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23309b3: mov    rdi,r15
    0x23309b6: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23309bb: jmp    2330a68
    0x23309c0: lea    rdi,[rsp+0x18]
    0x23309c5: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23309ca: mov    ecx,eax
    0x23309cc: lea    rdx,[rip+0xb657e7]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x23309d3: lea    rdi,[rsp+0x120]
    0x23309db: mov    esi,0x117
    0x23309e0: xor    eax,eax
    0x23309e2: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23309e7: lea    rdi,[rip+0xacc3fe]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x23309ee: lea    rsi,[rsp+0x120]
    0x23309f6: mov    edx,eax
    0x23309f8: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x23309fd: jmp    2330a68
    0x23309ff: lea    rdi,[rsp+0x18]
    0x2330a04: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330a09: mov    ecx,eax
    0x2330a0b: lea    rdx,[rip+0xb657a8]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x2330a12: lea    rdi,[rsp+0x240]
    0x2330a1a: mov    esi,0x100
    0x2330a1f: xor    eax,eax
    0x2330a21: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330a26: mov    ebx,0x117
    0x2330a2b: mov    edx,0x117
    0x2330a30: sub    edx,ebp
    0x2330a32: lea    rdi,[rsp+0x120]
    0x2330a3a: lea    rsi,[rsp+0x240]
    0x2330a42: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330a47: cmp    r12d,0x117
    0x2330a4e: cmovb  ebx,r12d
    0x2330a52: lea    rdi,[rip+0xacc393]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330a59: lea    rsi,[rsp+0x120]
    0x2330a61: mov    edx,ebx
    0x2330a63: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330a68: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330a6d: test   rdi,rdi
    0x2330a70: je     2330ecf
    0x2330a76: mov    rax,QWORD PTR [rdi]
    0x2330a79: call   QWORD PTR [rax+0x28]
    0x2330a7c: mov    rcx,QWORD PTR [rax]
    0x2330a7f: mov    QWORD PTR [rsp+0x60],rcx
    0x2330a84: mov    rax,QWORD PTR [rax+0x8]
    0x2330a88: mov    QWORD PTR [rsp+0x68],rax
    0x2330a8d: test   rax,rax
    0x2330a90: je     2330a9b
    0x2330a92: lock add QWORD PTR [rax+0x8],0x1
    0x2330a9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330aa0: mov    rax,QWORD PTR [rdi]
    0x2330aa3: call   QWORD PTR [rax+0x20]
    0x2330aa6: mov    rcx,QWORD PTR [rax]
    0x2330aa9: mov    QWORD PTR [rsp+0x40],rcx
    0x2330aae: mov    rax,QWORD PTR [rax+0x8]
    0x2330ab2: mov    QWORD PTR [rsp+0x48],rax
    0x2330ab7: test   rax,rax
    0x2330aba: je     2330ac5
    0x2330abc: lock add QWORD PTR [rax+0x8],0x1
    0x2330ac5: mov    rsi,QWORD PTR [rsp+0x8]
    0x2330aca: mov    rax,QWORD PTR [rsi]
    0x2330acd: lea    rdi,[rsp+0x20]
    0x2330ad2: call   QWORD PTR [rax+0x30]
    0x2330ad5: mov    rsi,QWORD PTR [rsp+0x8]
    0x2330ada: mov    rax,QWORD PTR [rsi]
    0x2330add: lea    rdi,[rsp+0x88]
    0x2330ae5: call   QWORD PTR [rax+0x40]
    0x2330ae8: mov    rsi,QWORD PTR [rsp+0x8]
    0x2330aed: mov    rax,QWORD PTR [rsi]
    0x2330af0: lea    rdi,[rsp+0xa8]
    0x2330af8: call   QWORD PTR [rax+0x38]
    0x2330afb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330b00: mov    rax,QWORD PTR [rdi]
    0x2330b03: call   QWORD PTR [rax+0x70]
    0x2330b06: mov    r14d,eax
    0x2330b09: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330b0e: mov    rax,QWORD PTR [rdi]
    0x2330b11: call   QWORD PTR [rax+0x78]
    0x2330b14: mov    r15d,eax
    0x2330b17: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330b1c: mov    rax,QWORD PTR [rdi]
    0x2330b1f: call   QWORD PTR [rax+0xa8]
    0x2330b25: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330b2a: mov    rdi,rax
    0x2330b2d: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330b32: mov    rdi,rax
    0x2330b35: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330b3a: lea    rsi,[rsp+0x8]
    0x2330b3f: mov    rdi,rax
    0x2330b42: call   1fb0d40 <GameEffects::ModifierSystem::ClearModifier(std::__1::shared_ptr<GameEffects::IModifier> const&)@plt>
    0x2330b47: xorps  xmm0,xmm0
    0x2330b4a: movaps XMMWORD PTR [rsp+0x240],xmm0
    0x2330b52: movaps xmm1,XMMWORD PTR [rsp+0x240]
    0x2330b5a: movaps XMMWORD PTR [rsp+0x240],xmm0
    0x2330b62: movups xmm0,XMMWORD PTR [rsp+0x8]
    0x2330b67: movups XMMWORD PTR [rsp+0x120],xmm0
    0x2330b6f: movups XMMWORD PTR [rsp+0x8],xmm1
    0x2330b74: lea    rdi,[rsp+0x120]
    0x2330b7c: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330b81: lea    rdi,[rsp+0x240]
    0x2330b89: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330b8e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330b93: mov    rdi,rax
    0x2330b96: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330b9b: mov    rdi,rax
    0x2330b9e: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330ba3: mov    r13,rax
    0x2330ba6: mov    rax,QWORD PTR [rsp+0x40]
    0x2330bab: mov    QWORD PTR [rsp+0x50],rax
    0x2330bb0: mov    rax,QWORD PTR [rsp+0x48]
    0x2330bb5: mov    QWORD PTR [rsp+0x58],rax
    0x2330bba: test   rax,rax
    0x2330bbd: je     2330bc8
    0x2330bbf: lock add QWORD PTR [rax+0x8],0x1
    0x2330bc8: lea    rdi,[rsp+0xd8]
    0x2330bd0: lea    rsi,[rsp+0x20]
    0x2330bd5: call   1e17760 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::vector(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > > const&)@plt>
    0x2330bda: lea    rdi,[rsp+0xc0]
    0x2330be2: lea    rsi,[rsp+0x88]
    0x2330bea: call   1e17760 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::vector(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > > const&)@plt>
    0x2330bef: lea    r12,[rsp+0x108]
    0x2330bf7: lea    rsi,[rsp+0xa8]
    0x2330bff: mov    rdi,r12
    0x2330c02: call   1e17760 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::vector(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > > const&)@plt>
    0x2330c07: lea    rdi,[rsp+0x18]
    0x2330c0c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330c11: movzx  ebx,r15b
    0x2330c15: movzx  ebp,r14b
    0x2330c19: lea    rdi,[rsp+0xf0]
    0x2330c21: lea    rdx,[rsp+0x60]
    0x2330c26: lea    rcx,[rsp+0x50]
    0x2330c2b: lea    r8,[rsp+0xd8]
    0x2330c33: lea    r9,[rsp+0xc0]
    0x2330c3b: mov    rsi,r13
    0x2330c3e: push   rax
    0x2330c3f: push   rbx
    0x2330c40: push   rbp
    0x2330c41: push   r12
    0x2330c43: call   1e5b7f0 <GameEffects::ModifierSystem::AttachModifierWithState(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, bool, bool, int)@plt>
    0x2330c48: add    rsp,0x20
    0x2330c4c: lea    rdi,[rsp+0x108]
    0x2330c54: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330c59: lea    rdi,[rsp+0xc0]
    0x2330c61: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330c66: lea    rdi,[rsp+0xd8]
    0x2330c6e: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330c73: lea    rdi,[rsp+0x50]
    0x2330c78: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330c7d: cmp    DWORD PTR [rsp+0xf0],0x0
    0x2330c85: je     2330e8a
    0x2330c8b: mov    QWORD PTR [rsp+0x38],0x1
    0x2330c94: mov    QWORD PTR [rsp+0xa0],0x1
    0x2330ca0: lea    rdi,[rsp+0x38]
    0x2330ca5: lea    rsi,[rsp+0xa0]
    0x2330cad: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2330cb2: cmp    QWORD PTR [rsp+0x38],0x0
    0x2330cb8: je     2330dfa
    0x2330cbe: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2330cc3: lea    rdi,[rsp+0x70]
    0x2330cc8: mov    rsi,rax
    0x2330ccb: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2330cd0: lea    rdi,[rip+0xb65523]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330cd7: xor    eax,eax
    0x2330cd9: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x2330cde: mov    r12d,eax
    0x2330ce1: mov    ecx,DWORD PTR [rsp+0x70]
    0x2330ce5: mov    r8d,DWORD PTR [rsp+0x74]
    0x2330cea: mov    r9d,DWORD PTR [rsp+0x78]
    0x2330cef: mov    r10d,DWORD PTR [rsp+0x7c]
    0x2330cf4: mov    ebx,DWORD PTR [rsp+0x80]
    0x2330cfb: mov    ebp,DWORD PTR [rsp+0x84]
    0x2330d02: sub    rsp,0x8
    0x2330d06: lea    rdx,[rip+0xacc025]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x2330d0d: lea    rdi,[rsp+0x128]
    0x2330d15: mov    esi,0x17
    0x2330d1a: mov    eax,0x0
    0x2330d1f: push   rbp
    0x2330d20: push   rbx
    0x2330d21: push   r10
    0x2330d23: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330d28: add    rsp,0x20
    0x2330d2c: mov    ebp,eax
    0x2330d2e: add    r12d,ebp
    0x2330d31: cmp    r12d,0x118
    0x2330d38: jb     2330e2d
    0x2330d3e: lea    ebp,[r12+0x1]
    0x2330d43: lea    rsi,[rip+0xb653f6]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330d4a: mov    edx,0x16f
    0x2330d4f: mov    ecx,0x3
    0x2330d54: xor    r8d,r8d
    0x2330d57: mov    rdi,rbp
    0x2330d5a: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330d5f: mov    r14,rax
    0x2330d62: lea    rsi,[rip+0xb653d7]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330d69: mov    edx,0x16f
    0x2330d6e: mov    ecx,0x3
    0x2330d73: xor    r8d,r8d
    0x2330d76: mov    rdi,rbp
    0x2330d79: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330d7e: mov    r15,rax
    0x2330d81: xor    esi,esi
    0x2330d83: mov    rdi,r14
    0x2330d86: mov    rdx,rbp
    0x2330d89: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330d8e: xor    esi,esi
    0x2330d90: mov    rdi,r15
    0x2330d93: mov    rdx,rbp
    0x2330d96: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330d9b: mov    ebp,r12d
    0x2330d9e: lea    rdx,[rip+0xb65455]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330da5: xor    eax,eax
    0x2330da7: mov    rdi,r14
    0x2330daa: mov    rsi,rbp
    0x2330dad: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330db2: lea    rsi,[rsp+0x120]
    0x2330dba: mov    rdi,r15
    0x2330dbd: mov    rdx,rbp
    0x2330dc0: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330dc5: mov    rdi,r15
    0x2330dc8: mov    rsi,r14
    0x2330dcb: mov    rdx,rbp
    0x2330dce: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330dd3: lea    rdi,[rip+0xacc012]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330dda: mov    rsi,r15
    0x2330ddd: mov    edx,r12d
    0x2330de0: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330de5: mov    rdi,r14
    0x2330de8: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2330ded: mov    rdi,r15
    0x2330df0: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2330df5: jmp    2330e8a
    0x2330dfa: lea    rdx,[rip+0xb653f9]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330e01: lea    rdi,[rsp+0x120]
    0x2330e09: mov    esi,0x117
    0x2330e0e: xor    eax,eax
    0x2330e10: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330e15: lea    rdi,[rip+0xacbfd0]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330e1c: lea    rsi,[rsp+0x120]
    0x2330e24: mov    edx,eax
    0x2330e26: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330e2b: jmp    2330e8a
    0x2330e2d: lea    rdx,[rip+0xb653c6]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330e34: lea    rdi,[rsp+0x240]
    0x2330e3c: mov    esi,0x100
    0x2330e41: xor    eax,eax
    0x2330e43: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330e48: mov    ebx,0x117
    0x2330e4d: mov    edx,0x117
    0x2330e52: sub    edx,ebp
    0x2330e54: lea    rdi,[rsp+0x120]
    0x2330e5c: lea    rsi,[rsp+0x240]
    0x2330e64: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330e69: cmp    r12d,0x117
    0x2330e70: cmovb  ebx,r12d
    0x2330e74: lea    rdi,[rip+0xacbf71]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330e7b: lea    rsi,[rsp+0x120]
    0x2330e83: mov    edx,ebx
    0x2330e85: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330e8a: lea    rdi,[rsp+0xf0]
    0x2330e92: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2330e97: lea    rdi,[rsp+0xa8]
    0x2330e9f: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330ea4: lea    rdi,[rsp+0x88]
    0x2330eac: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330eb1: lea    rdi,[rsp+0x20]
    0x2330eb6: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330ebb: lea    rdi,[rsp+0x40]
    0x2330ec0: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330ec5: lea    rdi,[rsp+0x60]
    0x2330eca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2330ecf: lea    rdi,[rsp+0x8]
    0x2330ed4: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330ed9: add    rsp,0x348
    0x2330ee0: pop    rbx
    0x2330ee1: pop    r12
    0x2330ee3: pop    r13
    0x2330ee5: pop    r14
    0x2330ee7: pop    r15
    0x2330ee9: pop    rbp
    0x2330eea: ret
    0x2330eeb: jmp    2330f62
    0x2330eed: jmp    2330f67
    0x2330eef: jmp    2330f62
    0x2330ef1: jmp    2330f62
    0x2330ef3: jmp    2330f67
    0x2330ef5: jmp    2330f67
    0x2330ef7: jmp    2330f62
    0x2330ef9: jmp    2330f62
    0x2330efb: jmp    2330f67
    0x2330efd: jmp    2330f62
    0x2330eff: jmp    2330f67
    0x2330f01: mov    rbx,rax
    0x2330f04: lea    rdi,[rsp+0x108]
    0x2330f0c: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f11: jmp    2330f16
    0x2330f13: mov    rbx,rax
    0x2330f16: lea    rdi,[rsp+0xc0]
    0x2330f1e: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f23: jmp    2330f28
    0x2330f25: mov    rbx,rax
    0x2330f28: lea    rdi,[rsp+0xd8]
    0x2330f30: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f35: jmp    2330f3a
    0x2330f37: mov    rbx,rax
    0x2330f3a: lea    rdi,[rsp+0x50]
    0x2330f3f: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330f44: jmp    2330f7c
    0x2330f46: jmp    2330f79
    0x2330f48: jmp    2330f79
    0x2330f4a: mov    rbx,rax
    0x2330f4d: jmp    2330f89
    0x2330f4f: mov    rbx,rax
    0x2330f52: jmp    2330f96
    0x2330f54: mov    rbx,rax
    0x2330f57: jmp    2330fa0
    0x2330f59: mov    rbx,rax
    0x2330f5c: jmp    2330faa
    0x2330f5e: jmp    2330f62
    0x2330f60: jmp    2330f67
    0x2330f62: mov    rbx,rax
    0x2330f65: jmp    2330fb4
    0x2330f67: mov    rbx,rax
    0x2330f6a: lea    rdi,[rsp+0xf0]
    0x2330f72: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2330f77: jmp    2330f7c
    0x2330f79: mov    rbx,rax
    0x2330f7c: lea    rdi,[rsp+0xa8]
    0x2330f84: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f89: lea    rdi,[rsp+0x88]
    0x2330f91: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f96: lea    rdi,[rsp+0x20]
    0x2330f9b: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330fa0: lea    rdi,[rsp+0x40]
    0x2330fa5: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330faa: lea    rdi,[rsp+0x60]
    0x2330faf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2330fb4: lea    rdi,[rsp+0x8]
    0x2330fb9: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330fbe: mov    rdi,rbx
    0x2330fc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23307d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifier
// XP2 pending 0x2331920
c6::modifiers::DynamicModifier::DynamicModifier(GameEffects::Instance & gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t dummy) {
    /* XP2 assembly
    0x2331920: push   rbp
    0x2331921: push   r15
    0x2331923: push   r14
    0x2331925: push   r13
    0x2331927: push   r12
    0x2331929: push   rbx
    0x233192a: sub    rsp,0x78
    0x233192e: mov    r12,rsi
    0x2331931: mov    rbx,rdi
    0x2331934: call   1f9ed70 <GameEffects::IModifier::IModifier()@plt>
    0x2331939: mov    rax,QWORD PTR [rip+0x17e2e00]        # 3b14740 <vtable for GameEffects::Modifiers::DynamicModifier+0xec130>
    0x2331940: add    rax,0x10
    0x2331944: mov    QWORD PTR [rbx],rax
    0x2331947: lea    rbp,[rbx+0x18]
    0x233194b: mov    rdi,rbp
    0x233194e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331953: lea    r14,[rbx+0x28]
    0x2331957: mov    rdi,r14
    0x233195a: mov    QWORD PTR [rsp+0x70],rbp
    0x233195f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331964: lea    r15,[rbx+0x38]
    0x2331968: mov    rdi,r15
    0x233196b: mov    QWORD PTR [rsp+0x68],r14
    0x2331970: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331975: lea    rsi,[rip+0xb648b3]        # 2e9622f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaff>
    0x233197c: lea    rdi,[rsp+0x10]
    0x2331981: mov    QWORD PTR [rsp+0x60],r15
    0x2331986: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x233198b: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2331990: lea    r13,[rbx+0x48]
    0x2331994: lea    rdx,[rsp+0x10]
    0x2331999: mov    rdi,r13
    0x233199c: mov    rsi,rbx
    0x233199f: mov    rcx,rax
    0x23319a2: call   1eae3d0 <FAutoArchiveClassContainer<GameEffects::Modifiers::DynamicModifier>::FAutoArchiveClassContainer(GameEffects::Modifiers::DynamicModifier&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x23319a7: mov    QWORD PTR [rsp],r12
    0x23319ab: lea    rdi,[rsp+0x10]
    0x23319b0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x23319b5: lea    rsi,[rip+0xacd325]        # 2dfece1 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0xa1>
    0x23319bc: lea    rdi,[rsp+0x10]
    0x23319c1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x23319c6: lea    r12,[rbx+0xe0]
    0x23319cd: mov    DWORD PTR [rsp+0xc],0x0
    0x23319d5: lea    rsi,[rsp+0x10]
    0x23319da: lea    rcx,[rsp+0xc]
    0x23319df: xor    r8d,r8d
    0x23319e2: mov    rdi,r12
    0x23319e5: mov    rdx,r13
    0x23319e8: call   1e22370 <FAutoVariable<int, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x23319ed: lea    rdi,[rsp+0x10]
    0x23319f2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x23319f7: lea    rsi,[rip+0xb64841]        # 2e9623f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0f>
    0x23319fe: lea    rdi,[rsp+0x10]
    0x2331a03: mov    QWORD PTR [rsp+0x58],r12
    0x2331a08: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331a0d: lea    rbp,[rbx+0xf8]
    0x2331a14: mov    BYTE PTR [rsp+0xc],0x0
    0x2331a19: lea    rsi,[rsp+0x10]
    0x2331a1e: lea    rcx,[rsp+0xc]
    0x2331a23: xor    r8d,r8d
    0x2331a26: mov    rdi,rbp
    0x2331a29: mov    rdx,r13
    0x2331a2c: call   1e17350 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2331a31: lea    rdi,[rsp+0x10]
    0x2331a36: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331a3b: lea    rsi,[rip+0xb6480b]        # 2e9624d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb1d>
    0x2331a42: lea    rdi,[rsp+0x10]
    0x2331a47: mov    QWORD PTR [rsp+0x50],rbp
    0x2331a4c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331a51: lea    rdi,[rbx+0x110]
    0x2331a58: mov    BYTE PTR [rsp+0xc],0x0
    0x2331a5d: lea    rsi,[rsp+0x10]
    0x2331a62: lea    rcx,[rsp+0xc]
    0x2331a67: xor    r8d,r8d
    0x2331a6a: mov    QWORD PTR [rsp+0x48],rdi
    0x2331a6f: mov    rdx,r13
    0x2331a72: call   1e17350 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2331a77: lea    rdi,[rsp+0x10]
    0x2331a7c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331a81: lea    rsi,[rip+0xb647d4]        # 2e9625c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb2c>
    0x2331a88: lea    rdi,[rsp+0x10]
    0x2331a8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331a92: lea    rdi,[rbx+0x128]
    0x2331a99: mov    BYTE PTR [rsp+0xc],0x1
    0x2331a9e: lea    rsi,[rsp+0x10]
    0x2331aa3: lea    rcx,[rsp+0xc]
    0x2331aa8: xor    r8d,r8d
    0x2331aab: mov    QWORD PTR [rsp+0x40],rdi
    0x2331ab0: mov    rdx,r13
    0x2331ab3: call   1e17350 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2331ab8: lea    rdi,[rsp+0x10]
    0x2331abd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331ac2: lea    rsi,[rip+0xb647a0]        # 2e96269 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb39>
    0x2331ac9: lea    rdi,[rsp+0x10]
    0x2331ace: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331ad3: lea    rdi,[rbx+0x140]
    0x2331ada: lea    rsi,[rsp+0x10]
    0x2331adf: mov    QWORD PTR [rsp+0x38],rdi
    0x2331ae4: mov    rdx,r13
    0x2331ae7: call   1f66df0 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2331aec: lea    rdi,[rsp+0x10]
    0x2331af1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331af6: lea    rsi,[rip+0xb64774]        # 2e96271 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb41>
    0x2331afd: lea    rdi,[rsp+0x10]
    0x2331b02: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331b07: lea    r15,[rbx+0x160]
    0x2331b0e: lea    rsi,[rsp+0x10]
    0x2331b13: mov    rdi,r15
    0x2331b16: mov    rdx,r13
    0x2331b19: call   1e8d6a0 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2331b1e: lea    rdi,[rsp+0x10]
    0x2331b23: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331b28: lea    rsi,[rip+0xb6474f]        # 2e9627e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb4e>
    0x2331b2f: lea    rdi,[rsp+0x10]
    0x2331b34: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2331b39: lea    r12,[rbx+0x180]
    0x2331b40: lea    rsi,[rsp+0x10]
    0x2331b45: mov    rdi,r12
    0x2331b48: mov    rdx,r13
    0x2331b4b: call   1ee0110 <FAutoVariable<std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, GameEffects::Modifiers::DynamicModifier>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2331b50: lea    rdi,[rsp+0x10]
    0x2331b55: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331b5a: mov    rax,QWORD PTR [rsp]
    0x2331b5e: mov    QWORD PTR [rbx+0x1a8],rax
    0x2331b65: xorps  xmm0,xmm0
    0x2331b68: movups XMMWORD PTR [rbx+0x1e8],xmm0
    0x2331b6f: mov    QWORD PTR [rbx+0x1f8],0x0
    0x2331b7a: movups XMMWORD PTR [rbx+0x1d0],xmm0
    0x2331b81: movups XMMWORD PTR [rbx+0x1c0],xmm0
    0x2331b88: lea    rbp,[rbx+0x200]
    0x2331b8f: movups XMMWORD PTR [rbx+0x1b0],xmm0
    0x2331b96: mov    DWORD PTR [rbx+0x1e0],0x0
    0x2331ba0: lea    rsi,[rsp+0x10]
    0x2331ba5: mov    rdi,rbp
    0x2331ba8: call   1ee3740 <std::__1::__tree<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, std::__1::__map_value_compare<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, GameEffects::Modifiers::DynamicModifierComparator, true>, GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > >::__tree(std::__1::__map_value_compare<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, GameEffects::Modifiers::DynamicModifierComparator, true> const&)@plt>
    0x2331bad: lea    r14,[rbx+0x218]
    0x2331bb4: mov    rdi,r14
    0x2331bb7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2331bbc: mov    rdi,rbx
    0x2331bbf: call   1ee5c90 <GameEffects::Modifiers::DynamicModifier::SubscribeToDesyncCallbacks()@plt>
    0x2331bc4: add    rsp,0x78
    0x2331bc8: pop    rbx
    0x2331bc9: pop    r12
    0x2331bcb: pop    r13
    0x2331bcd: pop    r14
    0x2331bcf: pop    r15
    0x2331bd1: pop    rbp
    0x2331bd2: ret
    0x2331bd3: mov    QWORD PTR [rsp],rax
    0x2331bd7: mov    rdi,r14
    0x2331bda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331bdf: jmp    2331be5
    0x2331be1: mov    QWORD PTR [rsp],rax
    0x2331be5: mov    rdi,rbp
    0x2331be8: call   1eb19a0 <std::__1::map<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject, GameEffects::Modifiers::DynamicModifierComparator, GameEffects::Memory::Allocator<std::__1::pair<std::__1::shared_ptr<GameEffects::IModifierObject> const, GameEffects::Modifiers::TrackedSubject> > >::~map()@plt>
    0x2331bed: jmp    2331bf3
    0x2331bef: mov    QWORD PTR [rsp],rax
    0x2331bf3: lea    rax,[rbx+0x1b0]
    0x2331bfa: mov    QWORD PTR [rsp+0x30],rax
    0x2331bff: lea    rbp,[rbx+0x1c0]
    0x2331c06: lea    r14,[rbx+0x1d0]
    0x2331c0d: lea    rdi,[rbx+0x1e8]
    0x2331c14: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2331c19: mov    rdi,r14
    0x2331c1c: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2331c21: mov    rdi,rbp
    0x2331c24: call   1f2f0b0 <std::__1::shared_ptr<GameEffects::IModifierEffect>::~shared_ptr()@plt>
    0x2331c29: mov    rdi,QWORD PTR [rsp+0x30]
    0x2331c2e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2331c33: mov    rdi,r12
    0x2331c36: call   1e0f340 <FAutoVariable<std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c3b: jmp    2331c51
    0x2331c3d: mov    QWORD PTR [rsp],rax
    0x2331c41: lea    rdi,[rsp+0x10]
    0x2331c46: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331c4b: jmp    2331c51
    0x2331c4d: mov    QWORD PTR [rsp],rax
    0x2331c51: mov    rdi,r15
    0x2331c54: call   1e7f7d0 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c59: mov    rdi,QWORD PTR [rsp+0x38]
    0x2331c5e: call   1f1f680 <FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c63: mov    rdi,QWORD PTR [rsp+0x40]
    0x2331c68: call   1fb8460 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c6d: mov    rdi,QWORD PTR [rsp+0x48]
    0x2331c72: call   1fb8460 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c77: mov    rdi,QWORD PTR [rsp+0x50]
    0x2331c7c: call   1fb8460 <FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c81: mov    rdi,QWORD PTR [rsp+0x58]
    0x2331c86: call   1e4c600 <FAutoVariable<int, GameEffects::Modifiers::DynamicModifier>::~FAutoVariable()@plt>
    0x2331c8b: mov    rdi,r13
    0x2331c8e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2331c93: mov    rdi,QWORD PTR [rsp+0x60]
    0x2331c98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331c9d: mov    rdi,QWORD PTR [rsp+0x68]
    0x2331ca2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331ca7: mov    rdi,QWORD PTR [rsp+0x70]
    0x2331cac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2331cb1: mov    rdi,rbx
    0x2331cb4: call   1e1d130 <GameEffects::IModifier::~IModifier()@plt>
    0x2331cb9: mov    rdi,QWORD PTR [rsp]
    0x2331cbd: call   1f76d40 <_Unwind_Resume@plt>
    0x2331cc2: mov    QWORD PTR [rsp],rax
    0x2331cc6: lea    rdi,[rsp+0x10]
    0x2331ccb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331cd0: jmp    2331c59
    0x2331cd2: mov    QWORD PTR [rsp],rax
    0x2331cd6: jmp    2331c59
    0x2331cd8: mov    QWORD PTR [rsp],rax
    0x2331cdc: lea    rdi,[rsp+0x10]
    0x2331ce1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331ce6: jmp    2331c63
    0x2331ceb: mov    QWORD PTR [rsp],rax
    0x2331cef: jmp    2331c63
    0x2331cf4: mov    QWORD PTR [rsp],rax
    0x2331cf8: lea    rdi,[rsp+0x10]
    0x2331cfd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d02: jmp    2331c6d
    0x2331d07: mov    QWORD PTR [rsp],rax
    0x2331d0b: jmp    2331c6d
    0x2331d10: mov    QWORD PTR [rsp],rax
    0x2331d14: lea    rdi,[rsp+0x10]
    0x2331d19: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d1e: jmp    2331c77
    0x2331d23: mov    QWORD PTR [rsp],rax
    0x2331d27: jmp    2331c77
    0x2331d2c: mov    QWORD PTR [rsp],rax
    0x2331d30: lea    rdi,[rsp+0x10]
    0x2331d35: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d3a: jmp    2331c81
    0x2331d3f: mov    QWORD PTR [rsp],rax
    0x2331d43: jmp    2331c81
    0x2331d48: mov    QWORD PTR [rsp],rax
    0x2331d4c: lea    rdi,[rsp+0x10]
    0x2331d51: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d56: jmp    2331c8b
    0x2331d5b: mov    QWORD PTR [rsp],rax
    0x2331d5f: jmp    2331c8b
    0x2331d64: mov    QWORD PTR [rsp],rax
    0x2331d68: jmp    2331c93
    0x2331d6d: mov    QWORD PTR [rsp],rax
    0x2331d71: jmp    2331c9d
    0x2331d76: mov    QWORD PTR [rsp],rax
    0x2331d7a: jmp    2331ca7
    0x2331d7f: mov    QWORD PTR [rsp],rax
    0x2331d83: jmp    2331cb1
    0x2331d88: mov    QWORD PTR [rsp],rax
    0x2331d8c: lea    rdi,[rsp+0x10]
    0x2331d91: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2331d96: jmp    2331c93
    */
    throw "TODO: reconstruct 0x2331920";
}
// XP2 pending 0x23334d0
c6::modifiers::DynamicModifier::~DynamicModifier() {
    /* XP2 assembly
    0x23334d0: push   rbx
    0x23334d1: mov    rbx,rdi
    0x23334d4: call   1efcbf0 <GameEffects::Modifiers::DynamicModifier::~DynamicModifier()@plt>
    0x23334d9: mov    rdi,rbx
    0x23334dc: pop    rbx
    0x23334dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23334d0";
}
// XP2 pending 0x2333060
const std::__1::string & c6::modifiers::DynamicModifier::ToString() const {
    /* XP2 assembly
    0x2333060: push   rbp
    0x2333061: push   r15
    0x2333063: push   r14
    0x2333065: push   r13
    0x2333067: push   r12
    0x2333069: push   rbx
    0x233306a: sub    rsp,0x148
    0x2333071: mov    rbx,rdi
    0x2333074: mov    al,BYTE PTR [rbx+0x1e8]
    0x233307a: test   al,0x1
    0x233307c: jne    2333085
    0x233307e: shr    al,1
    0x2333080: movzx  eax,al
    0x2333083: jmp    233308c
    0x2333085: mov    rax,QWORD PTR [rbx+0x1f0]
    0x233308c: lea    r14,[rbx+0x1e8]
    0x2333093: test   rax,rax
    0x2333096: jne    2333241
    0x233309c: lea    r12,[rsp+0xb0]
    0x23330a4: mov    rbp,QWORD PTR [rip+0x17ea20d]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23330ab: lea    r13,[rbp+0x40]
    0x23330af: mov    QWORD PTR [rsp+0x40],r13
    0x23330b4: lea    r15,[rsp+0x48]
    0x23330b9: mov    rax,QWORD PTR [rip+0x17e5188]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23330c0: lea    rcx,[rax+0x18]
    0x23330c4: mov    QWORD PTR [rsp+0x30],rcx
    0x23330c9: add    rax,0x40
    0x23330cd: mov    QWORD PTR [rsp+0xb0],rax
    0x23330d5: mov    QWORD PTR [rsp+0x38],0x0
    0x23330de: mov    rdi,r12
    0x23330e1: mov    rsi,r15
    0x23330e4: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23330e9: mov    QWORD PTR [rsp+0x138],0x0
    0x23330f5: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23330fa: mov    DWORD PTR [rsp+0x140],eax
    0x2333101: lea    rax,[rbp+0x18]
    0x2333105: mov    QWORD PTR [rsp+0x30],rax
    0x233310a: add    rbp,0x68
    0x233310e: mov    QWORD PTR [rsp+0xb0],rbp
    0x2333116: mov    QWORD PTR [rsp+0x40],r13
    0x233311b: mov    rdi,r15
    0x233311e: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x2333123: mov    rax,QWORD PTR [rip+0x17d9bae]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233312a: add    rax,0x10
    0x233312e: mov    QWORD PTR [rsp+0x48],rax
    0x2333133: xorps  xmm0,xmm0
    0x2333136: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233313e: movups XMMWORD PTR [rsp+0x88],xmm0
    0x2333146: mov    DWORD PTR [rsp+0xa8],0x18
    0x2333151: mov    rdi,rbx
    0x2333154: call   1e60910 <GameEffects::Modifiers::DynamicModifier::GetDefinition() const@plt>
    0x2333159: mov    rdi,QWORD PTR [rax]
    0x233315c: test   rdi,rdi
    0x233315f: je     2333177
    0x2333161: mov    rax,QWORD PTR [rdi]
    0x2333164: call   QWORD PTR [rax+0x10]
    0x2333167: mov    r12,rax
    0x233316a: test   BYTE PTR [r12],0x1
    0x233316f: jne    2333180
    0x2333171: add    r12,0x1
    0x2333175: jmp    2333185
    0x2333177: lea    r12,[rip+0xb6317c]        # 2e962fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbca>
    0x233317e: jmp    2333185
    0x2333180: mov    r12,QWORD PTR [r12+0x10]
    0x2333185: mov    rdi,rbx
    0x2333188: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x233318d: lea    rdi,[rsp+0x40]
    0x2333192: mov    esi,eax
    0x2333194: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x2333199: lea    rsi,[rip+0xc1ea5e]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x23331a0: mov    rdi,rax
    0x23331a3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23331a8: mov    rdi,rax
    0x23331ab: mov    rsi,r12
    0x23331ae: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23331b3: lea    rdi,[rsp+0x10]
    0x23331b8: mov    rsi,r15
    0x23331bb: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23331c0: test   BYTE PTR [r14],0x1
    0x23331c4: jne    23331df
    0x23331c6: lea    rdi,[r14+0x1]
    0x23331ca: mov    BYTE PTR [rsp+0xf],0x0
    0x23331cf: lea    rsi,[rsp+0xf]
    0x23331d4: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23331d9: mov    BYTE PTR [r14],0x0
    0x23331dd: jmp    2333200
    0x23331df: mov    rdi,QWORD PTR [rbx+0x1f8]
    0x23331e6: mov    BYTE PTR [rsp+0xf],0x0
    0x23331eb: lea    rsi,[rsp+0xf]
    0x23331f0: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23331f5: mov    QWORD PTR [rbx+0x1f0],0x0
    0x2333200: xor    esi,esi
    0x2333202: mov    rdi,r14
    0x2333205: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233320a: mov    rax,QWORD PTR [rsp+0x20]
    0x233320f: mov    QWORD PTR [r14+0x10],rax
    0x2333213: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x2333218: movups XMMWORD PTR [r14],xmm0
    0x233321c: xorps  xmm0,xmm0
    0x233321f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2333224: mov    QWORD PTR [rsp+0x20],0x0
    0x233322d: lea    rdi,[rsp+0x10]
    0x2333232: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2333237: lea    rdi,[rsp+0x30]
    0x233323c: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2333241: mov    rax,r14
    0x2333244: add    rsp,0x148
    0x233324b: pop    rbx
    0x233324c: pop    r12
    0x233324e: pop    r13
    0x2333250: pop    r14
    0x2333252: pop    r15
    0x2333254: pop    rbp
    0x2333255: ret
    0x2333256: mov    rdi,rax
    0x2333259: call   1fcd1f0 <__clang_call_terminate>
    0x233325e: jmp    233328d
    0x2333260: mov    rbx,rax
    0x2333263: mov    rsi,QWORD PTR [rip+0x17dbdce]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233326a: add    rsi,0x8
    0x233326e: lea    rdi,[rsp+0x30]
    0x2333273: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x2333278: jmp    233327d
    0x233327a: mov    rbx,rax
    0x233327d: mov    rdi,r12
    0x2333280: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x2333285: mov    rdi,rbx
    0x2333288: call   1f76d40 <_Unwind_Resume@plt>
    0x233328d: mov    rbx,rax
    0x2333290: lea    rdi,[rsp+0x30]
    0x2333295: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233329a: mov    rdi,rbx
    0x233329d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2333060";
}
// XP2 pending 0x2334270
void c6::modifiers::DynamicModifier::PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2334270: push   r15
    0x2334272: push   r14
    0x2334274: push   r13
    0x2334276: push   r12
    0x2334278: push   rbx
    0x2334279: sub    rsp,0x40
    0x233427d: mov    r14,rdx
    0x2334280: mov    r12,rsi
    0x2334283: mov    r15,rdi
    0x2334286: mov    rsi,QWORD PTR [r15+0x150]
    0x233428d: mov    rax,QWORD PTR [rsi]
    0x2334290: lea    rdi,[rsp+0x28]
    0x2334295: call   QWORD PTR [rax+0x38]
    0x2334298: test   BYTE PTR [rsp+0x28],0x1
    0x233429d: lea    rsi,[rsp+0x29]
    0x23342a2: cmovne rsi,QWORD PTR [rsp+0x38]
    0x23342a8: mov    rdi,r12
    0x23342ab: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x23342b0: mov    rdi,r12
    0x23342b3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23342b8: lea    rdx,[rip+0xc4ea07]        # 2f82cc6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x3c6>
    0x23342bf: mov    rdi,r12
    0x23342c2: mov    esi,eax
    0x23342c4: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23342c9: mov    rsi,QWORD PTR [r14]
    0x23342cc: test   rsi,rsi
    0x23342cf: je     233431a
    0x23342d1: mov    rax,QWORD PTR [rsi]
    0x23342d4: lea    rdi,[rsp+0x10]
    0x23342d9: call   QWORD PTR [rax+0x38]
    0x23342dc: test   BYTE PTR [rsp+0x10],0x1
    0x23342e1: je     23342ea
    0x23342e3: mov    rsi,QWORD PTR [rsp+0x20]
    0x23342e8: jmp    23342ef
    0x23342ea: lea    rsi,[rsp+0x11]
    0x23342ef: mov    rdi,r12
    0x23342f2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x23342f7: mov    rdi,r12
    0x23342fa: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23342ff: lea    rdx,[rip+0xb62007]        # 2e9630d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbdd>
    0x2334306: mov    rdi,r12
    0x2334309: mov    esi,eax
    0x233430b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2334310: lea    rdi,[rsp+0x10]
    0x2334315: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233431a: mov    rdi,QWORD PTR [r15+0x1b0]
    0x2334321: test   rdi,rdi
    0x2334324: je     233432f
    0x2334326: mov    rax,QWORD PTR [rdi]
    0x2334329: mov    rsi,r12
    0x233432c: call   QWORD PTR [rax+0x28]
    0x233432f: mov    rbx,QWORD PTR [r15+0x1c0]
    0x2334336: test   rbx,rbx
    0x2334339: je     233437e
    0x233433b: mov    rax,QWORD PTR [rbx]
    0x233433e: mov    r13,QWORD PTR [rax+0x40]
    0x2334342: mov    rdi,r15
    0x2334345: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x233434a: mov    rcx,QWORD PTR [r14]
    0x233434d: mov    QWORD PTR [rsp],rcx
    0x2334351: mov    rcx,QWORD PTR [r14+0x8]
    0x2334355: mov    QWORD PTR [rsp+0x8],rcx
    0x233435a: test   rcx,rcx
    0x233435d: je     2334368
    0x233435f: lock add QWORD PTR [rcx+0x8],0x1
    0x2334368: mov    rcx,rsp
    0x233436b: mov    rdi,rbx
    0x233436e: mov    rsi,r12
    0x2334371: mov    edx,eax
    0x2334373: call   r13
    0x2334376: mov    rdi,rsp
    0x2334379: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233437e: lea    rdi,[rsp+0x28]
    0x2334383: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2334388: add    rsp,0x40
    0x233438c: pop    rbx
    0x233438d: pop    r12
    0x233438f: pop    r13
    0x2334391: pop    r14
    0x2334393: pop    r15
    0x2334395: ret
    0x2334396: mov    rbx,rax
    0x2334399: mov    rdi,rsp
    0x233439c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23343a1: jmp    23343b7
    0x23343a3: jmp    23343b4
    0x23343a5: mov    rbx,rax
    0x23343a8: lea    rdi,[rsp+0x10]
    0x23343ad: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23343b2: jmp    23343b7
    0x23343b4: mov    rbx,rax
    0x23343b7: lea    rdi,[rsp+0x28]
    0x23343bc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23343c1: mov    rdi,rbx
    0x23343c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2334270";
}
// XP2 pending 0x23343d0
bool c6::modifiers::DynamicModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23343d0: push   rbp
    0x23343d1: push   r15
    0x23343d3: push   r14
    0x23343d5: push   r13
    0x23343d7: push   r12
    0x23343d9: push   rbx
    0x23343da: sub    rsp,0x28
    0x23343de: mov    r13,rcx
    0x23343e1: mov    r14,rdx
    0x23343e4: mov    r15,rsi
    0x23343e7: mov    r12,rdi
    0x23343ea: mov    rbp,QWORD PTR [r12+0x1c0]
    0x23343f2: mov    rax,QWORD PTR [rbp+0x0]
    0x23343f6: mov    rbx,QWORD PTR [rax+0x48]
    0x23343fa: mov    rax,QWORD PTR [r14]
    0x23343fd: mov    QWORD PTR [rsp+0x18],rax
    0x2334402: mov    rax,QWORD PTR [r14+0x8]
    0x2334406: mov    QWORD PTR [rsp+0x20],rax
    0x233440b: test   rax,rax
    0x233440e: je     2334419
    0x2334410: lock add QWORD PTR [rax+0x8],0x1
    0x2334419: mov    rdi,r12
    0x233441c: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334421: lea    rdx,[rsp+0x18]
    0x2334426: mov    rdi,rbp
    0x2334429: mov    rsi,r15
    0x233442c: mov    ecx,eax
    0x233442e: mov    r8,r13
    0x2334431: call   rbx
    0x2334433: mov    ebx,eax
    0x2334435: lea    rdi,[rsp+0x18]
    0x233443a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233443f: mov    bpl,0x1
    0x2334442: test   bl,bl
    0x2334444: jne    23344a7
    0x2334446: mov    rbp,r13
    0x2334449: mov    r13,QWORD PTR [r12+0x1b0]
    0x2334451: test   r13,r13
    0x2334454: je     23344a5
    0x2334456: mov    rax,QWORD PTR [r13+0x0]
    0x233445a: mov    rbx,QWORD PTR [rax+0x30]
    0x233445e: mov    rax,QWORD PTR [r14]
    0x2334461: mov    QWORD PTR [rsp+0x8],rax
    0x2334466: mov    rax,QWORD PTR [r14+0x8]
    0x233446a: mov    QWORD PTR [rsp+0x10],rax
    0x233446f: test   rax,rax
    0x2334472: je     233447d
    0x2334474: lock add QWORD PTR [rax+0x8],0x1
    0x233447d: mov    rdi,r12
    0x2334480: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334485: lea    rdx,[rsp+0x8]
    0x233448a: mov    rdi,r13
    0x233448d: mov    rsi,r15
    0x2334490: mov    ecx,eax
    0x2334492: mov    r8,rbp
    0x2334495: call   rbx
    0x2334497: mov    ebp,eax
    0x2334499: lea    rdi,[rsp+0x8]
    0x233449e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23344a3: jmp    23344a7
    0x23344a5: xor    ebp,ebp
    0x23344a7: mov    eax,ebp
    0x23344a9: add    rsp,0x28
    0x23344ad: pop    rbx
    0x23344ae: pop    r12
    0x23344b0: pop    r13
    0x23344b2: pop    r14
    0x23344b4: pop    r15
    0x23344b6: pop    rbp
    0x23344b7: ret
    0x23344b8: mov    rbx,rax
    0x23344bb: lea    rdi,[rsp+0x8]
    0x23344c0: jmp    23344ca
    0x23344c2: mov    rbx,rax
    0x23344c5: lea    rdi,[rsp+0x18]
    0x23344ca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23344cf: mov    rdi,rbx
    0x23344d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23343d0";
}
// XP2 pending 0x23344e0
bool c6::modifiers::DynamicModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, std::__1::string & value) const {
    /* XP2 assembly
    0x23344e0: push   rbp
    0x23344e1: push   r15
    0x23344e3: push   r14
    0x23344e5: push   r13
    0x23344e7: push   r12
    0x23344e9: push   rbx
    0x23344ea: sub    rsp,0x28
    0x23344ee: mov    r13,rcx
    0x23344f1: mov    r14,rdx
    0x23344f4: mov    r15,rsi
    0x23344f7: mov    r12,rdi
    0x23344fa: mov    rbp,QWORD PTR [r12+0x1c0]
    0x2334502: mov    rax,QWORD PTR [rbp+0x0]
    0x2334506: mov    rbx,QWORD PTR [rax+0x50]
    0x233450a: mov    rax,QWORD PTR [r14]
    0x233450d: mov    QWORD PTR [rsp+0x18],rax
    0x2334512: mov    rax,QWORD PTR [r14+0x8]
    0x2334516: mov    QWORD PTR [rsp+0x20],rax
    0x233451b: test   rax,rax
    0x233451e: je     2334529
    0x2334520: lock add QWORD PTR [rax+0x8],0x1
    0x2334529: mov    rdi,r12
    0x233452c: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334531: lea    rdx,[rsp+0x18]
    0x2334536: mov    rdi,rbp
    0x2334539: mov    rsi,r15
    0x233453c: mov    ecx,eax
    0x233453e: mov    r8,r13
    0x2334541: call   rbx
    0x2334543: mov    ebx,eax
    0x2334545: lea    rdi,[rsp+0x18]
    0x233454a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233454f: mov    bpl,0x1
    0x2334552: test   bl,bl
    0x2334554: jne    23345b7
    0x2334556: mov    rbp,r13
    0x2334559: mov    r13,QWORD PTR [r12+0x1b0]
    0x2334561: test   r13,r13
    0x2334564: je     23345b5
    0x2334566: mov    rax,QWORD PTR [r13+0x0]
    0x233456a: mov    rbx,QWORD PTR [rax+0x38]
    0x233456e: mov    rax,QWORD PTR [r14]
    0x2334571: mov    QWORD PTR [rsp+0x8],rax
    0x2334576: mov    rax,QWORD PTR [r14+0x8]
    0x233457a: mov    QWORD PTR [rsp+0x10],rax
    0x233457f: test   rax,rax
    0x2334582: je     233458d
    0x2334584: lock add QWORD PTR [rax+0x8],0x1
    0x233458d: mov    rdi,r12
    0x2334590: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x2334595: lea    rdx,[rsp+0x8]
    0x233459a: mov    rdi,r13
    0x233459d: mov    rsi,r15
    0x23345a0: mov    ecx,eax
    0x23345a2: mov    r8,rbp
    0x23345a5: call   rbx
    0x23345a7: mov    ebp,eax
    0x23345a9: lea    rdi,[rsp+0x8]
    0x23345ae: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23345b3: jmp    23345b7
    0x23345b5: xor    ebp,ebp
    0x23345b7: mov    eax,ebp
    0x23345b9: add    rsp,0x28
    0x23345bd: pop    rbx
    0x23345be: pop    r12
    0x23345c0: pop    r13
    0x23345c2: pop    r14
    0x23345c4: pop    r15
    0x23345c6: pop    rbp
    0x23345c7: ret
    0x23345c8: mov    rbx,rax
    0x23345cb: lea    rdi,[rsp+0x8]
    0x23345d0: jmp    23345da
    0x23345d2: mov    rbx,rax
    0x23345d5: lea    rdi,[rsp+0x18]
    0x23345da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23345df: mov    rdi,rbx
    0x23345e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23344e0";
}
// XP2 pending 0x241bd40
FAutoArchive & c6::modifiers::DynamicModifier::GetAutoArchive() {
    /* XP2 assembly
    0x241bd40: lea    rax,[rdi+0x48]
    0x241bd44: ret
    */
    throw "TODO: reconstruct 0x241bd40";
}
// XP2 pending 0x2333610
void c6::modifiers::DynamicModifier::CheckIntegrity() const {
    /* XP2 assembly
    0x2333610: ret
    */
    throw "TODO: reconstruct 0x2333610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifierComparator
// XP2 pending 0x23318c0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    /* XP2 assembly
    0x23318c0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    throw "TODO: reconstruct 0x23318c0";
}
// XP2 pending 0x23318d0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    /* XP2 assembly
    0x23318d0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    throw "TODO: reconstruct 0x23318d0";
}
// XP2 pending 0x23318e0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const {
    /* XP2 assembly
    0x23318e0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    throw "TODO: reconstruct 0x23318e0";
}
// XP2 pending 0x23318f0
bool c6::modifiers::DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const {
    /* XP2 assembly
    0x23318f0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    throw "TODO: reconstruct 0x23318f0";
}
// XP2 pending 0x2331900
bool c6::modifiers::DynamicModifierComparator::operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const {
    /* XP2 assembly
    0x2331900: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    throw "TODO: reconstruct 0x2331900";
}
// XP2 pending 0x2331910
bool c6::modifiers::DynamicModifierComparator::operator()(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const {
    /* XP2 assembly
    0x2331910: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    throw "TODO: reconstruct 0x2331910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::TrackedSubject
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject
// XP2 pending 0x23358c0
c6::modifiers::ModifierObject::~ModifierObject() {
    /* XP2 assembly
    0x23358c0: push   rbx
    0x23358c1: mov    rbx,rdi
    0x23358c4: mov    rax,QWORD PTR [rip+0x17d17ed]        # 3b070b8 <vtable for GameEffects::Objects::ModifierObject+0xde9d8>
    0x23358cb: add    rax,0x10
    0x23358cf: mov    QWORD PTR [rbx],rax
    0x23358d2: lea    rdi,[rbx+0xe0]
    0x23358d9: call   1e5f820 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x23358de: lea    rdi,[rbx+0x98]
    0x23358e5: call   1f47400 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::weak_ptr<GameEffects::IRequirementSet>, std::MSVC2012::Detail::_Uhash_compare<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::__1::equal_to<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >, std::__1::allocator<std::__1::pair<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > const, std::__1::weak_ptr<GameEffects::IRequirementSet> > >, false> >::~_Hash()@plt>
    0x23358ea: lea    rdi,[rbx+0x50]
    0x23358ee: call   1ee9ea0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::weak_ptr<GameEffects::IRequirement>, std::MSVC2012::Detail::_Uhash_compare<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, GameEffects::Objects::ModifierObject::LookupKeyHasher, std::__1::equal_to<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >, std::__1::allocator<std::__1::pair<std::__1::tuple<int, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > const, std::__1::weak_ptr<GameEffects::IRequirement> > >, false> >::~_Hash()@plt>
    0x23358f3: lea    rdi,[rbx+0x38]
    0x23358f7: call   1e08ec0 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, int> > >::~__vector_base()@plt>
    0x23358fc: lea    rdi,[rbx+0x20]
    0x2335900: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2335905: mov    rdi,rbx
    0x2335908: pop    rbx
    0x2335909: jmp    1e2e090 <GameEffects::IModifierObject::~IModifierObject()@plt>
    */
    throw "TODO: reconstruct 0x23358c0";
}
// XP2 pending 0x2335910
c6::modifiers::ModifierObject::~ModifierObject() {
    /* XP2 assembly
    0x2335910: ud2
    */
    throw "TODO: reconstruct 0x2335910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject::LookupKeyHasher
// XP2 pending 0x2336110
size_t GameEffects::Objects::ModifierObject::LookupKeyHasher::operator()(const GameEffects::Objects::ModifierObject::LookupKey & k) const {
    /* XP2 assembly
    0x2336110: push   rax
    0x2336111: mov    QWORD PTR [rsp],0x0
    0x2336119: mov    edx,DWORD PTR [rsi+0x4]
    0x233611c: mov    rdi,rsp
    0x233611f: call   1eee550 <void GameEffects::MakeHash<int, unsigned int>(unsigned long&, int const&, unsigned int)@plt>
    0x2336124: mov    rax,QWORD PTR [rsp]
    0x2336128: pop    rcx
    0x2336129: ret
    */
    throw "TODO: reconstruct 0x2336110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleModifierDefinition
// XP2 pending 0x2430c20
c6::modifiers::SimpleModifierDefinition::~SimpleModifierDefinition() {
    /* XP2 assembly
    0x2430c20: push   rbx
    0x2430c21: mov    rbx,rdi
    0x2430c24: mov    rax,QWORD PTR [rip+0x16d681d]        # 3b07448 <vtable for GameEffects::SimpleModifierDefinition+0xde958>
    0x2430c2b: add    rax,0x10
    0x2430c2f: mov    QWORD PTR [rbx],rax
    0x2430c32: lea    rdi,[rbx+0x68]
    0x2430c36: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430c3b: lea    rdi,[rbx+0x50]
    0x2430c3f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430c44: lea    rdi,[rbx+0x38]
    0x2430c48: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x2430c4d: lea    rdi,[rbx+0x18]
    0x2430c51: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430c56: mov    rdi,rbx
    0x2430c59: pop    rbx
    0x2430c5a: jmp    1eb4620 <GameEffects::IModifierDefinition::~IModifierDefinition()@plt>
    */
    throw "TODO: reconstruct 0x2430c20";
}
// XP2 pending 0x2430c60
c6::modifiers::SimpleModifierDefinition::~SimpleModifierDefinition() {
    /* XP2 assembly
    0x2430c60: push   rbx
    0x2430c61: mov    rbx,rdi
    0x2430c64: call   1ede820 <GameEffects::SimpleModifierDefinition::~SimpleModifierDefinition()@plt>
    0x2430c69: mov    rdi,rbx
    0x2430c6c: pop    rbx
    0x2430c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430c60";
}
#endif // XP2 scaffold
