#pragma once

#if 0 // XP2 scaffold
// GameEffects::IModifierDefinition
namespace GameEffects {
class IModifierDefinition : public std::__1::enable_shared_from_this<GameEffects::IModifierDefinition> {
public:
    // XP2 declaration 0x241ea00
    IModifierDefinition();
    // XP2 declaration 0x243a640
    // XP2 declaration 0x243a650
    virtual ~IModifierDefinition();  // virtual slot 0
    // No separate body
    virtual const GameEffects::ModifierId & GetId() const = 0;  // virtual slot 2
    // No separate body
    virtual GameEffects::ModifierTypeId GetTypeId() const = 0;  // virtual slot 3
    // No separate body
    virtual bool IsPermanent() const = 0;  // virtual slot 4
    // No separate body
    virtual bool IsRunOnce() const = 0;  // virtual slot 5
    // No separate body
    virtual bool IsNewOnly() const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsRepeatable() const = 0;  // virtual slot 7
    // No separate body
    virtual uint16_t GetOwnerStackLimit() const = 0;  // virtual slot 8
    // No separate body
    virtual uint16_t GetSubjectStackLimit() const = 0;  // virtual slot 9
    // No separate body
    virtual const GameEffects::ArgumentList & GetArguments() const = 0;  // virtual slot 10
    // No separate body
    virtual GameEffects::ArgumentList & EditArguments() = 0;  // virtual slot 11
    // No separate body
    virtual const GameEffects::RequirementSetId & GetOwnerRequirementSetId() const = 0;  // virtual slot 12
    // No separate body
    virtual const GameEffects::RequirementSetId & GetSubjectRequirementSetId() const = 0;  // virtual slot 13
};
}
#endif // XP2 scaffold
