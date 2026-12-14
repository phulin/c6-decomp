#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298eb0
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
