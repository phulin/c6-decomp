#include "GameCore/Definition/goody_hut_sub_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa260
void GoodyHutSubType::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21fa2c0
void GoodyHutSubType::SetGoodyHut(const char* goodyHut) {
    m_GoodyHut = goodyHut ? goodyHut : "";
}

// Linux XP2 RVA 0x21fa2e0
void GoodyHutSubType::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
}

// Linux XP2 RVA 0x21fa300
void GoodyHutSubType::SetSubTypeGoodyHut(const char* subTypeGoodyHut) {
    m_SubTypeGoodyHut = subTypeGoodyHut ? subTypeGoodyHut : "";
    m_SubTypeGoodyHutHash = subTypeGoodyHut ? c6::initialization::MakeHash(subTypeGoodyHut) : 0;
}

// Linux XP2 RVA 0x2235a70
GoodyHutSubType::GoodyHutSubType() = default;

// Linux XP2 RVA 0x227c3b0
// Linux XP2 RVA 0x227c3f0
GoodyHutSubType::~GoodyHutSubType() = default;

// Linux XP2 RVA 0x231c200
void GoodyHutSubType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c230
const char* GoodyHutSubType::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

// Linux XP2 RVA 0x2b07dd0
const char* GoodyHutSubType::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
