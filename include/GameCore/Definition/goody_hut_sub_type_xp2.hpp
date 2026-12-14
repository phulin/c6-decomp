#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GoodyHutSubType_XP2 : public IProperties {
public:
    bool m_CityState{};
    bool m_StrategicResources{};

    // Linux XP2 RVA 0x2b07c60
    [[nodiscard]] bool IsCityState() const { return m_CityState; }
    // Linux XP2 RVA 0x2b07c70
    [[nodiscard]] bool IsStrategicResources() const { return m_StrategicResources; }

    std::uint32_t m_SubTypeGoodyHutHash{};

    // Linux XP2 RVA 0x22d09a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SubTypeGoodyHutHash; }

public:
    // XP2 declaration 0x21fa560
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2235ba0
    static void Construct();
    // XP2 declaration 0x2235be0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235bf0
    void SetIsCityState(bool cityState);
    // XP2 declaration 0x2235c00
    void SetIsStrategicResources(bool strategicResources);
    // XP2 declaration 0x227c410
    // XP2 declaration 0x227c440
    void Destruct();
    // XP2 declaration 0x22d0470
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c290
    const char * GetTypeName() const;
};
}
