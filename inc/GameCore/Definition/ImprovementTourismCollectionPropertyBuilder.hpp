#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_Tourism; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_TourismReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x2297770
    static const char * GetPropertySql();
    // XP2 declaration 0x2297780
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
};

} // namespace GameCore::Definition
