#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorPromotion; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GovernorReferenceCollection.hpp"

namespace GameCore::Definition {

class GovernorPromotionGovernorCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor> > {
public:
    // XP2 declaration 0x2295630
    static const char * GetPropertySql();
    // XP2 declaration 0x22956e0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection);
};

} // namespace GameCore::Definition
