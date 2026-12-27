#include "GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "au/GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa5a0
GameCore::Definition::GoodyHutSubType_XP2 * GoodyHutSubType_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235ba0
    auto* row = new GoodyHutSubType_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCityState(query->GetBool(1));
    row->SetIsStrategicResources(query->GetBool(2));
    row->SetSubTypeGoodyHut(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
