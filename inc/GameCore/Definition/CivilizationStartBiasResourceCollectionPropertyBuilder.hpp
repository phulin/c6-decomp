#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class StartBiasResource; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartBiasResourceReferenceCollection.hpp"

namespace GameCore::Definition {

class CivilizationStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
public:
    // XP2 declaration 0x228a500
    static const char * GetPropertySql();
    // XP2 declaration 0x228a590
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

} // namespace GameCore::Definition
