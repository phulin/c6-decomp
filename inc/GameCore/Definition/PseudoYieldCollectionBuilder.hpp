#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PseudoYield; }

namespace GameCore::Definition {

class PseudoYieldCollectionBuilder {
public:
    // XP2 declaration 0x2207900
    static GameCore::Definition::PseudoYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22079a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22079b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
