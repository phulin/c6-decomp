#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_ResourceMaintenanceTypeHash{};
    std::int32_t m_ResourceCost{};
    std::int32_t m_ResourceMaintenanceAmount{};
    std::int32_t m_TourismBomb{};
    std::string m_UnitType{};
    std::optional<std::string> m_ResourceMaintenanceType{};
    bool m_CanCauseDisasters{};
    bool m_CanEarnExperience{};
    bool m_CanFormMilitaryFormation{};
    bool m_CanSacrificeUnits{};
    bool m_MajorCivOnly{};
    bool m_TourismBombPossible{};
    const Resource* m_ResourceReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] bool IsCanCauseDisasters() const;
    void SetIsCanCauseDisasters(bool canCauseDisasters);
    void SetIsCanEarnExperience(bool canEarnExperience);
    void SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation);
    void SetIsCanSacrificeUnits(bool canSacrificeUnits);
    void SetIsMajorCivOnly(bool majorCivOnly);
    void SetResourceCost(std::int32_t resourceCost);
    void SetResourceMaintenanceAmount(std::int32_t resourceMaintenanceAmount);
    void SetTourismBomb(std::int32_t tourismBomb);
    void SetIsTourismBombPossible(bool tourismBombPossible);
    void SetResourceReference(const Resource* resourceReference);

    [[nodiscard]] const char* GetResourceMaintenanceType() const;
    [[nodiscard]] const Resource* GetResourceReference() const;
    [[nodiscard]] bool IsCanEarnExperience() const;
    [[nodiscard]] bool IsCanFormMilitaryFormation() const;
    [[nodiscard]] bool IsMajorCivOnly() const;
    [[nodiscard]] bool IsTourismBombPossible() const;

    [[nodiscard]] std::int32_t GetResourceCost() const;
    [[nodiscard]] std::int32_t GetResourceMaintenanceAmount() const;
    [[nodiscard]] std::uint32_t GetResourceMaintenanceTypeHash() const;
    [[nodiscard]] std::int32_t GetTourismBomb() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetResourceMaintenanceType(const char * resourceMaintenanceType);
    void SetUnitType(const char * unitType);
    Unit_XP2();
    ~Unit_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
