#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
namespace GameCore::Exports {
inline bool Context::CanStartPlayerOperation(
    GameCore::PlayerTypes ePlayer,
    GameCore::Player::Operations::Types::TypeHash eOperation,
    const GameCore::Interfaces::VariantParameters& kParameters,
    const bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) {
    return GameCore::Player::Operations::Manager::CanStart(
        ePlayer, eOperation, kParameters, bIsExclusionTest, pkResults);
}
}
namespace GameCore::Exports {
inline void Context::Destroy() {

}
}
namespace GameCore::Exports {
inline bool Context::IsTunerStateLoaded(const ::Types::IOPath * pszPath) {
    return m_pkContext->GetTuner().IsStateLoaded(pszPath);
}
}
namespace GameCore::Exports {
inline void Context::LoadTunerState(const ::Types::IOPath * pszPath) {
    m_pkContext->GetTuner().LoadState(pszPath);
}
}
namespace GameCore::Exports {
inline void Context::UnloadAllTunerStates(const ::Types::IOPath * pszPath) {
    m_pkContext->GetTuner().Uninitialize();
    m_pkContext->GetTuner().Initialize();
}
}
namespace GameCore::Exports {
inline void Context::UnloadTunerState(const ::Types::IOPath * pszPath) {
    m_pkContext->GetTuner().UnloadState(pszPath);
}
}
