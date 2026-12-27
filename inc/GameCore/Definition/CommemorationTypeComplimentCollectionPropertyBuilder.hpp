#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CommemorationType; }
namespace GameCore::Definition { class ComplimentModifiers; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ComplimentModifiersReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CommemorationTypeComplimentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers> > {
public:
    // XP2 declaration 0x228b700
    static const char * GetPropertySql();
    // XP2 declaration 0x228b790
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
};

} // namespace GameCore::Definition
