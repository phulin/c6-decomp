#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Leader; }
namespace GameCore::Definition { class Religion; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ReligionReferenceCollection.hpp"

namespace GameCore::Definition {

class LeaderReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
public:
    // XP2 declaration 0x2299770
    static const char * GetPropertySql();
    // XP2 declaration 0x2299780
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

} // namespace GameCore::Definition
