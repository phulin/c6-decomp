#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_RockbandResult_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::int32_t m_PerformanceStars{};

    // Linux XP2 RVA 0x22773a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2310d10
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22773b0
    void SetAlbumSales(std::int32_t albumSales) { m_AlbumSales = albumSales; }
    // Linux XP2 RVA 0x22773c0
    void SetBaseProbability(std::int32_t baseProbability) { m_BaseProbability = baseProbability; }
    // Linux XP2 RVA 0x22773d0
    void SetIsDies(bool dies) { m_Dies = dies; }
    // Linux XP2 RVA 0x22773e0
    void SetIsExtraPromotion(bool extraPromotion) { m_ExtraPromotion = extraPromotion; }
    // Linux XP2 RVA 0x22773f0
    void SetIsGainsLevel(bool gainsLevel) { m_GainsLevel = gainsLevel; }
    // Linux XP2 RVA 0x2277400
    void SetPerformanceStars(std::int32_t performanceStars) { m_PerformanceStars = performanceStars; }
    // Linux XP2 RVA 0x2277410
    void SetTourismBomb(std::int32_t tourismBomb) { m_TourismBomb = tourismBomb; }

    bool m_ExtraPromotion{};
    bool m_GainsLevel{};
    bool m_Dies{};

    // Linux XP2 RVA 0x2bf3d40
    [[nodiscard]] bool IsDies() const { return m_Dies; }
    // Linux XP2 RVA 0x2bf3c90
    [[nodiscard]] bool IsExtraPromotion() const { return m_ExtraPromotion; }
    // Linux XP2 RVA 0x2bf3ca0
    [[nodiscard]] bool IsGainsLevel() const { return m_GainsLevel; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ResultTypeHash{};
    std::int32_t m_AlbumSales{};
    std::int32_t m_BaseProbability{};
    std::int32_t m_TourismBomb{};

    // Linux XP2 RVA 0x2bf3c70
    [[nodiscard]] std::int32_t GetAlbumSales() const { return m_AlbumSales; }
    // Linux XP2 RVA 0x2bf3d70
    [[nodiscard]] std::int32_t GetBaseProbability() const { return m_BaseProbability; }
    // Linux XP2 RVA 0x295e1e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2dca8e0
    [[nodiscard]] std::int32_t GetTourismBomb() const { return m_TourismBomb; }
    // Linux XP2 RVA 0x2311240
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResultTypeHash; }

    // XP2 declaration 0x221e730
    void SetDescription(const char * description);
    // XP2 declaration 0x221e750
    void SetName(const char * name);
    // XP2 declaration 0x221e770
    void SetResultType(const char * resultType);
    // XP2 declaration 0x2277320
    static void Construct();
    // XP2 declaration 0x2281b80
    // XP2 declaration 0x2281bc0
    void Destruct();
    // XP2 declaration 0x231edb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ede0
    const char * GetTypeName() const;
    // XP2 declaration 0x295e350
    const char * GetName() const;
};
}
