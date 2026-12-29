#include "Civ6/Src/GameCore/Interfaces/GameCore_Configuration_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Values.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

static const char* const configurationManagerSource = "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Manager.cpp";

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5da80
void Manager::Uninitialize() {
    ClearValueHandlers();
    m_kChangedObjects.Clear();
}

// Linux XP2 RVA 0x2d5d9a0
void Manager::ClearValueHandlers() {
    for (auto it = m_kValueHandlers.begin(); it != m_kValueHandlers.end(); ++it)
        delete it->second;
    m_kValueHandlers.clear();
}

// Linux XP2 RVA 0x2d5d8c0
void Manager::Initialize() {
    ClearValueHandlers();
    RegisterValueHandler(0x6ced5ca0u, new (Platform::GetMemBlockType(), configurationManagerSource, 39, 51, 0) MapScriptHandler(&m_kChangedObjects));
    RegisterValueHandler(0xc45925deu, new (Platform::GetMemBlockType(), configurationManagerSource, 40, 51, 0) RulesetHandler(&m_kChangedObjects));
}

// Linux XP2 RVA 0x2d5da00
void Manager::RegisterValueHandler(uint uiType, ConfigurationValueHandler* pkHandler) {
    const auto it = m_kValueHandlers.find(uiType);
    if (it != m_kValueHandlers.end()) {
        delete it->second;
        if (pkHandler) {
            it->second = pkHandler;
        } else {
            m_kValueHandlers.erase(it);
            return;
        }
    }
    if (pkHandler) m_kValueHandlers[uiType] = pkHandler;
}

Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::Configuration {
Manager::~Manager() = default;
}

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5dc60
GameCore::WorldBuilder::Configuration::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetConfigurationManager();
}

// Linux XP2 RVA 0x2d5daa0
void Manager::SetMapValue(uint uiType, const char * pszName, ::Data::TypedVariant && kValue) {
    GameCore::WorldBuilder::ValueEntry valueEntry;
    valueEntry.SetName(pszName);
    valueEntry.SetValue(kValue);
    SetMapValue(uiType, std::move(valueEntry));
}

} // namespace GameCore::WorldBuilder::Configuration
