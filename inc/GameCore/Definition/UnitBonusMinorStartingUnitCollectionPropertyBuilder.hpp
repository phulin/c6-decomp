#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BonusMinorStartingUnit; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/BonusMinorStartingUnitReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2323f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2323f70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};

} // namespace GameCore::Definition
