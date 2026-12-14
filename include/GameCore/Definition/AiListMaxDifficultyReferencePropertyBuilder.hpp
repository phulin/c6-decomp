#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class AiListMaxDifficultyReferencePropertyBuilder : public ScalerPropertyBuilder<AiListMaxDifficultyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * maxDifficultyReference);
};

} // namespace GameCore::Definition
