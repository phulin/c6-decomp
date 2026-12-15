#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DeforestationEffect : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DeforestationEffectTypeHash{};
    std::int32_t m_CO2PercentModifier{};
    float m_MaxAverageDeforestation{};
    std::string m_DeforestationEffectType{};
    std::optional<std::string> m_Name{};

    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetCO2PercentModifier(std::int32_t cO2PercentModifier);
    void SetMaxAverageDeforestation(float maxAverageDeforestation);

    [[nodiscard]] float GetMaxAverageDeforestation() const;

    [[nodiscard]] std::int32_t GetCO2PercentModifier() const;

    void SetDeforestationEffectType(const char * deforestationEffectType);
    void SetName(const char * name);
    DeforestationEffect();
    ~DeforestationEffect() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
