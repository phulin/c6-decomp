#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiListMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f40
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

} // namespace GameCore::Definition
