#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class FAutoArchive;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class IModifier : public std::enable_shared_from_this<GameEffects::IModifier> {
public:
    // XP2 declaration 0x2439c60
    // XP2 declaration 0x2439c70
    virtual ~IModifier() = default;
    virtual int GetInstanceId() const = 0;
    virtual void SetInstanceId(int) = 0;
    virtual const GameEffects::ModifierDefinitionReference & GetDefinition() const = 0;
    virtual const GameEffects::ModifierObjectReference & GetOwner() const = 0;
    virtual GameEffects::ModifierObjectReferenceList GetSubjects() const = 0;
    virtual GameEffects::ModifierObjectReferenceList GetIgnoredObjects() const = 0;
    virtual GameEffects::ModifierObjectReferenceList GetTrackedObjects() const = 0;
    virtual const GameEffects::RequirementSetReference & GetOwnerRequirementSet() const = 0;
    virtual GameEffects::RequirementSetReference GetTrackedObjectRequirementSet(const GameEffects::ModifierObjectReference &) const = 0;
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual bool IsActivated() const = 0;
    virtual bool WasActivated() const = 0;
    virtual const std::string & ToString() const = 0;
    virtual bool LoadState(GameEffects::ModifierObjectReferenceList, GameEffects::ModifierObjectReferenceList, GameEffects::ModifierObjectReferenceList, bool, bool) = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &, GameEffects::ModifierObjectReference) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, GameCore::FixedPoint &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, std::string &) const = 0;
    virtual void Disable() = 0;
    virtual void ObjectDestroyed(const GameEffects::ModifierObjectReference &) = 0;
    virtual FAutoArchive & GetAutoArchive() = 0;
};

} // namespace GameEffects
