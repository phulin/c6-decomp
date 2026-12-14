#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class NotMet : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x233aaa0
    static const char * GetTypeName();
    // XP2 declaration 0x233aab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x233aad0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2430c00
    virtual ~NotMet();
    // XP2 declaration 0x24554a0
    NotMet();
};

} // namespace xp2::GameEffects::Requirements
