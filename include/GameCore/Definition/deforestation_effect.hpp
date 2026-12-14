#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DeforestationEffect : public IProperties {
public:
    float m_MaxAverageDeforestation{};

    // Linux XP2 RVA 0x29743d0
    [[nodiscard]] float GetMaxAverageDeforestation() const { return m_MaxAverageDeforestation; }

    std::int32_t m_CO2PercentModifier{};

    // Linux XP2 RVA 0x29743e0
    [[nodiscard]] std::int32_t GetCO2PercentModifier() const { return m_CO2PercentModifier; }

public:
    // XP2 declaration 0x21f1f20
    void SetDeforestationEffectType(const char * deforestationEffectType);
    // XP2 declaration 0x21f1f60
    void SetName(const char * name);
    // XP2 declaration 0x222b6a0
    static void Construct();
    // XP2 declaration 0x222b700
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b710
    void SetCO2PercentModifier(int32_t cO2PercentModifier);
    // XP2 declaration 0x222b720
    void SetMaxAverageDeforestation(float maxAverageDeforestation);
    // XP2 declaration 0x227a530
    // XP2 declaration 0x227a560
    void Destruct();
    // XP2 declaration 0x22bc320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22bc850
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231b6c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b6f0
    const char * GetTypeName() const;
    // XP2 declaration 0x295e640
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x295e7b0
    const char * GetName() const;
};
}
