#pragma once

#if 0 // XP2 scaffold
// GameEffects::IRequirementSetDefinition
namespace GameEffects {
class IRequirementSetDefinition {
public:
    // XP2 declaration 0x241ece0
    IRequirementSetDefinition();
    // XP2 declaration 0x243a730
    // XP2 declaration 0x243a740
    virtual ~IRequirementSetDefinition();  // virtual slot 0
    // No separate body
    virtual const GameEffects::RequirementSetId & GetId() const = 0;  // virtual slot 2
    // No separate body
    virtual GameEffects::RequirementSetTypeId GetTypeId() const = 0;  // virtual slot 3
    // No separate body
    virtual const std::__1::vector<std::__1::basic_string<char>, GameEffects::Memory::Allocator<std::__1::basic_string<char> > > & GetRequirements() const = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
