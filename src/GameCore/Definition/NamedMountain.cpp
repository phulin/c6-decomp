#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203be0
void NamedMountain::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203c00
void NamedMountain::SetNamedMountainType(const char* namedMountainType) {
    m_NamedMountainType = namedMountainType ? namedMountainType : "";
    m_NamedMountainTypeHash = namedMountainType ? GameCore::Utilities::MakeHash(namedMountainType) : 0;
}

// Linux XP2 RVA 0x2240010
NamedMountain::NamedMountain() = default;

// Linux XP2 RVA 0x227e380
// Linux XP2 RVA 0x227e3c0
NamedMountain::~NamedMountain() = default;

// Linux XP2 RVA 0x231d190
void NamedMountain::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d1c0
const char* NamedMountain::GetTypeName() const {
    return m_NamedMountainType.c_str();
}

} // namespace GameCore::Definition
