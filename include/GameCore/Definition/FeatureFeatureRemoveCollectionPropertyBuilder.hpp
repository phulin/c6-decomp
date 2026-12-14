#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureFeatureRemoveCollectionPropertyBuilder : public CollectionPropertyBuilder<FeatureFeatureRemoveCollectionPropertyBuilder, Feature_RemoveReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
};

} // namespace GameCore::Definition
