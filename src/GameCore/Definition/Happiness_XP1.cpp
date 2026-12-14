#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe680
void Happiness_XP1::SetHappinessType(const char* happinessType) {
    m_HappinessType = happinessType ? happinessType : "";
    m_HappinessTypeHash = happinessType ? GameCore::Utilities::MakeHash(happinessType) : 0;
}

// Linux XP2 RVA 0x22398c0
Happiness_XP1::Happiness_XP1() = default;

// Linux XP2 RVA 0x227d150
// Linux XP2 RVA 0x227d180
Happiness_XP1::~Happiness_XP1() = default;

// Linux XP2 RVA 0x231c9a0
void Happiness_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c9d0
const char* Happiness_XP1::GetTypeName() const {
    return m_HappinessType.c_str();
}

} // namespace GameCore::Definition
