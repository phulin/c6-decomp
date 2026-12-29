#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_ConstRequirement.h"

namespace GameEffects::Requirements {

class OpponentUnitTagMatches final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237bd50
    static const char * GetTypeName();
    // XP2 declaration 0x237bd60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237bd70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements
