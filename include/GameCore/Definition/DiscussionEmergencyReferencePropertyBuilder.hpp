#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiscussionEmergencyReferencePropertyBuilder : public ScalerPropertyBuilder<DiscussionEmergencyReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

} // namespace GameCore::Definition
