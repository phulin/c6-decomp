#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GameSpeed_Duration : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_NumberOfTurnsOnStandard{};
    std::int32_t m_NumberOfTurnsScaled{};
    std::string m_GameSpeedScalingType{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNumberOfTurnsOnStandard(std::int32_t numberOfTurnsOnStandard);
    void SetNumberOfTurnsScaled(std::int32_t numberOfTurnsScaled);

    [[nodiscard]] std::int32_t GetNumberOfTurnsOnStandard() const;
    [[nodiscard]] std::int32_t GetNumberOfTurnsScaled() const;

    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    GameSpeed_Duration();
    ~GameSpeed_Duration() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
