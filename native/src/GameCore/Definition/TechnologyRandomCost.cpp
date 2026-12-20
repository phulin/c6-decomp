#include "String/BasicT.inl"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology.hpp"

// Linux XP2 RVA 0x2271d50
void GameCore::Definition::TechnologyRandomCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2271d60
void GameCore::Definition::TechnologyRandomCost::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x230b190
void GameCore::Definition::TechnologyRandomCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23227f0
int32 GameCore::Definition::TechnologyRandomCost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2a2e570
int32 GameCore::Definition::TechnologyRandomCost::GetCost() const {
    return m_Cost;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22199e0
void TechnologyRandomCost::SetTechnologyType(const char * value) {
        m_TechnologyType = value ? value : "";
    }

// Linux XP2 RVA 0x231e950
void TechnologyRandomCost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2322810
void TechnologyRandomCost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }

// Linux XP2 RVA 0x2a2e550
const GameCore::Definition::Technology * TechnologyRandomCost::GetTechnologyReference() const { return m_TechnologyReference; }

// Linux XP2 RVA 0x2271d10
TechnologyRandomCost::TechnologyRandomCost() = default;

// Linux XP2 RVA 0x2280c30
// Linux XP2 RVA 0x2280c60
TechnologyRandomCost::~TechnologyRandomCost() = default;

} // namespace GameCore::Definition
