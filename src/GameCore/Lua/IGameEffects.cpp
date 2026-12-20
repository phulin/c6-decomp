#include "GameCore/Lua/IGameEffects.hpp"

#include "GameCore/ExecuteGameCore.hpp"
#include "GameCore/Lua/API.hpp"
#include <optional>
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameCore::Lua {

namespace effect_queries {
using namespace Simulation::Modifiers;
constexpr int registry = -10000;
char gameKey;

int integer(lua_State* L, int value) {
    lua_pushinteger(L, value);
    return 1;
}

int stringResult(lua_State* L, const std::string& value) {
    if (value.empty()) return 0;
    lua_pushstring(L, value.c_str());
    return 1;
}

int instanceId(lua_State* L, const char* expected, int count = 1) {
    if (lua_gettop(L) != count)
        luaL_error(L, "Invalid number of arguments.  Expected %s", expected);
    return static_cast<int>(luaL_checkinteger(L, 1));
}

// Validate Lua arguments before locking. Only return owned results to the VM.
template<class Query>
auto query(lua_State* L, Query read) {
    std::invoke_result_t<Query, GameEffects::Instance&> result{};
    ExecuteGameCore([&] {
        if (auto* game = IGameEffects::GetInstance(L, 0)) result = read(*game);
    });
    return result;
}

template<class Read>
auto modifier(lua_State* L, Read read) {
    const auto id = instanceId(L, "1 - modifier_instance");
    return query(L, [&](auto& game) { return read(game.GetModifierSystem().GetModifier(id)); });
}

template<class Read>
auto object(lua_State* L, Read read) {
    const auto id = instanceId(L, "- object_instance");
    return query(L, [&](auto& game) { return read(GameEffects::GetModifierObject(game, id)); });
}

template<class Read>
auto requirement(lua_State* L, Read read) {
    const auto id = instanceId(L, "- requirement_instance");
    return query(L, [&](auto& game) { return read(game.GetRequirementSystem().GetRequirement(id)); });
}

template<class Read>
auto requirementSet(lua_State* L, Read read) {
    const auto id = instanceId(L, "- requirementset_instance");
    return query(L, [&](auto& game) { return read(game.GetRequirementSystem().GetRequirementSet(id)); });
}

std::vector<int> instanceIds(const auto& values) {
    std::vector<int> result;
    result.reserve(values.size());
    for (const auto& value : values) result.push_back(value->GetInstanceId());
    return result;
}

int state(lua_State* L, int value) {
    constexpr const char* names[] = {"Met", "NotMet", "AlwaysMet", "NeverMet"};
    lua_pushstring(L, value >= 0 && value < 4 ? names[value] : "Unknown");
    return 1;
}

int ids(lua_State* L, const std::vector<int>& values, std::size_t minimum = 1) {
    if (values.size() < minimum) return 0;
    lua_createtable(L, static_cast<int>(values.size()), 0);
    int index = 1;
    for (const auto& value : values) {
        lua_pushinteger(L, value);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

void definition(lua_State* L, const auto& def, int capacity) {
    lua_createtable(L, 0, capacity);
    lua_pushstring(L, def.GetId().c_str());
    lua_setfield(L, -2, "Id");
    lua_pushinteger(L, static_cast<int32_t>(def.GetTypeId()));
    lua_setfield(L, -2, "Type");
}

void arguments(lua_State* L, const auto& args) {
    lua_createtable(L, 0, static_cast<int>(args.size()));
    for (const auto& arg : args) {
        lua_pushstring(L, arg.name.c_str());
        lua_pushstring(L, arg.value.c_str());
        lua_rawset(L, -3);
    }
    lua_setfield(L, -2, "Arguments");
}

int textKey(lua_State* L, bool forRequirement) {
    if (lua_gettop(L) != 2 && lua_gettop(L) != 3)
        return luaL_error(L, "Invalid number of arguments.  Expected - %s_instance or %s_id, context",
                          forRequirement ? "requirement" : "modifier", forRequirement ? "requirement" : "modifier");
    const char* context = luaL_checklstring(L, 2, nullptr);
    const int type = lua_type(L, 1);
    if (type != 3 && type != 4)
        return luaL_error(L, "Invalid argument type.  Expected number or string.");
    const char* key = type == 4 ? lua_tolstring(L, 1, nullptr) : nullptr;
    const int id = type == 3 ? static_cast<int>(lua_tointeger(L, 1)) : 0;
    return stringResult(L, query(L, [&](auto& game) -> std::string {
        auto& provider = game.GetTextProvider();
        // Both string paths call the modifier query, including 0x2cbc6aa.
        if (key) return provider.GetTextKeyByContext(key, context);
        if (forRequirement) {
            if (id == -1) return {};
            auto leaf = game.GetRequirementSystem().GetRequirement(id);
            if (!leaf || !leaf->GetDefinition()) return {};
            return provider.GetRequirementTextKeyByContext(leaf->GetDefinition()->GetId(), context);
        }
        if (!id) return {};
        auto mod = game.GetModifierSystem().GetModifier(id);
        if (!mod || !mod->GetDefinition()) return {};
        return provider.GetTextKeyByContext(mod->GetDefinition()->GetId(), context);
    }));
}
} // namespace effect_queries

void IGameEffects::Bind(lua_State* L, GameEffects::Instance* game) {
    lua_pushlightuserdata(L, &effect_queries::gameKey);
    if (game) lua_pushlightuserdata(L, game);
    else lua_pushnil(L);
    lua_rawset(L, effect_queries::registry);
}

// Linux XP2 RVA 0x2cb7b30
void IGameEffects::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameEffects>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb7ba0
GameEffects::Instance* IGameEffects::GetInstance(lua_State* L, int) {
    lua_pushlightuserdata(L, &effect_queries::gameKey);
    lua_rawget(L, effect_queries::registry);
    auto* game = static_cast<GameEffects::Instance*>(lua_touserdata(L, -1));
    lua_settop(L, -2);
    return game;
}

// Linux XP2 RVA 0x2cb7bb0
void IGameEffects::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetModifierCount, "GetModifierCount");
    RegisterMethod(L, lGetModifiers, "GetModifiers");
    RegisterMethod(L, lGetModifierDefinition, "GetModifierDefinition");
    RegisterMethod(L, lGetModifierActive, "GetModifierActive");
    RegisterMethod(L, lGetModifierArgumentString, "GetModifierArgumentString");
    RegisterMethod(L, lGetModifierOwner, "GetModifierOwner");
    RegisterMethod(L, lGetModifierOwnerRequirementSet, "GetModifierOwnerRequirementSet");
    RegisterMethod(L, lGetModifierReferenceCount, "GetModifierReferenceCount");
    RegisterMethod(L, lGetModifierSubjectCount, "GetModifierSubjectCount");
    RegisterMethod(L, lGetModifierSubjects, "GetModifierSubjects");
    RegisterMethod(L, lGetModifierTrackedObjectCount, "GetModifierTrackedObjectCount");
    RegisterMethod(L, lGetModifierTrackedObjects, "GetModifierTrackedObjects");
    RegisterMethod(L, lGetModifierTrackedOjectRequirementSet, "GetModifierTrackedOjectRequirementSet");
    RegisterMethod(L, lGetModifierText, "GetModifierText");
    RegisterMethod(L, lGetModifierTextKey, "GetModifierTextKey");
    RegisterMethod(L, lGetObjectName, "GetObjectName");
    RegisterMethod(L, lGetObjectReferenceCount, "GetObjectReferenceCount");
    RegisterMethod(L, lGetObjectString, "GetObjectString");
    RegisterMethod(L, lGetObjectType, "GetObjectType");
    RegisterMethod(L, lGetObjectsPlayerId, "GetObjectsPlayerId");
    RegisterMethod(L, lGetRequirementCount, "GetRequirementCount");
    RegisterMethod(L, lGetRequirements, "GetRequirements");
    RegisterMethod(L, lGetRequirementDefinition, "GetRequirementDefinition");
    RegisterMethod(L, lGetRequirementContext, "GetRequirementContext");
    RegisterMethod(L, lGetRequirementReferenceCount, "GetRequirementReferenceCount");
    RegisterMethod(L, lGetRequirementSubject, "GetRequirementSubject");
    RegisterMethod(L, lGetRequirementState, "GetRequirementState");
    RegisterMethod(L, lGetRequirementInnerRequirements, "GetRequirementInnerRequirements");
    RegisterMethod(L, lGetRequirementInnerRequirementSets, "GetRequirementInnerRequirementSets");
    RegisterMethod(L, lGetRequirementText, "GetRequirementText");
    RegisterMethod(L, lGetRequirementTextKey, "GetRequirementTextKey");
    RegisterMethod(L, lGetRequirementSetCount, "GetRequirementSetCount");
    RegisterMethod(L, lGetRequirementSets, "GetRequirementSets");
    RegisterMethod(L, lGetRequirementSetDefinition, "GetRequirementSetDefinition");
    RegisterMethod(L, lGetRequirementSetContext, "GetRequirementSetContext");
    RegisterMethod(L, lGetRequirementSetReferenceCount, "GetRequirementSetReferenceCount");
    RegisterMethod(L, lGetRequirementSetSubject, "GetRequirementSetSubject");
    RegisterMethod(L, lGetRequirementSetState, "GetRequirementSetState");
    RegisterMethod(L, lGetRequirementSetInnerRequirements, "GetRequirementSetInnerRequirements");
}

// Linux XP2 RVA 0x2cb7f10, 0x2cbaa70
int32_t IGameEffects::lGetModifierCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::query(L, [](auto& game) {
        return static_cast<int>(game.GetModifierSystem().GetAllModifiers().size());
    }));
}

