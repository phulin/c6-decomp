#pragma once

#include "xp2/types.hpp"
#include "c6/requirements/requirements.hpp"

namespace GameEffects::Requirements {

class Met : public GameEffects::Requirements::ConstRequirement {
public:
    static const char * GetTypeName();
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

} // namespace GameEffects::Requirements
