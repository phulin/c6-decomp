#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Adjacent_AppealYieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_MaximumValue{};
    std::int32_t m_MinimumValue{};
    std::int32_t m_YieldChange{};
    std::string m_BuildingType{};
    std::string m_Description{};
    std::string m_DistrictType{};
    std::string m_YieldType{};
    bool m_Unimproved{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMaximumValue(std::int32_t maximumValue);
    void SetMinimumValue(std::int32_t minimumValue);
    void SetIsUnimproved(bool unimproved);
    void SetYieldChange(std::int32_t yieldChange);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const Yield* GetYieldReference() const;
    [[nodiscard]] bool IsUnimproved() const;

    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const;
    [[nodiscard]] std::int32_t GetMaximumValue() const;
    [[nodiscard]] std::int32_t GetMinimumValue() const;
    [[nodiscard]] std::int32_t GetYieldChange() const;

    void SetBuildingType(const char * buildingType);
    void SetDescription(const char * description);
    void SetDistrictType(const char * districtType);
    void SetYieldType(const char * yieldType);
    Adjacent_AppealYieldChange();
    ~Adjacent_AppealYieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
