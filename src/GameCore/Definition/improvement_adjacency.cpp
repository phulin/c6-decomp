#include "GameCore/Definition/improvement_adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffc60
void Improvement_Adjacency::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x21ffc80
void Improvement_Adjacency::SetYieldChangeId(const char* yieldChangeId) {
    m_YieldChangeId = yieldChangeId ? yieldChangeId : "";
}

// Linux XP2 RVA 0x223b7b0
Improvement_Adjacency::Improvement_Adjacency() = default;

// Linux XP2 RVA 0x227d620
// Linux XP2 RVA 0x227d650
Improvement_Adjacency::~Improvement_Adjacency() = default;

// Linux XP2 RVA 0x231ca60
void Improvement_Adjacency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
