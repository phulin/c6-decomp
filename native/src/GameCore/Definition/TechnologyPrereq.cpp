#include "String/BasicT.inl"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology.hpp"

// Linux XP2 RVA 0x2271b00
void GameCore::Definition::TechnologyPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x230ae90
void GameCore::Definition::TechnologyPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2322440
int32 GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22198e0
void TechnologyPrereq::SetPrereqTech(const char * value) {
    if (value) {
        m_PrereqTech = value;
    } else {
        m_PrereqTech.Empty();
    }
}

// Linux XP2 RVA 0x2219900
void TechnologyPrereq::SetTechnology(const char * value) {
    if (value) {
        m_Technology = value;
    } else {
        m_Technology.Empty();
    }
}

// Linux XP2 RVA 0x231e920
void TechnologyPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}

// Linux XP2 RVA 0x23227a0
void TechnologyPrereq::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x23227d0
void TechnologyPrereq::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }

// Linux XP2 RVA 0x252ad50
const GameCore::Definition::Technology * TechnologyPrereq::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2280be0
// Linux XP2 RVA 0x2280c10
TechnologyPrereq::~TechnologyPrereq() = default;

} // namespace GameCore::Definition
