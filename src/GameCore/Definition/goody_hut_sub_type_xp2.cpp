#include "GameCore/Definition/goody_hut_sub_type_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa560
void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char* subTypeGoodyHut) {
    m_SubTypeGoodyHut = subTypeGoodyHut ? subTypeGoodyHut : "";
    m_SubTypeGoodyHutHash = subTypeGoodyHut ? c6::initialization::MakeHash(subTypeGoodyHut) : 0;
}

// Linux XP2 RVA 0x2235ba0
GoodyHutSubType_XP2::GoodyHutSubType_XP2() = default;

// Linux XP2 RVA 0x227c410
// Linux XP2 RVA 0x227c440
GoodyHutSubType_XP2::~GoodyHutSubType_XP2() = default;

// Linux XP2 RVA 0x231c260
void GoodyHutSubType_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c290
const char* GoodyHutSubType_XP2::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

} // namespace GameCore::Definition
