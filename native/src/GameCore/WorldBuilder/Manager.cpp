#include "GameCore/WorldBuilder/Manager.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "Types/guid_t.hpp"

// Linux XP2 RVA 0x2d5e200
bool GameCore::WorldBuilder::Manager::IsMod() const {
    return m_bIsMod;
}

// Linux XP2 RVA 0x2d5e210
void GameCore::WorldBuilder::Manager::SetMod(bool bState) {
    this->m_bIsMod = bState;
}

// Linux XP2 RVA 0x2d5e220
bool GameCore::WorldBuilder::Manager::IsAdvancedMode() const {
    return m_bIsAdvancedMode;
}

// Linux XP2 RVA 0x2d5e230
void GameCore::WorldBuilder::Manager::SetAdvancedMode(bool bNewValue) {
    this->m_bIsAdvancedMode = bNewValue;
}

// Linux XP2 RVA 0x2d5ea40
bool GameCore::WorldBuilder::Manager::IsUnserializing() const {
    return m_bIsUnserializing;
}

// Linux XP2 RVA 0x2d5ea50
bool GameCore::WorldBuilder::Manager::IsGenerating() const {
    return m_bIsGenerating;
}

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d41970
GameCore::WorldBuilder::City::Manager & Manager::GetCityManager() {
    return m_kCityManager;
}

// Linux XP2 RVA 0x2d41e30
GameCore::WorldBuilder::Mod::Manager & Manager::GetModManager() {
    return m_kModManager;
}

// Linux XP2 RVA 0x2d420a0
GameCore::WorldBuilder::Command::Manager & Manager::GetCommandManager() {
    return m_kCommandManager;
}

// Linux XP2 RVA 0x2d5e160
void Manager::SetID(::Types::GUID & kID) {
    m_ID = kID;
}

// Linux XP2 RVA 0x2d5e170
void Manager::Uninitialize() {
    ShutdownGame();
}

// Linux XP2 RVA 0x2d5e180
void Manager::ShutdownGame() {
    m_kConfigurationManager.Uninitialize();
    m_kCommandManager.Uninitialize();
    m_kModManager.Uninitialize();
    m_kUnitManager.Uninitialize();
    m_kCityManager.Uninitialize();
    m_kPlayerManager.Uninitialize();
    m_kMapManager.Uninitialize();
    m_bIsUnserializing = false;
    m_bIsGenerating = false;
    m_bIsMod = true;
    m_ID = {};
}

// Linux XP2 RVA 0x2d5e1f0
void Manager::StartupGame() {
    return;
}

} // namespace GameCore::WorldBuilder

// Linux XP2 RVA 0x2d5e240
const ::Types::GUID & GameCore::WorldBuilder::Manager::GetID() const { return m_ID; }
