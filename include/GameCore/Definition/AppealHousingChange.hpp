#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AppealHousingChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_AppealChange{};
    std::int32_t m_MinimumValue{};
    std::string m_Description{};
    std::string m_DistrictType{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAppealChange(std::int32_t appealChange);
    void SetMinimumValue(std::int32_t minimumValue);

    [[nodiscard]] std::int32_t GetAppealChange() const;
    [[nodiscard]] std::int32_t GetMinimumValue() const;

    void SetDescription(const char * description);
    void SetDistrictType(const char * districtType);
    AppealHousingChange();
    ~AppealHousingChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
