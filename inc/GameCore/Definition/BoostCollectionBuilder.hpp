#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Boost; }

namespace GameCore::Definition {

class BoostCollectionBuilder {
public:
    // XP2 declaration 0x21ebb60
    static GameCore::Definition::Boost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ebf90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ebfa0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
