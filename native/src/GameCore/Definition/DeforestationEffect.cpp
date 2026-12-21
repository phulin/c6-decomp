#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222b700
void GameCore::Definition::DeforestationEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b710
void GameCore::Definition::DeforestationEffect::SetCO2PercentModifier(int32 cO2PercentModifier) {
    this->m_CO2PercentModifier = cO2PercentModifier;
}

// Linux XP2 RVA 0x222b720
void GameCore::Definition::DeforestationEffect::SetMaxAverageDeforestation(float maxAverageDeforestation) {
    this->m_MaxAverageDeforestation = maxAverageDeforestation;
}

// Linux XP2 RVA 0x22bc320
void GameCore::Definition::DeforestationEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22bc850
uint32 GameCore::Definition::DeforestationEffect::GetTypeHash() const {
    return m_DeforestationEffectTypeHash;
}

// Linux XP2 RVA 0x295e640
uint32 GameCore::Definition::DeforestationEffect::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x29743d0
float GameCore::Definition::DeforestationEffect::GetMaxAverageDeforestation() const {
    return m_MaxAverageDeforestation;
}

// Linux XP2 RVA 0x29743e0
int32 GameCore::Definition::DeforestationEffect::GetCO2PercentModifier() const {
    return m_CO2PercentModifier;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f20
void DeforestationEffect::SetDeforestationEffectType(const char * deforestationEffectType) {
    if (deforestationEffectType) {
        m_DeforestationEffectType = deforestationEffectType;
        m_DeforestationEffectTypeHash = GameCore::Utilities::MakeHash(deforestationEffectType);
    } else {
        m_DeforestationEffectType.Empty();
        m_DeforestationEffectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f1f60
void DeforestationEffect::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x231b6c0
void DeforestationEffect::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b6f0
const char * DeforestationEffect::GetTypeName() const {
    return m_DeforestationEffectType.c_str();
}

// Linux XP2 RVA 0x295e7b0
const char * DeforestationEffect::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x222b6a0
DeforestationEffect::DeforestationEffect() = default;

// Linux XP2 RVA 0x227a530
// Linux XP2 RVA 0x227a560
DeforestationEffect::~DeforestationEffect() = default;

} // namespace GameCore::Definition
