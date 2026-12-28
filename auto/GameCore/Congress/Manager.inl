#pragma once
#include "GameCore/Congress/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Congress {
inline const int Manager::GetLastCongressTurn() const { return m_iLastNormalSession.get(); }
}
namespace GameCore::Congress {
inline const int Manager::GetLastSpecialCongressTurn() const { return m_iLastSpecialSession.get(); }
}
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Instance.hpp"
namespace GameCore::Congress {
inline Game::Instance* Manager::EditParent() { return static_cast<Game::Instance*>(m_pkParent); }
}
namespace GameCore::Congress {
inline const Game::Instance* Manager::GetParent() const { return static_cast<const Game::Instance*>(m_pkParent); }
}
namespace GameCore::Congress {
inline void Manager::FindResolutionOptions() {
    for (auto& entry : m_Resolutions.edit()) entry.FindResolutionOptions();
}
}
