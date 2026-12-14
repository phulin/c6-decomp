#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsMajor : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x2386400
    static const char * GetTypeName();
    // XP2 declaration 0x2386410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2386420
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2435280
    virtual ~PlayerIsMajor();
    // XP2 declaration 0x252e540
    PlayerIsMajor();
};

} // namespace xp2::GameEffects::Requirements
