#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/ChangedObjects.hpp"

#include <unordered_map>

namespace GameCore::WorldBuilder::Configuration {

class Manager {
    using ValueHandlerMap = std::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*>;

public:
    Manager();
    ~Manager();
    // XP2 declaration 0x2d5d8c0
    void Initialize();
private:
    // XP2 declaration 0x2d5d9a0
    void ClearValueHandlers();
    // XP2 declaration 0x2d5da00
    void RegisterValueHandler(unsigned int uiType, GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * pkHandler);
public:
    // XP2 declaration 0x2d5da80
    void Uninitialize();
    // XP2 declaration 0x2d5daa0
    // DWARF: void SetMapValue(uint uiType, const char * pszName, Data::TypedVariant && kValue);
    void SetMapValue(unsigned int uiType, const char * pszName, ::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d5db20
    void SetMapValue(unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue);
private:
    // XP2 declaration 0x2d5db70
    GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * FindValueHandler(unsigned int uiType);
public:
    // XP2 declaration 0x2d5dbb0
    const GameCore::WorldBuilder::ValueEntry & GetMapValue(unsigned int uiType);
    // XP2 declaration 0x2d5dc00
    const GameCore::WorldBuilder::ValueEntry & GetMapValue(unsigned int uiType, const char * pszName);
    // XP2 declaration 0x2d5dc60
    static GameCore::WorldBuilder::Configuration::Manager & GetInstance();
private:
    ValueHandlerMap m_kValueHandlers;  // 0x0
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;  // 0x48
};

} // namespace GameCore::WorldBuilder::Configuration
