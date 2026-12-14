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
