#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiListMinDifficultyReferencePropertyBuilder : public ScalerPropertyBuilder<AiListMinDifficultyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * minDifficultyReference);
};

} // namespace GameCore::Definition
