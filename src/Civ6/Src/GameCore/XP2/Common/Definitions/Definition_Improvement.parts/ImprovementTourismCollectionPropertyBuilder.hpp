#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_Tourism; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x2297770
    static const char * GetPropertySql();
    // XP2 declaration 0x2297780
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
};

} // namespace GameCore::Definition
