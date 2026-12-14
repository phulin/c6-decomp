#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>">> {
public:
    // XP2 declaration 0x22935b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2293640
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition
