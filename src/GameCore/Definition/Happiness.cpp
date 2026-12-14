#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char* happinessType) {
    m_HappinessType = happinessType ? happinessType : "";
    m_HappinessTypeHash = happinessType ? GameCore::Utilities::MakeHash(happinessType) : 0;
}

// Linux XP2 RVA 0x21fe3f0
void Happiness::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22397c0
Happiness::Happiness() = default;

// Linux XP2 RVA 0x227d0f0
// Linux XP2 RVA 0x227d120
Happiness::~Happiness() = default;

// Linux XP2 RVA 0x231c940
void Happiness::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2907630
const char* Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x295d400
const char* Happiness::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
