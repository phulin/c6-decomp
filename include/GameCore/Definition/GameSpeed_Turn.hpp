#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GameSpeed_Turn : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_MonthIncrement{};
    std::int32_t m_TurnsPerIncrement{};
    std::string m_GameSpeedType{};
    const GameSpeed* m_GameSpeedReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMonthIncrement(std::int32_t monthIncrement);
    void SetTurnsPerIncrement(std::int32_t turnsPerIncrement);
    void SetGameSpeedReference(const GameSpeed* gameSpeedReference);

    [[nodiscard]] std::int32_t GetMonthIncrement() const;
    [[nodiscard]] std::int32_t GetTurnsPerIncrement() const;

    void SetGameSpeedType(const char * gameSpeedType);
    GameSpeed_Turn();
    ~GameSpeed_Turn() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
