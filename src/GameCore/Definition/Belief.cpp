#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eafe0
void Belief::SetBeliefClassType(const char* beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? GameCore::Utilities::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb020
void Belief::SetBeliefType(const char* beliefType) {
    m_BeliefType = beliefType ? beliefType : "";
    m_BeliefTypeHash = beliefType ? GameCore::Utilities::MakeHash(beliefType) : 0;
}

// Linux XP2 RVA 0x21eb060
void Belief::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21eb080
void Belief::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2222f20
Belief::Belief() = default;

// Linux XP2 RVA 0x2278bc0
// Linux XP2 RVA 0x2278c00
Belief::~Belief() = default;

// Linux XP2 RVA 0x231ae70
void Belief::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
