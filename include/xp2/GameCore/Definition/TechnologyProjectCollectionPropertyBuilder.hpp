#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>">> {
public:
    // XP2 declaration 0x2322720
    static const char * GetPropertySql();
    // XP2 declaration 0x2322730
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

} // namespace xp2::GameCore::Definition
