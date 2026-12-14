#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9970
void Flavor::SetFlavorType(const char* flavorType) {
    m_FlavorType = flavorType ? flavorType : "";
    m_FlavorTypeHash = flavorType ? GameCore::Utilities::MakeHash(flavorType) : 0;
}

// Linux XP2 RVA 0x2235050
Flavor::Flavor() = default;

// Linux XP2 RVA 0x227c090
// Linux XP2 RVA 0x227c0c0
Flavor::~Flavor() = default;

// Linux XP2 RVA 0x231c0a0
void Flavor::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c0d0
const char* Flavor::GetTypeName() const {
    return m_FlavorType.c_str();
}

} // namespace GameCore::Definition
