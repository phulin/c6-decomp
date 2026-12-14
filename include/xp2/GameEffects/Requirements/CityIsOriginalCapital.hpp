#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityIsOriginalCapital : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23771c0
    static const char * GetTypeName();
    // XP2 declaration 0x23771d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23771e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2434fa0
    virtual ~CityIsOriginalCapital();
    // XP2 declaration 0x2503190
    CityIsOriginalCapital();
};

} // namespace xp2::GameEffects::Requirements
