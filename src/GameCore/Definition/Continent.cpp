#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0ef0
void Continent::SetContinentType(const char* continentType) {
    m_ContinentType = continentType ? continentType : "";
    m_ContinentTypeHash = continentType ? GameCore::Utilities::MakeHash(continentType) : 0;
}

// Linux XP2 RVA 0x21f0f30
void Continent::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x222b430
Continent::Continent() = default;

// Linux XP2 RVA 0x227a3d0
// Linux XP2 RVA 0x227a400
Continent::~Continent() = default;

// Linux XP2 RVA 0x231b570
void Continent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b5a0
const char* Continent::GetTypeName() const {
    return m_ContinentType.c_str();
}

} // namespace GameCore::Definition
