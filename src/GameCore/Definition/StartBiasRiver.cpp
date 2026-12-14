#include "GameCore/Definition/StartBiasRiver.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217e80
void StartBiasRiver::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? c6::initialization::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x226ea10
StartBiasRiver::StartBiasRiver() = default;

// Linux XP2 RVA 0x22804f0
// Linux XP2 RVA 0x2280520
StartBiasRiver::~StartBiasRiver() = default;

// Linux XP2 RVA 0x231e4b0
void StartBiasRiver::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e4e0
const char* StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition
