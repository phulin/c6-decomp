#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class FeatureRemoveTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22931a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931b0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Technology * removeTechReference);
};

} // namespace GameCore::Definition
