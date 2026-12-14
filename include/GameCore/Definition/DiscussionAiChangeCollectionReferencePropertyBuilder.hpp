#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiscussionAiChangeCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<DiscussionAiChangeCollectionReferencePropertyBuilder, CongressAiChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Discussion * discussion, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

} // namespace GameCore::Definition
