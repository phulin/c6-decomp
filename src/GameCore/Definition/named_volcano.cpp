#include "GameCore/Definition/named_volcano.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204520
void NamedVolcano::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char* namedVolcanoType) {
    m_NamedVolcanoType = namedVolcanoType ? namedVolcanoType : "";
    m_NamedVolcanoTypeHash = namedVolcanoType ? c6::initialization::MakeHash(namedVolcanoType) : 0;
}

// Linux XP2 RVA 0x2240c90
NamedVolcano::NamedVolcano() = default;

// Linux XP2 RVA 0x227e640
// Linux XP2 RVA 0x227e680
NamedVolcano::~NamedVolcano() = default;

// Linux XP2 RVA 0x231d2d0
void NamedVolcano::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d300
const char* NamedVolcano::GetTypeName() const {
    return m_NamedVolcanoType.c_str();
}

} // namespace GameCore::Definition
