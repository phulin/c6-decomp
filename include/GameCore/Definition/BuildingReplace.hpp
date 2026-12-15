#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BuildingReplace : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivUniqueBuildingTypeHash{};
    std::string m_CivUniqueBuildingType{};
    std::string m_ReplacesBuildingType{};
    const Building* m_BaseBuildingReference{};
    const Building* m_ReplacementBuildingReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBaseBuildingReference(const Building* baseBuildingReference);
    void SetReplacementBuildingReference(const Building* replacementBuildingReference);

    [[nodiscard]] const Building* GetBaseBuildingReference() const;
    [[nodiscard]] const Building* GetReplacementBuildingReference() const;

    [[nodiscard]] std::uint32_t GetCivUniqueBuildingTypeHash() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;

    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    void SetReplacesBuildingType(const char * replacesBuildingType);
    BuildingReplace();
    ~BuildingReplace() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
