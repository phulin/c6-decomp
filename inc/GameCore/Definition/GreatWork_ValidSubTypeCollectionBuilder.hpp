#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_ValidSubType; }

namespace GameCore::Definition {

class GreatWork_ValidSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fe1a0
    static GameCore::Definition::GreatWork_ValidSubType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe240
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe250
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
