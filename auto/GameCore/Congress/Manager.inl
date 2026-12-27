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
