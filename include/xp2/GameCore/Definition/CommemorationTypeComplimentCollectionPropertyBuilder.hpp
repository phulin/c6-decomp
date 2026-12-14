#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CommemorationTypeComplimentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers>">> {
public:
    // XP2 declaration 0x228b700
    static const char * GetPropertySql();
    // XP2 declaration 0x228b790
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
};

} // namespace xp2::GameCore::Definition
