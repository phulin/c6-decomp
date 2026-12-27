#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivicPrereq; }

namespace GameCore::Definition {

class CivicPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ef640
    static GameCore::Definition::CivicPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef6e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef6f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
