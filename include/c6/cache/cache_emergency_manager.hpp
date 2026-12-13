#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::Manager
namespace GameCore::Cache::Emergency {
class Manager {
public:
    // XP2 declaration 0x272ccb0
    Manager();
    // XP2 declaration 0x272ccc0
    ~Manager();
private:
    struct EmergencyInfoCache;
public:
    // XP2 declaration 0x272ccd0
    void Initialize(const GameCore::Emergency::Manager * pkEmergencyManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x272e710
    void Uninitialize();
    // XP2 declaration 0x272e720
    void Update(const GameCore::Emergency::Manager * pkEmergencyManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x272e7c0
    void Update(const GameCore::Cache::Emergency::EventStream::ManagerEntry & kEventData, bool bUpdateChildObjects);
private:
    struct Values;
public:
    // XP2 declaration 0x272e7d0
    const GameCore::Cache::Emergency::Manager::Values & GetCacheValues() const;
    // XP2 declaration 0x272cce0
    static void Fill(const GameCore::Emergency::Manager * pkEmergencyManager, GameCore::Cache::Emergency::Manager::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x272e770
    static void Check(const GameCore::Emergency::Manager * pkEmergencyManager, const GameCore::Cache::Emergency::Manager::Values & kValues);
protected:
    GameCore::Cache::Emergency::Manager::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::Manager::EmergencyInfoCache
namespace GameCore::Cache::Emergency {
struct Manager::EmergencyInfoCache {
public:
    // XP2 declaration 0x2729760
    ~EmergencyInfoCache();
    // XP2 declaration 0x272a740
    EmergencyInfoCache(GameCore::Cache::Emergency::Manager::EmergencyInfoCache &&);
    // XP2 declaration 0x272b310
    EmergencyInfoCache(const GameCore::Cache::Emergency::Manager::EmergencyInfoCache &);
    // XP2 declaration 0x272ed90
    EmergencyInfoCache();
    // XP2 declaration 0x2785f00
    GameCore::Cache::Emergency::Manager::EmergencyInfoCache & operator=(const GameCore::Cache::Emergency::Manager::EmergencyInfoCache &);
    GameCore::Emergency::Reflection::Constants1 typeCache;  // offset 0x0
    GameCore::Emergency::Reflection::DynamicData1 dynamicsCache;  // offset 0x120
    GameCore::Emergency::Reflection::Status1 statusCache;  // offset 0x188
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::Manager::Values
namespace GameCore::Cache::Emergency {
struct Manager::Values {
public:
    // XP2 declaration 0x2729610
    Values();
    // XP2 declaration 0x27298c0
    ~Values();
    // XP2 declaration 0x272a450
    Values(GameCore::Cache::Emergency::Manager::Values &&);
    // XP2 declaration 0x272b1e0
    Values(const GameCore::Cache::Emergency::Manager::Values &);
    // XP2 declaration 0x272e7f0
    GameCore::Cache::Emergency::Manager::Values & operator=(const GameCore::Cache::Emergency::Manager::Values &);
    Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1, 0> > m_vkCurrentCache;  // offset 0x0
    Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1, 0> > m_vkTentativeCache;  // offset 0x18
};
}
#endif // XP2 scaffold
