#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe; }

namespace GameCore::Definition {

class BarbarianTribeCollectionBuilder {
public:
    // XP2 declaration 0x21e9c10
    static GameCore::Definition::BarbarianTribe * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9f20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9f30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
