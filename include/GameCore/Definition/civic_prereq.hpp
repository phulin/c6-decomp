#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivicPrereq : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Civic{};
    std::string m_PrereqCivic{};
    const Civic* m_CivicReference{};
    const Civic* m_PrereqCivicReference{};

    // Linux XP2 RVA 0x2288f60
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22b6ee0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2289630
    void SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }
    // Linux XP2 RVA 0x2289660
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x21ef600
    void SetCivic(const char* value) {
        m_Civic = value ? value : "";
    }
    // Linux XP2 RVA 0x21ef620
    void SetPrereqCivic(const char* value) {
        m_PrereqCivic = value ? value : "";
    }
    CivicPrereq();

    // Linux XP2 RVA 0x2520100
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2229570
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

    ~CivicPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
