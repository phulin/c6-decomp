#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209a40
void RandomEvent_PillagedImprovement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2209a60
void RandomEvent_PillagedImprovement::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
}

// Linux XP2 RVA 0x22460b0
RandomEvent_PillagedImprovement::RandomEvent_PillagedImprovement() = default;

// Linux XP2 RVA 0x227f820
// Linux XP2 RVA 0x227f850
RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement() = default;

// Linux XP2 RVA 0x231dba0
void RandomEvent_PillagedImprovement::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229cfc0
    [[nodiscard]] std::int32_t RandomEvent_PillagedImprovement::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2246110
    void RandomEvent_PillagedImprovement::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fa840
    void RandomEvent_PillagedImprovement::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x29740b0
    [[nodiscard]] const char* RandomEvent_PillagedImprovement::GetImprovementType() const { return m_ImprovementType.c_str(); }

}
