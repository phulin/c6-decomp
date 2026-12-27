#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class StartBiasFeature; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasFeatureCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f80
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
