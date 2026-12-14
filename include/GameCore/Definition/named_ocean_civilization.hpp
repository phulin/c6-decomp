#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedOceanCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedOcean* m_NamedOceanReference{};

    // Linux XP2 RVA 0x2df2e10
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2e20
    [[nodiscard]] const NamedOcean* GetNamedOceanReference() const { return m_NamedOceanReference; }

public:
    // XP2 declaration 0x2203f70
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2203f90
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x22404e0
    static void Construct();
    // XP2 declaration 0x2240540
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e490
    // XP2 declaration 0x227e4c0
    void Destruct();
    // XP2 declaration 0x229a2b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a320
    void SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference);
    // XP2 declaration 0x22eb7f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d220
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
