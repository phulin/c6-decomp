#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedDesertCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedDesert* m_NamedDesertReference{};

    // Linux XP2 RVA 0x2df2a70
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2a80
    [[nodiscard]] const NamedDesert* GetNamedDesertReference() const { return m_NamedDesertReference; }

public:
    // XP2 declaration 0x2203880
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x22038a0
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x223fb80
    static void Construct();
    // XP2 declaration 0x223fbe0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e280
    // XP2 declaration 0x227e2b0
    void Destruct();
    // XP2 declaration 0x2299f80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299ff0
    void SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference);
    // XP2 declaration 0x22e9660
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
