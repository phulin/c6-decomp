#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitCaptureCollectionBuilder {
public:
    // XP2 declaration 0x221c830
    static GameCore::Definition::UnitCapture * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c8d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c8e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
