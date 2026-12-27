#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class CivicPrereq; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22895f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289620
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
