#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245e50
void GameCore::Definition::RandomEvent_Frequency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2245e60
void GameCore::Definition::RandomEvent_Frequency::SetOccurrencesPerGame(float occurrencesPerGame) {
    this->m_OccurrencesPerGame = occurrencesPerGame;
}

// Linux XP2 RVA 0x229cc10
int32 GameCore::Definition::RandomEvent_Frequency::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f9940
void GameCore::Definition::RandomEvent_Frequency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x29aaba0
uint32 GameCore::Definition::RandomEvent_Frequency::GetRealismSettingTypeHash() const {
    return m_RealismSettingTypeHash;
}

// Linux XP2 RVA 0x29aabb0
float GameCore::Definition::RandomEvent_Frequency::GetOccurrencesPerGame() const {
    return m_OccurrencesPerGame;
}

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x231dab0
void RandomEvent_Frequency::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2245df0
RandomEvent_Frequency::RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x227f680
// Linux XP2 RVA 0x227f6b0
RandomEvent_Frequency::~RandomEvent_Frequency() = default;

} // namespace GameCore::Definition
