#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects {

using TypeId = uint32_t;

} // namespace GameEffects

namespace GameEffects {

using EffectTypeId = GameEffects::TypeId;

} // namespace GameEffects

namespace GameEffects {

using CollectionTypeId = GameEffects::TypeId;

} // namespace GameEffects

namespace GameEffects {

using ModifierTypeId = GameEffects::TypeId;

} // namespace GameEffects

namespace GameEffects {

using RequirementTypeId = GameEffects::TypeId;

} // namespace GameEffects

namespace GameEffects {

using RequirementSetTypeId = GameEffects::TypeId;

} // namespace GameEffects

namespace GameEffects {

using Identifier = std::string;

} // namespace GameEffects

namespace GameEffects {

using ModifierId = GameEffects::Identifier;

} // namespace GameEffects

namespace GameEffects {

using RequirementId = GameEffects::Identifier;

} // namespace GameEffects

namespace GameEffects {

using RequirementSetId = GameEffects::Identifier;

} // namespace GameEffects

namespace Localization { class String; }

namespace GameEffects {

using LocalizedString = Localization::String;

} // namespace GameEffects

#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameEffects {

using ModifierObjectTypeId = ::Types::GUID;

} // namespace GameEffects

namespace GameEffects {

using ModifierObjectInterfaceTypeId = ::Types::GUID;

} // namespace GameEffects

namespace GameEffects {

enum class RequirementState : int { Met = 0, NotMet = 1, AlwaysMet = 2, NeverMet = 3, MetOnce = 4, };

} // namespace GameEffects

namespace GameEffects {

enum class SubRequirementState : int { InProgress = 0, Tied = 1, Completed = 2, Failed = 3, };

} // namespace GameEffects

namespace GameEffects {

enum class ValidateDefinitionResult : int { Valid = 0, NotSupported = 1, InvalidArguments = 2, InvalidRequirements = 3, UnknownError = 4, MissingDefinition = 5, };

} // namespace GameEffects

namespace GameEffects {

using ArgumentString = std::string;

} // namespace GameEffects

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameEffects {

using ArgumentNumeric = GameCore::FixedPoint;

} // namespace GameEffects

namespace GameEffects {

struct ArgumentDefinition {
    GameEffects::ArgumentString Name;
    GameEffects::ArgumentString Value;
    GameEffects::ArgumentString Function;
    GameEffects::ArgumentString Extra;
    GameEffects::ArgumentString SecondExtra;
    // XP2 declaration 0x2325d50
    ArgumentDefinition() = default;
    // XP2 declaration 0x2325d80
    ArgumentDefinition(GameEffects::ArgumentString name, GameEffects::ArgumentString value);
    // XP2 declaration 0x2325dd0
    ArgumentDefinition(GameEffects::ArgumentString name, GameEffects::ArgumentString value, GameEffects::ArgumentString function, GameEffects::ArgumentString extra, GameEffects::ArgumentString secondExtra);
    // XP2 declaration 0x2325e60
    bool operator==(const GameEffects::ArgumentDefinition & rhs) const;
};

} // namespace GameEffects

namespace GameEffects { struct ArgumentDefinition; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

namespace GameEffects {

using ArgumentList = std::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >;

} // namespace GameEffects

namespace GameEffects { class IModifierObject; }

namespace GameEffects {

using ModifierObjectReference = std::shared_ptr<GameEffects::IModifierObject>;

} // namespace GameEffects

namespace GameEffects { class IModifierObject; }

namespace GameEffects {

using ModifierObjectReferenceList = std::vector<std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifierObject> > >;

} // namespace GameEffects

namespace GameEffects { class IModifierDefinition; }

namespace GameEffects {

using ModifierDefinitionReference = std::shared_ptr<GameEffects::IModifierDefinition>;

} // namespace GameEffects

namespace GameEffects { class IModifierDefinition; }

namespace GameEffects {

using ModifierDefinitionReferenceList = std::vector<std::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifierDefinition> > >;

} // namespace GameEffects

namespace GameEffects { class IRequirementDefinition; }

namespace GameEffects {

using RequirementDefinitionReference = std::shared_ptr<GameEffects::IRequirementDefinition>;

} // namespace GameEffects

namespace GameEffects { class IRequirementSetDefinition; }

namespace GameEffects {

using RequirementSetDefinitionReference = std::shared_ptr<GameEffects::IRequirementSetDefinition>;

} // namespace GameEffects

#include "Civ6/Src/GameCore/Shared/Signals.h"

namespace GameEffects {

using Signal = GameCore::Message::Signal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >;

} // namespace GameEffects

namespace GameEffects { class IModifierObject; }

namespace GameEffects {

using SignalWithObject = GameCore::Message::Signal<void (std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >;

} // namespace GameEffects

namespace GameEffects { class Instance; }

namespace GameEffects {

struct RequirementParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::RequirementDefinitionReference Definition;
    GameEffects::ModifierObjectReference Context;
    GameEffects::ModifierObjectReference Subject;
    // XP2 declaration 0x241e040
    RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
};

} // namespace GameEffects

namespace GameEffects { class Instance; }

namespace GameEffects {

struct RequirementSetParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::RequirementSetDefinitionReference Definition;
    GameEffects::ModifierObjectReference Context;
    GameEffects::ModifierObjectReference Subject;
    // XP2 declaration 0x241e130
    RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
};

} // namespace GameEffects

