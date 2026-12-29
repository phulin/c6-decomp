#pragma once

#include <functional>
#include <memory>
#include <utility>
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

namespace Data { class TypedVariant; }
namespace GameCore::WorldBuilder { class ValueChangeHandler; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Values.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::WorldBuilder::Configuration {

class Manager {
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::Configuration::Manager::ValueHandlerMap m_kValueHandlers;
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;
public:
    // XP2 declaration 0x2d5d870
    Manager();
    // XP2 declaration 0x2d5d8a0
    ~Manager();
    // XP2 declaration 0x2d5d8c0
    void Initialize();
    // XP2 declaration 0x2d5da80
    void Uninitialize();
    // XP2 declaration 0x2d5daa0
    void SetMapValue(uint uiType, const char * pszName, ::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d5db20
    void SetMapValue(uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d5dbb0
    const GameCore::WorldBuilder::ValueEntry & GetMapValue(uint uiType);
    // XP2 declaration 0x2d5dc00
    const GameCore::WorldBuilder::ValueEntry & GetMapValue(uint uiType, const char * pszName);
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5dc60
    static GameCore::WorldBuilder::Configuration::Manager & GetInstance();
private:
    Manager(const GameCore::WorldBuilder::Configuration::Manager &);
    GameCore::WorldBuilder::Configuration::Manager & operator=(const GameCore::WorldBuilder::Configuration::Manager &);
    // XP2 declaration 0x2d5db70
    GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * FindValueHandler(uint uiType);
    // XP2 declaration 0x2d5da00
    void RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * pkHandler);
    // XP2 declaration 0x2d5d9a0
    void ClearValueHandlers();
};

} // namespace GameCore::WorldBuilder::Configuration
