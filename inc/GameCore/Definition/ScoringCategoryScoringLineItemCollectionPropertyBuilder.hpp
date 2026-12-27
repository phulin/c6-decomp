#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ScoringCategory; }
namespace GameCore::Definition { class ScoringLineItem; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ScoringLineItemReferenceCollection.hpp"

namespace GameCore::Definition {

class ScoringCategoryScoringLineItemCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> > {
public:
    // XP2 declaration 0x2320b30
    static const char * GetPropertySql();
    // XP2 declaration 0x2320bd0
    static void AssignProperty(GameCore::Definition::ScoringCategory * scoringCategory, GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
};

} // namespace GameCore::Definition
