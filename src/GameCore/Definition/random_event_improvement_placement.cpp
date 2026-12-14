#include "GameCore/Definition/random_event_improvement_placement.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209390
void RandomEvent_ImprovementPlacement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x22093d0
void RandomEvent_ImprovementPlacement::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245e70
RandomEvent_ImprovementPlacement::RandomEvent_ImprovementPlacement() = default;

// Linux XP2 RVA 0x227f6d0
// Linux XP2 RVA 0x227f700
RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() = default;

// Linux XP2 RVA 0x231dae0
void RandomEvent_ImprovementPlacement::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
