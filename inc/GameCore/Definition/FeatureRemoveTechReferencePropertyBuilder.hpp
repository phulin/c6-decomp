#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureRemoveTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22931a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931b0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Technology * removeTechReference);
};

} // namespace GameCore::Definition
