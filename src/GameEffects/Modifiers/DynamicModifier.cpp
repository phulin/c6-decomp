#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "Localization/String.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "Serialization/ModifierStream.hpp"
#include "Serialization/ObjectStream.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/StringStream.hpp"

#include <bit>

namespace GameEffects {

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

} // namespace GameEffects

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23357f0
ModifierObject::ModifierObject() : Simulation::Requirements::ModifierObject{0} {}

// Linux XP2 RVA 0x2335960
bool ModifierObject::Equals(const ModifierObject& other) const { return Equal(other); }

ModifierObject::ModifierObject(Simulation::Modifiers::Id id) : Simulation::Requirements::ModifierObject{id} {}

bool ModifierObject::Equal(const ModifierObject& other) const {
    return GetTypeId() == other.GetTypeId() && instance_id == other.instance_id;
}

bool ModifierObject::Less(const ModifierObject& other) const {
    return *this < other;
}

// Linux XP2 RVA 0x2335920
Simulation::Modifiers::Object ModifierObject::GetPrimaryObject() { return std::static_pointer_cast<ModifierObject>(weak_from_this().lock()); }

// Linux XP2 RVA 0x2335940
Simulation::Modifiers::Id ModifierObject::GetInstanceId() const { return instance_id; }

// Linux XP2 RVA 0x2335950
void ModifierObject::SetInstanceId(Simulation::Modifiers::Id id) { instance_id = id; }

// Linux XP2 RVA 0x2335970
void ModifierObject::MarkAsOwner(Simulation::Modifiers::Id id) {
    const auto pos = std::lower_bound(owned_.begin(), owned_.end(), id);
    if (pos == owned_.end() || *pos != id) owned_.insert(pos, id);
}

// Linux XP2 RVA 0x23359c0
void ModifierObject::ClearOwner(Simulation::Modifiers::Id id) {
    const auto pos = std::lower_bound(owned_.begin(), owned_.end(), id);
    if (pos != owned_.end() && *pos == id) owned_.erase(pos);
}

// Linux XP2 RVA 0x2335a20
const std::vector<Simulation::Modifiers::Id>& ModifierObject::GetOwnedModifiers() const { return owned_; }

// Linux XP2 RVA 0x2335a30
void ModifierObject::MarkAsAffected(const std::string& name, Simulation::Modifiers::Id id) {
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
void ModifierObject::ClearAffected(Simulation::Modifiers::Id id) {
    std::erase_if(affected_,
        // Linux XP2 RVA 0x23f96c0
        [id](const auto& item) { return item.second == id; });
}

// Linux XP2 RVA 0x2335c10
void ModifierObject::GetModifiersAffecting(const std::string& name, std::vector<Simulation::Modifiers::Id>& out) const {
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
void ModifierObject::GetModifiersAffecting(std::vector<Simulation::Modifiers::Id>& out) const {
    out.reserve(affected_.size());
    for (const auto& item : affected_) out.push_back(item.second);
}

} // namespace GameEffects::Objects

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x2331890
bool DynamicModifierComparator::operator()(const Simulation::Modifiers::Object& a, const Simulation::Modifiers::Object& b) const {
    if (!a || !b) return !a && b;
    return *a < *b;
}

} // namespace GameEffects::Modifiers

namespace GameEffects {

// Linux XP2 RVA 0x2331500
Simulation::Modifiers::Id ModifierSystem::GetModifierAffectedByCount(const std::string& name, const Simulation::Modifiers::Object& subject) {
    std::vector<Simulation::Modifiers::Id> matches;
    if (subject) subject->GetModifiersAffecting(name, matches);
    return static_cast<Simulation::Modifiers::Id>(matches.size());
}

} // namespace GameEffects

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2430a90
Simulation::Requirements::Signal<const Simulation::Modifiers::Object&>& ModifierObject::GetOnDestroyed() { return destroyed_; }

} // namespace GameEffects::Objects

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2327030
SimpleCollection::SimpleCollection() = default;

// Linux XP2 RVA 0x23270e0
bool SimpleCollection::Initialize(Simulation::Modifiers::Object owner) {
    owner_ = std::move(owner);
    return OnInitialize();
}

// Linux XP2 RVA 0x2327020
const Simulation::Modifiers::Object& SimpleCollection::GetOwner() const { return owner_; }