// Linux XP2 RVA 0x2cb7f50, 0x2cbaac0
int32_t IGameEffects::lGetModifiers(lua_State* L) {
    return effect_queries::ids(L, effect_queries::query(L, [](auto& game) {
        return effect_queries::instanceIds(game.GetModifierSystem().GetAllModifiers());
    }), 0);
}

// Linux XP2 RVA 0x2cb8010, 0x2cbaba0
int32_t IGameEffects::lGetModifierDefinition(lua_State* L) {
    const auto definition = effect_queries::modifier(L, [](const auto& value) {
        return value ? value->GetDefinition() : nullptr;
    });
    if (!definition) return 0;
    const auto& def = *definition;
    effect_queries::definition(L, def, 7);
    if (!def.GetOwnerRequirementSetId().empty()) {
        lua_pushstring(L, def.GetOwnerRequirementSetId().c_str());
        lua_setfield(L, -2, "OwnerRequirementSetId");
    }
    if (!def.GetSubjectRequirementSetId().empty()) {
        lua_pushstring(L, def.GetSubjectRequirementSetId().c_str());
        lua_setfield(L, -2, "SubjectRequirementSetId");
    }
    lua_pushboolean(L, def.IsPermanent());
    lua_setfield(L, -2, "IsPermanent");
    lua_pushboolean(L, def.IsRunOnce());
    lua_setfield(L, -2, "IsRunOnce");
    effect_queries::arguments(L, def.GetArguments());
    return 1;
}

