#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DistrictTypeHash{};
    std::int32_t m_AttackRange{};
    std::string m_DistrictType{};
    bool m_Canal{};
    bool m_OnePerRiver{};
    bool m_PreventsDrought{};
    bool m_PreventsFloods{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAttackRange(std::int32_t attackRange);
    void SetIsCanal(bool canal);
    void SetIsOnePerRiver(bool onePerRiver);
    void SetIsPreventsDrought(bool preventsDrought);
    void SetIsPreventsFloods(bool preventsFloods);

    [[nodiscard]] bool IsCanal() const;
    [[nodiscard]] bool IsOnePerRiver() const;
    [[nodiscard]] bool IsPreventsDrought() const;
    [[nodiscard]] bool IsPreventsFloods() const;

    [[nodiscard]] std::int32_t GetAttackRange() const;
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDistrictType(const char * districtType);
    District_XP2();
    ~District_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
