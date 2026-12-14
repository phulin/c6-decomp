#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ResolutionEffect : public IProperties {
public:
    std::string m_ModifierId{};

    // Linux XP2 RVA 0x2907880
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

    std::int32_t m_WhichEffect{};

    // Linux XP2 RVA 0x242c490
    [[nodiscard]] std::int32_t GetWhichEffect() const { return m_WhichEffect; }

public:
    // XP2 declaration 0x2215020
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2215040
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x226b470
    static void Construct();
    // XP2 declaration 0x226b4d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226b4e0
    void SetResolutionEffectId(int32_t resolutionEffectId);
    // XP2 declaration 0x226b4f0
    void SetWhichEffect(int32_t whichEffect);
    // XP2 declaration 0x227fad0
    // XP2 declaration 0x227fb00
    void Destruct();
    // XP2 declaration 0x22fc990
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x231f590
    int32_t GetDatabaseRowId() const;
};
}
