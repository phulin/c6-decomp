#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2c9b170
int GetProperty(lua_State* L, int index, const PropertyMap& properties) {
    unsigned int hKey = 0;
    if (lua_isnumber(L, index)) {
        hKey = static_cast<unsigned int>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        const char * pszString = lua_tostring(L, index);
        if (*pszString == '\0') {
            return 0;
        }
        hKey = properties.GetManager()->CreateKey(pszString);
    }
    const Data::TypedVariant * pkVariant = properties.FindVariant(hKey);
    if (pkVariant) {
        const Data::TypedVariant & kVariant = *pkVariant;
        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, kVariant);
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
