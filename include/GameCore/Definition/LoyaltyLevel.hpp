#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class LoyaltyLevel : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_LoyaltyLevelTypeHash{};
    std::int32_t m_LoyaltyMax{};
    std::int32_t m_LoyaltyMin{};
    float m_GrowthChange{};
    float m_IdentityChange{};
    float m_YieldChange{};
    std::string m_LoyaltyLevelType{};
    std::string m_Name{};
    std::optional<std::string> m_Description{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetGrowthChange(float growthChange);
    void SetIdentityChange(float identityChange);
    void SetLoyaltyMax(std::int32_t loyaltyMax);
    void SetLoyaltyMin(std::int32_t loyaltyMin);
    void SetYieldChange(float yieldChange);

    [[nodiscard]] float GetGrowthChange() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] float GetYieldChange() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetLoyaltyMax() const;
    [[nodiscard]] std::int32_t GetLoyaltyMin() const;

    void SetDescription(const char * description);
    void SetLoyaltyLevelType(const char * loyaltyLevelType);
    void SetName(const char * name);
    LoyaltyLevel();
    ~LoyaltyLevel() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
