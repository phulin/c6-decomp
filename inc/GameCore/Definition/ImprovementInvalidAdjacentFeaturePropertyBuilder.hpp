#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_InvalidAdjacentFeature; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementInvalidAdjacentFeaturePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> > {
public:
    // XP2 declaration 0x2297390
    static const char * GetPropertySql();
    // XP2 declaration 0x2297420
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};

} // namespace GameCore::Definition
