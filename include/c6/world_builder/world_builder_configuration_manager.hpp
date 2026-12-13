#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Configuration::Manager
namespace GameCore::WorldBuilder::Configuration {
class Manager {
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
    void SetMapValue(uint uiType, const char * pszName, Data::TypedVariant && kValue);
    // XP2 declaration 0x2d5db20
    void SetMapValue(uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d5dbb0
    const GameCore::WorldBuilder::ValueEntry & GetMapValue(uint uiType);
    // XP2 declaration 0x2d5dc00
    const GameCore::WorldBuilder::ValueEntry & GetMapValue(uint uiType, const char * pszName);
    // No separate body
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
    // No separate body
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5dc60
    static GameCore::WorldBuilder::Configuration::Manager & GetInstance();
private:
    // No separate body
    Manager(const GameCore::WorldBuilder::Configuration::Manager &);
    // No separate body
    GameCore::WorldBuilder::Configuration::Manager & operator=(const GameCore::WorldBuilder::Configuration::Manager &);
    // XP2 declaration 0x2d5db70
    GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * FindValueHandler(uint uiType);
    // XP2 declaration 0x2d5da00
    void RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * pkHandler);
    // XP2 declaration 0x2d5d9a0
    void ClearValueHandlers();
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::Configuration::Manager::ValueHandlerMap m_kValueHandlers;  // offset 0x0
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;  // offset 0x48
};
}
#endif // XP2 scaffold
