#pragma once
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "lua_State.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Lua/Details/Functions.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
namespace GameCore::Lua {
inline int32 IUnit::lIsHero(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}
}
namespace GameCore::Lua {
inline int32 IUnit::lSetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::SetActionCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnit::lChangeActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::ChangeActionCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnit::lGetActionCharges(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetActionCharges());
    return 1;
}
}
namespace GameCore::Lua {
inline int32 IUnit::lGetHeroClassType(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetHero().GetClass()));
    return 1;
}
}
namespace GameCore::Lua {
inline const char * IUnit::GetTypeName() { return "Unit"; }
}
namespace GameCore::Lua {
inline int32 IUnit::lChangeMovesRemaining(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::ChangeMovesRemaining);
}
}
