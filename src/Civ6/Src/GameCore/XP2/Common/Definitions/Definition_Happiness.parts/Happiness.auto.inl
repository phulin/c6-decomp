#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Happiness::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Happiness::SetRebellionPoints(int32 rebellionPoints) {
    this->m_RebellionPoints = rebellionPoints;
}
inline void GameCore::Definition::Happiness::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Happiness::GetTypeHash() const {
    return m_HappinessTypeHash;
}
inline uint32 GameCore::Definition::Happiness::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void Happiness::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Happiness::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Happiness::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Happiness::GetTypeName() const { return m_HappinessType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Happiness::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<float> Happiness::GetGrowthModifier() const {
    return m_GrowthModifier;
}
}
namespace GameCore::Definition {
inline void Happiness::SetGrowthModifier(const GameCore::Optional<float> & growthModifier) {
    m_GrowthModifier = growthModifier;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Happiness::GetMaximumAmenityScore() const {
    return m_MaximumAmenityScore;
}
}
namespace GameCore::Definition {
inline void Happiness::SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore) {
    m_MaximumAmenityScore = maximumAmenityScore;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Happiness::GetMinimumAmenityScore() const {
    return m_MinimumAmenityScore;
}
}
namespace GameCore::Definition {
inline void Happiness::SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore) {
    m_MinimumAmenityScore = minimumAmenityScore;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<float> Happiness::GetNonFoodYieldModifier() const {
    return m_NonFoodYieldModifier;
}
}
namespace GameCore::Definition {
inline void Happiness::SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier) {
    m_NonFoodYieldModifier = nonFoodYieldModifier;
}
}
