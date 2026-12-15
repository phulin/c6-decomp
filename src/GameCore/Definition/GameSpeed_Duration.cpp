#include "GameCore/Definition/GameSpeed_Duration.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9d20
void GameSpeed_Duration::SetGameSpeedScalingType(const char* gameSpeedScalingType) {
    m_GameSpeedScalingType = gameSpeedScalingType ? gameSpeedScalingType : "";
}

// Linux XP2 RVA 0x22353e0
GameSpeed_Duration::GameSpeed_Duration() = default;

// Linux XP2 RVA 0x227c1d0
// Linux XP2 RVA 0x227c200
GameSpeed_Duration::~GameSpeed_Duration() = default;

// Linux XP2 RVA 0x231c140
void GameSpeed_Duration::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2294240
    [[nodiscard]] std::int32_t GameSpeed_Duration::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2235420
    void GameSpeed_Duration::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ce5c0
    void GameSpeed_Duration::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2235430
    void GameSpeed_Duration::SetNumberOfTurnsOnStandard(std::int32_t numberOfTurnsOnStandard) { m_NumberOfTurnsOnStandard = numberOfTurnsOnStandard; }

    // Linux XP2 RVA 0x2235440
    void GameSpeed_Duration::SetNumberOfTurnsScaled(std::int32_t numberOfTurnsScaled) { m_NumberOfTurnsScaled = numberOfTurnsScaled; }

    // Linux XP2 RVA 0x2be5a00
    [[nodiscard]] std::int32_t GameSpeed_Duration::GetNumberOfTurnsOnStandard() const { return m_NumberOfTurnsOnStandard; }

    // Linux XP2 RVA 0x2be5a10
    [[nodiscard]] std::int32_t GameSpeed_Duration::GetNumberOfTurnsScaled() const { return m_NumberOfTurnsScaled; }

}
