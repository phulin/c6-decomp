#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class PrevailingWind : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_MaximumLatitude{};
    std::int32_t m_MinimumLatitude{};
    std::int32_t m_Weight{};
    std::string m_DirectionType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMaximumLatitude(std::int32_t maximumLatitude);
    void SetMinimumLatitude(std::int32_t minimumLatitude);
    void SetWeight(std::int32_t weight);

    [[nodiscard]] const char* GetDirectionType() const;

    [[nodiscard]] std::int32_t GetMaximumLatitude() const;
    [[nodiscard]] std::int32_t GetMinimumLatitude() const;
    [[nodiscard]] std::int32_t GetWeight() const;

    void SetDirectionType(const char * directionType);
    PrevailingWind();
    ~PrevailingWind() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
