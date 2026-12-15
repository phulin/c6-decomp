#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e730
void Unit_RockbandResult_XP2::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221e750
void Unit_RockbandResult_XP2::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char* resultType) {
    m_ResultType = resultType ? resultType : "";
    m_ResultTypeHash = resultType ? GameCore::Utilities::MakeHash(resultType) : 0;
}

// Linux XP2 RVA 0x2277320
Unit_RockbandResult_XP2::Unit_RockbandResult_XP2() = default;

// Linux XP2 RVA 0x2281b80
// Linux XP2 RVA 0x2281bc0
Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2() = default;

// Linux XP2 RVA 0x231edb0
void Unit_RockbandResult_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ede0
const char* Unit_RockbandResult_XP2::GetTypeName() const {
    return m_ResultType.c_str();
}

// Linux XP2 RVA 0x295e350
const char* Unit_RockbandResult_XP2::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22773a0
    void Unit_RockbandResult_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2310d10
    void Unit_RockbandResult_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22773b0
    void Unit_RockbandResult_XP2::SetAlbumSales(std::int32_t albumSales) { m_AlbumSales = albumSales; }

    // Linux XP2 RVA 0x22773c0
    void Unit_RockbandResult_XP2::SetBaseProbability(std::int32_t baseProbability) { m_BaseProbability = baseProbability; }

    // Linux XP2 RVA 0x22773d0
    void Unit_RockbandResult_XP2::SetIsDies(bool dies) { m_Dies = dies; }

    // Linux XP2 RVA 0x22773e0
    void Unit_RockbandResult_XP2::SetIsExtraPromotion(bool extraPromotion) { m_ExtraPromotion = extraPromotion; }

    // Linux XP2 RVA 0x22773f0
    void Unit_RockbandResult_XP2::SetIsGainsLevel(bool gainsLevel) { m_GainsLevel = gainsLevel; }

    // Linux XP2 RVA 0x2277400
    void Unit_RockbandResult_XP2::SetPerformanceStars(std::int32_t performanceStars) { m_PerformanceStars = performanceStars; }

    // Linux XP2 RVA 0x2277410
    void Unit_RockbandResult_XP2::SetTourismBomb(std::int32_t tourismBomb) { m_TourismBomb = tourismBomb; }

    // Linux XP2 RVA 0x2bf3d40
    [[nodiscard]] bool Unit_RockbandResult_XP2::IsDies() const { return m_Dies; }

    // Linux XP2 RVA 0x2bf3c90
    [[nodiscard]] bool Unit_RockbandResult_XP2::IsExtraPromotion() const { return m_ExtraPromotion; }

    // Linux XP2 RVA 0x2bf3ca0
    [[nodiscard]] bool Unit_RockbandResult_XP2::IsGainsLevel() const { return m_GainsLevel; }

    // Linux XP2 RVA 0x2bf3c70
    [[nodiscard]] std::int32_t Unit_RockbandResult_XP2::GetAlbumSales() const { return m_AlbumSales; }

    // Linux XP2 RVA 0x2bf3d70
    [[nodiscard]] std::int32_t Unit_RockbandResult_XP2::GetBaseProbability() const { return m_BaseProbability; }

    // Linux XP2 RVA 0x295e1e0
    [[nodiscard]] std::uint32_t Unit_RockbandResult_XP2::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2dca8e0
    [[nodiscard]] std::int32_t Unit_RockbandResult_XP2::GetTourismBomb() const { return m_TourismBomb; }

    // Linux XP2 RVA 0x2311240
    [[nodiscard]] std::uint32_t Unit_RockbandResult_XP2::GetTypeHash() const { return m_ResultTypeHash; }

}
