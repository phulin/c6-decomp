#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Requirements/ConstRequirement.hpp"

namespace GameEffects::Requirements {

class NeverMet final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x233aa60
    static const char * GetTypeName();
    // XP2 declaration 0x233aa70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x233aa90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
