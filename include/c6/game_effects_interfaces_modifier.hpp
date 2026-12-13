#pragma once

#if 0 // XP2 scaffold
// GameEffects::IModifier
namespace GameEffects {
class IModifier : public std::__1::enable_shared_from_this<GameEffects::IModifier> {
public:
    // XP2 declaration 0x241c000
    IModifier();
    // XP2 declaration 0x2439c60
    // XP2 declaration 0x2439c70
    virtual ~IModifier();  // virtual slot 0
    // No separate body
    virtual int GetInstanceId() const = 0;  // virtual slot 2
    // No separate body
    virtual void SetInstanceId(int) = 0;  // virtual slot 3
    // No separate body
    virtual const GameEffects::ModifierDefinitionReference & GetDefinition() const = 0;  // virtual slot 4
    // No separate body
    virtual const GameEffects::ModifierObjectReference & GetOwner() const = 0;  // virtual slot 5
    // No separate body
    virtual GameEffects::ModifierObjectReferenceList GetSubjects() const = 0;  // virtual slot 6
    // No separate body
    virtual GameEffects::ModifierObjectReferenceList GetIgnoredObjects() const = 0;  // virtual slot 7
    // No separate body
    virtual GameEffects::ModifierObjectReferenceList GetTrackedObjects() const = 0;  // virtual slot 8
    // No separate body
    virtual const GameEffects::RequirementSetReference & GetOwnerRequirementSet() const = 0;  // virtual slot 9
    // No separate body
    virtual GameEffects::RequirementSetReference GetTrackedObjectRequirementSet(const GameEffects::ModifierObjectReference &) const = 0;  // virtual slot 10
    // No separate body
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;  // virtual slot 11
    // No separate body
    virtual void Activate() = 0;  // virtual slot 12
    // No separate body
    virtual void Deactivate() = 0;  // virtual slot 13
    // No separate body
    virtual bool IsActivated() const = 0;  // virtual slot 14
    // No separate body
    virtual bool WasActivated() const = 0;  // virtual slot 15
    // No separate body
    virtual const std::__1::string & ToString() const = 0;  // virtual slot 16
    // No separate body
    virtual bool LoadState(GameEffects::ModifierObjectReferenceList, GameEffects::ModifierObjectReferenceList, GameEffects::ModifierObjectReferenceList, bool, bool) = 0;  // virtual slot 17
    // No separate body
    virtual void PushTextArguments(GameEffects::LocalizedString &, GameEffects::ModifierObjectReference) const = 0;  // virtual slot 18
    // No separate body
    virtual bool GetMetaDataValue(const std::__1::string &, GameEffects::ModifierObjectReference, GameCore::FixedPoint &) const = 0;  // virtual slot 19
    // No separate body
    virtual bool GetMetaDataValue(const std::__1::string &, GameEffects::ModifierObjectReference, std::__1::string &) const = 0;  // virtual slot 20
    // No separate body
    virtual void Disable() = 0;  // virtual slot 21
    // No separate body
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference &) = 0;  // virtual slot 22
    // No separate body
    virtual FAutoArchive & GetAutoArchive() = 0;  // virtual slot 23
};
}
#endif // XP2 scaffold
