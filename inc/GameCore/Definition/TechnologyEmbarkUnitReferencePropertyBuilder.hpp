#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyEmbarkUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyEmbarkUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f70
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Unit * embarkUnitReference);
};

} // namespace GameCore::Definition
