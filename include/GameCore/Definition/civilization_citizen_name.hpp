#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CivilizationCitizenName : public IProperties {
public:
    std::string m_CivilizationType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22897a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222a480
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b7d00
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222a490
    void SetIsFemale(bool female) { m_Female = female; }
    // Linux XP2 RVA 0x222a4a0
    void SetIsModern(bool modern) { m_Modern = modern; }

    std::string m_CitizenName{};
    bool m_Female{};
    bool m_Modern{};

    // Linux XP2 RVA 0x29b3710
    [[nodiscard]] const char* GetCitizenName() const { return m_CitizenName.c_str(); }
    // Linux XP2 RVA 0x2b557c0
    [[nodiscard]] bool IsFemale() const { return m_Female; }
    // Linux XP2 RVA 0x2b557d0
    [[nodiscard]] bool IsModern() const { return m_Modern; }

    void SetCitizenName(const char * citizenName);
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x222a420
    static void Construct();
    // XP2 declaration 0x2279fb0
    // XP2 declaration 0x2279fe0
    void Destruct();
    // XP2 declaration 0x231b390
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
