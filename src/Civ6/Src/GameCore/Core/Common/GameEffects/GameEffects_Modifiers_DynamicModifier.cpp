#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include <utility>

// Keep the original getters above this include: their emitted code depends on
// the same declaration visibility as the existing reconstruction.
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

#include <algorithm>

#include <functional>

#include <sstream>

namespace GameEffects::Logging {

void DetachingModifier(const std::string&, const std::string&);

void AttachingModifierWithState(const std::string&, const GameEffects::ModifierDefinitionReference&,
                                const std::string&, unsigned int, bool, bool);

void AttachingModifierWithStatePostReconcile(const std::string&,
                                             const GameEffects::ModifierDefinitionReference&,
                                             unsigned int, unsigned int);

void LogWarning(const std::string&);

void RemovingEffect(const std::string&, const std::string&);

void FailedToRemoveEffect(const std::string&, const std::string&);

void ApplyingEffect(const std::string&, const std::string&);

void FailedToApplyEffect(const std::string&, const std::string&);

} // namespace GameEffects::Logging

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x23315c0
TrackedSubject::TrackedSubject(GameEffects::Modifiers::DynamicModifier * modifier,
                               GameEffects::ModifierObjectReference subject)
    : Subject(std::move(subject)), EffectApplied(false), Ignored(false) {
    if (Subject) {
        SubjectDestroyedEventHandle = Subject->GetOnDestroyed().Subscribe(
            // Linux XP2 RVA 0x23f9300
            [modifier](const GameEffects::ModifierObjectReference & target) {
                modifier->DynamicModifier::ObjectDestroyed(target);
            });
    }
}

// Linux XP2 RVA 0x23316e0
TrackedSubject::TrackedSubject(GameEffects::Modifiers::TrackedSubject && rhs)
    : Subject(std::move(rhs.Subject)),
      SubjectDestroyedEventHandle(std::move(rhs.SubjectDestroyedEventHandle)),
      RequirementSet(std::move(rhs.RequirementSet)),
      RequirementSetOnChangedHandle(std::move(rhs.RequirementSetOnChangedHandle)),
      EffectApplied(rhs.EffectApplied),
      Ignored(rhs.Ignored) {}

// Linux XP2 RVA 0x2331780
TrackedSubject::~TrackedSubject() {
    SubjectDestroyedEventHandle.Unsubscribe();
    RequirementSetOnChangedHandle.Unsubscribe();
    RequirementSet = GameEffects::RequirementSetReference();
    Subject = GameEffects::ModifierObjectReference();
}

// Linux XP2 RVA 0x2332d70
DynamicModifier::~DynamicModifier() {
    m_OwnerDestroyedEventHandle.Unsubscribe();
    m_OwnerRequirementSetStateChangedHandle.Unsubscribe();
    m_OnCollectionChangedEventHandle.Unsubscribe();
    m_OnCollectionItemsAddedOrRemovedHandle.Unsubscribe();
    if (m_Effect) {
        if (m_Owner.get())
            GameEffects::Logging::DetachingModifier(DynamicModifier::ToString(), m_Owner.get()->ToString());
        else
            GameEffects::Logging::DetachingModifier(DynamicModifier::ToString(), "No Owner");
        DynamicModifier::Deactivate();
        m_TrackedSubjects.clear();
        if (m_Owner.get() && m_id != 0) m_Owner.edit()->ClearOwner(m_id.get());
    }
}

} // namespace GameEffects::Modifiers

// Linux XP2 RVA 0x2330690
int GameEffects::Modifiers::DynamicModifier::GetInstanceId() const { return m_id.get(); }

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x23334f0
void DynamicModifier::SetInstanceId(int id) {
    CopyAssignment(m_id, id);
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        static_cast<GameCore::PlayerTypes>(-1), static_cast<unsigned>(m_id.get()),
        GameCore::Player::ComponentID::MODIFIER_DYNAMIC).GetBits());
    m_syncArchive.getHeader().SetPriority(7);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
    m_Owner.edit()->MarkAsOwner(m_id.get());
}

