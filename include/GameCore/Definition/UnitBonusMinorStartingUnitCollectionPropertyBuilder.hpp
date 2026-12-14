#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitBonusMinorStartingUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitBonusMinorStartingUnitCollectionPropertyBuilder, BonusMinorStartingUnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

} // namespace GameCore::Definition
