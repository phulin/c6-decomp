#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class AllianceActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>">> {
public:
    // XP2 declaration 0x2282fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283000
    static void AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
};

} // namespace GameCore::Definition