// Linux XP2 RVA 0x2330420
const GameEffects::ModifierDefinitionReference& DynamicModifier::GetDefinition() const { return m_Definition.get(); }

DynamicModifier::DynamicModifier(GameEffects::Instance& gameEffects, DynamicModifierDummy_t)
    : m_syncArchive(*this, AutoVariableString("DynamicModifier"), AutoVariable::GetSyncManager()),
      m_id(AutoVariableString("m_id"), m_syncArchive, 0, false),
      m_IsActivated(AutoVariableString("m_IsActivated"), m_syncArchive, false, false),
      m_WasActivated(AutoVariableString("m_WasActivated"), m_syncArchive, false, false),
      m_IsDisabled(AutoVariableString("m_IsDisabled"), m_syncArchive, true, false),
      m_Owner(AutoVariableString("m_Owner"), m_syncArchive),
      m_Definition(AutoVariableString("m_Definition"), m_syncArchive),
      m_Subjects(AutoVariableString("m_Subjects"), m_syncArchive),
      m_GameEffects(gameEffects),
      m_IteratingCollectionCounter(0) {
    SubscribeToDesyncCallbacks();
}

DynamicModifier::DynamicModifier(GameEffects::Instance& gameEffects,
                                 const GameEffects::ModifierObjectReference& owner,
                                 const GameEffects::ModifierDefinitionReference& definition,
                                 const GameEffects::ModifierCollectionReference& collection,
                                 const GameEffects::ModifierEffectReference& effect)
    : m_syncArchive(*this, AutoVariableString("DynamicModifier"), AutoVariable::GetSyncManager()),
      m_id(AutoVariableString("m_id"), m_syncArchive, 0, false),
      m_IsActivated(AutoVariableString("m_IsActivated"), m_syncArchive, false, false),
      m_WasActivated(AutoVariableString("m_WasActivated"), m_syncArchive, false, false),
      m_IsDisabled(AutoVariableString("m_IsDisabled"), m_syncArchive, false, false),
      m_Owner(AutoVariableString("m_Owner"), m_syncArchive, owner, false),
      m_Definition(AutoVariableString("m_Definition"), m_syncArchive, definition, false),
      m_Subjects(AutoVariableString("m_Subjects"), m_syncArchive),
      m_GameEffects(gameEffects),
      m_Collection(collection),
      m_Effect(effect),
      m_IteratingCollectionCounter(0) {
    SubscribeToDesyncCallbacks();

    const std::string ownerRequirementSetId = m_Definition.get()->GetOwnerRequirementSetId();
    if (!ownerRequirementSetId.empty()) {
        auto& requirementSystem = m_GameEffects.GetRequirementSystem();
        auto ownerPrimaryObject = m_Owner.get()->GetPrimaryObject();
        m_OwnerRequirementSet = requirementSystem.GetRequirementSet(
            ownerPrimaryObject, ownerPrimaryObject, ownerRequirementSetId);
        if (m_OwnerRequirementSet) {
            m_OwnerRequirementSetStateChangedHandle = m_OwnerRequirementSet->GetOnStateChanged().Subscribe(
                std::bind(&DynamicModifier::OnOwnerRequirementSetStateChanged, this));
        }
    }
    if (m_Collection && !m_Definition.get()->IsRunOnce()) {
        m_OnCollectionChangedEventHandle = m_Collection->GetOnChanged().Subscribe(
            GameCore::Message::Slot<DynamicModifier, void>(this, &DynamicModifier::OnCollectionChanged));
        m_OnCollectionItemsAddedOrRemovedHandle = m_Collection->GetOnItemsAddedOrRemoved().Subscribe(
            GameCore::Message::Slot<DynamicModifier, void, GameEffects::ModifierObjectReference&, bool>(
                this, &DynamicModifier::OnCollectionItemAddedOrRemoved));
    }
    if (owner) {
        m_OwnerDestroyedEventHandle = owner->GetOnDestroyed().Subscribe(
            // Linux XP2 RVA 0x23f93e0
            [this](const GameEffects::ModifierObjectReference&) {
                GameEffects::Logging::LogWarning(
                    "A modifier exists for which the owner of the modifier has been destroyed.  "
                    "Did this modifier kill it's owner? Detaching modifier to avoid null references.");
                auto keepAlive = shared_from_this();
                m_GameEffects.GetModifierSystem().ClearModifier(DynamicModifier::GetInstanceId());
            });
    }
}

