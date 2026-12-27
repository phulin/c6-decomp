#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatWorkObjectType; }
namespace GameCore::Definition { class PseudoYield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkObjectTypePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWorkObjectTypePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22968d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22968e0
    static void AssignProperty(GameCore::Definition::GreatWorkObjectType * greatWorkObjectType, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
