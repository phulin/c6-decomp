#pragma once

namespace Data { class TypedVariantMap; }
struct lua_State;

namespace Lua::Details {

void TableToTypedVariantMap(lua_State* L, int index, ::Data::TypedVariantMap* map);

} // namespace Lua::Details
