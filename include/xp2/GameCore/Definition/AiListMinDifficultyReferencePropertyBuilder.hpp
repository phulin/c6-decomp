#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class AiListMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f80
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * minDifficultyReference);
};

} // namespace xp2::GameCore::Definition
