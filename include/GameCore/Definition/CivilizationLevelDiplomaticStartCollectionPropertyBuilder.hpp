#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationLevelDiplomaticStartCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>">> {
public:
    // XP2 declaration 0x228afb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228b070
    static void AssignProperty(GameCore::Definition::CivilizationLevel * civilizationLevel, GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
};

} // namespace GameCore::Definition
