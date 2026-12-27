#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }

#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/RequirementDefinitionReference.hpp"
#include "GameEffects/RequirementReferenceList.hpp"
#include "GameEffects/RequirementSetReferenceList.hpp"
#include "GameEffects/RequirementState.hpp"

namespace GameEffects {

class IRequirement : public std::enable_shared_from_this<GameEffects::IRequirement> {
public:
    using OnStateChangedEvent = GameCore::Message::Signal<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >;
    // XP2 declaration 0x243a530
    // XP2 declaration 0x243a540
    virtual ~IRequirement() = default;
    virtual bool Initialize(const GameEffects::RequirementParameters &) = 0;
    virtual int GetInstanceId() const = 0;
    virtual void SetInstanceId(int) = 0;
    virtual const GameEffects::RequirementDefinitionReference & GetDefinition() const = 0;
    virtual const GameEffects::ModifierObjectReference & GetContext() const = 0;
    virtual const GameEffects::ModifierObjectReference & GetSubject() const = 0;
    virtual GameEffects::RequirementState GetState() = 0;
    virtual void ForceState(GameEffects::RequirementState) = 0;
    virtual bool IsMet() const = 0;
    virtual bool GetProgress(int &, int &) const = 0;
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual bool IsActive() const = 0;
    virtual bool IsEphemeral() const = 0;
    virtual GameEffects::IRequirement::OnStateChangedEvent & GetOnStateChanged() = 0;
    virtual GameEffects::RequirementReferenceList GetInnerRequirements() const = 0;
    virtual GameEffects::RequirementSetReferenceList GetInnerRequirementSets() const = 0;
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;
    virtual const std::string & ToString() const = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &) const = 0;
};

} // namespace GameEffects
