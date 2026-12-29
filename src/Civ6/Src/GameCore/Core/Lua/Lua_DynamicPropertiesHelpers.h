#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Lua::Utility {

enum class PropertyResult : int { Success = 0, MissingKey = 1, InvalidKey = 2, Updated = 3, Removed = 4, };

} // namespace GameCore::Lua::Utility

namespace Data { class TypedVariantKeyedContainer; }

namespace GameCore::Lua::Utility {

using PropertyMap = ::Data::TypedVariantKeyedContainer;

} // namespace GameCore::Lua::Utility

namespace Data { class TypedVariantMap; }
namespace Data { class TypedVariantVectorMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Interfaces { class IScriptSystem1; }
namespace GameCore::Interfaces { class IScriptSystemArgs1; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Lua::Utility {

// XP2 declaration 0x2c9b170
int GetProperty(lua_State * L, int idx, const GameCore::Lua::Utility::PropertyMap & kPropertiesMap);
// XP2 declaration 0x2c9b200
GameCore::Lua::Utility::PropertyResult SetProperty(lua_State * L, int idx, GameCore::Lua::Utility::PropertyMap & kPropertiesMap, uint * puiKey);

} // namespace GameCore::Lua::Utility
