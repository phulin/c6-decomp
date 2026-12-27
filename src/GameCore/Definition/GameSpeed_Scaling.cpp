#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GameSpeed_Scaling.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9e20
void GameSpeed_Scaling::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
        m_GameSpeedScalingTypeHash = GameCore::Utilities::MakeHash(gameSpeedScalingType);
    } else {
        m_GameSpeedScalingType.Empty();
        m_GameSpeedScalingTypeHash = 0;
    }
}



// Linux XP2 RVA 0x21f9e80
void GameSpeed_Scaling::SetScalingType(const char * scalingType) {
    if (scalingType) {
        m_ScalingType = scalingType;
        m_ScalingTypeHash = GameCore::Utilities::MakeHash(scalingType);
    } else {
        m_ScalingType.Empty();
        m_ScalingTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231c180
const char * GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}







} // namespace GameCore::Definition
