#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RealismSetting::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RealismSetting::SetClimateChangePoints(int32 climateChangePoints) {
    this->m_ClimateChangePoints = climateChangePoints;
}
inline void GameCore::Definition::RealismSetting::SetIsExtraRange(bool extraRange) {
    this->m_ExtraRange = extraRange;
}
inline void GameCore::Definition::RealismSetting::SetPercentVolcanoesActive(int32 percentVolcanoesActive) {
    this->m_PercentVolcanoesActive = percentVolcanoesActive;
}
inline void GameCore::Definition::RealismSetting::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RealismSetting::GetTypeHash() const {
    return m_RealismSettingTypeHash;
}
inline uint32 GameCore::Definition::RealismSetting::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::RealismSetting::GetClimateChangePoints() const {
    return m_ClimateChangePoints;
}
inline uint32 GameCore::Definition::RealismSetting::GetRealismSettingTypeHash() const {
    return m_RealismSettingTypeHash;
}
inline int32 GameCore::Definition::RealismSetting::GetPercentVolcanoesActive() const {
    return m_PercentVolcanoesActive;
}

namespace GameCore::Definition {
inline void RealismSetting::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * RealismSetting::GetTypeName() const { return m_RealismSettingType.c_str(); }
}
namespace GameCore::Definition {
inline const char * RealismSetting::GetName() const {
    return m_Name.c_str();
}
}
