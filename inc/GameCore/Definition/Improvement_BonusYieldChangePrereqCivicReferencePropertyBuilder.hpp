#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement_BonusYieldChange; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a80
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a90
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
