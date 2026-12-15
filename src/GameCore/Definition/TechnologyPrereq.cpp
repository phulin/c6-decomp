#include "GameCore/Definition/TechnologyPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2271aa0
TechnologyPrereq::TechnologyPrereq() = default;

// Linux XP2 RVA 0x2280be0
// Linux XP2 RVA 0x2280c10
TechnologyPrereq::~TechnologyPrereq() = default;

// Linux XP2 RVA 0x231e920
void TechnologyPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2322440
    [[nodiscard]] std::int32_t TechnologyPrereq::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x230ae90
    void TechnologyPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x23227a0
    void TechnologyPrereq::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x23227d0
    void TechnologyPrereq::SetTechnologyReference(const Technology* technologyReference) { m_TechnologyReference = technologyReference; }

    // Linux XP2 RVA 0x22198e0
    void TechnologyPrereq::SetPrereqTech(const char* value) {
        m_PrereqTech = value ? value : "";
    }

    // Linux XP2 RVA 0x2219900
    void TechnologyPrereq::SetTechnology(const char* value) {
        m_Technology = value ? value : "";
    }

    // Linux XP2 RVA 0x252ad50
    [[nodiscard]] const Technology* TechnologyPrereq::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2271b00
    void TechnologyPrereq::SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

}
