#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyMandatoryObsoleteTechCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>">> {
public:
    // XP2 declaration 0x2322310
    static const char * GetPropertySql();
    // XP2 declaration 0x2322320
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection);
};

} // namespace xp2::GameCore::Definition
