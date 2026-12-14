#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureFeatureRemoveCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>">> {
public:
    // XP2 declaration 0x2292dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292e50
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
};

} // namespace GameCore::Definition
