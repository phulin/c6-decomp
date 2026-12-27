#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324430
    static const char * GetPropertySql();
    // XP2 declaration 0x2324440
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
