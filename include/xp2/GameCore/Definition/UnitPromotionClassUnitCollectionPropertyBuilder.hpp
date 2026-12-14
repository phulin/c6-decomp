#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionClassUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>">> {
public:
    // XP2 declaration 0x2325610
    static const char * GetPropertySql();
    // XP2 declaration 0x2325620
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace xp2::GameCore::Definition
