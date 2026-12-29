#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2c9b170
int GetProperty(lua_State* L, int index, const PropertyMap& properties) {
    unsigned int key = 0;
    if (lua_isnumber(L, index)) {
        key = static_cast<unsigned int>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        const char* name = lua_tostring(L, index);
        if (!*name) return 0;
        key = properties.GetManager()->CreateKey(name);
    }

    const Data::TypedVariant* value = properties.FindVariant(key);
    if (value) {
        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2c9b200
PropertyResult SetProperty(lua_State* L, int index, PropertyMap& properties, unsigned int* outKey) {
    unsigned int key;
    if (lua_isnumber(L, index)) {
        key = static_cast<unsigned int>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        if (!*lua_tostring(L, index)) return PropertyResult::MissingKey;
        key = properties.EditManager()->RegisterKey(lua_tostring(L, index));
    } else {
        return PropertyResult::InvalidKey;
    }

    if (key + 1 <= 1) return PropertyResult::InvalidKey;
    if (outKey) *outKey = key;
    if (lua_type(L, index + 1) <= 0)
        return properties.RemoveVariant(key) ? PropertyResult::Removed : PropertyResult::Success;

    Data::TypedVariant* value = properties.CreateVariant(
        key, Data::VariantValueType::dvt_None, Data::VariantModifierType::dvt_NoModifiers);
    auto* scriptSystem = Context::Globals::GetScriptSystem();
    scriptSystem->ToVariantValue(L, value, properties.EditManager(), index + 1);
    return PropertyResult::Updated;
}

} // namespace GameCore::Lua::Utility
