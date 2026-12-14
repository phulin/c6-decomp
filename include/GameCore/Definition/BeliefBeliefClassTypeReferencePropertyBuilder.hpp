#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BeliefBeliefClassTypeReferencePropertyBuilder : public ScalerPropertyBuilder<BeliefBeliefClassTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284050
    static const char * GetPropertySql();
    // XP2 declaration 0x22840e0
    static void AssignProperty(GameCore::Definition::Belief * belief, const GameCore::Definition::BeliefClass * beliefClassTypeReference);
};

} // namespace GameCore::Definition
