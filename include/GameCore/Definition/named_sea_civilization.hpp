#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class NamedSeaCivilization : public IProperties {
public:
    std::string m_CivilizationType{};
    const NamedSea* m_NamedSeaReference{};

    // Linux XP2 RVA 0x2df2f50
    [[nodiscard]] const char* GetCivilizationType() const { return m_CivilizationType.c_str(); }
    // Linux XP2 RVA 0x2df2f60
    [[nodiscard]] const NamedSea* GetNamedSeaReference() const { return m_NamedSeaReference; }

public:
    // XP2 declaration 0x2204410
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2204430
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2240b20
    static void Construct();
    // XP2 declaration 0x2240b80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e5f0
    // XP2 declaration 0x227e620
    void Destruct();
    // XP2 declaration 0x229a4d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a540
    void SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference);
    // XP2 declaration 0x22ece50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d2c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
