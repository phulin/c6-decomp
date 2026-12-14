#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class Met : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x233aa20
    static const char * GetTypeName();
    // XP2 declaration 0x233aa30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x233aa50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2430bc0
    virtual ~Met();
    // XP2 declaration 0x24544c0
    Met();
};

} // namespace xp2::GameEffects::Requirements
