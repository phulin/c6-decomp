#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingEraCollectionPropertyBuilder : public CollectionPropertyBuilder<EraStartingEraCollectionPropertyBuilder, StartEraReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
};

} // namespace GameCore::Definition
