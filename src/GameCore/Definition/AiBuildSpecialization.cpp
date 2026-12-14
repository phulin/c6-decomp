#include "GameCore/Definition/AiBuildSpecialization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char* buildingYield) {
    if (buildingYield) m_BuildingYield = buildingYield;
    else m_BuildingYield.reset();
}

// Linux XP2 RVA 0x21e8570
void AiBuildSpecialization::SetPrioritizationYield(const char* prioritizationYield) {
    m_PrioritizationYield = prioritizationYield ? prioritizationYield : "";
}

// Linux XP2 RVA 0x21e8590
void AiBuildSpecialization::SetSpecializationType(const char* specializationType) {
    m_SpecializationType = specializationType ? specializationType : "";
}

// Linux XP2 RVA 0x22211a0
AiBuildSpecialization::AiBuildSpecialization() = default;

// Linux XP2 RVA 0x2278390
// Linux XP2 RVA 0x22783d0
AiBuildSpecialization::~AiBuildSpecialization() = default;

// XP2 pending 0x231aa50
void AiBuildSpecialization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aa50: ret
    */
    xp2::unimplemented(0x231aa50);
}

} // namespace GameCore::Definition
