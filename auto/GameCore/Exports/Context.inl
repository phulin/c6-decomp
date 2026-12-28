#pragma once
#include "GameCore/Exports/Context.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Exports/Player.hpp"
#include "auto/GameCore/Player/Manager.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "GameCore/Game/Autoplay/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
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
