#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_CitizenYieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};
    std::string m_DistrictType{};
    std::string m_YieldType{};
    const District* m_DistrictReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChange(std::int32_t yieldChange);
    void SetDistrictReference(const District* districtReference);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] std::int32_t GetYieldChange() const;
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const;

    void SetDistrictType(const char * districtType);
    void SetYieldType(const char * yieldType);
    District_CitizenYieldChange();
    ~District_CitizenYieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
