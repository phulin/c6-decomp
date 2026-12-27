#pragma once
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.inl"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetAlbumSales(int32 albumSales) {
    this->m_AlbumSales = albumSales;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetBaseProbability(int32 baseProbability) {
    this->m_BaseProbability = baseProbability;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetIsDies(bool dies) {
    this->m_Dies = dies;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetIsExtraPromotion(bool extraPromotion) {
    this->m_ExtraPromotion = extraPromotion;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetIsGainsLevel(bool gainsLevel) {
    this->m_GainsLevel = gainsLevel;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetPerformanceStars(int32 performanceStars) {
    this->m_PerformanceStars = performanceStars;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetTourismBomb(int32 tourismBomb) {
    this->m_TourismBomb = tourismBomb;
}
inline void GameCore::Definition::Unit_RockbandResult_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Unit_RockbandResult_XP2::GetTypeHash() const {
    return m_ResultTypeHash;
}
inline int32 GameCore::Definition::Unit_RockbandResult_XP2::GetAlbumSales() const {
    return m_AlbumSales;
}
inline bool GameCore::Definition::Unit_RockbandResult_XP2::IsExtraPromotion() const {
    return m_ExtraPromotion;
}
inline bool GameCore::Definition::Unit_RockbandResult_XP2::IsGainsLevel() const {
    return m_GainsLevel;
}
inline bool GameCore::Definition::Unit_RockbandResult_XP2::IsDies() const {
    return m_Dies;
}
inline int32 GameCore::Definition::Unit_RockbandResult_XP2::GetTourismBomb() const {
    return m_TourismBomb;
}
namespace GameCore::Definition {
inline void Unit_RockbandResult_XP2::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Unit_RockbandResult_XP2::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Unit_RockbandResult_XP2::SetResultType(const char * resultType) {
    if (resultType) {
        m_ResultType = resultType;
        m_ResultTypeHash = GameCore::Utilities::MakeHash(resultType);
    } else {
        m_ResultType.Empty();
        m_ResultTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Unit_RockbandResult_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Unit_RockbandResult_XP2::GetTypeName() const {
    return m_ResultType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Unit_RockbandResult_XP2::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2() = default;
}
