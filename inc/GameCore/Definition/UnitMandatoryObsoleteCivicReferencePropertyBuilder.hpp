#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitMandatoryObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324340
    static const char * GetPropertySql();
    // XP2 declaration 0x2324350
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
};

} // namespace GameCore::Definition