// Linux XP2 RVA 0x23273b0
bool SimpleCollection::OnInitialize() { return true; }

// Linux XP2 RVA 0x2327150
bool SimpleCollection::IsStreamingCollection() const { return false; }

// Linux XP2 RVA 0x2327160
bool SimpleCollection::Items(Simulation::Modifiers::Objects& out) {
    out.clear();
    if (GetItems(out)) return true;
    out.clear();
    return false;
}

// Linux XP2 RVA 0x2326fc0
bool Owner::GetItems(Simulation::Modifiers::Objects& out) {
    out.reserve(1);
    out.push_back(GetOwner());
    return true;
}

// Linux XP2 RVA 0x2327240
bool SimpleCollection::References(const Simulation::Modifiers::Object& object) const {
    return object->GetInstanceId() == owner_->GetInstanceId();
}

// Linux XP2 RVA 0x2327270
void SimpleCollection::ObjectDestroyed(const Simulation::Modifiers::Object&) {}

// Linux XP2 RVA 0x2327280
Simulation::Requirements::Signal<>& SimpleCollection::GetOnChanged() { return changed_; }

// Linux XP2 RVA 0x2327290
Simulation::Requirements::Signal<const Simulation::Modifiers::Object&, bool>& SimpleCollection::GetOnItemsAddedOrRemoved() { return item_; }

// Linux XP2 RVA 0x23272a0
void SimpleCollection::AddItem(Simulation::Modifiers::Object object) {
    const auto keep_alive = weak_from_this().lock();
    item_.Emit(object, true);
}

// Linux XP2 RVA 0x2327300
void SimpleCollection::RemoveItem(Simulation::Modifiers::Object object) {
    const auto keep_alive = weak_from_this().lock();
    item_.Emit(object, false);
}

// Linux XP2 RVA 0x2327360
void SimpleCollection::Invalidate() {
    const auto keep_alive = weak_from_this().lock();
    changed_.Emit();
}

} // namespace GameEffects::Collections

namespace Simulation::Modifiers {

// Linux XP2 RVA 0x23315c0
TrackedSubject::TrackedSubject(GameEffects::Modifiers::DynamicModifier* modifier, Object object) : subject(std::move(object)) {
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

}

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x2331da0
void DynamicModifier::SubscribeToDesyncCallbacks() {
    for (auto& field : m_syncArchive.variables) {
        if (field.value == &m_Owner.m_value || field.value == &m_Definition.m_value ||
            field.value == &m_Subjects.m_value)
            field.onDeltaDesync = &ModifierSystem::DynamicModifierDesynced;
    }
}

} // namespace GameEffects::Modifiers

namespace Simulation::Modifiers {

// Linux XP2 RVA 0x2331780
TrackedSubject::~TrackedSubject() {
    if (destroyed) destroyed();
    if (changed) changed();
    requirements.reset();
}

}

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x2331920
DynamicModifier::DynamicModifier(GameEffects::Instance& gameEffects, DynamicModifierDummy_t)
    : m_IsDisabled("m_IsDisabled", m_syncArchive, true), m_GameEffects(&gameEffects) {
    SubscribeToDesyncCallbacks();
    m_syncArchive.loadFields = [](void* owner, Serialization::IStream& in) {
        auto& loaded = *static_cast<DynamicModifier*>(owner);
        in >> loaded.m_id.m_value >> loaded.m_IsActivated.m_value
           >> loaded.m_WasActivated.m_value >> loaded.m_IsDisabled.m_value;
        ModifierObjectReference object;
        ModifierDefinitionReference definition;
        in >> object;
        loaded.m_Owner.m_value = std::static_pointer_cast<Objects::ModifierObject>(std::move(object));
        in >> definition;
        loaded.m_Definition.m_value = std::static_pointer_cast<SimpleModifierDefinition>(std::move(definition));
        ModifierObjectReferenceList references;
        in >> references;
        auto& subjects = loaded.m_Subjects.m_value;
        subjects.clear();
        subjects.reserve(references.size());
        for (auto& subject : references)
            subjects.push_back(std::static_pointer_cast<Objects::ModifierObject>(std::move(subject)));
    };
}

