#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9e20
void GameSpeed_Scaling::SetGameSpeedScalingType(const char* gameSpeedScalingType) {
    m_GameSpeedScalingType = gameSpeedScalingType ? gameSpeedScalingType : "";
    m_GameSpeedScalingTypeHash = gameSpeedScalingType ? GameCore::Utilities::MakeHash(gameSpeedScalingType) : 0;
}

// Linux XP2 RVA 0x21f9e60
void GameSpeed_Scaling::SetGameSpeedType(const char* gameSpeedType) {
    m_GameSpeedType = gameSpeedType ? gameSpeedType : "";
}

// Linux XP2 RVA 0x21f9e80
void GameSpeed_Scaling::SetScalingType(const char* scalingType) {
    m_ScalingType = scalingType ? scalingType : "";
    m_ScalingTypeHash = scalingType ? GameCore::Utilities::MakeHash(scalingType) : 0;
}

// Linux XP2 RVA 0x2235450
GameSpeed_Scaling::GameSpeed_Scaling() = default;

// Linux XP2 RVA 0x227c230
// Linux XP2 RVA 0x227c270
GameSpeed_Scaling::~GameSpeed_Scaling() = default;

// Linux XP2 RVA 0x231c150
void GameSpeed_Scaling::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c180
const char* GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2293b20
    [[nodiscard]] std::int32_t GameSpeed_Scaling::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22354e0
    void GameSpeed_Scaling::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ce8e0
    void GameSpeed_Scaling::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22cee10
    [[nodiscard]] std::uint32_t GameSpeed_Scaling::GetTypeHash() const { return m_GameSpeedScalingTypeHash; }

    // Linux XP2 RVA 0x22354f0
    void GameSpeed_Scaling::SetDefaultCostMultiplier(std::int32_t defaultCostMultiplier) { m_DefaultCostMultiplier = defaultCostMultiplier; }

    // Linux XP2 RVA 0x2294480
    void GameSpeed_Scaling::SetGameSpeedDurationCollection(GameSpeed_DurationReferenceCollection&& gameSpeedDurationCollection) { m_GameSpeedDurationCollection = std::move(gameSpeedDurationCollection); }

    // Linux XP2 RVA 0x2be59d0
    [[nodiscard]] const DefinitionReferenceCollection<GameSpeed_Duration>& GameSpeed_Scaling::GetGameSpeedDurationCollection() const { return m_GameSpeedDurationCollection; }

    // Linux XP2 RVA 0x2be5a20
    [[nodiscard]] std::int32_t GameSpeed_Scaling::GetDefaultCostMultiplier() const { return m_DefaultCostMultiplier; }

    // Linux XP2 RVA 0x2be59c0
    [[nodiscard]] std::uint32_t GameSpeed_Scaling::GetScalingTypeHash() const { return m_ScalingTypeHash; }

}
