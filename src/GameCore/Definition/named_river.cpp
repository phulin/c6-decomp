#include "GameCore/Definition/named_river.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204080
void NamedRiver::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22040a0
void NamedRiver::SetNamedRiverType(const char* namedRiverType) {
    m_NamedRiverType = namedRiverType ? namedRiverType : "";
    m_NamedRiverTypeHash = namedRiverType ? c6::initialization::MakeHash(namedRiverType) : 0;
}

// Linux XP2 RVA 0x2240650
NamedRiver::NamedRiver() = default;

// Linux XP2 RVA 0x227e4e0
// Linux XP2 RVA 0x227e520
NamedRiver::~NamedRiver() = default;

// Linux XP2 RVA 0x231d230
void NamedRiver::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d260
const char* NamedRiver::GetTypeName() const {
    return m_NamedRiverType.c_str();
}

} // namespace GameCore::Definition
