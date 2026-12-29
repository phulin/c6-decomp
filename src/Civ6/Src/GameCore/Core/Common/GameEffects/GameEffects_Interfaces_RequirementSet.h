#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementSetParameters; }

#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class IRequirementSet : public std::enable_shared_from_this<GameEffects::IRequirementSet> {
public:
    using OnStateChangedEvent = GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >;
    // XP2 declaration 0x243a180
    // XP2 declaration 0x243a190
    virtual ~IRequirementSet() = default;
    virtual bool Initialize(const GameEffects::RequirementSetParameters &) = 0;
    virtual void Attach() = 0;
    virtual void Detach() = 0;
    virtual int GetInstanceId() const = 0;
    virtual void SetInstanceId(int) = 0;
    virtual const GameEffects::RequirementSetDefinitionReference & GetDefinition() const = 0;
    virtual const GameEffects::ModifierObjectReference & GetContext() const = 0;
    virtual const GameEffects::ModifierObjectReference & GetSubject() const = 0;
    virtual GameEffects::RequirementState GetState() = 0;
    virtual bool IsMet() const = 0;
    virtual bool GetProgress(int &, int &) const = 0;
    virtual bool IsTriggered() const = 0;
    virtual void ResetTrigger() = 0;
    virtual GameEffects::IRequirementSet::OnStateChangedEvent & GetOnStateChanged() = 0;
    virtual const GameEffects::RequirementReferenceList & GetRequirements() const = 0;
    virtual bool Has(GameEffects::RequirementReference) const = 0;
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;
    virtual const std::string & ToString() const = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &) const = 0;
};

} // namespace GameEffects