// Linux XP2 RVA 0x2cb8420, 0x2cbac50
int32_t IGameEffects::lGetModifierActive(lua_State* L) {
    lua_pushboolean(L, effect_queries::modifier(L, [](const auto& value) {
        return value && value->IsActivated();
    }));
    return 1;
}

// Linux XP2 RVA 0x2cb8480, 0x2cbacb0
int32_t IGameEffects::lGetModifierArgumentString(lua_State* L) {
    const int id = effect_queries::instanceId(L, "2 - modifier_instance, argument", 2);
    const char* name = luaL_checklstring(L, 2, nullptr);
    return effect_queries::stringResult(L, effect_queries::query(L, [&](auto& game) -> std::string {
        auto mod = game.GetModifierSystem().GetModifier(id);
        if (!mod || !mod->GetDefinition()) return {};
        GameEffects::ArgumentProcessor processor(mod->GetDefinition()->GetArguments(), mod->GetOwner());
        return processor.GetStringValue(name, "");
    }));
}

// Linux XP2 RVA 0x2cb8580, 0x2cbae10
int32_t IGameEffects::lGetModifierOwner(lua_State* L) {
    const int id = effect_queries::modifier(L, [](const auto& instance) {
        const auto value = instance ? instance->GetOwner() : nullptr;
        return value ? value->GetInstanceId() : 0;
    });
    return id ? effect_queries::integer(L, id) : 0;
}

// Linux XP2 RVA 0x2cb85f0, 0x2cbaec0
int32_t IGameEffects::lGetModifierOwnerRequirementSet(lua_State* L) {
    const int id = effect_queries::modifier(L, [](const auto& instance) {
        const auto value = instance ? instance->GetOwnerRequirementSet() : nullptr;
        return value ? value->GetInstanceId() : 0;
    });
    return id ? effect_queries::integer(L, id) : 0;
}

// Linux XP2 RVA 0x2cb8660, 0x2cbaf70
int32_t IGameEffects::lGetModifierReferenceCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::modifier(L, [](const auto& value) {
        return static_cast<int>(value.use_count());
    }));
}

// Linux XP2 RVA 0x2cb86d0, 0x2cbafd0
int32_t IGameEffects::lGetModifierSubjectCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::modifier(L, [](const auto& value) {
        return value ? static_cast<int>(value->GetSubjects().size()) : 0;
    }));
}

// Linux XP2 RVA 0x2cb8740, 0x2cbb060
int32_t IGameEffects::lGetModifierSubjects(lua_State* L) {
    return effect_queries::ids(L, effect_queries::modifier(L, [](const auto& value) {
        return value ? effect_queries::instanceIds(value->GetSubjects()) : std::vector<int>{};
    }));
}

// Linux XP2 RVA 0x2cb8840, 0x2cbb170
int32_t IGameEffects::lGetModifierTrackedObjectCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::modifier(L, [](const auto& value) {
        return value ? static_cast<int>(value->GetTrackedObjects().size()) : 0;
    }));
}

// Linux XP2 RVA 0x2cb88b0, 0x2cbb200
int32_t IGameEffects::lGetModifierTrackedObjects(lua_State* L) {
    return effect_queries::ids(L, effect_queries::modifier(L, [](const auto& value) {
        return value ? effect_queries::instanceIds(value->GetTrackedObjects()) : std::vector<int>{};
    }), 2);
}

// Linux XP2 RVA 0x2cb89b0, 0x2cbb310
int32_t IGameEffects::lGetModifierTrackedOjectRequirementSet(lua_State* L) {
    const int id = effect_queries::instanceId(L, "2 - modifier_instance, object_instance", 2);
    const int objectId = static_cast<int>(luaL_checkinteger(L, 2));
    const int result = effect_queries::query(L, [&](auto& game) {
        auto mod = game.GetModifierSystem().GetModifier(id);
        if (!mod) return 0;
        auto set = mod->GetTrackedObjectRequirementSet(GameEffects::GetModifierObject(game, objectId));
        return set ? set->GetInstanceId() : 0;
    });
    return result ? effect_queries::integer(L, result) : 0;
}

