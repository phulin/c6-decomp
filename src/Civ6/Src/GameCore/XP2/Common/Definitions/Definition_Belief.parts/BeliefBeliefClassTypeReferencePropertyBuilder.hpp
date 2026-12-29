#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Belief; }
namespace GameCore::Definition { class BeliefClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BeliefBeliefClassTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BeliefBeliefClassTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284050
    static const char * GetPropertySql();
    // XP2 declaration 0x22840e0
    static void AssignProperty(GameCore::Definition::Belief * belief, const GameCore::Definition::BeliefClass * beliefClassTypeReference);
};

} // namespace GameCore::Definition
