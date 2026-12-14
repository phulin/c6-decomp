#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Government_SlotCountGovernmentReferencePropertyBuilder : public ScalerPropertyBuilder<Government_SlotCountGovernmentReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e50
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::Government * governmentReference);
};

} // namespace GameCore::Definition
