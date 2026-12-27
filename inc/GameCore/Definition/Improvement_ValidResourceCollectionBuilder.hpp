#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidResource; }

namespace GameCore::Definition {

class Improvement_ValidResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200b80
    static GameCore::Definition::Improvement_ValidResource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200c40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200c50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
