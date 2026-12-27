#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameEffects { class IModifierDefinition; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IRequirementSet; }
namespace GameEffects { class Instance; }
namespace GameEffects::Modifiers { class DynamicModifierDummy_t; }
namespace GameEffects::Modifiers { class TrackedSubject; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/ModifierCollectionReference.hpp"
#include "GameEffects/ModifierDefinitionReference.hpp"
#include "GameEffects/ModifierEffectReference.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Modifiers/DynamicModifierComparator.hpp"
#include "GameEffects/RequirementSetReference.hpp"
#include "GameEffects/RequirementState.hpp"

namespace GameEffects::Modifiers {

class DynamicModifier : public GameEffects::IModifier {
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
