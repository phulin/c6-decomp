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
