#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementBonusYieldChangesPropertyBuilder : public CollectionPropertyBuilder<ImprovementBonusYieldChangesPropertyBuilder, Improvement_BonusYieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x2297010
    static const char * GetPropertySql();
    // XP2 declaration 0x22970a0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};

} // namespace GameCore::Definition
