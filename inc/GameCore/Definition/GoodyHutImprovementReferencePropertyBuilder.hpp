#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GoodyHut; }
namespace GameCore::Definition { class Improvement; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GoodyHutImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22945c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294600
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
