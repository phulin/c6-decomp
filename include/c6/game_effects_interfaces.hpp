#pragma once

#if 0 // XP2 scaffold
// GameEffects::CollectionParameters
namespace GameEffects {
struct CollectionParameters {
public:
    // XP2 declaration 0x241b750
    ~CollectionParameters();
    // XP2 declaration 0x241b730
    CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner);
    GameEffects::Instance & GameEffects;  // offset 0x0
    GameEffects::ModifierObjectReference Owner;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::EffectParameters
namespace GameEffects {
struct EffectParameters {
public:
    // XP2 declaration 0x241b800
    ~EffectParameters();
    // XP2 declaration 0x241b760
    EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner);
    GameEffects::Instance & GameEffects;  // offset 0x0
    GameEffects::ModifierDefinitionReference Definition;  // offset 0x8
    GameEffects::ModifierObjectReference Owner;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierCollection
namespace GameEffects {
class IModifierCollection : public std::__1::enable_shared_from_this<GameEffects::IModifierCollection> {
public:
    // XP2 declaration 0x241b250
    IModifierCollection();
    // XP2 declaration 0x241b3a0
    ~IModifierCollection();
    // No separate body
    virtual bool Initialize(const GameEffects::CollectionParameters &) = 0;  // virtual slot 0
    // No separate body
    virtual bool IsStreamingCollection() const = 0;  // virtual slot 1
    // No separate body
    virtual bool Items(GameEffects::ModifierObjectReferenceList &) = 0;  // virtual slot 2
    // No separate body
    virtual GameEffects::Signal & GetOnChanged() = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Message::Signal<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & GetOnItemsAddedOrRemoved() = 0;  // virtual slot 4
    // No separate body
    virtual void PushTextArguments(GameEffects::LocalizedString &) const = 0;  // virtual slot 5
    // No separate body
    virtual bool GetMetaDataValue(const std::__1::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const = 0;  // virtual slot 6
    // No separate body
    virtual bool GetMetaDataValue(const std::__1::string &, GameEffects::ModifierObjectReference, int, std::__1::string &) const = 0;  // virtual slot 7
    // No separate body
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;  // virtual slot 8
    // No separate body
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference &) = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierEffect
namespace GameEffects {
class IModifierEffect {
public:
    // XP2 declaration 0x2423800
    IModifierEffect();
    // No separate body
    virtual bool Initialize(const GameEffects::EffectParameters &) = 0;  // virtual slot 0
    // No separate body
    virtual void AttachModifier(int) = 0;  // virtual slot 1
    // No separate body
    virtual void DetachModifier(int) = 0;  // virtual slot 2
    // No separate body
    virtual void BeforeUpdate(int) = 0;  // virtual slot 3
    // No separate body
    virtual void AfterUpdate(int) = 0;  // virtual slot 4
    // No separate body
    virtual bool Apply(const GameEffects::ModifierObjectReference &, int) = 0;  // virtual slot 5
    // No separate body
    virtual bool Remove(const GameEffects::ModifierObjectReference &, int) = 0;  // virtual slot 6
    // No separate body
    virtual bool SupportsRemove() const = 0;  // virtual slot 7
    // No separate body
    virtual void PushTextArguments(GameEffects::LocalizedString &, int, GameEffects::ModifierObjectReference) const = 0;  // virtual slot 8
    // No separate body
    virtual bool GetMetaDataValue(const std::__1::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const = 0;  // virtual slot 9
    // No separate body
    virtual bool GetMetaDataValue(const std::__1::string &, GameEffects::ModifierObjectReference, int, std::__1::string &) const = 0;  // virtual slot 10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementParameters
namespace GameEffects {
struct RequirementParameters {
public:
    // XP2 declaration 0x241e080
    ~RequirementParameters();
    // XP2 declaration 0x241e040
    RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
    GameEffects::Instance & GameEffects;  // offset 0x0
    GameEffects::RequirementDefinitionReference Definition;  // offset 0x8
    GameEffects::ModifierObjectReference Context;  // offset 0x18
    GameEffects::ModifierObjectReference Subject;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSetParameters
namespace GameEffects {
struct RequirementSetParameters {
public:
    // XP2 declaration 0x241e170
    ~RequirementSetParameters();
    // XP2 declaration 0x241e130
    RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
    GameEffects::Instance & GameEffects;  // offset 0x0
    GameEffects::RequirementSetDefinitionReference Definition;  // offset 0x8
    GameEffects::ModifierObjectReference Context;  // offset 0x18
    GameEffects::ModifierObjectReference Subject;  // offset 0x28
};
}
#endif // XP2 scaffold
