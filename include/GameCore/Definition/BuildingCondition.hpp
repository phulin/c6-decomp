#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BuildingCondition : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::string m_BuildingType{};
    bool m_UnlocksFromEffect{};
    const Building* m_BuildingReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    void SetBuildingReference(const Building* buildingReference);

    [[nodiscard]] bool IsUnlocksFromEffect() const;

    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const;

    void SetBuildingType(const char * buildingType);
    BuildingCondition();
    ~BuildingCondition() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
