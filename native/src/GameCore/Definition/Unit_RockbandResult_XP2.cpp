#include "String/BasicT.inl"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22773a0
void GameCore::Definition::Unit_RockbandResult_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22773b0
void GameCore::Definition::Unit_RockbandResult_XP2::SetAlbumSales(int32 albumSales) {
    this->m_AlbumSales = albumSales;
}

// Linux XP2 RVA 0x22773c0
void GameCore::Definition::Unit_RockbandResult_XP2::SetBaseProbability(int32 baseProbability) {
    this->m_BaseProbability = baseProbability;
}

// Linux XP2 RVA 0x22773d0
void GameCore::Definition::Unit_RockbandResult_XP2::SetIsDies(bool dies) {
    this->m_Dies = dies;
}

// Linux XP2 RVA 0x22773e0
void GameCore::Definition::Unit_RockbandResult_XP2::SetIsExtraPromotion(bool extraPromotion) {
    this->m_ExtraPromotion = extraPromotion;
}

// Linux XP2 RVA 0x22773f0
void GameCore::Definition::Unit_RockbandResult_XP2::SetIsGainsLevel(bool gainsLevel) {
    this->m_GainsLevel = gainsLevel;
}

// Linux XP2 RVA 0x2277400
void GameCore::Definition::Unit_RockbandResult_XP2::SetPerformanceStars(int32 performanceStars) {
    this->m_PerformanceStars = performanceStars;
}

// Linux XP2 RVA 0x2277410
void GameCore::Definition::Unit_RockbandResult_XP2::SetTourismBomb(int32 tourismBomb) {
    this->m_TourismBomb = tourismBomb;
}

// Linux XP2 RVA 0x2310d10
void GameCore::Definition::Unit_RockbandResult_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2311240
uint32 GameCore::Definition::Unit_RockbandResult_XP2::GetTypeHash() const {
    return m_ResultTypeHash;
}

// Linux XP2 RVA 0x295e1e0
uint32 GameCore::Definition::Unit_RockbandResult_XP2::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2bf3c70
int32 GameCore::Definition::Unit_RockbandResult_XP2::GetAlbumSales() const {
    return m_AlbumSales;
}

// Linux XP2 RVA 0x2bf3c90
bool GameCore::Definition::Unit_RockbandResult_XP2::IsExtraPromotion() const {
    return m_ExtraPromotion;
}

// Linux XP2 RVA 0x2bf3ca0
bool GameCore::Definition::Unit_RockbandResult_XP2::IsGainsLevel() const {
    return m_GainsLevel;
}

// Linux XP2 RVA 0x2bf3d40
bool GameCore::Definition::Unit_RockbandResult_XP2::IsDies() const {
    return m_Dies;
}

// Linux XP2 RVA 0x2bf3d70
int32 GameCore::Definition::Unit_RockbandResult_XP2::GetBaseProbability() const {
    return m_BaseProbability;
}

// Linux XP2 RVA 0x2dca8e0
int32 GameCore::Definition::Unit_RockbandResult_XP2::GetTourismBomb() const {
    return m_TourismBomb;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e730
void Unit_RockbandResult_XP2::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221e750
void Unit_RockbandResult_XP2::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char * resultType) {
    if (resultType) {
        m_ResultType = resultType;
        m_ResultTypeHash = GameCore::Utilities::MakeHash(resultType);
    } else {
        m_ResultType.Empty();
        m_ResultTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231edb0
void Unit_RockbandResult_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ede0
const char * Unit_RockbandResult_XP2::GetTypeName() const {
    return m_ResultType.c_str();
}

// Linux XP2 RVA 0x295e350
const char * Unit_RockbandResult_XP2::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2277320
Unit_RockbandResult_XP2::Unit_RockbandResult_XP2() = default;

// Linux XP2 RVA 0x2281b80
// Linux XP2 RVA 0x2281bc0
Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2() = default;

} // namespace GameCore::Definition
