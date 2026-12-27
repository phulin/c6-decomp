#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_BonusYieldChange; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298af0
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
