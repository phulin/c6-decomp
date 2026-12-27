#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature_Remove; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Feature_RemoveYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22939d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22939e0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
