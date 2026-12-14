#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char* beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? GameCore::Utilities::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb1f0
void BeliefClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22230c0
BeliefClass::BeliefClass() = default;

// Linux XP2 RVA 0x2278c20
// Linux XP2 RVA 0x2278c50
BeliefClass::~BeliefClass() = default;

// Linux XP2 RVA 0x231aed0
void BeliefClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231af00
const char* BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

} // namespace GameCore::Definition
