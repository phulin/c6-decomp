#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3270
const char* WMD::GetTypeName() const {
    return m_WeaponType.c_str();
}

// Linux XP2 RVA 0x221f370
void WMD::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221f390
void WMD::SetWeaponType(const char* weaponType) {
    m_WeaponType = weaponType ? weaponType : "";
    m_WeaponTypeHash = weaponType ? GameCore::Utilities::MakeHash(weaponType) : 0;
}

// Linux XP2 RVA 0x22778d0
WMD::WMD() = default;

// Linux XP2 RVA 0x2281da0
// Linux XP2 RVA 0x2281dd0
WMD::~WMD() = default;

// Linux XP2 RVA 0x231f440
void WMD::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c090
const char* WMD::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
