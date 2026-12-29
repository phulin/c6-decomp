#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Context::Component {

enum class InstanceTypes : uint { GameInstance = static_cast<uint>(-1123915299), TutorialInstance = 1498005906, WorldBuilderManager = static_cast<uint>(-1495286464), ScriptingManager = static_cast<uint>(-2100756728), };

} // namespace GameCore::Context::Component

namespace GameCore::Game::Component {

enum class InstanceTypes : uint { MapInstance = static_cast<uint>(-1723417983), Notifications = 746652889, UnitCommands = static_cast<uint>(-1534608702), UnitOperations = 104512032, CityCommands = 1300630098, CityOperations = static_cast<uint>(-1139119433), FalloutManager = 704354692, Culture = static_cast<uint>(-2031396216), BarbarianManager = 976675103, DiplomaticRelations = static_cast<uint>(-588420804), GossipManager = static_cast<uint>(-462900566), TradeManager = 307061171, NameManager = static_cast<uint>(-1280239421), GreatPeople = 358435231, FreeCitiesManager = static_cast<uint>(-1492622308), EmergencyManager = static_cast<uint>(-404291683), GameEras = 1068050139, HistoryManager = 767438962, Techs = static_cast<uint>(-703606136), GameClimate = 137164552, RandomEvents = 231881853, WorldCongress = 865792851, BoostManager = static_cast<uint>(-227307811), };

} // namespace GameCore::Game::Component
