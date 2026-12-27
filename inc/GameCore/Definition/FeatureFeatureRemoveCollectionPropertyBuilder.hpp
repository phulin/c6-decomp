#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Feature_Remove; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Feature_RemoveReferenceCollection.hpp"

namespace GameCore::Definition {

class FeatureFeatureRemoveCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove> > {
public:
    // XP2 declaration 0x2292dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292e50
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
};

} // namespace GameCore::Definition
