#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DealItem; }

namespace GameCore::Definition {

class DealItemCollectionBuilder {
public:
    // XP2 declaration 0x21f1bd0
    static GameCore::Definition::DealItem * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1cb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1cc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
