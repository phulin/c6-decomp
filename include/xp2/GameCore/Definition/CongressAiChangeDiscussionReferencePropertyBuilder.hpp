#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CongressAiChangeDiscussionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bae0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb20
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference);
};

} // namespace xp2::GameCore::Definition
