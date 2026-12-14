#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivilizationCitizenName : public IProperties {
public:
    std::string m_CitizenName{};
    bool m_Female{};
    bool m_Modern{};

    // Linux XP2 RVA 0x29b3710
    [[nodiscard]] const char* GetCitizenName() const { return m_CitizenName.c_str(); }
    // Linux XP2 RVA 0x2b557c0
    [[nodiscard]] bool IsFemale() const { return m_Female; }
    // Linux XP2 RVA 0x2b557d0
    [[nodiscard]] bool IsModern() const { return m_Modern; }

public:
    // XP2 declaration 0x21efc90
    void SetCitizenName(const char * citizenName);
    // XP2 declaration 0x21efcb0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x222a420
    static void Construct();
    // XP2 declaration 0x222a480
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222a490
    void SetIsFemale(bool female);
    // XP2 declaration 0x222a4a0
    void SetIsModern(bool modern);
    // XP2 declaration 0x2279fb0
    // XP2 declaration 0x2279fe0
    void Destruct();
    // XP2 declaration 0x22897a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b7d00
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b390
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
