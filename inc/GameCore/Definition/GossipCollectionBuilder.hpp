#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Gossip; }

namespace GameCore::Definition {

class GossipCollectionBuilder {
public:
    // XP2 declaration 0x21fa7c0
    static GameCore::Definition::Gossip * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa970
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
