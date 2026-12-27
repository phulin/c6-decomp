#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Map_GreatPersonClass; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299c30
    static const char * GetPropertySql();
    // XP2 declaration 0x2299c60
    static void AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
