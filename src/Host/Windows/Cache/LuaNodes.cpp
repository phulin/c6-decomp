#include "GameCore/Cache/Lua/IGameTechs.hpp"
#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "GameCore/Cache/Lua/IGame.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/GameTechs/Reflection/TechNode1.hpp"
#include "GameCore/GameCulture/Reflection/CivicNode1.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "Lua/Table.inl"
#include "Lua/Details/Functions.hpp"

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
