#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class VotingBlocker; }

namespace GameCore::Definition {

class VotingBlockerCollectionBuilder {
public:
    // XP2 declaration 0x221f270
    static GameCore::Definition::VotingBlocker * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f360
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
