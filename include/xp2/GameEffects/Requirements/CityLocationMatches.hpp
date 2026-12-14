#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityLocationMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23776f0
    static const char * GetTypeName();
    // XP2 declaration 0x2377700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2377770
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2434fc0
    virtual ~CityLocationMatches();
    // XP2 declaration 0x25049a0
    CityLocationMatches();
};

} // namespace xp2::GameEffects::Requirements