// XP2 pending 0x2cb8a60
int32_t IGameEffects::lGetModifierText(lua_State * L) {
    /* XP2 assembly
    0x2cb8a60: push   rbp
    0x2cb8a61: push   rbx
    0x2cb8a62: sub    rsp,0x88
    0x2cb8a69: mov    rbx,rdi
    0x2cb8a6c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8a71: or     eax,0x1
    0x2cb8a74: cmp    eax,0x3
    0x2cb8a77: je     2cb8a8a
    0x2cb8a79: lea    rsi,[rip+0x2c7170]        # 2f7fbf0 <typeinfo name for GameCore::Lua::IGameEffects+0x510>
    0x2cb8a80: xor    eax,eax
    0x2cb8a82: mov    rdi,rbx
    0x2cb8a85: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8a8a: mov    QWORD PTR [rsp+0x50],0x0
    0x2cb8a93: mov    DWORD PTR [rsp+0x2c],0x0
    0x2cb8a9b: mov    DWORD PTR [rsp+0x28],0x0
    0x2cb8aa3: mov    esi,0x1
    0x2cb8aa8: mov    rdi,rbx
    0x2cb8aab: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb8ab0: cmp    eax,0x4
    0x2cb8ab3: je     2cb8ade
    0x2cb8ab5: cmp    eax,0x3
    0x2cb8ab8: jne    2cb8af2
    0x2cb8aba: mov    esi,0x1
    0x2cb8abf: mov    rdi,rbx
    0x2cb8ac2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb8ac7: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb8acb: mov    esi,0x3
    0x2cb8ad0: mov    rdi,rbx
    0x2cb8ad3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb8ad8: mov    DWORD PTR [rsp+0x28],eax
    0x2cb8adc: jmp    2cb8b03
    0x2cb8ade: mov    esi,0x1
    0x2cb8ae3: mov    rdi,rbx
    0x2cb8ae6: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb8aeb: mov    QWORD PTR [rsp+0x50],rax
    0x2cb8af0: jmp    2cb8b03
    0x2cb8af2: lea    rsi,[rip+0x25471d]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb8af9: xor    eax,eax
    0x2cb8afb: mov    rdi,rbx
    0x2cb8afe: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8b03: mov    esi,0x2
    0x2cb8b08: xor    edx,edx
    0x2cb8b0a: mov    rdi,rbx
    0x2cb8b0d: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb8b12: mov    QWORD PTR [rsp+0x58],rax
    0x2cb8b17: xorps  xmm0,xmm0
    0x2cb8b1a: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cb8b1f: lea    rax,[rsp+0x50]
    0x2cb8b24: mov    QWORD PTR [rsp+0x60],rax
    0x2cb8b29: lea    rax,[rsp+0x58]
    0x2cb8b2e: mov    QWORD PTR [rsp+0x68],rax
    0x2cb8b33: lea    rax,[rsp+0x30]
    0x2cb8b38: mov    QWORD PTR [rsp+0x70],rax
    0x2cb8b3d: lea    rax,[rsp+0x2c]
    0x2cb8b42: mov    QWORD PTR [rsp+0x78],rax
    0x2cb8b47: mov    QWORD PTR [rsp+0x40],0x0
    0x2cb8b50: lea    rax,[rsp+0x28]
    0x2cb8b55: mov    QWORD PTR [rsp+0x80],rax
    0x2cb8b5d: mov    rax,QWORD PTR [rsp+0x80]
    0x2cb8b65: mov    QWORD PTR [rsp+0x20],rax
    0x2cb8b6a: movups xmm0,XMMWORD PTR [rsp+0x60]
    0x2cb8b6f: movups xmm1,XMMWORD PTR [rsp+0x70]
    0x2cb8b74: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cb8b79: movups XMMWORD PTR [rsp],xmm0
    0x2cb8b7d: call   2cba470 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierText(lua_State*)::$_13>(GameCore::Lua::IGameEffects::lGetModifierText(lua_State*)::$_13)>
    0x2cb8b82: mov    al,BYTE PTR [rsp+0x30]
    0x2cb8b86: test   al,0x1
    0x2cb8b88: je     2cb8b9f
    0x2cb8b8a: mov    rcx,QWORD PTR [rsp+0x38]
    0x2cb8b8f: test   rcx,rcx
    0x2cb8b92: je     2cb8bab
    0x2cb8b94: test   al,0x1
    0x2cb8b96: je     2cb8baf
    0x2cb8b98: mov    rsi,QWORD PTR [rsp+0x40]
    0x2cb8b9d: jmp    2cb8bb4
    0x2cb8b9f: mov    ecx,eax
    0x2cb8ba1: shr    cl,1
    0x2cb8ba3: movzx  ecx,cl
    0x2cb8ba6: test   rcx,rcx
    0x2cb8ba9: jne    2cb8b94
    0x2cb8bab: xor    ebp,ebp
    0x2cb8bad: jmp    2cb8bc1
    0x2cb8baf: lea    rsi,[rsp+0x31]
    0x2cb8bb4: mov    ebp,0x1
    0x2cb8bb9: mov    rdi,rbx
    0x2cb8bbc: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8bc1: lea    rdi,[rsp+0x30]
    0x2cb8bc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8bcb: mov    eax,ebp
    0x2cb8bcd: add    rsp,0x88
    0x2cb8bd4: pop    rbx
    0x2cb8bd5: pop    rbp
    0x2cb8bd6: ret
    0x2cb8bd7: mov    rbx,rax
    0x2cb8bda: lea    rdi,[rsp+0x30]
    0x2cb8bdf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8be4: mov    rdi,rbx
    0x2cb8be7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb8a60);
}

// Linux XP2 RVA 0x2cb8bf0, 0x2cbb6a0
int32_t IGameEffects::lGetModifierTextKey(lua_State* L) {
    return effect_queries::textKey(L, false);
}

// XP2 pending 0x2cb8d50
int32_t IGameEffects::lGetObjectName(lua_State * L) {
    /* XP2 assembly
    0x2cb8d50: push   rbp
    0x2cb8d51: push   rbx
    0x2cb8d52: sub    rsp,0x28
    0x2cb8d56: mov    rbx,rdi
    0x2cb8d59: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8d5e: cmp    eax,0x1
    0x2cb8d61: je     2cb8d74
    0x2cb8d63: lea    rsi,[rip+0x2c6f3b]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8d6a: xor    eax,eax
    0x2cb8d6c: mov    rdi,rbx
    0x2cb8d6f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8d74: mov    esi,0x1
    0x2cb8d79: mov    rdi,rbx
    0x2cb8d7c: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8d81: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8d85: xorps  xmm0,xmm0
    0x2cb8d88: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8d8d: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb8d96: lea    rdi,[rsp+0xc]
    0x2cb8d9b: lea    rsi,[rsp+0x10]
    0x2cb8da0: call   2cba4d0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectName(lua_State*)::$_15>(GameCore::Lua::IGameEffects::lGetObjectName(lua_State*)::$_15)>
    0x2cb8da5: mov    al,BYTE PTR [rsp+0x10]
    0x2cb8da9: test   al,0x1
    0x2cb8dab: je     2cb8dc2
    0x2cb8dad: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb8db2: test   rcx,rcx
    0x2cb8db5: je     2cb8dce
    0x2cb8db7: test   al,0x1
    0x2cb8db9: je     2cb8dd2
    0x2cb8dbb: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb8dc0: jmp    2cb8dd7
    0x2cb8dc2: mov    ecx,eax
    0x2cb8dc4: shr    cl,1
    0x2cb8dc6: movzx  ecx,cl
    0x2cb8dc9: test   rcx,rcx
    0x2cb8dcc: jne    2cb8db7
    0x2cb8dce: xor    ebp,ebp
    0x2cb8dd0: jmp    2cb8de4
    0x2cb8dd2: lea    rsi,[rsp+0x11]
    0x2cb8dd7: mov    ebp,0x1
    0x2cb8ddc: mov    rdi,rbx
    0x2cb8ddf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8de4: lea    rdi,[rsp+0x10]
    0x2cb8de9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8dee: mov    eax,ebp
    0x2cb8df0: add    rsp,0x28
    0x2cb8df4: pop    rbx
    0x2cb8df5: pop    rbp
    0x2cb8df6: ret
    0x2cb8df7: mov    rbx,rax
    0x2cb8dfa: lea    rdi,[rsp+0x10]
    0x2cb8dff: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8e04: mov    rdi,rbx
    0x2cb8e07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb8d50);
}

// Linux XP2 RVA 0x2cb8e10, 0x2cbbab0
int32_t IGameEffects::lGetObjectReferenceCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::object(L, [](const auto& value) {
        return static_cast<int>(value.use_count());
    }));
}

// XP2 pending 0x2cb8e80
int32_t IGameEffects::lGetObjectString(lua_State * L) {
    /* XP2 assembly
    0x2cb8e80: push   rbp
    0x2cb8e81: push   rbx
    0x2cb8e82: sub    rsp,0x28
    0x2cb8e86: mov    rbx,rdi
    0x2cb8e89: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8e8e: cmp    eax,0x1
    0x2cb8e91: je     2cb8ea4
    0x2cb8e93: lea    rsi,[rip+0x2c6e0b]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8e9a: xor    eax,eax
    0x2cb8e9c: mov    rdi,rbx
    0x2cb8e9f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8ea4: mov    esi,0x1
    0x2cb8ea9: mov    rdi,rbx
    0x2cb8eac: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8eb1: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8eb5: xorps  xmm0,xmm0
    0x2cb8eb8: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8ebd: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb8ec6: lea    rdi,[rsp+0xc]
    0x2cb8ecb: lea    rsi,[rsp+0x10]
    0x2cb8ed0: call   2cba5d0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectString(lua_State*)::$_19>(GameCore::Lua::IGameEffects::lGetObjectString(lua_State*)::$_19)>
    0x2cb8ed5: mov    al,BYTE PTR [rsp+0x10]
    0x2cb8ed9: test   al,0x1
    0x2cb8edb: je     2cb8ef2
    0x2cb8edd: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb8ee2: test   rcx,rcx
    0x2cb8ee5: je     2cb8efe
    0x2cb8ee7: test   al,0x1
    0x2cb8ee9: je     2cb8f02
    0x2cb8eeb: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb8ef0: jmp    2cb8f07
    0x2cb8ef2: mov    ecx,eax
    0x2cb8ef4: shr    cl,1
    0x2cb8ef6: movzx  ecx,cl
    0x2cb8ef9: test   rcx,rcx
    0x2cb8efc: jne    2cb8ee7
    0x2cb8efe: xor    ebp,ebp
    0x2cb8f00: jmp    2cb8f14
    0x2cb8f02: lea    rsi,[rsp+0x11]
    0x2cb8f07: mov    ebp,0x1
    0x2cb8f0c: mov    rdi,rbx
    0x2cb8f0f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8f14: lea    rdi,[rsp+0x10]
    0x2cb8f19: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8f1e: mov    eax,ebp
    0x2cb8f20: add    rsp,0x28
    0x2cb8f24: pop    rbx
    0x2cb8f25: pop    rbp
    0x2cb8f26: ret
    0x2cb8f27: mov    rbx,rax
    0x2cb8f2a: lea    rdi,[rsp+0x10]
    0x2cb8f2f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8f34: mov    rdi,rbx
    0x2cb8f37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb8e80);
}

// XP2 pending 0x2cb8f40
int32_t IGameEffects::lGetObjectType(lua_State * L) {
    /* XP2 assembly
    0x2cb8f40: push   rbp
    0x2cb8f41: push   rbx
    0x2cb8f42: sub    rsp,0x28
    0x2cb8f46: mov    rbx,rdi
    0x2cb8f49: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8f4e: cmp    eax,0x1
    0x2cb8f51: je     2cb8f64
    0x2cb8f53: lea    rsi,[rip+0x2c6d4b]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8f5a: xor    eax,eax
    0x2cb8f5c: mov    rdi,rbx
    0x2cb8f5f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8f64: mov    esi,0x1
    0x2cb8f69: mov    rdi,rbx
    0x2cb8f6c: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8f71: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8f75: xorps  xmm0,xmm0
    0x2cb8f78: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8f7d: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb8f86: lea    rdi,[rsp+0xc]
    0x2cb8f8b: lea    rsi,[rsp+0x10]
    0x2cb8f90: call   2cba550 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectType(lua_State*)::$_17>(GameCore::Lua::IGameEffects::lGetObjectType(lua_State*)::$_17)>
    0x2cb8f95: mov    al,BYTE PTR [rsp+0x10]
    0x2cb8f99: test   al,0x1
    0x2cb8f9b: je     2cb8fb2
    0x2cb8f9d: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb8fa2: test   rcx,rcx
    0x2cb8fa5: je     2cb8fbe
    0x2cb8fa7: test   al,0x1
    0x2cb8fa9: je     2cb8fc2
    0x2cb8fab: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb8fb0: jmp    2cb8fc7
    0x2cb8fb2: mov    ecx,eax
    0x2cb8fb4: shr    cl,1
    0x2cb8fb6: movzx  ecx,cl
    0x2cb8fb9: test   rcx,rcx
    0x2cb8fbc: jne    2cb8fa7
    0x2cb8fbe: xor    ebp,ebp
    0x2cb8fc0: jmp    2cb8fd4
    0x2cb8fc2: lea    rsi,[rsp+0x11]
    0x2cb8fc7: mov    ebp,0x1
    0x2cb8fcc: mov    rdi,rbx
    0x2cb8fcf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8fd4: lea    rdi,[rsp+0x10]
    0x2cb8fd9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8fde: mov    eax,ebp
    0x2cb8fe0: add    rsp,0x28
    0x2cb8fe4: pop    rbx
    0x2cb8fe5: pop    rbp
    0x2cb8fe6: ret
    0x2cb8fe7: mov    rbx,rax
    0x2cb8fea: lea    rdi,[rsp+0x10]
    0x2cb8fef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8ff4: mov    rdi,rbx
    0x2cb8ff7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb8f40);
}

// Linux XP2 RVA 0x2cb9000, 0x2cbbbe0
int32_t IGameEffects::lGetObjectsPlayerId(lua_State* L) {
    const auto id = effect_queries::object(L, [](const auto& object) {
        auto* player = dynamic_cast<Simulation::Modifiers::Events::PlayerInterface*>(object.get());
        return player ? std::optional<int>(int(player->GetPlayerId())) : std::nullopt;
    });
    return !id || *id == -1 ? 0 : effect_queries::integer(L, *id);
}

// Linux XP2 RVA 0x2cb9070, 0x2cbbd30
int32_t IGameEffects::lGetRequirementCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::query(L, [](auto& game) {
        return static_cast<int>(game.GetRequirementSystem().GetAllRequirements().size());
    }));
}

// Linux XP2 RVA 0x2cb90b0, 0x2cbbd80
int32_t IGameEffects::lGetRequirements(lua_State* L) {
    return effect_queries::ids(L, effect_queries::query(L, [](auto& game) {
        return effect_queries::instanceIds(game.GetRequirementSystem().GetAllRequirements());
    }));
}

// Linux XP2 RVA 0x2cb9170, 0x2cbbe60
int32_t IGameEffects::lGetRequirementDefinition(lua_State* L) {
    const auto definition = effect_queries::requirement(L, [](const auto& value) {
        return value ? value->GetDefinition() : nullptr;
    });
    if (!definition) return 0;
    const auto& def = *definition;
    effect_queries::definition(L, def, 5);
    lua_pushboolean(L, def.IsInverse());
    lua_setfield(L, -2, "IsInverse");
    lua_pushinteger(L, def.IsTriggered());
    lua_setfield(L, -2, "Triggered");
    lua_pushinteger(L, def.GetLikeliness());
    lua_setfield(L, -2, "Likeliness");
    effect_queries::arguments(L, def.GetArguments());
    return 1;
}

// Linux XP2 RVA 0x2cb9480, 0x2cbbf10
int32_t IGameEffects::lGetRequirementContext(lua_State* L) {
    const int id = effect_queries::requirement(L, [](const auto& instance) {
        const auto value = instance ? instance->GetContext() : nullptr;
        return value ? value->GetInstanceId() : 0;
    });
    return effect_queries::integer(L, id);
}

// Linux XP2 RVA 0x2cb94f0, 0x2cbbfc0
int32_t IGameEffects::lGetRequirementReferenceCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::requirement(L, [](const auto& value) {
        return static_cast<int>(value.use_count());
    }));
}

// Linux XP2 RVA 0x2cb9560, 0x2cbc020
int32_t IGameEffects::lGetRequirementSubject(lua_State* L) {
    const int id = effect_queries::requirement(L, [](const auto& instance) {
        const auto value = instance ? instance->GetSubject() : nullptr;
        return value ? value->GetInstanceId() : 0;
    });
    return effect_queries::integer(L, id);
}

// Linux XP2 RVA 0x2cb95d0, 0x2cbc0d0
int32_t IGameEffects::lGetRequirementState(lua_State* L) {
    const auto state = effect_queries::requirement(L, [](const auto& value) {
        return value ? std::optional<int>(value->GetState()) : std::nullopt;
    });
    return state ? effect_queries::state(L, *state) : 0;
}

// Linux XP2 RVA 0x2cb9690, 0x2cbc1a0
int32_t IGameEffects::lGetRequirementInnerRequirements(lua_State* L) {
    return effect_queries::ids(L, effect_queries::requirement(L, [](const auto& value) {
        return value ? effect_queries::instanceIds(value->GetInnerRequirements()) : std::vector<int>{};
    }));
}

// Linux XP2 RVA 0x2cb9790, 0x2cbc2c0
int32_t IGameEffects::lGetRequirementInnerRequirementSets(lua_State* L) {
    return effect_queries::ids(L, effect_queries::requirement(L, [](const auto& leaf) {
        std::vector<int> ids;
        if (leaf) {
            for (const auto& inner : leaf->GetInnerRequirementSets()) {
                if (auto set = std::dynamic_pointer_cast<GameEffects::RequirementSets::SimpleRequirementSet>(inner))
                    ids.push_back(set->GetInstanceId());
            }
        }
        return ids;
    }));
}

// XP2 pending 0x2cb9890
int32_t IGameEffects::lGetRequirementText(lua_State * L) {
    /* XP2 assembly
    0x2cb9890: push   rbp
    0x2cb9891: push   rbx
    0x2cb9892: sub    rsp,0x78
    0x2cb9896: mov    rbx,rdi
    0x2cb9899: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb989e: or     eax,0x1
    0x2cb98a1: cmp    eax,0x3
    0x2cb98a4: je     2cb98b7
    0x2cb98a6: lea    rsi,[rip+0x2c6484]        # 2f7fd31 <typeinfo name for GameCore::Lua::IGameEffects+0x651>
    0x2cb98ad: xor    eax,eax
    0x2cb98af: mov    rdi,rbx
    0x2cb98b2: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb98b7: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x2cb98bf: mov    QWORD PTR [rsp+0x48],0x0
    0x2cb98c8: mov    esi,0x1
    0x2cb98cd: mov    rdi,rbx
    0x2cb98d0: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb98d5: cmp    eax,0x4
    0x2cb98d8: je     2cb98f2
    0x2cb98da: cmp    eax,0x3
    0x2cb98dd: jne    2cb9906
    0x2cb98df: mov    esi,0x1
    0x2cb98e4: mov    rdi,rbx
    0x2cb98e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb98ec: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb98f0: jmp    2cb9917
    0x2cb98f2: mov    esi,0x1
    0x2cb98f7: mov    rdi,rbx
    0x2cb98fa: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb98ff: mov    QWORD PTR [rsp+0x48],rax
    0x2cb9904: jmp    2cb9917
    0x2cb9906: lea    rsi,[rip+0x253909]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb990d: xor    eax,eax
    0x2cb990f: mov    rdi,rbx
    0x2cb9912: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9917: mov    esi,0x2
    0x2cb991c: xor    edx,edx
    0x2cb991e: mov    rdi,rbx
    0x2cb9921: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb9926: mov    QWORD PTR [rsp+0x50],rax
    0x2cb992b: xorps  xmm0,xmm0
    0x2cb992e: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cb9933: lea    rax,[rsp+0x48]
    0x2cb9938: mov    QWORD PTR [rsp+0x58],rax
    0x2cb993d: lea    rax,[rsp+0x50]
    0x2cb9942: mov    QWORD PTR [rsp+0x60],rax
    0x2cb9947: lea    rax,[rsp+0x30]
    0x2cb994c: mov    QWORD PTR [rsp+0x68],rax
    0x2cb9951: mov    QWORD PTR [rsp+0x40],0x0
    0x2cb995a: lea    rax,[rsp+0x2c]
    0x2cb995f: mov    QWORD PTR [rsp+0x70],rax
    0x2cb9964: movups xmm0,XMMWORD PTR [rsp+0x58]
    0x2cb9969: movups xmm1,XMMWORD PTR [rsp+0x68]
    0x2cb996e: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cb9973: movups XMMWORD PTR [rsp],xmm0
    0x2cb9977: call   2cba830 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementText(lua_State*)::$_29>(GameCore::Lua::IGameEffects::lGetRequirementText(lua_State*)::$_29)>
    0x2cb997c: mov    al,BYTE PTR [rsp+0x30]
    0x2cb9980: test   al,0x1
    0x2cb9982: je     2cb9999
    0x2cb9984: mov    rcx,QWORD PTR [rsp+0x38]
    0x2cb9989: test   rcx,rcx
    0x2cb998c: je     2cb99a5
    0x2cb998e: test   al,0x1
    0x2cb9990: je     2cb99a9
    0x2cb9992: mov    rsi,QWORD PTR [rsp+0x40]
    0x2cb9997: jmp    2cb99ae
    0x2cb9999: mov    ecx,eax
    0x2cb999b: shr    cl,1
    0x2cb999d: movzx  ecx,cl
    0x2cb99a0: test   rcx,rcx
    0x2cb99a3: jne    2cb998e
    0x2cb99a5: xor    ebp,ebp
    0x2cb99a7: jmp    2cb99bb
    0x2cb99a9: lea    rsi,[rsp+0x31]
    0x2cb99ae: mov    ebp,0x1
    0x2cb99b3: mov    rdi,rbx
    0x2cb99b6: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb99bb: lea    rdi,[rsp+0x30]
    0x2cb99c0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb99c5: mov    eax,ebp
    0x2cb99c7: add    rsp,0x78
    0x2cb99cb: pop    rbx
    0x2cb99cc: pop    rbp
    0x2cb99cd: ret
    0x2cb99ce: mov    rbx,rax
    0x2cb99d1: lea    rdi,[rsp+0x30]
    0x2cb99d6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb99db: mov    rdi,rbx
    0x2cb99de: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cb9890);
}

// Linux XP2 RVA 0x2cb99f0, 0x2cbc600
int32_t IGameEffects::lGetRequirementTextKey(lua_State* L) {
    return effect_queries::textKey(L, true);
}

// Linux XP2 RVA 0x2cb9b50, 0x2cbc930
int32_t IGameEffects::lGetRequirementSetCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::query(L, [](auto& game) {
        return static_cast<int>(game.GetRequirementSystem().GetAllRequirementSets().size());
    }));
}

// Linux XP2 RVA 0x2cb9b90, 0x2cbc980
int32_t IGameEffects::lGetRequirementSets(lua_State* L) {
    return effect_queries::ids(L, effect_queries::query(L, [](auto& game) {
        return effect_queries::instanceIds(game.GetRequirementSystem().GetAllRequirementSets());
    }));
}

// Linux XP2 RVA 0x2cb9c50, 0x2cbca60
int32_t IGameEffects::lGetRequirementSetDefinition(lua_State* L) {
    const auto definition = effect_queries::requirementSet(L, [](const auto& value) {
        return value ? value->GetDefinition() : nullptr;
    });
    if (!definition) return 0;
    const auto& def = *definition;
    effect_queries::definition(L, def, 3);
    const auto& members = def.GetRequirements();
    lua_createtable(L, static_cast<int>(members.size()), 0);
    int index = 1;
    for (const auto& member : members) {
        lua_pushstring(L, member.c_str());
        lua_rawseti(L, -2, index++);
    }
    lua_setfield(L, -2, "Requirements");
    return 1;
}

// Linux XP2 RVA 0x2cb9e60, 0x2cbcb10
int32_t IGameEffects::lGetRequirementSetContext(lua_State* L) {
    const int id = effect_queries::requirementSet(L, [](const auto& instance) {
        const auto value = instance ? instance->GetContext() : nullptr;
        return value ? value->GetInstanceId() : 0;
    });
    return effect_queries::integer(L, id);
}

// Linux XP2 RVA 0x2cb9ed0, 0x2cbcbc0
int32_t IGameEffects::lGetRequirementSetReferenceCount(lua_State* L) {
    return effect_queries::integer(L, effect_queries::requirementSet(L, [](const auto& value) {
        return static_cast<int>(value.use_count());
    }));
}

// Linux XP2 RVA 0x2cb9f40, 0x2cbcc20
int32_t IGameEffects::lGetRequirementSetSubject(lua_State* L) {
    const int id = effect_queries::requirementSet(L, [](const auto& instance) {
        const auto value = instance ? instance->GetSubject() : nullptr;
        return value ? value->GetInstanceId() : 0;
    });
    return effect_queries::integer(L, id);
}

// Linux XP2 RVA 0x2cb9fb0, 0x2cbccd0
int32_t IGameEffects::lGetRequirementSetState(lua_State* L) {
    const auto state = effect_queries::requirementSet(L, [](const auto& value) {
        return value ? std::optional<int>(value->GetState()) : std::nullopt;
    });
    return state ? effect_queries::state(L, *state) : 0;
}

// Linux XP2 RVA 0x2cba070, 0x2cbcda0
int32_t IGameEffects::lGetRequirementSetInnerRequirements(lua_State* L) {
    return effect_queries::ids(L, effect_queries::requirementSet(L, [](const auto& value) {
        return value ? effect_queries::instanceIds(value->GetRequirements()) : std::vector<int>{};
    }));
}

// Linux XP2 RVA 0x2cbcea0
IGameEffects::IGameEffects() = default;

// Linux XP2 RVA 0x2cbcfb0
const char* IGameEffects::GetInstanceName() { return "GameEffects"; }

} // namespace GameCore::Lua
