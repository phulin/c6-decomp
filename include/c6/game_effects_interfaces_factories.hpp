#pragma once

#if 0 // XP2 scaffold
// GameEffects::IModifierCollectionFactory
namespace GameEffects {
class IModifierCollectionFactory {
public:
    // XP2 declaration 0x243e130
    IModifierCollectionFactory();
    // XP2 declaration 0x243e340
    // XP2 declaration 0x243e350
    virtual ~IModifierCollectionFactory();  // virtual slot 0
    // No separate body
    virtual GameEffects::CollectionTypeId GetTypeId() const = 0;  // virtual slot 2
    // No separate body
    virtual const char * GetTypeName() const = 0;  // virtual slot 3
    // No separate body
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;  // virtual slot 4
    // No separate body
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters &) = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierEffectFactory
namespace GameEffects {
class IModifierEffectFactory {
public:
    // XP2 declaration 0x243fa80
    IModifierEffectFactory();
    // XP2 declaration 0x243fb90
    // XP2 declaration 0x24b4390
    virtual ~IModifierEffectFactory();  // virtual slot 0
    // No separate body
    virtual GameEffects::EffectTypeId GetTypeId() const = 0;  // virtual slot 2
    // No separate body
    virtual const char * GetTypeName() const = 0;  // virtual slot 3
    // No separate body
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;  // virtual slot 4
    // No separate body
    virtual bool GetSupportsRemove() const = 0;  // virtual slot 5
    // No separate body
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters &) = 0;  // virtual slot 6
    // No separate body
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference &) = 0;  // virtual slot 7
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierFactory
namespace GameEffects {
class IModifierFactory {
public:
    // XP2 declaration 0x241b720
    IModifierFactory();
    // XP2 declaration 0x2430a60
    // XP2 declaration 0x2438fb0
    virtual ~IModifierFactory();  // virtual slot 0
    // No separate body
    virtual GameEffects::ModifierReference Create(const GameEffects::ModifierObjectReference &, const GameEffects::ModifierDefinitionReference &) = 0;  // virtual slot 2
    // No separate body
    virtual bool ExtendArguments(GameEffects::ModifierDefinitionReference &) const = 0;  // virtual slot 3
    // No separate body
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference &) const = 0;  // virtual slot 4
    // No separate body
    virtual GameEffects::CollectionTypeId GetCollectionTypeId() const = 0;  // virtual slot 5
    // No separate body
    virtual GameEffects::EffectTypeId GetEffectTypeId() const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IRequirementFactory
namespace GameEffects {
class IRequirementFactory {
public:
    // XP2 declaration 0x2450240
    IRequirementFactory();
    // XP2 declaration 0x2450500
    // XP2 declaration 0x25cead0
    virtual ~IRequirementFactory();  // virtual slot 0
    // No separate body
    virtual const char * GetTypeName() const = 0;  // virtual slot 2
    // No separate body
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;  // virtual slot 3
    // No separate body
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters &) = 0;  // virtual slot 4
    // No separate body
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference &) const = 0;  // virtual slot 5
    // No separate body
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference &) const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IRequirementSetFactory
namespace GameEffects {
class IRequirementSetFactory {
public:
    // XP2 declaration 0x244d010
    IRequirementSetFactory();
    // XP2 declaration 0x244d020
    // XP2 declaration 0x244d160
    virtual ~IRequirementSetFactory();  // virtual slot 0
    // No separate body
    virtual const char * GetTypeName() const = 0;  // virtual slot 2
    // No separate body
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;  // virtual slot 3
    // No separate body
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters &) = 0;  // virtual slot 4
    // No separate body
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference &) const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold
