#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Feature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class FeatureAddCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureAddCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292990
    static const char * GetPropertySql();
    // XP2 declaration 0x22929c0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Civic * addCivicReference);
};

} // namespace GameCore::Definition
