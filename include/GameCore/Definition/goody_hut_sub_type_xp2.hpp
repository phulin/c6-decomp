#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GoodyHutSubType_XP2 : public IProperties {
public:
    std::string m_SubTypeGoodyHut{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2235be0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d0470
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2235bf0
    void SetIsCityState(bool cityState) { m_CityState = cityState; }
    // Linux XP2 RVA 0x2235c00
    void SetIsStrategicResources(bool strategicResources) { m_StrategicResources = strategicResources; }

    bool m_CityState{};
    bool m_StrategicResources{};

    // Linux XP2 RVA 0x2b07c60
    [[nodiscard]] bool IsCityState() const { return m_CityState; }
    // Linux XP2 RVA 0x2b07c70
    [[nodiscard]] bool IsStrategicResources() const { return m_StrategicResources; }

    std::uint32_t m_SubTypeGoodyHutHash{};

    // Linux XP2 RVA 0x22d09a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SubTypeGoodyHutHash; }

    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2235ba0
    static void Construct();
    // XP2 declaration 0x227c410
    // XP2 declaration 0x227c440
    void Destruct();
    // XP2 declaration 0x231c260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
