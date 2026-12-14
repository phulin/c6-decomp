#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>">> {
public:
    // XP2 declaration 0x2298630
    static const char * GetPropertySql();
    // XP2 declaration 0x22986c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace xp2::GameCore::Definition
