#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243b0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference);
};

} // namespace GameCore::Definition
