#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance; }
namespace GameCore::Definition { class EmergencyBuff; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class EmergencyAllianceEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff> > {
public:
    // XP2 declaration 0x228fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fd60
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects);
};

} // namespace GameCore::Definition
