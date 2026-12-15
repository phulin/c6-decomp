#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_TradeRouteYield : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    float m_YieldChangeAsDomesticDestination{};
    float m_YieldChangeAsInternationalDestination{};
    float m_YieldChangeAsOrigin{};
    std::string m_DistrictType{};
    std::string m_YieldType{};
    const District* m_DistrictReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination);
    void SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination);
    void SetYieldChangeAsOrigin(float yieldChangeAsOrigin);
    void SetDistrictReference(const District* districtReference);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const District* GetDistrictReference() const;
    [[nodiscard]] float GetYieldChangeAsDomesticDestination() const;
    [[nodiscard]] float GetYieldChangeAsInternationalDestination() const;
    [[nodiscard]] float GetYieldChangeAsOrigin() const;
    [[nodiscard]] const Yield* GetYieldReference() const;

    void SetDistrictType(const char * districtType);
    void SetYieldType(const char * yieldType);
    District_TradeRouteYield();
    ~District_TradeRouteYield() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
