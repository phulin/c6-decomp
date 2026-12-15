#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209230
void RandomEvent_Frequency::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209270
void RandomEvent_Frequency::SetRealismSettingType(const char* realismSettingType) {
    m_RealismSettingType = realismSettingType ? realismSettingType : "";
    m_RealismSettingTypeHash = realismSettingType ? GameCore::Utilities::MakeHash(realismSettingType) : 0;
}

// Linux XP2 RVA 0x2245df0
RandomEvent_Frequency::RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x227f680
// Linux XP2 RVA 0x227f6b0
RandomEvent_Frequency::~RandomEvent_Frequency() = default;

// Linux XP2 RVA 0x231dab0
void RandomEvent_Frequency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229cc10
    [[nodiscard]] std::int32_t RandomEvent_Frequency::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2245e50
    void RandomEvent_Frequency::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f9940
    void RandomEvent_Frequency::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2245e60
    void RandomEvent_Frequency::SetOccurrencesPerGame(float occurrencesPerGame) { m_OccurrencesPerGame = occurrencesPerGame; }

    // Linux XP2 RVA 0x29aabb0
    [[nodiscard]] float RandomEvent_Frequency::GetOccurrencesPerGame() const { return m_OccurrencesPerGame; }

    // Linux XP2 RVA 0x29aaba0
    [[nodiscard]] std::uint32_t RandomEvent_Frequency::GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

}
