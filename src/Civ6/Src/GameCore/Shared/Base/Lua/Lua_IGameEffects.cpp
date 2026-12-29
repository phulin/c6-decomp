#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameEffects.h"
#include "Reconstruction/src/ExecuteGameCore.inl"
#include <algorithm>
#include <iterator>
#include <vector>
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/GameCore/Lua/PushLiteral.inl"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_SimpleRequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IPlayerInterface.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb7bb0
void IGameEffects::RegisterMembers(lua_State * L) {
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

// Linux XP2 RVA 0x2cb7b30
void IGameEffects::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IGameEffects.cpp"),
            45, 51, 0) IGameEffects());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb7f10
int32_t IGameEffects::lGetModifierCount(lua_State* L) {
    int count = 0;
    // Linux XP2 RVA 0x2cbaa70
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0))
            count = static_cast<int>(game->GetModifierSystem().GetAllModifiers().size());
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb7f50
int32_t IGameEffects::lGetModifiers(lua_State* L) {
    std::vector<int> modifiers;
    // Linux XP2 RVA 0x2cbaac0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto all = game->GetModifierSystem().GetAllModifiers();
            modifiers.reserve(all.size());
            std::transform(all.begin(), all.end(), std::back_inserter(modifiers),
                // Linux XP2 RVA 0x2cbab90
                [](const GameEffects::ModifierReference& value) {
                    return value->GetInstanceId();
                });
        }
    });
    lua_createtable(L, static_cast<int>(modifiers.size()), 0);
    const int top = lua_gettop(L);
    int index = 1;
    for (const auto& modifier : modifiers) {
        lua_pushinteger(L, modifier);
        lua_rawseti(L, top, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cb8010
int32_t IGameEffects::lGetModifierDefinition(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    GameEffects::ModifierDefinitionReference definition;
    // Linux XP2 RVA 0x2cbaba0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) definition = modifier->GetDefinition();
        }
    });
    if (definition) {
        lua_createtable(L, 0, 7);
        const int top = lua_gettop(L);
        PushLiteralKey(L, "Id", 2, 0xbd6852ec);
        lua_pushstring(L, definition->GetId().c_str());
        lua_rawset(L, top);
        PushLiteralKey(L, "Type", 4, 0xb8e79bb7);
        lua_pushinteger(L, static_cast<int32_t>(definition->GetTypeId()));
        lua_rawset(L, top);
        PushLiteralKey(L, "OwnerRequirementSetId", 21, 0x4e6b76e7);
        const auto ownerRequirementSetId = definition->GetOwnerRequirementSetId();
        if (!ownerRequirementSetId.empty()) {
            lua_pushstring(L, ownerRequirementSetId.c_str());
        } else {
            lua_pushnil(L);
        }
        lua_rawset(L, top);
        PushLiteralKey(L, "SubjectRequirementSetId", 23, 0x3567c54a);
        const auto subjectRequirementSetId = definition->GetSubjectRequirementSetId();
        if (!subjectRequirementSetId.empty()) {
            lua_pushstring(L, subjectRequirementSetId.c_str());
        } else {
            lua_pushnil(L);
        }
        lua_rawset(L, top);
        PushLiteralKey(L, "IsPermanent", 11, 0xc0016d0e);
        lua_pushboolean(L, definition->IsPermanent());
        lua_rawset(L, top);
        PushLiteralKey(L, "IsRunOnce", 9, 0xd9e7ca50);
        lua_pushboolean(L, definition->IsRunOnce());
        lua_rawset(L, top);
        const auto& args = definition->GetArguments();
        PushLiteralKey(L, "Arguments", 9, 0x55753017);
        lua_createtable(L, 0, static_cast<int>(args.size()));
        const int argsTop = lua_gettop(L);
        for (const auto& arg : args) {
            lua_pushstring(L, arg.Name.c_str());
            lua_pushstring(L, arg.Value.c_str());
            lua_rawset(L, argsTop);
        }
        lua_rawset(L, top);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8420
int32_t IGameEffects::lGetModifierActive(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    bool active = false;
    // Linux XP2 RVA 0x2cbac50
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) active = modifier->IsActivated();
        }
    });
    lua_pushboolean(L, active);
    return 1;
}

