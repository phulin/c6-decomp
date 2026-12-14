#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivicPrereq : public IProperties {
public:
    std::string m_Civic{};
    std::string m_PrereqCivic{};

    // Linux XP2 RVA 0x21ef600
    void SetCivic(const char* value) {
        m_Civic = value ? value : "";
    }
    // Linux XP2 RVA 0x21ef620
    void SetPrereqCivic(const char* value) {
        m_PrereqCivic = value ? value : "";
    }
    // Linux XP2 RVA 0x2229510
    CivicPrereq() = default;

    const Civic* m_PrereqCivicReference{};

    // Linux XP2 RVA 0x2520100
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2229570
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

public:
    // XP2 declaration 0x2279c30
    // XP2 declaration 0x2279c60
    void Destruct();
    // XP2 declaration 0x2288f60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2289630
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2289660
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x22b6ee0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
