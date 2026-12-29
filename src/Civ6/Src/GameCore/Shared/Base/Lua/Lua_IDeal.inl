#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDeal.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
namespace GameCore::Lua {
inline void IDeal::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IDeal::lSetUnacceptableItem(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItem);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lSetUnacceptableItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::SetUnacceptableItemByID);
}
}
namespace GameCore::Lua {
inline const char * IDeal::GetTypeName() { return "DiplomacyDeal"; }
}
namespace GameCore::Lua {
inline int32 IDeal::lHasUnacceptableItems(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::HasUnacceptableItems);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lIsDemand(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsDemand);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lIsGift(lua_State * L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::IsGift);
}
}
namespace GameCore::Lua {
inline int32 IDeal::lRemoveItemByID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Instance::RemoveItemByID);
}
}
