#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirementSetDefinition.hpp"

namespace xp2::GameEffects {

class SimpleRequirementSetDefinition : public GameEffects::IRequirementSetDefinition {
public:
    // XP2 declaration 0x2430cd0
    // XP2 declaration 0x2430d00
    virtual ~SimpleRequirementSetDefinition();
private:
    GameEffects::RequirementSetId m_Id;  // 0x8
    GameEffects::RequirementSetTypeId m_TypeId;  // 0x20
    xp2::Type<"std::__1::vector<std::__1::basic_string<char>, GameEffects::Memory::Allocator<std::__1::basic_string<char> > >"> m_Requirements;  // 0x28
};

} // namespace xp2::GameEffects
