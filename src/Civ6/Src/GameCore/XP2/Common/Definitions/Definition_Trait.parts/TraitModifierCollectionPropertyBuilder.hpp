#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class TraitModifier; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TraitModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> > {
public:
    // XP2 declaration 0x2323300
    static const char * GetPropertySql();
    // XP2 declaration 0x2323390
    static void AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
};

} // namespace GameCore::Definition
