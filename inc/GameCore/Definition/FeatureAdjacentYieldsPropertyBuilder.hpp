#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Feature_AdjacentYield; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldReferenceCollection.hpp"

namespace GameCore::Definition {

class FeatureAdjacentYieldsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield> > {
public:
    // XP2 declaration 0x2292a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2292ad0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
};

} // namespace GameCore::Definition
