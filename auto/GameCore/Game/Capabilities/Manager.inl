#pragma once
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include "ASL/StdLib/Sort.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Game/Capabilities/Instance.inl"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.inl"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
