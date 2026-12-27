#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class CivicPrereq; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPrereqPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2289640
    static const char * GetPropertySql();
    // XP2 declaration 0x2289650
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
