#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedDistrict.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209980
GameCore::Definition::RandomEvent_PillagedDistrict * RandomEvent_PillagedDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246040
    auto* row = new RandomEvent_PillagedDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2209900
void RandomEvent_PillagedDistrict::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209940
void RandomEvent_PillagedDistrict::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209a20
const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedDistricts";
}

// Linux XP2 RVA 0x2209a30
const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, RandomEventType FROM RandomEvent_PillagedDistricts ORDER BY rowid";
}

} // namespace GameCore::Definition
