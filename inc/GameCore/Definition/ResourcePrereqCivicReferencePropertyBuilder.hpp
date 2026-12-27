#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ResourcePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ResourcePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x231fc50
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc60
    static void AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
