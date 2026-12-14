#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraStartingEraCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>">> {
public:
    // XP2 declaration 0x2291a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2291ae0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
};

} // namespace GameCore::Definition