// Linux XP2 RVA 0x2331da0
void DynamicModifier::SubscribeToDesyncCallbacks() {
    m_Owner.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&GameEffects::ModifierSystem::DynamicModifierDesynced));
    m_Definition.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&GameEffects::ModifierSystem::DynamicModifierDesynced));
    m_Subjects.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&GameEffects::ModifierSystem::DynamicModifierDesynced));
}

// Linux XP2 RVA 0x2330410
const GameEffects::ModifierObjectReference& DynamicModifier::GetOwner() const { return m_Owner.get(); }

// Linux XP2 RVA 0x2330430
GameEffects::ModifierObjectReferenceList DynamicModifier::GetSubjects() const { return m_Subjects.get(); }

// Linux XP2 RVA 0x2330560
GameEffects::ModifierObjectReferenceList DynamicModifier::GetIgnoredObjects() const {
    GameEffects::ModifierObjectReferenceList objects;
    objects.reserve(m_TrackedSubjects.size());
    for (const auto& tracked : m_TrackedSubjects) {
        if (tracked.second.Ignored) objects.emplace_back(tracked.second.Subject);
    }
    return objects;
}

// Linux XP2 RVA 0x2333590
bool DynamicModifier::References(const GameEffects::ModifierObjectReference& object) const {
    if (!object) return false;
    const int objectInstanceId = object->GetInstanceId();
    if (objectInstanceId == m_Owner.get()->GetInstanceId()) return true;
    {
        auto it = m_TrackedSubjects.find(object);
        if (it != m_TrackedSubjects.end()) return true;
    }
    {
        const auto& subjects = m_Subjects.get();
        auto bounds = std::equal_range(subjects.begin(), subjects.end(), object,
                                       DynamicModifierComparator{});
        if (bounds.first != bounds.second) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2333620
bool DynamicModifier::LoadState(GameEffects::ModifierObjectReferenceList subjects,
                                GameEffects::ModifierObjectReferenceList trackedObjects,
                                GameEffects::ModifierObjectReferenceList ignoredObjects,
                                bool activated, bool wasActivated) {
    const DynamicModifierComparator less;
    // Linux XP2 RVA 0x23f94a0
    const auto nullSubject = [](const GameEffects::ModifierObjectReference& object) {
        return !object;
    };
    subjects.erase(std::remove_if(subjects.begin(), subjects.end(), nullSubject), subjects.end());
    trackedObjects.erase(std::remove_if(trackedObjects.begin(), trackedObjects.end(),
                                        nullSubject),
                         trackedObjects.end());
    ASL::StdLib::Sort::sort(subjects.begin(), subjects.end(), less);
    ASL::StdLib::Sort::sort(trackedObjects.begin(), trackedObjects.end(), less);
    for (auto& object : ignoredObjects) {
        if (object) {
            GameEffects::Modifiers::TrackedSubject trackedSubject(this, object);
            trackedSubject.Ignored = true;
            m_TrackedSubjects.emplace(object, std::move(trackedSubject));
        }
    }
    for (auto& subject : subjects) {
        if (subject) {
            subject->MarkAsAffected(DynamicModifier::GetDefinition()->GetId(), DynamicModifier::GetInstanceId());
            GameEffects::Modifiers::TrackedSubject trackedSubject(this, subject);
            if (!DynamicModifier::GetDefinition()->IsRepeatable()) trackedSubject.EffectApplied = true;
            m_TrackedSubjects.emplace(subject, std::move(trackedSubject));
            const auto range = std::equal_range(trackedObjects.begin(), trackedObjects.end(), subject, less);
            if (range.first == range.second) trackedObjects.insert(range.first, subject);
        }
    }
    m_Subjects = std::move(subjects);
    CopyAssignment(m_IsActivated, activated);
    CopyAssignment(m_WasActivated, wasActivated);
    const unsigned int originalSubjectCount = static_cast<unsigned int>(m_Subjects.get().size());
    GameEffects::Logging::AttachingModifierWithState(
        DynamicModifier::ToString(), DynamicModifier::GetDefinition(), DynamicModifier::ToString(),
        originalSubjectCount, activated, wasActivated);
    if (m_IsActivated != OwnerRequirementsMet()) {
        GameEffects::Logging::LogWarning(
            "Loading Modifier State - Modifier active state doesn't match owner requirements state! Correcting this.");
        if (m_IsActivated.get()) DynamicModifier::Deactivate();
        else DynamicModifier::Activate();
    } else if (m_IsActivated.get()) {
        m_Effect->BeforeUpdate(DynamicModifier::GetInstanceId());
        UpdateTrackedSubjects(trackedObjects);
        if (m_IsActivated.get() && !m_Definition.get()->IsRunOnce()) TrackSubjectsFromCollection();
        m_Effect->AfterUpdate(DynamicModifier::GetInstanceId());
    }
    GameEffects::Logging::AttachingModifierWithStatePostReconcile(
        DynamicModifier::ToString(), m_Definition.get(), originalSubjectCount,
        static_cast<unsigned int>(m_Subjects.get().size()));
    return true;
}

// Linux XP2 RVA 0x2333b50
void DynamicModifier::Activate() {
    if (m_IsDisabled.get() || m_IsActivated.get() || !OwnerRequirementsMet()) return;
    m_IsActivated = true;
    if (m_Effect) m_Effect->AttachModifier(DynamicModifier::GetInstanceId());
    if (!m_WasActivated.get() && m_Definition.get()->IsNewOnly()) {
        if (!m_Collection) {
            GameEffects::Modifiers::TrackedSubject trackedSubject(this, m_Owner.get());
            trackedSubject.Ignored = true;
            m_TrackedSubjects.emplace(m_Owner.get(), std::move(trackedSubject));
        } else {
            GameEffects::ModifierObjectReferenceList items;
            if (m_Collection->Items(items)) {
                for (auto& item : items) {
                    if (item) {
                        GameEffects::Modifiers::TrackedSubject trackedSubject(this, item);
                        trackedSubject.Ignored = true;
                        m_TrackedSubjects.emplace(item, std::move(trackedSubject));
                    }
                }
            }
        }
    }
    m_Effect->BeforeUpdate(DynamicModifier::GetInstanceId());
    TrackSubjectsFromCollection();
    m_Effect->AfterUpdate(DynamicModifier::GetInstanceId());
    m_WasActivated = true;
}

// Linux XP2 RVA 0x23332b0
void DynamicModifier::Deactivate() {
    if (m_IsDisabled.get() || !m_IsActivated.get()) return;
    m_IsActivated = false;
    const bool permanent = m_Definition.get()->IsPermanent();
    if (!permanent) {
        for (auto it = m_TrackedSubjects.begin(); it != m_TrackedSubjects.end();) {
            if (!it->second.Ignored)
                it = m_TrackedSubjects.erase(it);
            else
                ++it;
        }
        GameEffects::ModifierObjectReferenceList subjects(std::move(m_Subjects.edit()));
        for (auto& subject : subjects) {
            if (subject)
                RemoveEffect(subject);
        }
    } else {
        for (auto it = m_TrackedSubjects.begin(); it != m_TrackedSubjects.end();) {
            const auto& tracked = it->second;
            if (tracked.Ignored || tracked.EffectApplied)
                ++it;
            else
                it = m_TrackedSubjects.erase(it);
        }
    }
    if (m_Effect) m_Effect->DetachModifier(DynamicModifier::GetInstanceId());
}

} // namespace GameEffects::Modifiers

// Linux XP2 RVA 0x2330670
bool GameEffects::Modifiers::DynamicModifier::IsActivated() const { return m_IsActivated.get(); }

// Linux XP2 RVA 0x2330680
bool GameEffects::Modifiers::DynamicModifier::WasActivated() const { return m_WasActivated.get(); }

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x2330450
GameEffects::ModifierObjectReferenceList DynamicModifier::GetTrackedObjects() const {
    GameEffects::ModifierObjectReferenceList objects;
    objects.reserve(m_TrackedSubjects.size());
    for (const auto& tracked : m_TrackedSubjects) {
        if (!tracked.second.Ignored) objects.emplace_back(tracked.first);
    }
    return objects;
}

} // namespace GameEffects::Modifiers

