#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitCaptureCollectionBuilder {
public:
    // XP2 declaration 0x221c830
    static GameCore::Definition::UnitCapture * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
