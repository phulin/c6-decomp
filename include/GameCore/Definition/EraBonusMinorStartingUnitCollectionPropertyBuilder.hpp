#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>">> {
public:
    // XP2 declaration 0x2290c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2290cf0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

} // namespace GameCore::Definition
