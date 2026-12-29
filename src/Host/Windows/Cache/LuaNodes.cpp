#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameTechs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IGameCulture.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGame.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameTechs_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"

namespace GameCore::Cache::Game {

GameID Instance::GetComponentID() const {
    return GameID(PlayerTypes::NO_PLAYER, 0, GameID::GAME);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Lua {

::Lua::Table IGameTechs::ExposeTechNode(lua_State* L, const Game::Techs::TechNode& node) {
    auto result = ::Lua::Table::Create(L, 0, 2);
    auto prereqs = ::Lua::Table::Create(L, node.m_vPrereqs.size(), 0);
    result["TechType"] = node.m_eType;
    result["Cost"] = node.m_xCost.AsInt();
    result["PrereqTechTypes"] = prereqs;
    int index = 1;
    for (auto type : node.m_vPrereqs) prereqs[index++] = type;
    return result;
}

::Lua::Table IGameCulture::ExposeCivicNode(lua_State* L, const Game::Culture::CivicNode& node) {
    auto result = ::Lua::Table::Create(L, 0, 2);
    auto prereqs = ::Lua::Table::Create(L, node.m_vPrereqs.size(), 0);
    result["CivicType"] = node.m_eType;
    result["Cost"] = node.m_xCost.AsInt();
    result["PrereqCivicTypes"] = prereqs;
    int index = 1;
    for (auto type : node.m_vPrereqs) prereqs[index++] = type;
    return result;
}

} // namespace GameCore::Cache::Lua