namespace GameEffects { class Instance; }

namespace GameEffects {

struct CollectionParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::ModifierObjectReference Owner;
    // XP2 declaration 0x241b730
    CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner);
};

} // namespace GameEffects

namespace GameEffects { class Instance; }

namespace GameEffects {

struct EffectParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::ModifierDefinitionReference Definition;
    GameEffects::ModifierObjectReference Owner;
    // XP2 declaration 0x241b760
    EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner);
};

} // namespace GameEffects

namespace GameEffects { class IModifier; }

namespace GameEffects {

using ModifierReference = std::shared_ptr<GameEffects::IModifier>;

} // namespace GameEffects

namespace GameEffects { class IModifier; }

namespace GameEffects {

using ModifierReferenceList = std::vector<std::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifier> > >;

} // namespace GameEffects

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class IModifierObject; }

namespace GameEffects {

class IModifierCollection : public std::enable_shared_from_this<GameEffects::IModifierCollection> {
public:
    virtual bool Initialize(const GameEffects::CollectionParameters &) = 0;
    virtual bool IsStreamingCollection() const = 0;
    virtual bool Items(GameEffects::ModifierObjectReferenceList &) = 0;
    virtual GameEffects::Signal & GetOnChanged() = 0;
    virtual GameCore::Message::Signal<void (std::shared_ptr<GameEffects::IModifierObject> &, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & GetOnItemsAddedOrRemoved() = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const = 0;
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference &) = 0;
};

} // namespace GameEffects

namespace GameEffects { class IModifierCollection; }

namespace GameEffects {

using ModifierCollectionReference = std::shared_ptr<GameEffects::IModifierCollection>;

} // namespace GameEffects

namespace GameEffects { struct EffectParameters; }

namespace GameEffects {

class IModifierEffect {
public:
    virtual bool Initialize(const GameEffects::EffectParameters &) = 0;
    virtual void AttachModifier(int) = 0;
    virtual void DetachModifier(int) = 0;
    virtual void BeforeUpdate(int) = 0;
    virtual void AfterUpdate(int) = 0;
    virtual bool Apply(const GameEffects::ModifierObjectReference &, int) = 0;
    virtual bool Remove(const GameEffects::ModifierObjectReference &, int) = 0;
    virtual bool SupportsRemove() const = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &, int, GameEffects::ModifierObjectReference) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const = 0;
};

} // namespace GameEffects

namespace GameEffects { class IModifierEffect; }

namespace GameEffects {

using ModifierEffectReference = std::shared_ptr<GameEffects::IModifierEffect>;

} // namespace GameEffects

namespace GameEffects { class IRequirement; }

namespace GameEffects {

using RequirementReference = std::shared_ptr<GameEffects::IRequirement>;

} // namespace GameEffects

namespace GameEffects { class IRequirement; }

namespace GameEffects {

using RequirementReferenceList = std::vector<std::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IRequirement> > >;

} // namespace GameEffects

namespace GameEffects { class IRequirementSet; }

namespace GameEffects {

using RequirementSetReference = std::shared_ptr<GameEffects::IRequirementSet>;

} // namespace GameEffects

namespace GameEffects { class IRequirementSet; }

namespace GameEffects {

using RequirementSetReferenceList = std::vector<std::shared_ptr<GameEffects::IRequirementSet>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IRequirementSet> > >;

} // namespace GameEffects
