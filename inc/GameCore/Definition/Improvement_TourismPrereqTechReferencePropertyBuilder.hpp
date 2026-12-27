#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_Tourism; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_TourismPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c20
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
