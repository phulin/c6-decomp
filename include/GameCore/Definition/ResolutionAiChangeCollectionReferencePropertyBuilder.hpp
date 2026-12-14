#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResolutionAiChangeCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<ResolutionAiChangeCollectionReferencePropertyBuilder, CongressAiChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

} // namespace GameCore::Definition
