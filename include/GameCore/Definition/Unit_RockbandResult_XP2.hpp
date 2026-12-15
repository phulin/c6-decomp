#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit_RockbandResult_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ResultTypeHash{};
    std::int32_t m_AlbumSales{};
    std::int32_t m_BaseProbability{};
    std::int32_t m_PerformanceStars{};
    std::int32_t m_TourismBomb{};
    std::string m_Description{};
    std::string m_Name{};
    std::string m_ResultType{};
    bool m_Dies{};
    bool m_ExtraPromotion{};
    bool m_GainsLevel{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAlbumSales(std::int32_t albumSales);
    void SetBaseProbability(std::int32_t baseProbability);
    void SetIsDies(bool dies);
    void SetIsExtraPromotion(bool extraPromotion);
    void SetIsGainsLevel(bool gainsLevel);
    void SetPerformanceStars(std::int32_t performanceStars);
    void SetTourismBomb(std::int32_t tourismBomb);

    [[nodiscard]] bool IsDies() const;
    [[nodiscard]] bool IsExtraPromotion() const;
    [[nodiscard]] bool IsGainsLevel() const;

    [[nodiscard]] std::int32_t GetAlbumSales() const;
    [[nodiscard]] std::int32_t GetBaseProbability() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetTourismBomb() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetResultType(const char * resultType);
    Unit_RockbandResult_XP2();
    ~Unit_RockbandResult_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
