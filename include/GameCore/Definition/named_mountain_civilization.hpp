#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedMountainCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedMountain* m_NamedMountainReference{};

    // Linux XP2 RVA 0x2df2ba0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2bb0
    [[nodiscard]] const NamedMountain* GetNamedMountainReference() const { return m_NamedMountainReference; }

public:
    // XP2 declaration 0x2203d20
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2203d40
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x22401c0
    static void Construct();
    // XP2 declaration 0x2240220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e3e0
    // XP2 declaration 0x227e410
    void Destruct();
    // XP2 declaration 0x229a1a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a210
    void SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference);
    // XP2 declaration 0x22eacc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d1d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
