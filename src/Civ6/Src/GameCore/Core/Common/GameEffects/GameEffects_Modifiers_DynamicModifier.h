#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::Modifiers { class DynamicModifier; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Modifiers {

class TrackedSubject {
public:
    GameEffects::ModifierObjectReference Subject;
    GameCore::Message::Handle SubjectDestroyedEventHandle;
    GameEffects::RequirementSetReference RequirementSet;
    GameCore::Message::Handle RequirementSetOnChangedHandle;
    bool EffectApplied;
    bool Ignored;
    // XP2 declaration 0x23315c0
    TrackedSubject(GameEffects::Modifiers::DynamicModifier * modifier, GameEffects::ModifierObjectReference subject);
    // XP2 declaration 0x23316e0
    TrackedSubject(GameEffects::Modifiers::TrackedSubject && rhs);
    TrackedSubject(const GameEffects::Modifiers::TrackedSubject &);
    // XP2 declaration 0x2331780
    ~TrackedSubject();
};

} // namespace GameEffects::Modifiers

namespace GameEffects { class IModifierObject; }
namespace GameEffects::Modifiers { class TrackedSubject; }

namespace GameEffects::Modifiers {

class DynamicModifierComparator {
public:
    // XP2 declaration 0x2331890
    bool operator()(const GameEffects::ModifierObjectReference & a, const GameEffects::ModifierObjectReference & b) const;
    // XP2 declaration 0x23318c0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318d0
    bool operator()(const GameEffects::ModifierObjectReference & objA, const GameEffects::Modifiers::TrackedSubject & objB) const;
    // XP2 declaration 0x23318e0
    bool operator()(const GameEffects::Modifiers::TrackedSubject & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x23318f0
    bool operator()(const GameEffects::ModifierObjectReference & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
    // XP2 declaration 0x2331900
    bool operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, const GameEffects::ModifierObjectReference & objB) const;
    // XP2 declaration 0x2331910
    bool operator()(std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objA, std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> & objB) const;
};

class DynamicModifierDummy_t {
};

} // namespace GameEffects::Modifiers

class FAutoArchive;
namespace GameEffects { class IModifierDefinition; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IRequirementSet; }
namespace GameEffects { class Instance; }
namespace GameEffects::Modifiers { class DynamicModifierDummy_t; }
namespace GameEffects::Modifiers { class TrackedSubject; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

namespace GameEffects::Modifiers {

class DynamicModifier final : public GameEffects::IModifier {
    using TrackedSubjectMap = std::map<std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject, GameEffects::Modifiers::DynamicModifierComparator, GameEffects::Memory::Allocator<std::pair<const std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > >;
    GameCore::Message::Handle m_OnCollectionChangedEventHandle;
    GameCore::Message::Handle m_OnCollectionItemsAddedOrRemovedHandle;
    GameCore::Message::Handle m_OwnerRequirementSetStateChangedHandle;
    FAutoArchiveClassContainer<GameEffects::Modifiers::DynamicModifier> m_syncArchive;
    FAutoVariable<int, GameEffects::Modifiers::DynamicModifier> m_id;
    FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier> m_IsActivated;
    FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier> m_WasActivated;
    FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier> m_IsDisabled;
    FAutoVariable<std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::DynamicModifier> m_Owner;
    FAutoVariable<std::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Modifiers::DynamicModifier> m_Definition;
    FAutoVariable<std::vector<std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifierObject> > >, GameEffects::Modifiers::DynamicModifier> m_Subjects;
    GameEffects::Instance & m_GameEffects;
    GameEffects::ModifierCollectionReference m_Collection;
    GameEffects::ModifierEffectReference m_Effect;
    GameEffects::RequirementSetReference m_OwnerRequirementSet;
    int m_IteratingCollectionCounter;
    mutable std::string m_String;
    GameEffects::Modifiers::DynamicModifier::TrackedSubjectMap m_TrackedSubjects;
    GameCore::Message::Handle m_OwnerDestroyedEventHandle;
public:
    // XP2 declaration 0x2331920
    DynamicModifier(GameEffects::Instance & gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t dummy);
    // XP2 declaration 0x2331e30
    DynamicModifier(GameEffects::Instance & gameEffects, const GameEffects::ModifierObjectReference & owner, const GameEffects::ModifierDefinitionReference & definition, const GameEffects::ModifierCollectionReference & collection, const GameEffects::ModifierEffectReference & effect);
    DynamicModifier(const GameEffects::Modifiers::DynamicModifier &);
    DynamicModifier(GameEffects::Modifiers::DynamicModifier &&);
    GameEffects::Modifiers::DynamicModifier & operator=(const GameEffects::Modifiers::DynamicModifier &);
    GameEffects::Modifiers::DynamicModifier & operator=(GameEffects::Modifiers::DynamicModifier &&);
    // XP2 declaration 0x2332d70
    // XP2 declaration 0x23334d0
    virtual ~DynamicModifier();
    // XP2 declaration 0x2330420
    virtual const GameEffects::ModifierDefinitionReference & GetDefinition() const;
    // XP2 declaration 0x2330410
    virtual const GameEffects::ModifierObjectReference & GetOwner() const;
    // XP2 declaration 0x2330430
    virtual GameEffects::ModifierObjectReferenceList GetSubjects() const;
    // XP2 declaration 0x2330560
    virtual GameEffects::ModifierObjectReferenceList GetIgnoredObjects() const;
    // XP2 declaration 0x2330450
    virtual GameEffects::ModifierObjectReferenceList GetTrackedObjects() const;
    // XP2 declaration 0x2334200
    virtual const GameEffects::RequirementSetReference & GetOwnerRequirementSet() const;
    // XP2 declaration 0x2334210
    virtual GameEffects::RequirementSetReference GetTrackedObjectRequirementSet(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x2333590
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x2333620
    virtual bool LoadState(GameEffects::ModifierObjectReferenceList subjects, GameEffects::ModifierObjectReferenceList trackedObjects, GameEffects::ModifierObjectReferenceList ignoredObjects, bool activated, bool wasActivated);
    // XP2 declaration 0x2330690
    virtual int GetInstanceId() const;
    // XP2 declaration 0x23334f0
    virtual void SetInstanceId(int id);
    // XP2 declaration 0x2333b50
    virtual void Activate();
    // XP2 declaration 0x23332b0
    virtual void Deactivate();
    // XP2 declaration 0x2330670
    virtual bool IsActivated() const;
    // XP2 declaration 0x2330680
    virtual bool WasActivated() const;
    // XP2 declaration 0x2333060
    virtual const std::string & ToString() const;
    // XP2 declaration 0x2334270
    virtual void PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23343d0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23344e0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, std::string & value) const;
    // XP2 declaration 0x23345f0
    virtual void Disable();
    // XP2 declaration 0x2334610
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference & object);
    // XP2 declaration 0x241bd40
    virtual FAutoArchive & GetAutoArchive();
private:
    // XP2 declaration 0x23348b0
    void ApplyEffect(GameEffects::ModifierObjectReference & subject);
    // XP2 declaration 0x2334060
    void RemoveEffect(GameEffects::ModifierObjectReference & subject);
    // XP2 declaration 0x2334a90
    bool CheckApplyEffects(GameEffects::Modifiers::TrackedSubject & trackedSubject);
    // XP2 declaration 0x2334770
    void RemoveEffects(GameEffects::Modifiers::TrackedSubject & trackedSubject);
    // XP2 declaration 0x2334c00
    void RemoveAllEffects();
    // XP2 declaration 0x2333b20
    bool OwnerRequirementsMet() const;
    // XP2 declaration 0x2333f20
    void TrackSubjectsFromCollection();
    // XP2 declaration 0x2334d40
    void AddTrackedSubject(GameEffects::ModifierObjectReference & item);
    // XP2 declaration 0x2334fb0
    void RemoveTrackedSubject(GameEffects::ModifierObjectReference & item);
    // XP2 declaration 0x2333df0
    void UpdateTrackedSubjects(GameEffects::ModifierObjectReferenceList & items);
    // XP2 declaration 0x2332c30
    void OnCollectionChanged();
    // XP2 declaration 0x2332cc0
    void OnCollectionItemAddedOrRemoved(GameEffects::ModifierObjectReference & object, bool bAdded);
    // XP2 declaration 0x2332b90
    void OnOwnerRequirementSetStateChanged();
    // XP2 declaration 0x2334f70
    void OnSubjectRequirementSetStateChanged(const GameEffects::IRequirementSet * requirement, GameEffects::RequirementState prevState, GameEffects::RequirementState state);
    // XP2 declaration 0x2331da0
    void SubscribeToDesyncCallbacks();
    // XP2 declaration 0x2333610
    void CheckIntegrity() const;
};

} // namespace GameEffects::Modifiers

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
namespace GameEffects::Modifiers {
inline bool DynamicModifierComparator::operator()(const GameEffects::ModifierObjectReference& a,
                                           const GameEffects::ModifierObjectReference& b) const {
    if (!a || !b) return !a && b;
    return *a < *b;
}
}

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x241bd40
inline FAutoArchive& DynamicModifier::GetAutoArchive() { return m_syncArchive; }

} // namespace GameEffects::Modifiers