// Linux XP2 RVA 0x241bd40
FAutoArchive& DynamicModifier::GetAutoArchive() { return m_syncArchive; }

// Linux XP2 RVA 0x2331e30
DynamicModifier::DynamicModifier(Simulation::Modifiers::Object owner, Simulation::Modifiers::Definition definition, Simulation::Modifiers::Effect effect, Simulation::Modifiers::Set owner_set,
                                 Simulation::Modifiers::Resolve resolve, std::shared_ptr<GameEffects::Collections::SimpleCollection> collection,
                                 std::function<void(Simulation::Modifiers::Id)> clear_modifier, GameEffects::Instance* gameEffects)
    : m_Owner("m_Owner", m_syncArchive, std::move(owner)),
      m_Definition("m_Definition", m_syncArchive, std::move(definition)),
      m_GameEffects(gameEffects), collection_(std::move(collection)), effect_(std::move(effect)),
      owner_set_(std::move(owner_set)), resolve_(std::move(resolve)) {
    SubscribeToDesyncCallbacks();
    const auto& key = m_Definition.m_value->GetOwnerRequirementSetId();
    if (!owner_set_ && !key.empty() && resolve_) {
        auto primary = m_Owner.m_value->GetPrimaryObject();
        owner_set_ = resolve_(primary, primary, key);
    }
    // Keep subscriptions local until all four succeed. The handle destructor
    // needs its signal alive even if a later subscription throws.
    GameCore::Message::Handle ownerChanged, collectionChanged, itemChanged;
    if (owner_set_) ownerChanged = owner_set_->GetOnStateChanged().SubscribeHandle(
        [this](const auto*, auto, auto) { OnOwnerRequirementSetStateChanged(); });
    if (collection_ && !m_Definition.m_value->IsRunOnce()) {
        collectionChanged = collection_->GetOnChanged().SubscribeHandle([this] { OnCollectionChanged(); });
        itemChanged = collection_->GetOnItemsAddedOrRemoved().SubscribeHandle(
            [this](const Simulation::Modifiers::Object& item, bool added) { OnCollectionItemAddedOrRemoved(item, added); });
    }
    if (m_Owner.m_value && clear_modifier) {
        owner_destroyed_ = m_Owner.m_value->GetOnDestroyed().SubscribeHandle(
            // Linux XP2 RVA 0x23f93e0
            [this, clear = std::move(clear_modifier)](const Simulation::Modifiers::Object&) { clear(GetInstanceId()); });
    }
    owner_changed_ = std::move(ownerChanged);
    collection_changed_ = std::move(collectionChanged);
    item_changed_ = std::move(itemChanged);
}

// Linux XP2 RVA 0x23334d0
// Linux XP2 RVA 0x2332d70
DynamicModifier::~DynamicModifier() {
    owner_destroyed_.Unsubscribe();
    owner_changed_.Unsubscribe();
    collection_changed_.Unsubscribe();
    item_changed_.Unsubscribe();
    if (effect_) {
        Deactivate();
        tracked_.clear();
        if (GetOwner() && GetInstanceId() != 0) m_Owner.edit()->ClearOwner(GetInstanceId());
    }
    m_syncArchive.Close();
}

// Linux XP2 RVA 0x2330410
const Simulation::Modifiers::Object& DynamicModifier::GetOwner() const { return m_Owner.m_value; }

// Linux XP2 RVA 0x2330420
const Simulation::Modifiers::Definition& DynamicModifier::GetDefinition() const { return m_Definition.m_value; }

// Linux XP2 RVA 0x2330430
Simulation::Modifiers::Objects DynamicModifier::GetSubjects() const { return m_Subjects.m_value; }

// Linux XP2 RVA 0x2330450
Simulation::Modifiers::Objects DynamicModifier::GetTrackedObjects() const {
    Simulation::Modifiers::Objects out;
    for (const auto& [key, entry] : tracked_) if (!entry.ignored) out.push_back(key);
    return out;
}

// Linux XP2 RVA 0x2330560
Simulation::Modifiers::Objects DynamicModifier::GetIgnoredObjects() const {
    Simulation::Modifiers::Objects out;
    for (const auto& [key, entry] : tracked_) if (entry.ignored) out.push_back(entry.subject);
    return out;
}

