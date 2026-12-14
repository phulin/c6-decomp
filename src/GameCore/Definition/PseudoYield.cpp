#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22078c0
void PseudoYield::SetPseudoYieldType(const char* pseudoYieldType) {
    m_PseudoYieldType = pseudoYieldType ? pseudoYieldType : "";
    m_PseudoYieldTypeHash = pseudoYieldType ? GameCore::Utilities::MakeHash(pseudoYieldType) : 0;
}

// Linux XP2 RVA 0x22441b0
PseudoYield::PseudoYield() = default;

// Linux XP2 RVA 0x227f000
// Linux XP2 RVA 0x227f030
PseudoYield::~PseudoYield() = default;

// Linux XP2 RVA 0x231d7e0
void PseudoYield::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d810
const char* PseudoYield::GetTypeName() const {
    return m_PseudoYieldType.c_str();
}

} // namespace GameCore::Definition
