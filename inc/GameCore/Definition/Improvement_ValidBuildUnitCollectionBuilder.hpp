#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidBuildUnit; }

namespace GameCore::Definition {

class Improvement_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x22007c0
    static GameCore::Definition::Improvement_ValidBuildUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22008a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22008b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
