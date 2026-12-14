#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DeforestationEffect : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DeforestationEffectTypeHash{};

    // Linux XP2 RVA 0x222b700
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x295e640
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bc320
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22bc850
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DeforestationEffectTypeHash; }
    // Linux XP2 RVA 0x222b710
    void SetCO2PercentModifier(std::int32_t cO2PercentModifier) { m_CO2PercentModifier = cO2PercentModifier; }
    // Linux XP2 RVA 0x222b720
    void SetMaxAverageDeforestation(float maxAverageDeforestation) { m_MaxAverageDeforestation = maxAverageDeforestation; }

    float m_MaxAverageDeforestation{};

    // Linux XP2 RVA 0x29743d0
    [[nodiscard]] float GetMaxAverageDeforestation() const { return m_MaxAverageDeforestation; }

    std::int32_t m_CO2PercentModifier{};

    // Linux XP2 RVA 0x29743e0
    [[nodiscard]] std::int32_t GetCO2PercentModifier() const { return m_CO2PercentModifier; }

    // XP2 declaration 0x21f1f20
    void SetDeforestationEffectType(const char * deforestationEffectType);
    // XP2 declaration 0x21f1f60
    void SetName(const char * name);
    // XP2 declaration 0x222b6a0
    static void Construct();
    // XP2 declaration 0x227a530
    // XP2 declaration 0x227a560
    void Destruct();
    // XP2 declaration 0x231b6c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b6f0
    const char * GetTypeName() const;
    // XP2 declaration 0x295e7b0
    const char * GetName() const;
};
}
