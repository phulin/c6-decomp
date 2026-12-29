#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CongressAiChange; }
namespace GameCore::Definition { class Discussion; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CongressAiChangeDiscussionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bae0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb20
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference);
};

} // namespace GameCore::Definition
