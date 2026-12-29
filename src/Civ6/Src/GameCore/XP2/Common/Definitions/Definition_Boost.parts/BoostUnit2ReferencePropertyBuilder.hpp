#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostUnit2ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit2ReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284530
    static const char * GetPropertySql();
    // XP2 declaration 0x2284540
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference);
};

} // namespace GameCore::Definition
