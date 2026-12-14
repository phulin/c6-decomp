#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GoodyHutSubTypeGoodyHutCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>">> {
public:
    // XP2 declaration 0x2294620
    static const char * GetPropertySql();
    // XP2 declaration 0x22946b0
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
};

} // namespace xp2::GameCore::Definition
