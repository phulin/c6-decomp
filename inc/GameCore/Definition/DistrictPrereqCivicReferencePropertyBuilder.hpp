#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee20
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee30
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
