#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeDiscussionReferencePropertyBuilder : public ScalerPropertyBuilder<CongressAiChangeDiscussionReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference);
};

} // namespace GameCore::Definition
