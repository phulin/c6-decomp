#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ProposalType; }

namespace GameCore::Definition {

class ProposalTypeCollectionBuilder {
public:
    // XP2 declaration 0x2207720
    static GameCore::Definition::ProposalType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22078a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22078b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
