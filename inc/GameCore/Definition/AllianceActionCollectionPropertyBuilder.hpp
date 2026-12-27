#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Alliance; }
namespace GameCore::Definition { class DiplomaticAction; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticActionReferenceCollection.hpp"

namespace GameCore::Definition {

class AllianceActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> > {
public:
    // XP2 declaration 0x2282fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283000
    static void AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
};

} // namespace GameCore::Definition
