#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class IModifierFactory {
public:
    // XP2 declaration 0x2430a60
    // XP2 declaration 0x2438fb0
    virtual ~IModifierFactory() = default;
    virtual GameEffects::ModifierReference Create(const GameEffects::ModifierObjectReference &, const GameEffects::ModifierDefinitionReference &) = 0;
    virtual bool ExtendArguments(GameEffects::ModifierDefinitionReference &) const = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference &) const = 0;
    virtual GameEffects::CollectionTypeId GetCollectionTypeId() const = 0;
    virtual GameEffects::EffectTypeId GetEffectTypeId() const = 0;
};

} // namespace GameEffects

namespace GameEffects { class IModifierFactory; }

namespace GameEffects {

using ModifierFactoryReference = std::shared_ptr<GameEffects::IModifierFactory>;

} // namespace GameEffects

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

namespace GameEffects {

class IModifierCollectionFactory {
public:
    // XP2 declaration 0x243e340
    // XP2 declaration 0x243e350
    virtual ~IModifierCollectionFactory() = default;
    virtual GameEffects::CollectionTypeId GetTypeId() const = 0;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters &) = 0;
};

} // namespace GameEffects

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

namespace GameEffects {

class IModifierEffectFactory {
public:
    // XP2 declaration 0x243fb90
    // XP2 declaration 0x24b4390
    virtual ~IModifierEffectFactory() = default;
    virtual GameEffects::EffectTypeId GetTypeId() const = 0;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual bool GetSupportsRemove() const = 0;
    virtual GameEffects::ModifierEffectReference Create(const GameEffects::EffectParameters &) = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::ModifierDefinitionReference &) = 0;
};

} // namespace GameEffects

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

namespace GameEffects {

class IRequirementFactory {
public:
    // XP2 declaration 0x2450500
    // XP2 declaration 0x25cead0
    virtual ~IRequirementFactory() = default;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters &) = 0;
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference &) const = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference &) const = 0;
};

} // namespace GameEffects

namespace GameEffects { struct RequirementSetParameters; }
namespace GameEffects { class TypeInfo; }

namespace GameEffects {

class IRequirementSetFactory {
public:
    // XP2 declaration 0x244d020
    // XP2 declaration 0x244d160
    virtual ~IRequirementSetFactory() = default;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual GameEffects::RequirementSetReference Create(const GameEffects::RequirementSetParameters &) = 0;
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementSetDefinitionReference &) const = 0;
};

} // namespace GameEffects
