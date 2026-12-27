#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorPromotion; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GovernorPromotionReferenceCollection.hpp"

namespace GameCore::Definition {

class GovernorPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> > {
public:
    // XP2 declaration 0x2294f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2294fc0
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
};

} // namespace GameCore::Definition
