#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedLakeCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedLake* m_NamedLakeReference{};

    // Linux XP2 RVA 0x2df2cd0
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2ce0
    [[nodiscard]] const NamedLake* GetNamedLakeReference() const { return m_NamedLakeReference; }

public:
    // XP2 declaration 0x2203ad0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2203af0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x223fea0
    static void Construct();
    // XP2 declaration 0x223ff00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e330
    // XP2 declaration 0x227e360
    void Destruct();
    // XP2 declaration 0x229a090
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a100
    void SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference);
    // XP2 declaration 0x22ea190
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d180
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
