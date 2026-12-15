#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DeforestationLevel : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DeforestationTypeHash{};
    std::int32_t m_DeforestationPointsPerTurn{};
    std::int32_t m_MaxDeforestationPercent{};
    std::string m_DeforestationType{};
    std::string m_Description{};
    std::string m_Name{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetDeforestationPointsPerTurn(std::int32_t deforestationPointsPerTurn);
    void SetMaxDeforestationPercent(std::int32_t maxDeforestationPercent);

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetDeforestationPointsPerTurn() const;
    [[nodiscard]] std::int32_t GetMaxDeforestationPercent() const;

    void SetDeforestationType(const char * deforestationType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    DeforestationLevel();
    ~DeforestationLevel() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
