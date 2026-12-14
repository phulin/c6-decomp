#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedVolcanoCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedVolcano* m_NamedVolcanoReference{};

    // Linux XP2 RVA 0x2dd9650
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2dd9660
    [[nodiscard]] const NamedVolcano* GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

public:
    // XP2 declaration 0x2204660
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2204680
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2240e40
    static void Construct();
    // XP2 declaration 0x2240ea0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e6a0
    // XP2 declaration 0x227e6d0
    void Destruct();
    // XP2 declaration 0x229a5e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a650
    void SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference);
    // XP2 declaration 0x22ed980
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
