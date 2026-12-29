#pragma once
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
namespace GameCore::Game::Capabilities {
}
namespace GameCore::Game::Capabilities {
inline bool Manager::HasInstance() {
    auto* context = Context::Globals::GetContext();
    return context && context->GetCapabilities();
}
}
namespace GameCore::Game::Capabilities {
inline const Manager& Manager::GetInstance() {
    return Get();
}
}
namespace GameCore::Game::Capabilities {
inline AllowanceTypes Manager::GetAllowance(PlayerTypes player, const char* name) const {
    return name ? GetAllowance(player, Utilities::MakeHash(name)) : AllowanceTypes::None;
}
}
