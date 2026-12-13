#pragma once

#if 0 // XP2 scaffold
// GameEffects::IRequirementSet
namespace GameEffects {
class IRequirementSet : public std::__1::enable_shared_from_this<GameEffects::IRequirementSet> {
public:
    // XP2 declaration 0x241d7d0
    IRequirementSet();
    // XP2 declaration 0x243a180
    // XP2 declaration 0x243a190
    virtual ~IRequirementSet();  // virtual slot 0
    // No separate body
    virtual bool Initialize(const GameEffects::RequirementSetParameters &) = 0;  // virtual slot 2
    // No separate body
    virtual void Attach() = 0;  // virtual slot 3
    // No separate body
    virtual void Detach() = 0;  // virtual slot 4
    // No separate body
    virtual int GetInstanceId() const = 0;  // virtual slot 5
    // No separate body
    virtual void SetInstanceId(int) = 0;  // virtual slot 6
    // No separate body
    virtual const GameEffects::RequirementSetDefinitionReference & GetDefinition() const = 0;  // virtual slot 7
    // No separate body
    virtual const GameEffects::ModifierObjectReference & GetContext() const = 0;  // virtual slot 8
    // No separate body
    virtual const GameEffects::ModifierObjectReference & GetSubject() const = 0;  // virtual slot 9
    // No separate body
    virtual GameEffects::RequirementState GetState() = 0;  // virtual slot 10
    // No separate body
    virtual bool IsMet() const = 0;  // virtual slot 11
    // No separate body
    virtual bool GetProgress(int &, int &) const = 0;  // virtual slot 12
    // No separate body
    virtual bool IsTriggered() const = 0;  // virtual slot 13
    // No separate body
    virtual void ResetTrigger() = 0;  // virtual slot 14
private:
    using OnStateChangedEvent = GameCore::Message::Signal<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >;
public:
    // No separate body
    virtual GameEffects::IRequirementSet::OnStateChangedEvent & GetOnStateChanged() = 0;  // virtual slot 15
    // No separate body
    virtual const GameEffects::RequirementReferenceList & GetRequirements() const = 0;  // virtual slot 16
    // No separate body
    virtual bool Has(GameEffects::RequirementReference) const = 0;  // virtual slot 17
    // No separate body
    virtual bool References(const GameEffects::ModifierObjectReference &) const = 0;  // virtual slot 18
    // No separate body
    virtual const std::__1::string & ToString() const = 0;  // virtual slot 19
    // No separate body
    virtual void PushTextArguments(GameEffects::LocalizedString &) const = 0;  // virtual slot 20
};
}
#endif // XP2 scaffold
