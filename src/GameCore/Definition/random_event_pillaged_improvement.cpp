#include "GameCore/Definition/random_event_pillaged_improvement.hpp"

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
