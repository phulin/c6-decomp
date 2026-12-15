#include "GameCore/Definition/TechnologyRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2271d10
TechnologyRandomCost::TechnologyRandomCost() = default;

// Linux XP2 RVA 0x2280c30
// Linux XP2 RVA 0x2280c60
TechnologyRandomCost::~TechnologyRandomCost() = default;

// Linux XP2 RVA 0x231e950
void TechnologyRandomCost::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23227f0
    [[nodiscard]] std::int32_t TechnologyRandomCost::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x230b190
    void TechnologyRandomCost::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2322810
    void TechnologyRandomCost::SetTechnologyReference(const Technology* technologyReference) { m_TechnologyReference = technologyReference; }

    // Linux XP2 RVA 0x22199e0
    void TechnologyRandomCost::SetTechnologyType(const char* value) {
        m_TechnologyType = value ? value : "";
    }

    // Linux XP2 RVA 0x2a2e550
    [[nodiscard]] const Technology* TechnologyRandomCost::GetTechnologyReference() const { return m_TechnologyReference; }

    // Linux XP2 RVA 0x2a2e570
    [[nodiscard]] std::int32_t TechnologyRandomCost::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x2271d60
    void TechnologyRandomCost::SetCost(std::int32_t value) { m_Cost = value; }

    // Linux XP2 RVA 0x2271d50
    void TechnologyRandomCost::SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

}
