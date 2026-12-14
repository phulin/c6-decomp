#include "GameCore/Definition/named_desert.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203740
void NamedDesert::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203760
void NamedDesert::SetNamedDesertType(const char* namedDesertType) {
    m_NamedDesertType = namedDesertType ? namedDesertType : "";
    m_NamedDesertTypeHash = namedDesertType ? c6::initialization::MakeHash(namedDesertType) : 0;
}

// Linux XP2 RVA 0x223f9d0
NamedDesert::NamedDesert() = default;

// Linux XP2 RVA 0x227e220
// Linux XP2 RVA 0x227e260
NamedDesert::~NamedDesert() = default;

// Linux XP2 RVA 0x231d0f0
void NamedDesert::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d120
const char* NamedDesert::GetTypeName() const {
    return m_NamedDesertType.c_str();
}

} // namespace GameCore::Definition
