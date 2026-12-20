#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Lua/IUnitAbility.hpp"
#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb5600
const char * IUnit::GetTypeName() { return "Unit"; }

// Linux XP2 RVA 0x2ce2ee0
void IUnit::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce2f20
int32 IUnit::lIsHero(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}

} // namespace GameCore::Lua
