#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Congress {
inline const int Manager::GetLastCongressTurn() const { return m_iLastNormalSession.get(); }
}
namespace GameCore::Congress {
inline const int Manager::GetLastSpecialCongressTurn() const { return m_iLastSpecialSession.get(); }
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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
