#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }
namespace GameCore::Definition { class UnitPromotionPrereq; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> > {
public:
    // XP2 declaration 0x2324ee0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324f80
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
};

} // namespace GameCore::Definition
