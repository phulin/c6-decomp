#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void DeforestationEffect::SetDeforestationEffectType(const char * deforestationEffectType) {
    if (deforestationEffectType) {
        m_DeforestationEffectType = deforestationEffectType;
        m_DeforestationEffectTypeHash = GameCore::Utilities::MakeHash(deforestationEffectType);
    } else {
        m_DeforestationEffectType.Empty();
        m_DeforestationEffectTypeHash = 0;
    }
}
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
}
