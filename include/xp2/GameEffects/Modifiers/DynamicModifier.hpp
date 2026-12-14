#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifier.hpp"

namespace xp2::GameEffects::Modifiers {

class DynamicModifier : public GameEffects::IModifier {
public:
    // XP2 declaration 0x2331920
    DynamicModifier(GameEffects::Instance & gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t dummy);
    // XP2 declaration 0x2333060
    // DWARF: virtual const std::__1::string & ToString() const;
    virtual const xp2::Type<"std::__1::string"> & ToString() const;
    // XP2 declaration 0x23334d0
    virtual ~DynamicModifier();
private:
    // XP2 declaration 0x2333610
    void CheckIntegrity() const;
public:
    // XP2 declaration 0x2334270
    virtual void PushTextArguments(GameEffects::LocalizedString & str, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23343d0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23344e0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x241bd40
    // DWARF: virtual FAutoArchive & GetAutoArchive();
    virtual xp2::Type<"FAutoArchive"> & GetAutoArchive();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCollectionChangedEventHandle;  // 0x18
    xp2::Type<"GameCore::Message::Handle"> m_OnCollectionItemsAddedOrRemovedHandle;  // 0x28
    xp2::Type<"GameCore::Message::Handle"> m_OwnerRequirementSetStateChangedHandle;  // 0x38
    xp2::Type<"FAutoArchiveClassContainer<GameEffects::Modifiers::DynamicModifier>"> m_syncArchive;  // 0x48
    xp2::Type<"FAutoVariable<int, GameEffects::Modifiers::DynamicModifier>"> m_id;  // 0xe0
    xp2::Type<"FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>"> m_IsActivated;  // 0xf8
    xp2::Type<"FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>"> m_WasActivated;  // 0x110
    xp2::Type<"FAutoVariable<bool, GameEffects::Modifiers::DynamicModifier>"> m_IsDisabled;  // 0x128
    xp2::Type<"FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::DynamicModifier>"> m_Owner;  // 0x140
    xp2::Type<"FAutoVariable<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Modifiers::DynamicModifier>"> m_Definition;  // 0x160
    xp2::Type<"FAutoVariable<std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, GameEffects::Modifiers::DynamicModifier>"> m_Subjects;  // 0x180
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x1a8
    GameEffects::ModifierCollectionReference m_Collection;  // 0x1b0
    GameEffects::ModifierEffectReference m_Effect;  // 0x1c0
    GameEffects::RequirementSetReference m_OwnerRequirementSet;  // 0x1d0
    int m_IteratingCollectionCounter;  // 0x1e0
    xp2::Type<"std::__1::string"> m_String;  // 0x1e8
    xp2::Type<"GameEffects::Modifiers::DynamicModifier::TrackedSubjectMap"> m_TrackedSubjects;  // 0x200
    xp2::Type<"GameCore::Message::Handle"> m_OwnerDestroyedEventHandle;  // 0x218
};

} // namespace xp2::GameEffects::Modifiers