// Linux XP2 RVA 0x2334200
const GameEffects::RequirementSetReference & GameEffects::Modifiers::DynamicModifier::GetOwnerRequirementSet() const { return m_OwnerRequirementSet; }

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x2334210
GameEffects::RequirementSetReference DynamicModifier::GetTrackedObjectRequirementSet(
    const GameEffects::ModifierObjectReference& object) const {
    const auto it = m_TrackedSubjects.find(object);
    return it == m_TrackedSubjects.end() ? nullptr : it->second.RequirementSet;
}

// Linux XP2 RVA 0x2333060
const std::string& DynamicModifier::ToString() const {
    if (m_String.empty()) {
        std::stringstream text;
        const auto& definition = DynamicModifier::GetDefinition();
        const char* id = definition ? definition->GetId().c_str() : "Unknown Definition";
        text << DynamicModifier::GetInstanceId() << ":" << id;
        m_String = text.str();
    }
    return m_String;
}

// Linux XP2 RVA 0x2334270
void DynamicModifier::PushTextArguments(GameEffects::LocalizedString& str,
                                        GameEffects::ModifierObjectReference subject) const {
    const std::string ownerName = m_Owner.get()->GetName();
    str << ownerName.c_str();
    str.NameArgument(str.GetArgumentCount(), "OwnerName");
    if (subject) {
        const std::string subjectName = subject->GetName();
        str << subjectName.c_str();
        str.NameArgument(str.GetArgumentCount(), "SubjectName");
    }
    if (m_Collection) m_Collection->PushTextArguments(str);
    if (m_Effect) m_Effect->PushTextArguments(str, DynamicModifier::GetInstanceId(), subject);
}