// Linux XP2 RVA 0x2cb8480
int32_t IGameEffects::lGetModifierArgumentString(lua_State* L) {
    if (lua_gettop(L) != 2)
        luaL_error(L, "Invalid number of arguments.  Expected 2 - modifier_instance, argument_name");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    const char* name = luaL_checklstring(L, 2, nullptr);
    std::string value;
    // Linux XP2 RVA 0x2cbacb0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) {
                GameEffects::ArgumentProcessor processor(modifier->GetDefinition()->GetArguments(), modifier->GetOwner());
                value = processor.GetStringValue(name, "");
            }
        }
    });
    if (value.size() > 0) {
        lua_pushstring(L, value.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8580
int32_t IGameEffects::lGetModifierOwner(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int ownerId = 0;
    // Linux XP2 RVA 0x2cbae10
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) {
                const auto owner = modifier->GetOwner();
                if (owner) ownerId = owner->GetInstanceId();
            }
        }
    });
    if (ownerId) {
        lua_pushinteger(L, ownerId);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb85f0
int32_t IGameEffects::lGetModifierOwnerRequirementSet(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int requirementSetId = 0;
    // Linux XP2 RVA 0x2cbaec0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) {
                const auto requirementSet = modifier->GetOwnerRequirementSet();
                if (requirementSet) requirementSetId = requirementSet->GetInstanceId();
            }
        }
    });
    if (requirementSetId) {
        lua_pushinteger(L, requirementSetId);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8660
int32_t IGameEffects::lGetModifierReferenceCount(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int count = 0;
    // Linux XP2 RVA 0x2cbaf70
    ::ExecuteGameCore([&id, &count] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) count = static_cast<int>(modifier.use_count());
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb86d0
int32_t IGameEffects::lGetModifierSubjectCount(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int count = 0;
    // Linux XP2 RVA 0x2cbafd0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) count = static_cast<int>(modifier->GetSubjects().size());
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb8740
int32_t IGameEffects::lGetModifierSubjects(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::vector<int> subjects;
    // Linux XP2 RVA 0x2cbb060
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) {
                const auto values = modifier->GetSubjects();
                subjects.reserve(values.size());
                std::transform(values.begin(), values.end(), std::back_inserter(subjects),
                    // Linux XP2 RVA 0x2cbb160
                    [](const GameEffects::ModifierObjectReference& value) {
                        return value->GetInstanceId();
                    });
            }
        }
    });
    if (subjects.size() != 0) {
        lua_createtable(L, static_cast<int>(subjects.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& subject : subjects) {
            lua_pushinteger(L, subject);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8840
int32_t IGameEffects::lGetModifierTrackedObjectCount(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int count = 0;
    // Linux XP2 RVA 0x2cbb170
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) count = static_cast<int>(modifier->GetTrackedObjects().size());
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb88b0
int32_t IGameEffects::lGetModifierTrackedObjects(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected 1 - modifier_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::vector<int> objects;
    // Linux XP2 RVA 0x2cbb200
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) {
                const auto values = modifier->GetTrackedObjects();
                objects.reserve(values.size());
                std::transform(values.begin(), values.end(), std::back_inserter(objects),
                    // Linux XP2 RVA 0x2cbb300
                    [](const GameEffects::ModifierObjectReference& value) {
                        return value->GetInstanceId();
                    });
            }
        }
    });
    if (objects.size() > 1) {
        lua_createtable(L, static_cast<int>(objects.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& object : objects) {
            lua_pushinteger(L, object);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb89b0
int32_t IGameEffects::lGetModifierTrackedOjectRequirementSet(lua_State* L) {
    if (lua_gettop(L) != 2)
        luaL_error(L, "Invalid number of arguments.  Expected 2 - modifier_instance, object_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    const int objectId = static_cast<int>(luaL_checkinteger(L, 2));
    int requirementSetId = 0;
    // Linux XP2 RVA 0x2cbb310
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto modifier = game->GetModifierSystem().GetModifier(id);
            if (modifier) {
                const auto object = GameEffects::GetModifierObject(objectId);
                const auto set = modifier->GetTrackedObjectRequirementSet(object);
                if (set) requirementSetId = set->GetInstanceId();
            }
        }
    });
    if (requirementSetId) {
        lua_pushinteger(L, requirementSetId);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8a60
int32_t IGameEffects::lGetModifierText(lua_State* L) {
    if ((lua_gettop(L) | 1) != 3)
        luaL_error(L, "Invalid number of arguments.  Expected - modifier_instance or modifier_id, key, [object_instance]");
    const char* definitionId = nullptr;
    int id = 0;
    int objectId = 0;
    const int type = lua_type(L, 1);
    if (type == 3) {
        id = static_cast<int>(lua_tointeger(L, 1));
        objectId = static_cast<int>(lua_tointeger(L, 3));
    } else if (type == 4) {
        definitionId = lua_tostring(L, 1);
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    const char* key = luaL_checklstring(L, 2, nullptr);
    std::string value;
    // Linux XP2 RVA 0x2cbb3d0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            auto& provider = game->GetTextProvider();
            if (definitionId) {
                auto text = provider.GetText(definitionId, key);
                if (const char* utf8 = text.toUTF8()) value = utf8;
            } else {
                const auto modifier = game->GetModifierSystem().GetModifier(id);
                if (modifier) {
                    GameEffects::ModifierObjectReference subject;
                    if (objectId) subject = GameEffects::GetModifierObject(objectId);
                    auto text = provider.GetText(modifier, key, subject);
                    if (const char* utf8 = text.toUTF8()) value = utf8;
                }
            }
        }
    });
    if (value.size() <= 0) return 0;
    lua_pushstring(L, value.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cb8bf0
int32_t IGameEffects::lGetModifierTextKey(lua_State* L) {
    if ((lua_gettop(L) | 1) != 3)
        luaL_error(L, "Invalid number of arguments.  Expected - modifier_instance or modifier_id, context");
    int id = 0;
    const char* key = nullptr;
    const char* context = luaL_checklstring(L, 2, nullptr);
    std::string value;
    const int type = lua_type(L, 1);
    if (type == 3) {
        id = static_cast<int>(lua_tointeger(L, 1));
    } else if (type == 4) {
        key = lua_tostring(L, 1);
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    // Linux XP2 RVA 0x2cbb6a0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            auto& provider = game->GetTextProvider();
            if (key) {
                value = provider.GetTextKeyByContext(key, context);
            } else if (id) {
                const auto modifier = game->GetModifierSystem().GetModifier(id);
                if (modifier) {
                    const std::string definitionId = modifier->GetDefinition()->GetId();
                    value = provider.GetTextKeyByContext(definitionId, context);
                }
            }
        }
    });
    if (value.size() <= 0) return 0;
    lua_pushstring(L, value.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cb8d50
int32_t IGameEffects::lGetObjectName(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - object_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::string value;
    // Linux XP2 RVA 0x2cbb9d0
    ::ExecuteGameCore([&] {
        if (GetInstance(nullptr, 0)) {
            const auto object = GameEffects::GetModifierObject(id);
            if (object) value = object->GetName();
        }
    });
    if (value.size() > 0) {
        lua_pushstring(L, value.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8e10
int32_t IGameEffects::lGetObjectReferenceCount(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - object_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int count = 0;
    // Linux XP2 RVA 0x2cbbab0
    ::ExecuteGameCore([&id, &count] {
        if (GetInstance(nullptr, 0)) {
            const auto object = GameEffects::GetModifierObject(id);
            if (object) count = static_cast<int>(object.use_count());
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb8f40
int32_t IGameEffects::lGetObjectType(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - object_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::string value;
    // Linux XP2 RVA 0x2cbbb00
    ::ExecuteGameCore([&] {
        if (GetInstance(nullptr, 0)) {
            const auto object = GameEffects::GetModifierObject(id);
            if (object) value = object->GetTypeName();
        }
    });
    if (value.size() > 0) {
        lua_pushstring(L, value.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9000
int32_t IGameEffects::lGetObjectsPlayerId(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - object_instance");
    const int instanceId = static_cast<int>(luaL_checkinteger(L, 1));
    int playerId = -1;
    // Linux XP2 RVA 0x2cbbbe0
    ::ExecuteGameCore([&] {
        if (GetInstance(nullptr, 0)) {
            const auto object = GameEffects::GetModifierObject(instanceId);
            if (object) {
                if (const auto* player = object->TryQueryInterface<GameEffects::IPlayerInterface>())
                    playerId = static_cast<int>(player->GetPlayerId());
            }
        }
    });
    if (playerId != -1) {
        lua_pushinteger(L, playerId);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb8e80
int32_t IGameEffects::lGetObjectString(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - object_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::string value;
    // Linux XP2 RVA 0x2cbbc50
    ::ExecuteGameCore([&] {
        if (GetInstance(nullptr, 0)) {
            const auto object = GameEffects::GetModifierObject(id);
            if (object) value = object->ToString();
        }
    });
    if (value.size() > 0) {
        lua_pushstring(L, value.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9070
int32_t IGameEffects::lGetRequirementCount(lua_State* L) {
    int count = 0;
    // Linux XP2 RVA 0x2cbbd30
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0))
            count = static_cast<int>(game->GetRequirementSystem().GetAllRequirements().size());
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb90b0
int32_t IGameEffects::lGetRequirements(lua_State* L) {
    std::vector<int> requirements;
    // Linux XP2 RVA 0x2cbbd80
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto all = game->GetRequirementSystem().GetAllRequirements();
            requirements.reserve(all.size());
            std::transform(all.begin(), all.end(), std::back_inserter(requirements),
                // Linux XP2 RVA 0x2cbbe50
                [](const GameEffects::RequirementReference& value) {
                    return value->GetInstanceId();
                });
        }
    });
    if (requirements.size() != 0) {
        lua_createtable(L, static_cast<int>(requirements.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& requirement : requirements) {
            lua_pushinteger(L, requirement);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9170
int32_t IGameEffects::lGetRequirementDefinition(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    GameEffects::RequirementDefinitionReference definition;
    // Linux XP2 RVA 0x2cbbe60
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) definition = requirement->GetDefinition();
        }
    });
    if (definition) {
        lua_createtable(L, 0, 5);
        const int top = lua_gettop(L);
        PushLiteralKey(L, "Id", 2, 0xbd6852ec);
        lua_pushstring(L, definition->GetId().c_str());
        lua_rawset(L, top);
        PushLiteralKey(L, "Type", 4, 0xb8e79bb7);
        lua_pushinteger(L, static_cast<int32_t>(definition->GetTypeId()));
        lua_rawset(L, top);
        PushLiteralKey(L, "IsInverse", 9, 0x9476e1cd);
        lua_pushboolean(L, definition->IsInverse());
        lua_rawset(L, top);
        PushLiteralKey(L, "Triggered", 9, 0xf380df5b);
        lua_pushinteger(L, definition->IsTriggered());
        lua_rawset(L, top);
        PushLiteralKey(L, "Likeliness", 10, 0xee4ab304);
        lua_pushinteger(L, definition->GetLikeliness());
        lua_rawset(L, top);
        PushLiteralKey(L, "Arguments", 9, 0x55753017);
        const auto& args = definition->GetArguments();
        lua_createtable(L, 0, static_cast<int>(args.size()));
        const int argsTop = lua_gettop(L);
        for (const auto& arg : args) {
            lua_pushstring(L, arg.Name.c_str());
            lua_pushstring(L, arg.Value.c_str());
            lua_rawset(L, argsTop);
        }
        lua_rawset(L, top);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9480
int32_t IGameEffects::lGetRequirementContext(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int contextId = 0;
    // Linux XP2 RVA 0x2cbbf10
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) {
                const auto context = requirement->GetContext();
                if (context) contextId = context->GetInstanceId();
            }
        }
    });
    lua_pushinteger(L, contextId);
    return 1;
}

// Linux XP2 RVA 0x2cb94f0
int32_t IGameEffects::lGetRequirementReferenceCount(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int count = 0;
    // Linux XP2 RVA 0x2cbbfc0
    ::ExecuteGameCore([&id, &count] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) count = static_cast<int>(requirement.use_count());
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb9560
int32_t IGameEffects::lGetRequirementSubject(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int subjectId = 0;
    // Linux XP2 RVA 0x2cbc020
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) {
                const auto subject = requirement->GetSubject();
                if (subject) subjectId = subject->GetInstanceId();
            }
        }
    });
    lua_pushinteger(L, subjectId);
    return 1;
}

// Linux XP2 RVA 0x2cb95d0
int32_t IGameEffects::lGetRequirementState(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::string state;
    // Linux XP2 RVA 0x2cbc0d0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) {
                switch (requirement->GetState()) {
                    case GameEffects::RequirementState::Met: state = "Met"; break;
                    case GameEffects::RequirementState::NotMet: state = "NotMet"; break;
                    case GameEffects::RequirementState::AlwaysMet: state = "AlwaysMet"; break;
                    case GameEffects::RequirementState::NeverMet: state = "NeverMet"; break;
                    default: state = "Unknown"; break;
                }
            }
        }
    });
    if (state.size() > 0) {
        lua_pushstring(L, state.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9690
int32_t IGameEffects::lGetRequirementInnerRequirements(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::vector<int> requirements;
    // Linux XP2 RVA 0x2cbc1a0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) {
                const auto values = requirement->GetInnerRequirements();
                requirements.reserve(values.size());
                std::transform(values.begin(), values.end(), std::back_inserter(requirements),
                    // Linux XP2 RVA 0x2cbc2b0
                    [](const GameEffects::RequirementReference& value) {
                        return value->GetInstanceId();
                    });
            }
        }
    });
    if (requirements.size() != 0) {
        lua_createtable(L, static_cast<int>(requirements.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& requirement : requirements) {
            lua_pushinteger(L, requirement);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9790
int32_t IGameEffects::lGetRequirementInnerRequirementSets(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::vector<int> requirementSets;
    // Linux XP2 RVA 0x2cbc2c0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirement = game->GetRequirementSystem().GetRequirement(id);
            if (requirement) {
                const auto innerRequirementSets = requirement->GetInnerRequirementSets();
                requirementSets.reserve(innerRequirementSets.size());
                for (const auto& inner : innerRequirementSets) {
                    if (inner) requirementSets.emplace_back(inner->GetInstanceId());
                }
            }
        }
    });
    if (requirementSets.size() != 0) {
        lua_createtable(L, static_cast<int>(requirementSets.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& requirementSet : requirementSets) {
            lua_pushinteger(L, requirementSet);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9890
int32_t IGameEffects::lGetRequirementText(lua_State* L) {
    if ((lua_gettop(L) | 1) != 3)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance or requirment_id, key");
    int id = -1;
    const char* definitionId = nullptr;
    const int type = lua_type(L, 1);
    if (type == 3) {
        id = static_cast<int>(lua_tointeger(L, 1));
    } else if (type == 4) {
        definitionId = lua_tostring(L, 1);
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    const char* key = luaL_checklstring(L, 2, nullptr);
    std::string value;
    // Linux XP2 RVA 0x2cbc3d0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            auto& provider = game->GetTextProvider();
            if (definitionId) {
                auto text = provider.GetRequirementText(definitionId, key);
                if (const char* utf8 = text.toUTF8()) value = utf8;
            } else {
                const auto requirement = game->GetRequirementSystem().GetRequirement(id);
                if (requirement) {
                    auto text = provider.GetRequirementText(requirement, key);
                    if (const char* utf8 = text.toUTF8()) value = utf8;
                }
            }
        }
    });
    if (value.size() <= 0) return 0;
    lua_pushstring(L, value.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cb99f0
int32_t IGameEffects::lGetRequirementTextKey(lua_State* L) {
    if ((lua_gettop(L) | 1) != 3)
        luaL_error(L, "Invalid number of arguments.  Expected - requirement_instance or requirement_id, context");
    int id = -1;
    const char* key = nullptr;
    const char* context = luaL_checklstring(L, 2, nullptr);
    std::string value;
    const int type = lua_type(L, 1);
    if (type == 3) {
        id = static_cast<int>(lua_tointeger(L, 1));
    } else if (type == 4) {
        key = lua_tostring(L, 1);
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    // Linux XP2 RVA 0x2cbc600
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            auto& provider = game->GetTextProvider();
            if (key) {
                value = provider.GetTextKeyByContext(key, context);
            } else if (id != -1) {
                const auto requirement = game->GetRequirementSystem().GetRequirement(id);
                if (requirement) {
                    const std::string definitionId = requirement->GetDefinition()->GetId();
                    value = provider.GetRequirementTextKeyByContext(definitionId, context);
                }
            }
        }
    });
    if (value.size() <= 0) return 0;
    lua_pushstring(L, value.c_str());
    return 1;
}

// Linux XP2 RVA 0x2cb9b50
int32_t IGameEffects::lGetRequirementSetCount(lua_State* L) {
    int count = 0;
    // Linux XP2 RVA 0x2cbc930
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0))
            count = static_cast<int>(game->GetRequirementSystem().GetAllRequirementSets().size());
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb9b90
int32_t IGameEffects::lGetRequirementSets(lua_State* L) {
    std::vector<int> requirementSets;
    // Linux XP2 RVA 0x2cbc980
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto all = game->GetRequirementSystem().GetAllRequirementSets();
            requirementSets.reserve(all.size());
            std::transform(all.begin(), all.end(), std::back_inserter(requirementSets),
                // Linux XP2 RVA 0x2cbca50
                [](const GameEffects::RequirementSetReference& value) {
                    return value->GetInstanceId();
                });
        }
    });
    if (requirementSets.size() != 0) {
        lua_createtable(L, static_cast<int>(requirementSets.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& requirementSet : requirementSets) {
            lua_pushinteger(L, requirementSet);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9c50
int32_t IGameEffects::lGetRequirementSetDefinition(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirementset_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    GameEffects::RequirementSetDefinitionReference definition;
    // Linux XP2 RVA 0x2cbca60
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirementSet = game->GetRequirementSystem().GetRequirementSet(id);
            if (requirementSet) definition = requirementSet->GetDefinition();
        }
    });
    if (definition) {
        lua_createtable(L, 0, 3);
        const int top = lua_gettop(L);
        PushLiteralKey(L, "Id", 2, 0xbd6852ec);
        lua_pushstring(L, definition->GetId().c_str());
        lua_rawset(L, top);
        PushLiteralKey(L, "Type", 4, 0xb8e79bb7);
        lua_pushinteger(L, static_cast<int32_t>(definition->GetTypeId()));
        lua_rawset(L, top);
        const auto& members = definition->GetRequirements();
        PushLiteralKey(L, "Requirements", 12, 0xd862f97f);
        lua_createtable(L, static_cast<int>(members.size()), 0);
        int index = 1;
        for (const auto& member : members) {
            lua_pushstring(L, member.c_str());
            lua_rawseti(L, lua_gettop(L), index++);
        }
        lua_rawset(L, top);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb9e60
int32_t IGameEffects::lGetRequirementSetContext(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirementset_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int contextId = 0;
    // Linux XP2 RVA 0x2cbcb10
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirementSet = game->GetRequirementSystem().GetRequirementSet(id);
            if (requirementSet) {
                const auto context = requirementSet->GetContext();
                if (context) contextId = context->GetInstanceId();
            }
        }
    });
    lua_pushinteger(L, contextId);
    return 1;
}

// Linux XP2 RVA 0x2cb9ed0
int32_t IGameEffects::lGetRequirementSetReferenceCount(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirementset_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int count = 0;
    // Linux XP2 RVA 0x2cbcbc0
    ::ExecuteGameCore([&id, &count] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirementSet = game->GetRequirementSystem().GetRequirementSet(id);
            if (requirementSet) count = static_cast<int>(requirementSet.use_count());
        }
    });
    lua_pushinteger(L, count);
    return 1;
}

// Linux XP2 RVA 0x2cb9f40
int32_t IGameEffects::lGetRequirementSetSubject(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirementset_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    int subjectId = 0;
    // Linux XP2 RVA 0x2cbcc20
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirementSet = game->GetRequirementSystem().GetRequirementSet(id);
            if (requirementSet) {
                const auto subject = requirementSet->GetSubject();
                if (subject) subjectId = subject->GetInstanceId();
            }
        }
    });
    lua_pushinteger(L, subjectId);
    return 1;
}

