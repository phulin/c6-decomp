#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>">> {
public:
    // XP2 declaration 0x2323f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2323f70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

} // namespace xp2::GameCore::Definition
