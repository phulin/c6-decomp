#include "GameCore/Definition/civilization_level.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char* civilizationLevelType) {
    m_CivilizationLevelType = civilizationLevelType ? civilizationLevelType : "";
    m_CivilizationLevelTypeHash = civilizationLevelType ? c6::initialization::MakeHash(civilizationLevelType) : 0;
}

// Linux XP2 RVA 0x222a540
CivilizationLevel::CivilizationLevel() = default;

// Linux XP2 RVA 0x227a070
// Linux XP2 RVA 0x227a0a0
CivilizationLevel::~CivilizationLevel() = default;

// Linux XP2 RVA 0x231b3d0
void CivilizationLevel::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b400
const char* CivilizationLevel::GetTypeName() const {
    return m_CivilizationLevelType.c_str();
}

} // namespace GameCore::Definition
