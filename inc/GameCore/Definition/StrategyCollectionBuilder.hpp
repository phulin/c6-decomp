#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy; }

namespace GameCore::Definition {

class StrategyCollectionBuilder {
public:
    // XP2 declaration 0x2218c60
    static GameCore::Definition::Strategy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218d50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218d60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
