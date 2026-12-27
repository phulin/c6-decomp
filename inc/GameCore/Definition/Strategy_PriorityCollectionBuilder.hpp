#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy_Priority; }

namespace GameCore::Definition {

class Strategy_PriorityCollectionBuilder {
public:
    // XP2 declaration 0x22190a0
    static GameCore::Definition::Strategy_Priority * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219150
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
