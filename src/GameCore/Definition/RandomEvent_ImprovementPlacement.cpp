#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209390
void RandomEvent_ImprovementPlacement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x22093d0
void RandomEvent_ImprovementPlacement::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245e70
RandomEvent_ImprovementPlacement::RandomEvent_ImprovementPlacement() = default;

// Linux XP2 RVA 0x227f6d0
// Linux XP2 RVA 0x227f700
RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() = default;

// Linux XP2 RVA 0x231dae0
void RandomEvent_ImprovementPlacement::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2245ed0
    void RandomEvent_ImprovementPlacement::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f9c40
    void RandomEvent_ImprovementPlacement::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2974e50
    [[nodiscard]] std::uint32_t RandomEvent_ImprovementPlacement::GetImprovementTypeHash() const { return m_ImprovementTypeHash; }

    // Linux XP2 RVA 0x2974e40
    [[nodiscard]] std::uint32_t RandomEvent_ImprovementPlacement::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

}
