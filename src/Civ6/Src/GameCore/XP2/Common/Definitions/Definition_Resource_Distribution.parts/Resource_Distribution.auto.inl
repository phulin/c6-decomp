#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Distribution.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Resource_Distribution::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_Distribution::SetAverage(int32 average) {
    this->m_Average = average;
}
inline void GameCore::Definition::Resource_Distribution::SetContinents(int32 continents) {
    this->m_Continents = continents;
}
inline void GameCore::Definition::Resource_Distribution::SetPercentAdjusted(int32 percentAdjusted) {
    this->m_PercentAdjusted = percentAdjusted;
}
inline void GameCore::Definition::Resource_Distribution::SetPlentiful(int32 plentiful) {
    this->m_Plentiful = plentiful;
}
inline void GameCore::Definition::Resource_Distribution::SetScarce(int32 scarce) {
    this->m_Scarce = scarce;
}
inline void GameCore::Definition::Resource_Distribution::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_Distribution::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
