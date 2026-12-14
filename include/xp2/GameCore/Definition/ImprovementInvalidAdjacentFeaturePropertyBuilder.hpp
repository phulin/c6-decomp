#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementInvalidAdjacentFeaturePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>">> {
public:
    // XP2 declaration 0x2297390
    static const char * GetPropertySql();
    // XP2 declaration 0x2297420
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};

} // namespace xp2::GameCore::Definition