// Linux XP2 RVA 0x2330670
bool DynamicModifier::IsActivated() const { return m_IsActivated.m_value; }

// Linux XP2 RVA 0x2330680
bool DynamicModifier::WasActivated() const { return m_WasActivated.m_value; }

// Linux XP2 RVA 0x2330690
Simulation::Modifiers::Id DynamicModifier::GetInstanceId() const { return m_id.m_value; }

// Linux XP2 RVA 0x23334f0
void DynamicModifier::SetInstanceId(Simulation::Modifiers::Id id) {
    m_id.edit() = id;
    m_syncArchive.SetID(GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), static_cast<unsigned>(id), GameCore::Player::ComponentID::MODIFIER_DYNAMIC}.GetBits());
    m_syncArchive.getHeader().SetPriority(7);
    m_syncArchive.debug_full_payload_delta_union = true;
    m_Owner.edit()->MarkAsOwner(GetInstanceId());
}

// Linux XP2 RVA 0x2333590
bool DynamicModifier::References(const Simulation::Modifiers::Object& object) const {
    if (!object) return false;
    return object->GetInstanceId() == m_Owner.m_value->GetInstanceId() || tracked_.contains(object) ||
        std::binary_search(m_Subjects.m_value.begin(), m_Subjects.m_value.end(), object, DynamicModifierComparator{});
}

// Linux XP2 RVA 0x2334200
const Simulation::Modifiers::Set& DynamicModifier::GetOwnerRequirementSet() const { return owner_set_; }

// Linux XP2 RVA 0x2334210
Simulation::Modifiers::Set DynamicModifier::GetTrackedObjectRequirementSet(const Simulation::Modifiers::Object& object) const {
    const auto it = tracked_.find(object);
    return it == tracked_.end() ? nullptr : it->second.requirements;
}

// Linux XP2 RVA 0x2333620
bool DynamicModifier::LoadState(Simulation::Modifiers::Objects subjects, Simulation::Modifiers::Objects tracked, const Simulation::Modifiers::Objects& ignored,
                                bool active, bool was_active) {
    const DynamicModifierComparator less;
    for (auto* list : {&subjects, &tracked}) {
        std::erase_if(*list,
            // Linux XP2 RVA 0x23f94a0
            [](const Simulation::Modifiers::Object& object) { return !object; });
        std::sort(list->begin(), list->end(), less);
    }
    for (const auto& object : ignored) if (object) Track(object, true);
    for (const auto& subject : subjects) {
        subject->MarkAsAffected(m_Definition.m_value->GetId(), GetInstanceId());
        auto [it, inserted] = tracked_.try_emplace(subject, this, subject);
        if (inserted) it->second.applied = !m_Definition.m_value->IsRepeatable();
        auto [first, last] = std::equal_range(tracked.begin(), tracked.end(), subject, less);
        if (first == last) tracked.insert(first, subject);
    }
    m_Subjects.edit() = std::move(subjects);
    m_IsActivated.edit() = active;
    m_WasActivated.edit() = was_active;
    if (m_IsActivated.m_value != OwnerRequirementsMet()) {
        if (m_IsActivated.m_value) Deactivate();
        else Activate();
    } else if (m_IsActivated.m_value) {
        if (effect_->before_update) effect_->before_update(GetInstanceId());
        UpdateTrackedSubjects(tracked);
        if (m_IsActivated.m_value && !m_Definition.m_value->IsRunOnce()) TrackSubjectsFromCollection();
        if (effect_->after_update) effect_->after_update(GetInstanceId());
    }
    return true;
}

// Linux XP2 RVA 0x2333b20
bool DynamicModifier::OwnerRequirementsMet() const {
    return !owner_set_ || owner_set_->IsMet() || owner_set_->IsTriggered();
}

// Linux XP2 RVA 0x23345f0
void DynamicModifier::Disable() { m_IsDisabled.edit() = true; }

void DynamicModifier::Refresh() {
    if (effect_->before_update) effect_->before_update(GetInstanceId());
    TrackSubjectsFromCollection();
    if (effect_->after_update) effect_->after_update(GetInstanceId());
}

// Linux XP2 RVA 0x2332b90
void DynamicModifier::OnOwnerRequirementSetStateChanged() {
    if (m_IsDisabled.m_value) return;
    if (!OwnerRequirementsMet()) Deactivate();
    else if (!IsActivated()) Activate();
    else Refresh();
}

