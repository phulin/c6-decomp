#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CommemorationTypeCommemorationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers>">> {
public:
    // XP2 declaration 0x228b360
    static const char * GetPropertySql();
    // XP2 declaration 0x228b410
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};

} // namespace xp2::GameCore::Definition
