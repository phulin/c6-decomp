#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203e30
void NamedOcean::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203e50
void NamedOcean::SetNamedOceanType(const char* namedOceanType) {
    m_NamedOceanType = namedOceanType ? namedOceanType : "";
    m_NamedOceanTypeHash = namedOceanType ? GameCore::Utilities::MakeHash(namedOceanType) : 0;
}

// Linux XP2 RVA 0x2240330
NamedOcean::NamedOcean() = default;

// Linux XP2 RVA 0x227e430
// Linux XP2 RVA 0x227e470
NamedOcean::~NamedOcean() = default;

// Linux XP2 RVA 0x231d1e0
void NamedOcean::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d210
const char* NamedOcean::GetTypeName() const {
    return m_NamedOceanType.c_str();
}

} // namespace GameCore::Definition
