#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ProposalBlocker; }

namespace GameCore::Definition {

class ProposalBlockerCollectionBuilder {
public:
    // XP2 declaration 0x22075a0
    static GameCore::Definition::ProposalBlocker * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207650
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
