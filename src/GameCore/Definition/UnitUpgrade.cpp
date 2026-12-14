#include "GameCore/Definition/UnitUpgrade.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e250
void UnitUpgrade::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
    m_UnitHash = unit ? GameCore::Utilities::MakeHash(unit) : 0;
}

// Linux XP2 RVA 0x221e290
void UnitUpgrade::SetUpgradeUnit(const char* upgradeUnit) {
    m_UpgradeUnit = upgradeUnit ? upgradeUnit : "";
}

// Linux XP2 RVA 0x2276d40
UnitUpgrade::UnitUpgrade() = default;

// Linux XP2 RVA 0x2281a40
// Linux XP2 RVA 0x2281a70
UnitUpgrade::~UnitUpgrade() = default;

// Linux XP2 RVA 0x231f230
void UnitUpgrade::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
