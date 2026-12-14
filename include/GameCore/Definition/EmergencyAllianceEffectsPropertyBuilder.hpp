#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyAllianceEffectsPropertyBuilder : public CollectionPropertyBuilder<EmergencyAllianceEffectsPropertyBuilder, EmergencyBuffReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects);
};

} // namespace GameCore::Definition
