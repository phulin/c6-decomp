#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedRiverCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedRiver* m_NamedRiverReference{};

    // Linux XP2 RVA 0x2dea240
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2dea250
    [[nodiscard]] const NamedRiver* GetNamedRiverReference() const { return m_NamedRiverReference; }

public:
    // XP2 declaration 0x22041c0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x22041e0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2240800
    static void Construct();
    // XP2 declaration 0x2240860
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e540
    // XP2 declaration 0x227e570
    void Destruct();
    // XP2 declaration 0x229a3c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a430
    void SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference);
    // XP2 declaration 0x22ec320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d270
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
