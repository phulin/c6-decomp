#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CommemorationTypeCommemorationCollectionPropertyBuilder : public CollectionPropertyBuilder<CommemorationTypeCommemorationCollectionPropertyBuilder, CommemorationModifiersReferenceCollection> {
public:
    // XP2 declaration 0x228b360
    static const char * GetPropertySql();
    // XP2 declaration 0x228b410
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};

} // namespace GameCore::Definition
