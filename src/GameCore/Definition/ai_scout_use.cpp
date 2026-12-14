#include "GameCore/Definition/ai_scout_use.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8cf0
void AiScoutUse::SetScoutUseType(const char* scoutUseType) {
    m_ScoutUseType = scoutUseType ? scoutUseType : "";
    m_ScoutUseTypeHash = scoutUseType ? c6::initialization::MakeHash(scoutUseType) : 0;
}

// Linux XP2 RVA 0x2221810
AiScoutUse::AiScoutUse() = default;

// Linux XP2 RVA 0x2278510
// Linux XP2 RVA 0x2278540
AiScoutUse::~AiScoutUse() = default;

// Linux XP2 RVA 0x231ab50
void AiScoutUse::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ab80
const char* AiScoutUse::GetTypeName() const {
    return m_ScoutUseType.c_str();
}

} // namespace GameCore::Definition
