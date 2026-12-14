#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementBonusYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>">> {
public:
    // XP2 declaration 0x2297010
    static const char * GetPropertySql();
    // XP2 declaration 0x22970a0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};

} // namespace xp2::GameCore::Definition