// Linux XP2 RVA 0x23343d0
bool DynamicModifier::GetMetaDataValue(const std::string& fieldName,
                                       GameEffects::ModifierObjectReference subject,
                                       GameCore::FixedPoint& value) const {
    if (!m_Effect->GetMetaDataValue(fieldName, subject, DynamicModifier::GetInstanceId(), value)) {
        if (m_Collection) return m_Collection->GetMetaDataValue(fieldName, subject, DynamicModifier::GetInstanceId(), value);
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x23344e0
bool DynamicModifier::GetMetaDataValue(const std::string& fieldName,
                                       GameEffects::ModifierObjectReference subject,
                                       std::string& value) const {
    if (!m_Effect->GetMetaDataValue(fieldName, subject, DynamicModifier::GetInstanceId(), value)) {
        if (m_Collection) return m_Collection->GetMetaDataValue(fieldName, subject, DynamicModifier::GetInstanceId(), value);
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x23345f0
void DynamicModifier::Disable() { m_IsDisabled = true; }

// Linux XP2 RVA 0x2334610
void DynamicModifier::ObjectDestroyed(const GameEffects::ModifierObjectReference& object) {
    if (!object) return;
    const auto it = m_TrackedSubjects.find(object);
    if (it != m_TrackedSubjects.end()) {
        if (!m_IsDisabled.get() && m_IsActivated.get() && !object->IsTemporary()) RemoveEffects(it->second);
        m_TrackedSubjects.erase(it);
    }
    auto& subjects = m_Subjects.edit();
    const auto range = std::equal_range(subjects.begin(), subjects.end(), object,
                                        DynamicModifierComparator{});
    if (range.first != range.second) subjects.erase(range.first);
}

// Linux XP2 RVA 0x23348b0
void DynamicModifier::ApplyEffect(GameEffects::ModifierObjectReference& subject) {
    subject->MarkAsAffected(DynamicModifier::GetDefinition()->GetId(), DynamicModifier::GetInstanceId());
    if (m_IsDisabled.get()) return;
    if (m_Definition.get() && m_Definition.get()->GetSubjectStackLimit()) {
        const int count = m_GameEffects.GetModifierSystem().GetModifierAffectedByCount(
            m_Definition.get()->GetId(), subject);
        if (count > m_Definition.get()->GetSubjectStackLimit()) return;
        GameEffects::Logging::ApplyingEffect(DynamicModifier::ToString(), subject->ToString());
        if (!m_Effect->Apply(subject, DynamicModifier::GetInstanceId()))
            GameEffects::Logging::FailedToApplyEffect(DynamicModifier::ToString(), subject->ToString());
    } else {
        GameEffects::Logging::ApplyingEffect(DynamicModifier::ToString(), subject->ToString());
        if (!m_Effect->Apply(subject, DynamicModifier::GetInstanceId()))
            GameEffects::Logging::FailedToApplyEffect(DynamicModifier::ToString(), subject->ToString());
    }
}

// Linux XP2 RVA 0x2334060
void DynamicModifier::RemoveEffect(GameEffects::ModifierObjectReference& subject) {
    subject->ClearAffected(DynamicModifier::GetInstanceId());
    if (m_Definition.get() && m_Definition.get()->GetSubjectStackLimit()) {
        const int count = m_GameEffects.GetModifierSystem().GetModifierAffectedByCount(
            m_Definition.get()->GetId(), subject);
        if (count >= m_Definition.get()->GetSubjectStackLimit()) return;
        GameEffects::Logging::RemovingEffect(DynamicModifier::ToString(), subject->ToString());
        if (!m_Effect->Remove(subject, DynamicModifier::GetInstanceId()))
            GameEffects::Logging::FailedToRemoveEffect(DynamicModifier::ToString(), subject->ToString());
    } else {
        GameEffects::Logging::RemovingEffect(DynamicModifier::ToString(), subject->ToString());
        if (!m_Effect->Remove(subject, DynamicModifier::GetInstanceId()))
            GameEffects::Logging::FailedToRemoveEffect(DynamicModifier::ToString(), subject->ToString());
    }
}

// Linux XP2 RVA 0x2334a90
bool DynamicModifier::CheckApplyEffects(GameEffects::Modifiers::TrackedSubject& trackedSubject) {
    if (!m_IsDisabled.get() && m_IsActivated.get() && !trackedSubject.Ignored) {
        GameEffects::ModifierObjectReference& subject = trackedSubject.Subject;
        GameEffects::RequirementSetReference& requirement = trackedSubject.RequirementSet;
        const bool bOwnerTriggered = m_OwnerRequirementSet && m_OwnerRequirementSet->IsTriggered();
        const bool bMet = !requirement || requirement->IsMet();
        const bool bTriggered = requirement && requirement->IsTriggered();
        if (bMet || bTriggered) {
            if (trackedSubject.EffectApplied != true || bTriggered || bOwnerTriggered) {
                const GameEffects::ModifierObjectReferenceList& subjects = m_Subjects.get();
                const auto bounds = std::equal_range(subjects.begin(), subjects.end(), subject, DynamicModifierComparator{});
                if (bounds.first == bounds.second) {
                    auto& mutSubjects = m_Subjects.edit();
                    mutSubjects.insert(bounds.first, subject);
                }
                const auto& definition = m_Definition.get();
                if (!definition->IsRepeatable()) trackedSubject.EffectApplied = true;
                ApplyEffect(subject);
                return true;
            }
        } else {
            if (requirement->GetState() == GameEffects::RequirementState::NeverMet) {
                trackedSubject.RequirementSetOnChangedHandle.Unsubscribe();
                requirement = nullptr;
                trackedSubject.Ignored = true;
            }
            RemoveEffects(trackedSubject);
        }
    }
    return false;
}

// Linux XP2 RVA 0x2334770
void DynamicModifier::RemoveEffects(GameEffects::Modifiers::TrackedSubject& trackedSubject) {
    if (m_IsDisabled.get() || m_Definition.get()->IsPermanent() || !trackedSubject.Subject ||
        !trackedSubject.EffectApplied)
        return;
    trackedSubject.EffectApplied = false;
    auto& subjects = m_Subjects.edit();
    const auto range = std::equal_range(subjects.begin(), subjects.end(), trackedSubject.Subject,
                                        DynamicModifierComparator{});
    if (range.first != range.second) subjects.erase(range.first);
    RemoveEffect(trackedSubject.Subject);
}

// Linux XP2 RVA 0x2334c00
void DynamicModifier::RemoveAllEffects() {
    if (m_IsDisabled.get() || m_Definition.get()->IsPermanent()) return;
    GameEffects::ModifierObjectReferenceList subjects(std::move(m_Subjects.edit()));
    for (auto& tracked : m_TrackedSubjects) tracked.second.EffectApplied = false;
    for (auto& subject : subjects) {
        if (subject) RemoveEffect(subject);
    }
}

// Linux XP2 RVA 0x2333f20
void DynamicModifier::TrackSubjectsFromCollection() {
    if (!m_Collection) {
        GameEffects::ModifierObjectReferenceList items;
        items.reserve(1);
        items.emplace_back(m_Owner.get());
        UpdateTrackedSubjects(items);
        return;
    }
    if (m_Collection->IsStreamingCollection() || m_IteratingCollectionCounter++ != 0) return;
    do {
        GameEffects::ModifierObjectReferenceList items;
        if (m_Collection->Items(items)) {
            ASL::StdLib::Sort::sort(items.begin(), items.end(), DynamicModifierComparator{});
            UpdateTrackedSubjects(items);
        }
        --m_IteratingCollectionCounter;
    } while (m_IteratingCollectionCounter > 0);
}

// Linux XP2 RVA 0x2334d40
void DynamicModifier::AddTrackedSubject(GameEffects::ModifierObjectReference& item) {
    GameEffects::Modifiers::TrackedSubject newTrackedSubject(this, item);
    auto result = m_TrackedSubjects.emplace(item, std::move(newTrackedSubject));
    GameEffects::Modifiers::TrackedSubject& trackedSubject = result.first->second;
    const auto& requirementSetId = m_Definition.get()->GetSubjectRequirementSetId();
    if (!trackedSubject.Ignored && !trackedSubject.RequirementSet && !requirementSetId.empty()) {
        const auto& owner = m_Owner.get();
        auto& requirementSystem = m_GameEffects.GetRequirementSystem();
        auto requirementSet = requirementSystem.GetRequirementSet(owner->GetPrimaryObject(), item, requirementSetId);
        if (requirementSet) {
            auto handle = requirementSet->GetOnStateChanged().Subscribe(
                GameCore::Message::Slot<DynamicModifier, void, const GameEffects::IRequirementSet*,
                                       GameEffects::RequirementState, GameEffects::RequirementState>(
                    this, &DynamicModifier::OnSubjectRequirementSetStateChanged));
            trackedSubject.RequirementSet = std::move(requirementSet);
            trackedSubject.RequirementSetOnChangedHandle = std::move(handle);
        } else {
            trackedSubject.Ignored = true;
        }
    }
    CheckApplyEffects(trackedSubject);
}

// Linux XP2 RVA 0x2334fb0
void DynamicModifier::RemoveTrackedSubject(GameEffects::ModifierObjectReference& item) {
    const auto it = m_TrackedSubjects.find(item);
    if (it != m_TrackedSubjects.end()) {
        RemoveEffects(it->second);
        m_TrackedSubjects.erase(it);
    }
}

// Linux XP2 RVA 0x2333df0
void DynamicModifier::UpdateTrackedSubjects(GameEffects::ModifierObjectReferenceList& items) {
    DynamicModifierComparator sort;
    const bool bPermanent = m_Definition.get()->IsPermanent();
    for (auto it = m_TrackedSubjects.begin(); it != m_TrackedSubjects.end();) {
        bool remove = false;
        if (!it->second.Ignored && !(bPermanent && it->second.EffectApplied)) {
            const auto range = std::equal_range(items.begin(), items.end(), it->first, sort);
            if (range.first == range.second) {
                remove = true;
            }
        }
        if (remove) {
            RemoveEffects(it->second);
            it = m_TrackedSubjects.erase(it);
        } else {
            ++it;
        }
    }
    for (auto & item : items) {
        AddTrackedSubject(item);
    }
}

// Linux XP2 RVA 0x2333b20
bool DynamicModifier::OwnerRequirementsMet() const {
    return !m_OwnerRequirementSet || m_OwnerRequirementSet->IsMet() || m_OwnerRequirementSet->IsTriggered();
}

// Linux XP2 RVA 0x2332c30
void DynamicModifier::OnCollectionChanged() {
    if (m_IsDisabled.get() || !OwnerRequirementsMet() || !DynamicModifier::IsActivated() ||
        m_Definition.get()->IsRunOnce())
        return;
    m_Effect->BeforeUpdate(DynamicModifier::GetInstanceId());
    TrackSubjectsFromCollection();
    m_Effect->AfterUpdate(DynamicModifier::GetInstanceId());
}

// Linux XP2 RVA 0x2332cc0
void DynamicModifier::OnCollectionItemAddedOrRemoved(GameEffects::ModifierObjectReference& object,
                                                      bool added) {
    if (m_IsDisabled.get() || !DynamicModifier::IsActivated() || !OwnerRequirementsMet()) return;
    const int instanceId = DynamicModifier::GetInstanceId();
    m_Effect->BeforeUpdate(instanceId);
    if (added) AddTrackedSubject(object);
    else RemoveTrackedSubject(object);
    m_Effect->AfterUpdate(instanceId);
}

// Linux XP2 RVA 0x2332b90
void DynamicModifier::OnOwnerRequirementSetStateChanged() {
    if (m_IsDisabled.get()) return;
    if (!OwnerRequirementsMet()) {
        DynamicModifier::Deactivate();
    } else if (DynamicModifier::IsActivated()) {
        m_Effect->BeforeUpdate(DynamicModifier::GetInstanceId());
        TrackSubjectsFromCollection();
        m_Effect->AfterUpdate(DynamicModifier::GetInstanceId());
    } else {
        DynamicModifier::Activate();
    }
}

// Linux XP2 RVA 0x2334f70
void DynamicModifier::OnSubjectRequirementSetStateChanged(const GameEffects::IRequirementSet* requirement,
                                                          GameEffects::RequirementState,
                                                          GameEffects::RequirementState) {
    if (!requirement) return;
    const auto& subject = requirement->GetSubject();
    const auto it = m_TrackedSubjects.find(subject);
    if (it != m_TrackedSubjects.end()) CheckApplyEffects(it->second);
}

} // namespace GameEffects::Modifiers

// Linux XP2 RVA 0x2333610
void GameEffects::Modifiers::DynamicModifier::CheckIntegrity() const {
}

namespace GameEffects::Modifiers {

bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference& a,
                                           const GameEffects::ModifierObjectReference& b) const {
    if (!a || !b) return !a && b;
    return *a < *b;
}

} // namespace GameEffects::Modifiers
