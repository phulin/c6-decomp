#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeDiscussionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bae0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb20
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference);
};

} // namespace GameCore::Definition