// Linux XP2 RVA 0x2332c30
void DynamicModifier::OnCollectionChanged() {
    if (m_IsDisabled.m_value || !OwnerRequirementsMet() || !IsActivated() || m_Definition.m_value->IsRunOnce()) return;
    Refresh();
}

// Linux XP2 RVA 0x2332cc0
void DynamicModifier::OnCollectionItemAddedOrRemoved(const Simulation::Modifiers::Object& object, bool added) {
    if (m_IsDisabled.m_value || !IsActivated() || !OwnerRequirementsMet()) return;
    const auto id = GetInstanceId();
    if (effect_->before_update) effect_->before_update(id);
    if (added) AddTrackedSubject(object);
    else RemoveTrackedSubject(object);
    if (effect_->after_update) effect_->after_update(id);
}

Simulation::Modifiers::TrackedSubject& DynamicModifier::Track(const Simulation::Modifiers::Object& object, bool ignore) {
    auto [it, inserted] = tracked_.try_emplace(object, this, object);
    if (inserted) it->second.ignored = ignore;
    return it->second;
}

// Linux XP2 RVA 0x2333b50
void DynamicModifier::Activate() {
    if (m_IsDisabled.m_value || m_IsActivated.m_value || !OwnerRequirementsMet()) return;
    m_IsActivated.edit() = true;
    if (effect_->activate) effect_->activate(GetInstanceId());
    if (!m_WasActivated.m_value && m_Definition.m_value->IsNewOnly()) {
        if (collection_) {
            Simulation::Modifiers::Objects items;
            if (collection_->Items(items)) {
                for (const auto& item : items) if (item) Track(item, true);
            }
        } else {
            Track(m_Owner.m_value, true);
        }
    }
    Refresh();
    m_WasActivated.edit() = true;
}

void DynamicModifier::DrainSubjects() {
    auto snapshot = std::exchange(m_Subjects.edit(), {});
    for (const auto& object : snapshot) if (object) RemoveEffect(object);
}

// Linux XP2 RVA 0x23332b0
void DynamicModifier::Deactivate() {
    if (m_IsDisabled.m_value || !m_IsActivated.m_value) return;
    m_IsActivated.edit() = false;
    const bool permanent = m_Definition.m_value->IsPermanent();
    std::erase_if(tracked_, [permanent](const auto& pair) {
        const auto& entry = pair.second;
        return !entry.ignored && !(permanent && entry.applied);
    });
    if (!permanent) DrainSubjects();
    if (effect_->deactivate) effect_->deactivate(GetInstanceId());
}

// Linux XP2 RVA 0x2333f20
void DynamicModifier::TrackSubjectsFromCollection() {
    if (!collection_) {
        UpdateTrackedSubjects({m_Owner.m_value});
        return;
    }
    if (collection_->IsStreamingCollection() || pending_++ != 0) return;
    do {
        Simulation::Modifiers::Objects items;
        if (collection_->Items(items)) {
            std::sort(items.begin(), items.end(), DynamicModifierComparator{});
            UpdateTrackedSubjects(items);
        }
    } while (--pending_ > 0);
}

