#include "GameCore/Definition/great_work_mode.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdf80
void GreatWork_MODE::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? c6::initialization::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fdfc0
void GreatWork_MODE::SetRequiredGovernor(const char* requiredGovernor) {
    if (requiredGovernor) m_RequiredGovernor = requiredGovernor;
    else m_RequiredGovernor.reset();
    m_RequiredGovernorHash = requiredGovernor ? c6::initialization::MakeHash(requiredGovernor) : 0;
}

// Linux XP2 RVA 0x2239360
GreatWork_MODE::GreatWork_MODE() = default;

// Linux XP2 RVA 0x227cff0
// Linux XP2 RVA 0x227d020
GreatWork_MODE::~GreatWork_MODE() = default;

// Linux XP2 RVA 0x231c800
void GreatWork_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c830
const char* GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
