#include "Civ6/Src/GameCore/Interfaces/GameCore_Configuration_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Values.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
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

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::WorldBuilder::Configuration {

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

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::WorldBuilder::Configuration {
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

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5daa0
void Manager::SetMapValue(uint uiType, const char * pszName, ::Data::TypedVariant && kValue) {
    GameCore::WorldBuilder::ValueEntry valueEntry;
    valueEntry.SetName(pszName);
    valueEntry.SetValue(kValue);
    SetMapValue(uiType, std::move(valueEntry));
}

} // namespace GameCore::WorldBuilder::Configuration
