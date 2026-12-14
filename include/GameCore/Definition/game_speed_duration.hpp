#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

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

    // Linux XP2 RVA 0x2294240
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2235420
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ce5c0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2235430
    void SetNumberOfTurnsOnStandard(std::int32_t numberOfTurnsOnStandard) { m_NumberOfTurnsOnStandard = numberOfTurnsOnStandard; }
    // Linux XP2 RVA 0x2235440
    void SetNumberOfTurnsScaled(std::int32_t numberOfTurnsScaled) { m_NumberOfTurnsScaled = numberOfTurnsScaled; }

    // Linux XP2 RVA 0x2be5a00
    [[nodiscard]] std::int32_t GetNumberOfTurnsOnStandard() const { return m_NumberOfTurnsOnStandard; }
    // Linux XP2 RVA 0x2be5a10
    [[nodiscard]] std::int32_t GetNumberOfTurnsScaled() const { return m_NumberOfTurnsScaled; }

    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    GameSpeed_Duration();
    ~GameSpeed_Duration() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
