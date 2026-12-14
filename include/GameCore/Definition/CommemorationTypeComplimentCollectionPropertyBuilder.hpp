#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CommemorationTypeComplimentCollectionPropertyBuilder : public CollectionPropertyBuilder<CommemorationTypeComplimentCollectionPropertyBuilder, ComplimentModifiersReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
};

} // namespace GameCore::Definition
