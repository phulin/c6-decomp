#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f20
void DeforestationEffect::SetDeforestationEffectType(const char* deforestationEffectType) {
    m_DeforestationEffectType = deforestationEffectType ? deforestationEffectType : "";
    m_DeforestationEffectTypeHash = deforestationEffectType ? GameCore::Utilities::MakeHash(deforestationEffectType) : 0;
}

// Linux XP2 RVA 0x21f1f60
void DeforestationEffect::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x222b6a0
DeforestationEffect::DeforestationEffect() = default;

// Linux XP2 RVA 0x227a530
// Linux XP2 RVA 0x227a560
DeforestationEffect::~DeforestationEffect() = default;

// Linux XP2 RVA 0x231b6c0
void DeforestationEffect::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b6f0
const char* DeforestationEffect::GetTypeName() const {
    return m_DeforestationEffectType.c_str();
}

// Linux XP2 RVA 0x295e7b0
const char* DeforestationEffect::GetName() const {
    return m_Name ? m_Name->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222b700
    void DeforestationEffect::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x295e640
    [[nodiscard]] std::uint32_t DeforestationEffect::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22bc320
    void DeforestationEffect::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22bc850
    [[nodiscard]] std::uint32_t DeforestationEffect::GetTypeHash() const { return m_DeforestationEffectTypeHash; }

    // Linux XP2 RVA 0x222b710
    void DeforestationEffect::SetCO2PercentModifier(std::int32_t cO2PercentModifier) { m_CO2PercentModifier = cO2PercentModifier; }

    // Linux XP2 RVA 0x222b720
    void DeforestationEffect::SetMaxAverageDeforestation(float maxAverageDeforestation) { m_MaxAverageDeforestation = maxAverageDeforestation; }

    // Linux XP2 RVA 0x29743d0
    [[nodiscard]] float DeforestationEffect::GetMaxAverageDeforestation() const { return m_MaxAverageDeforestation; }

    // Linux XP2 RVA 0x29743e0
    [[nodiscard]] std::int32_t DeforestationEffect::GetCO2PercentModifier() const { return m_CO2PercentModifier; }

}
