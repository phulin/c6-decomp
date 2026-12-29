#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22092b0
GameCore::Definition::RandomEvent_Frequency * RandomEvent_FrequencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245df0
    auto* row = new RandomEvent_Frequency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetOccurrencesPerGame(query->GetFloat(1));
    row->SetRandomEventType(query->GetText(2));
    row->SetRealismSettingType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2209230
void RandomEvent_Frequency::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209270
void RandomEvent_Frequency::SetRealismSettingType(const char * realismSettingType) {
    if (realismSettingType) {
        m_RealismSettingType = realismSettingType;
        m_RealismSettingTypeHash = GameCore::Utilities::MakeHash(realismSettingType);
    } else {
        m_RealismSettingType.Empty();
        m_RealismSettingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209370
const char * RandomEvent_FrequencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Frequencies";
}

// Linux XP2 RVA 0x2209380
const char * RandomEvent_FrequencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, OccurrencesPerGame, RandomEventType, RealismSettingType FROM RandomEvent_Frequencies "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
