#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeNameTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2283b70
    static const char * GetPropertySql();
    // XP2 declaration 0x2283bd0
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};

} // namespace GameCore::Definition
