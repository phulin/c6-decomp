#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed_Scaling; }

namespace GameCore::Definition {

class GameSpeed_ScalingCollectionBuilder {
public:
    // XP2 declaration 0x21f9ec0
    static GameCore::Definition::GameSpeed_Scaling * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9fa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9fb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
