#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicObsoleteCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>">> {
public:
    // XP2 declaration 0x2288b70
    static const char * GetPropertySql();
    // XP2 declaration 0x2288b80
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
};

} // namespace GameCore::Definition
