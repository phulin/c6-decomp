#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AiList; }
namespace GameCore::Definition { class Difficulty; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class AiListMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f80
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * minDifficultyReference);
};

} // namespace GameCore::Definition
