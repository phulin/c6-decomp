#include "GameCore/Definition/StartEra_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22183e0
void StartEra_XP2::SetEraType(const char* eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.reset();
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x226f080
StartEra_XP2::StartEra_XP2() = default;

// Linux XP2 RVA 0x22805e0
// Linux XP2 RVA 0x2280610
StartEra_XP2::~StartEra_XP2() = default;

// Linux XP2 RVA 0x231e5a0
void StartEra_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e5d0
const char* StartEra_XP2::GetTypeName() const {
    return m_EraType ? m_EraType->c_str() : nullptr;
}

} // namespace GameCore::Definition
