#pragma once
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::DeforestationEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DeforestationEffect::SetCO2PercentModifier(int32 cO2PercentModifier) {
    this->m_CO2PercentModifier = cO2PercentModifier;
}
inline void GameCore::Definition::DeforestationEffect::SetMaxAverageDeforestation(float maxAverageDeforestation) {
    this->m_MaxAverageDeforestation = maxAverageDeforestation;
}
inline void GameCore::Definition::DeforestationEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DeforestationEffect::GetTypeHash() const {
    return m_DeforestationEffectTypeHash;
}
inline uint32 GameCore::Definition::DeforestationEffect::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline float GameCore::Definition::DeforestationEffect::GetMaxAverageDeforestation() const {
    return m_MaxAverageDeforestation;
}
inline int32 GameCore::Definition::DeforestationEffect::GetCO2PercentModifier() const {
    return m_CO2PercentModifier;
}
namespace GameCore::Definition {
inline void DeforestationEffect::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DeforestationEffect::GetTypeName() const {
    return m_DeforestationEffectType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DeforestationEffect::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline DeforestationEffect::~DeforestationEffect() = default;
}
