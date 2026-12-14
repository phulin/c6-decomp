#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicMandatoryObsoleteCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>">> {
public:
    // XP2 declaration 0x2288b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2288b50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
};

} // namespace GameCore::Definition