// Linux XP2 RVA 0x2333df0
void DynamicModifier::UpdateTrackedSubjects(const Simulation::Modifiers::Objects& items) {
    const bool permanent = m_Definition.m_value->IsPermanent();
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
void DynamicModifier::AddTrackedSubject(const Simulation::Modifiers::Object& object) {
    auto& entry = Track(object, false);
    const auto& name = m_Definition.m_value->GetSubjectRequirementSetId();
    if (!entry.ignored && !entry.requirements && !name.empty()) {
        if (resolve_) entry.requirements = resolve_(m_Owner.m_value->GetPrimaryObject(), object, name);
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
void DynamicModifier::OnSubjectRequirementSetStateChanged(const GameEffects::RequirementSets::SimpleRequirementSet* source) {
    if (!source) return;
    const auto& subject = source->GetSubject();
    const auto it = std::find_if(tracked_.begin(), tracked_.end(), [&](const auto& pair) {
        return pair.first == subject;
    });
    if (it != tracked_.end()) CheckApplyEffects(it->second);
}

// Linux XP2 RVA 0x2334fb0
void DynamicModifier::RemoveTrackedSubject(const Simulation::Modifiers::Object& object) {
    const auto it = tracked_.find(object);
    if (it != tracked_.end()) {
        RemoveEffects(it->second);
        tracked_.erase(it);
    }
}

// Linux XP2 RVA 0x2334610
void DynamicModifier::ObjectDestroyed(const Simulation::Modifiers::Object& object) {
    if (!object) return;
    const auto it = tracked_.find(object);
    if (it != tracked_.end()) {
        if (!m_IsDisabled.m_value && m_IsActivated.m_value && !object->temporary) RemoveEffects(it->second);
        tracked_.erase(it);
    }
    const auto [first, last] = std::equal_range(
        m_Subjects.m_value.begin(), m_Subjects.m_value.end(), object, DynamicModifierComparator{});
    if (first != last) m_Subjects.edit().erase(first);
}

// Linux XP2 RVA 0x2334a90
bool DynamicModifier::CheckApplyEffects(Simulation::Modifiers::TrackedSubject& entry) {
    if (m_IsDisabled.m_value || !m_IsActivated.m_value || entry.ignored) return false;
    const bool owner_trigger = owner_set_ && owner_set_->IsTriggered();
    const bool met = !entry.requirements || entry.requirements->IsMet();
    const bool subject_trigger = entry.requirements && entry.requirements->IsTriggered();
    if (!met && !subject_trigger) {
        if (entry.requirements->GetState() == GameEffects::RequirementState::NeverMet) {
            if (auto unsubscribe = std::exchange(entry.changed, {})) unsubscribe();
            entry.requirements.reset();
            entry.ignored = true;
        }
        RemoveEffects(entry);
        return false;
    }
    if (entry.applied && !owner_trigger && !subject_trigger) return false;
    const auto [first, last] = std::equal_range(
        m_Subjects.m_value.begin(), m_Subjects.m_value.end(), entry.subject, DynamicModifierComparator{});
    if (first == last) m_Subjects.edit().insert(first, entry.subject);
    if (!m_Definition.m_value->IsRepeatable()) entry.applied = true;
    ApplyEffect(entry.subject);
    return true;
}

// Linux XP2 RVA 0x23348b0
void DynamicModifier::ApplyEffect(const Simulation::Modifiers::Object& subject) {
    const auto& name = GetDefinition()->GetId();
    subject->MarkAsAffected(name, GetInstanceId());
    if (m_IsDisabled.m_value) return;
    const auto limit = m_Definition.m_value->GetSubjectStackLimit();
    if (limit && GameEffects::ModifierSystem::GetModifierAffectedByCount(name, subject) > limit) return;
    effect_->apply(subject, GetInstanceId());
}

// Linux XP2 RVA 0x2334060
void DynamicModifier::RemoveEffect(const Simulation::Modifiers::Object& subject) {
    subject->ClearAffected(GetInstanceId());
    const auto limit = m_Definition.m_value->GetSubjectStackLimit();
    if (limit && GameEffects::ModifierSystem::GetModifierAffectedByCount(m_Definition.m_value->GetId(), subject) >= limit) return;
    effect_->remove(subject, GetInstanceId());
}

// Linux XP2 RVA 0x2334770
void DynamicModifier::RemoveEffects(Simulation::Modifiers::TrackedSubject& entry) {
    if (m_IsDisabled.m_value || m_Definition.m_value->IsPermanent() || !entry.subject || !entry.applied) return;
    entry.applied = false;
    const auto [first, last] = std::equal_range(
        m_Subjects.m_value.begin(), m_Subjects.m_value.end(), entry.subject, DynamicModifierComparator{});
    if (first != last) m_Subjects.edit().erase(first);
    RemoveEffect(entry.subject);
}

// Linux XP2 RVA 0x2334c00
void DynamicModifier::RemoveAllEffects() {
    if (m_IsDisabled.m_value || m_Definition.m_value->IsPermanent()) return;
    auto snapshot = std::exchange(m_Subjects.edit(), {});
    for (auto& [_, entry] : tracked_) entry.applied = false;
    for (const auto& object : snapshot) if (object) RemoveEffect(object);
}

} // namespace GameEffects::Modifiers

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2326fa0
const char* Owner::GetTypeName() { return "COLLECTION_OWNER"; }

// Linux XP2 RVA 0x2326fb0
void Owner::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2327210
void SimpleCollection::PushTextArguments(GameEffects::LocalizedString & str) const {

}

// Linux XP2 RVA 0x2327220
bool SimpleCollection::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x2327230
bool SimpleCollection::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

} // namespace GameEffects::Collections

namespace GameEffects::Factories {

// Linux XP2 RVA 0x23280c0
bool DynamicModifierFactory::ExtendArguments(GameEffects::ModifierDefinitionReference & definition) const {
    if (!effect || !effect->native || !definition) return false;
    TypeInfo info;
    effect->native->GetTypeInfo(info);
    auto& arguments = definition->EditArguments();
    bool extended = false;
    for (const auto& field : info.GetArguments()) {
        if (!field.HasDefaultValue()) continue;
        if (std::any_of(arguments.begin(), arguments.end(),
                // Linux XP2 RVA 0x23f9180
                [&field](const ArgumentDefinition& arg) { return arg.name == field.GetName(); })) continue;
        arguments.emplace_back(field.GetName(), field.GetDefaultValue());
        extended = true;
    }
    return extended;
}

// Linux XP2 RVA 0x2430a70
DynamicModifierFactory::~DynamicModifierFactory() = default;

} // namespace GameEffects::Factories

namespace GameEffects {

// Linux XP2 RVA 0x232ec40
ModifierLibrary::ModifierLibrary(Instance& gameEffects) : m_GameEffects(&gameEffects) {}

// Linux XP2 RVA 0x232ec80
// Linux XP2 RVA 0x232ec60
ModifierLibrary::~ModifierLibrary() = default;

// Linux XP2 RVA 0x232f040
ModifierSystem::~ModifierSystem() = default;

namespace {
// Linux Civ6 VA 0x3c451aa
void loadArchiveHeader(FAutoArchiveHeader& header, Serialization::IStream& in) {
    long id{};
    in >> id >> header.m_priority;
    header.m_id = std::bit_cast<std::uint64_t>(id);
    std::string name;
    Simulation::MessageStream::ReadString(in.bytes, name);
    header.m_typeName.assign(name.data(), name.size());
}
}

// Linux XP2 RVA 0x232ffd0
FAutoArchive* ModifierSystem::CreateDynamicModifier(FAutoArchiveHeader&, Serialization::IStream& archiveData) {
    auto& effects = *GameCore::Context::Globals::GetGame()->effects;
    Modifiers::DynamicModifier loaded(effects, Modifiers::DynamicModifierDummy_t{});
    // Civ6 VA 0x3c45a9a loads the embedded header before the bound fields.
    loadArchiveHeader(loaded.GetAutoArchive().getHeader(), archiveData);
    loaded.GetAutoArchive().load(archiveData);
    loaded.GetAutoArchive().SetID(0xffffffffu);
    auto& system = GameCore::Context::Globals::GetGame()->effects->GetModifierSystem();
    auto result = system.AttachModifierWithState(loaded.GetOwner(), loaded.GetDefinition(),
        loaded.GetSubjects(), loaded.GetTrackedObjects(), loaded.GetIgnoredObjects(),
        loaded.IsActivated(), loaded.WasActivated(), loaded.GetInstanceId());
    return result.code == 0 ? &result.modifier->GetAutoArchive() : nullptr;
}

// Linux XP2 RVA 0x23306a0
bool ModifierSystem::DestroyDynamicModifier(FAutoArchiveHeader& destroyArchive) {
    const auto id = GameCore::Player::ComponentID{destroyArchive.GetID()}.GetID();
    auto modifier = GameCore::Context::Globals::GetGame()->effects->GetModifierSystem().GetModifier(
        std::bit_cast<int>(id));
    if (!modifier) return false;
    modifier->Disable();
    GameCore::Context::Globals::GetGame()->effects->GetModifierSystem().ClearModifier(modifier);
    return true;
}

// Linux XP2 RVA 0x23307d0
void ModifierSystem::DynamicModifierDesynced(FAutoVariableBase* desyncedVariable) {
    const auto* delta = dynamic_cast<FAutoArchive::DeltaVariable*>(desyncedVariable);
    if (!delta) return;
    auto& archive = delta->archive;
    const auto id = GameCore::Player::ComponentID{archive.GetID()}.GetID();
    auto* game = GameCore::Context::Globals::GetGame();
    if (!game || !game->effects) return;
    auto& system = game->effects->GetModifierSystem();
    auto modifier = system.GetModifier(std::bit_cast<int>(id));
    if (!modifier) {
        // XP2 logs missing desynced modifier to net_message_debug.log via Platform::LogEvent.
        return;
    }
    auto owner = modifier->GetOwner();
    auto definition = modifier->GetDefinition();
    auto subjects = modifier->GetSubjects();
    auto tracked = modifier->GetTrackedObjects();
    auto ignored = modifier->GetIgnoredObjects();
    const bool isActivated = modifier->IsActivated();
    const bool wasActivated = modifier->WasActivated();
    modifier->Disable();
    system.ClearModifier(modifier);
    modifier.reset();
    (void)system.AttachModifierWithState(
        owner, std::move(definition), std::move(subjects), std::move(tracked),
        std::move(ignored), isActivated, wasActivated, std::bit_cast<int>(id));
}

} // namespace GameEffects

namespace GameEffects::Modifiers {

// XP2 pending 0x2333060
const std::string & DynamicModifier::ToString() const {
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
    ::xp2::unimplemented(0x2333060);
}

// Linux XP2 RVA 0x2333610
void DynamicModifier::CheckIntegrity() const {}

// Linux XP2 RVA 0x2334270
void DynamicModifier::PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const {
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
    auto appendName = [&](const ModifierObjectReference& object, const char* name) {
        const auto* player = dynamic_cast<const Objects::Player*>(object.get());
        str << (player ? player->GetName().c_str() : "");
        str.arguments.back().name = name;
    };
    appendName(GetOwner(), "OwnerName");
    if (subject) appendName(subject, "SubjectName");
    if (collection_) collection_->PushTextArguments(str);
    if (effect_ && effect_->instance)
        effect_->instance->PushTextArguments(str, GetInstanceId(), subject);
}

// Linux XP2 RVA 0x23343d0
bool DynamicModifier::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const {
    if (effect_ && effect_->instance &&
        effect_->instance->GetMetaDataValue(fieldName, subject, GetInstanceId(), value)) return true;
    return collection_ && collection_->GetMetaDataValue(fieldName, subject, GetInstanceId(), value);
}

// Linux XP2 RVA 0x23344e0
bool DynamicModifier::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, std::string & value) const {
    if (effect_ && effect_->instance &&
        effect_->instance->GetMetaDataValue(fieldName, subject, GetInstanceId(), value)) return true;
    return collection_ && collection_->GetMetaDataValue(fieldName, subject, GetInstanceId(), value);
}

// XP2 pending 0x23318c0
bool DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    /* XP2 assembly
    0x23318c0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    ::xp2::unimplemented(0x23318c0);
}

// XP2 pending 0x23318d0
bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const {
    /* XP2 assembly
    0x23318d0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    ::xp2::unimplemented(0x23318d0);
}

// XP2 pending 0x23318e0
bool DynamicModifierComparator::operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const {
    /* XP2 assembly
    0x23318e0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    ::xp2::unimplemented(0x23318e0);
}

// XP2 pending 0x23318f0
bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const {
    /* XP2 assembly
    0x23318f0: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    ::xp2::unimplemented(0x23318f0);
}

// XP2 pending 0x2331900
bool DynamicModifierComparator::operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const {
    /* XP2 assembly
    0x2331900: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    ::xp2::unimplemented(0x2331900);
}

// XP2 pending 0x2331910
bool DynamicModifierComparator::operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const {
    /* XP2 assembly
    0x2331910: jmp    1e934c0 <GameEffects::Modifiers::DynamicModifierComparator::operator()(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    */
    ::xp2::unimplemented(0x2331910);
}

} // namespace GameEffects::Modifiers

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2336110
size_t ModifierObject::LookupKeyHasher::operator()(const LookupKey& k) const {
    std::uint64_t seed = 0;
    MakeHash(seed, std::get<0>(k), std::get<1>(k));
    return seed;
}

} // namespace GameEffects::Objects
