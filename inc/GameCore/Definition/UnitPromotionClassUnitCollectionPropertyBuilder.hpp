#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitPromotionClass; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitPromotionClassUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2325610
    static const char * GetPropertySql();
    // XP2 declaration 0x2325620
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace GameCore::Definition
