#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class SecretSociety; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class GovernorSecretSocietyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> > {
public:
    // XP2 declaration 0x22952b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295340
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
};

} // namespace GameCore::Definition
