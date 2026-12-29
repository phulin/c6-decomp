#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class District; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Adjacency_YieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2281f10
    static const char * GetPropertySql();
    // XP2 declaration 0x2281f50
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
