#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_YieldDistrictCopy : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_BuildingType{};
    std::string m_NewYieldType{};
    std::string m_OldYieldType{};
    const Building* m_BuildingReference{};
    const Yield* m_NewYieldTypeReference{};
    const Yield* m_OldYieldTypeReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBuildingReference(const Building* buildingReference);
    void SetNewYieldTypeReference(const Yield* newYieldTypeReference);
    void SetOldYieldTypeReference(const Yield* oldYieldTypeReference);

    [[nodiscard]] const Yield* GetNewYieldTypeReference() const;
    [[nodiscard]] const Yield* GetOldYieldTypeReference() const;

    void SetBuildingType(const char * buildingType);
    void SetNewYieldType(const char * newYieldType);
    void SetOldYieldType(const char * oldYieldType);
    Building_YieldDistrictCopy();
    ~Building_YieldDistrictCopy() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
