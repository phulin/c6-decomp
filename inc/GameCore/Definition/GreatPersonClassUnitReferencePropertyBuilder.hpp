#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f40
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
