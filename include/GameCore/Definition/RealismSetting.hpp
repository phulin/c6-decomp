#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RealismSetting : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_RealismSettingTypeHash{};
    std::int32_t m_ClimateChangePoints{};
    std::int32_t m_PercentVolcanoesActive{};
    std::string m_Name{};
    std::string m_RealismSettingType{};
    bool m_ExtraRange{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetClimateChangePoints(std::int32_t climateChangePoints);
    void SetIsExtraRange(bool extraRange);
    void SetPercentVolcanoesActive(std::int32_t percentVolcanoesActive);

    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const;

    [[nodiscard]] bool IsExtraRange() const;

    [[nodiscard]] std::int32_t GetClimateChangePoints() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetName(const char * name);
    void SetRealismSettingType(const char * realismSettingType);
    RealismSetting();
    ~RealismSetting() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    [[nodiscard]] const char* GetTypeName() const;
    const char * GetName() const;
};
}