// Linux XP2 RVA 0x2cb9fb0
int32_t IGameEffects::lGetRequirementSetState(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirementset_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::string state;
    // Linux XP2 RVA 0x2cbccd0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirementSet = game->GetRequirementSystem().GetRequirementSet(id);
            if (requirementSet) {
                switch (requirementSet->GetState()) {
                    case GameEffects::RequirementState::Met: state = "Met"; break;
                    case GameEffects::RequirementState::NotMet: state = "NotMet"; break;
                    case GameEffects::RequirementState::AlwaysMet: state = "AlwaysMet"; break;
                    case GameEffects::RequirementState::NeverMet: state = "NeverMet"; break;
                    default: state = "Unknown"; break;
                }
            }
        }
    });
    if (state.size() > 0) {
        lua_pushstring(L, state.c_str());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cba070
int32_t IGameEffects::lGetRequirementSetInnerRequirements(lua_State* L) {
    if (lua_gettop(L) != 1)
        luaL_error(L, "Invalid number of arguments.  Expected - requirementset_instance");
    const int id = static_cast<int>(luaL_checkinteger(L, 1));
    std::vector<int> requirements;
    // Linux XP2 RVA 0x2cbcda0
    ::ExecuteGameCore([&] {
        if (auto* game = GetInstance(nullptr, 0)) {
            const auto requirementSet = game->GetRequirementSystem().GetRequirementSet(id);
            if (requirementSet) {
                const auto& values = requirementSet->GetRequirements();
                requirements.reserve(values.size());
                std::transform(values.begin(), values.end(), std::back_inserter(requirements),
                    // Linux XP2 RVA 0x2cbce90
                    [](const GameEffects::RequirementReference& value) {
                        return value->GetInstanceId();
                    });
            }
        }
    });
    if (requirements.size() != 0) {
        lua_createtable(L, static_cast<int>(requirements.size()), 0);
        const int top = lua_gettop(L);
        int index = 1;
        for (const auto& requirement : requirements) {
            lua_pushinteger(L, requirement);
            lua_rawseti(L, top, index++);
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb7ba0
GameEffects::Instance* IGameEffects::GetInstance(lua_State* L, int) {
    return Context::Globals::GetGame()->GetGameEffects();
}

} // namespace GameCore::Lua
