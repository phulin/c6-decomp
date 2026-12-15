#include "GameCore/Definition/CivicPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2229510
CivicPrereq::CivicPrereq() = default;

// Linux XP2 RVA 0x2279c30
// Linux XP2 RVA 0x2279c60
CivicPrereq::~CivicPrereq() = default;

// Linux XP2 RVA 0x231b310
void CivicPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2288f60
    [[nodiscard]] std::int32_t CivicPrereq::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22b6ee0
    void CivicPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2289630
    void CivicPrereq::SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }

    // Linux XP2 RVA 0x2289660
    void CivicPrereq::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x21ef600
    void CivicPrereq::SetCivic(const char* value) {
        m_Civic = value ? value : "";
    }

    // Linux XP2 RVA 0x21ef620
    void CivicPrereq::SetPrereqCivic(const char* value) {
        m_PrereqCivic = value ? value : "";
    }

    // Linux XP2 RVA 0x2520100
    [[nodiscard]] const Civic* CivicPrereq::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2229570
    void CivicPrereq::SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

}
