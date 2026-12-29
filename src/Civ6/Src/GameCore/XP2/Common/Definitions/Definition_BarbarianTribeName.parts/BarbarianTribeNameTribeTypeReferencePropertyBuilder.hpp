#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BarbarianTribe; }
namespace GameCore::Definition { class BarbarianTribeName; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BarbarianTribeNameTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283b70
    static const char * GetPropertySql();
    // XP2 declaration 0x2283bd0
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};

} // namespace GameCore::Definition
