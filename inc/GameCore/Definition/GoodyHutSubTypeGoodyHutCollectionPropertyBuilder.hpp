#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GoodyHut; }
namespace GameCore::Definition { class GoodyHutSubType; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GoodyHutSubTypeReferenceCollection.hpp"

namespace GameCore::Definition {

class GoodyHutSubTypeGoodyHutCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType> > {
public:
    // XP2 declaration 0x2294620
    static const char * GetPropertySql();
    // XP2 declaration 0x22946b0
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
};

} // namespace GameCore::Definition
