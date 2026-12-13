#pragma once

#if 0 // XP2 scaffold
// GameEffects::IRequirementDefinition
namespace GameEffects {
class IRequirementDefinition {
public:
    // XP2 declaration 0x241ecd0
    IRequirementDefinition();
    // XP2 declaration 0x243a710
    // XP2 declaration 0x243a720
    virtual ~IRequirementDefinition();  // virtual slot 0
    // No separate body
    virtual const GameEffects::RequirementId & GetId() const = 0;  // virtual slot 2
    // No separate body
    virtual GameEffects::RequirementTypeId GetTypeId() const = 0;  // virtual slot 3
    // No separate body
    virtual const GameEffects::ArgumentList & GetArguments() const = 0;  // virtual slot 4
    // No separate body
    virtual GameEffects::ArgumentList & EditArguments() = 0;  // virtual slot 5
    // No separate body
    virtual int GetImpact() const = 0;  // virtual slot 6
    // No separate body
    virtual int GetLikeliness() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetProgressWeight() const = 0;  // virtual slot 8
    // No separate body
    virtual bool IsInverse() const = 0;  // virtual slot 9
    // No separate body
    virtual bool IsPersistent() const = 0;  // virtual slot 10
    // No separate body
    virtual bool IsReverse() const = 0;  // virtual slot 11
    // No separate body
    virtual bool IsTriggered() const = 0;  // virtual slot 12
    // No separate body
    virtual bool Matches(GameEffects::IRequirementDefinition *) const = 0;  // virtual slot 13
};
}
#endif // XP2 scaffold
