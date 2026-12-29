#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class PseudoYield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GreatPersonClassPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f10
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace GameCore::Definition
