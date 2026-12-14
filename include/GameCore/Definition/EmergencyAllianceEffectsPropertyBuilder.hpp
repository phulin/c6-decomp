#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyAllianceEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>">> {
public:
    // XP2 declaration 0x228fcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fd60
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects);
};

} // namespace GameCore::Definition
