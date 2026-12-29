#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ExcludedAdjacency; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ExcludedAdjacencyTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedAdjacencyTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22927f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292830
    static void AssignProperty(GameCore::Definition::ExcludedAdjacency * excludedAdjacency, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
