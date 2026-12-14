#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CommemorationTypeCommemorationCollectionPropertyBuilder : public CollectionPropertyBuilder<CommemorationTypeCommemorationCollectionPropertyBuilder, CommemorationModifiersReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};

} // namespace GameCore::Definition
