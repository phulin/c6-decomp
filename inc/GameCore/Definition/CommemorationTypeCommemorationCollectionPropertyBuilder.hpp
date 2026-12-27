#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CommemorationModifiers; }
namespace GameCore::Definition { class CommemorationType; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationModifiersReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CommemorationTypeCommemorationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers> > {
public:
    // XP2 declaration 0x228b360
    static const char * GetPropertySql();
    // XP2 declaration 0x228b410
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};

} // namespace GameCore::Definition
