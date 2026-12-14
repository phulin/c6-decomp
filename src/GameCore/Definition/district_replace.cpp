#include "GameCore/Definition/district_replace.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5320
void DistrictReplace::SetCivUniqueDistrictType(const char* civUniqueDistrictType) {
    m_CivUniqueDistrictType = civUniqueDistrictType ? civUniqueDistrictType : "";
    m_CivUniqueDistrictTypeHash = civUniqueDistrictType ? c6::initialization::MakeHash(civUniqueDistrictType) : 0;
}

// Linux XP2 RVA 0x21f5360
void DistrictReplace::SetReplacesDistrictType(const char* replacesDistrictType) {
    m_ReplacesDistrictType = replacesDistrictType ? replacesDistrictType : "";
}

// Linux XP2 RVA 0x222ffb0
DistrictReplace::DistrictReplace() = default;

// Linux XP2 RVA 0x227b0a0
// Linux XP2 RVA 0x227b0d0
DistrictReplace::~DistrictReplace() = default;

// Linux XP2 RVA 0x231bb40
void DistrictReplace::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bb70
const char* DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

} // namespace GameCore::Definition
