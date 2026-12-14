#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22042d0
void NamedSea::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22042f0
void NamedSea::SetNamedSeaType(const char* namedSeaType) {
    m_NamedSeaType = namedSeaType ? namedSeaType : "";
    m_NamedSeaTypeHash = namedSeaType ? GameCore::Utilities::MakeHash(namedSeaType) : 0;
}

// Linux XP2 RVA 0x2240970
NamedSea::NamedSea() = default;

// Linux XP2 RVA 0x227e590
// Linux XP2 RVA 0x227e5d0
NamedSea::~NamedSea() = default;

// Linux XP2 RVA 0x231d280
void NamedSea::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d2b0
const char* NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}

} // namespace GameCore::Definition
