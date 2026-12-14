#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementBonusYieldChangesPropertyBuilder : public CollectionPropertyBuilder<ImprovementBonusYieldChangesPropertyBuilder, Improvement_BonusYieldChangeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};

} // namespace GameCore::Definition
