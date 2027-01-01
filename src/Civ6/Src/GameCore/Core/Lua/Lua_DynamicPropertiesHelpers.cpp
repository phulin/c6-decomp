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
    unsigned int hKey = 0;
    if (lua_isnumber(L, index)) {
        hKey = static_cast<unsigned int>(lua_tointeger(L, index));
    } else if (lua_isstring(L, index)) {
        const char* pszString = lua_tostring(L, index);
        if (pszString[0] != 0)
            hKey = properties.EditManager()->RegisterKey(pszString);
        else
            return PropertyResult::MissingKey;
    }

    if (hKey == 0 || hKey == static_cast<unsigned int>(-1)) return PropertyResult::InvalidKey;
    if (outKey) *outKey = hKey;

    ++index;
    if (lua_type(L, index) <= 0)
        return properties.RemoveVariant(hKey) ? PropertyResult::Removed : PropertyResult::Success;

    Data::TypedVariant* pkVariant = properties.CreateVariant(
        hKey, Data::VariantValueType::dvt_None, Data::VariantModifierType::dvt_NoModifiers);
    Context::Globals::GetScriptSystem()->ToVariantValue(L, pkVariant, properties.EditManager(), index);
    return PropertyResult::Updated;
}

} // namespace GameCore::Lua::Utility
