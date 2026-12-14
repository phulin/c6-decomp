#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Emergency {

class Manager {
public:
    class EmergencyInfoCache;
    class Values;
    // XP2 declaration 0x272ccb0
    Manager();
    // XP2 declaration 0x272ccc0
    ~Manager();
    // XP2 declaration 0x272ccd0
    void Initialize(const GameCore::Emergency::Manager * pkEmergencyManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x272cce0
    // DWARF: static void Fill(const GameCore::Emergency::Manager * pkEmergencyManager, GameCore::Cache::Emergency::Manager::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Emergency::Manager * pkEmergencyManager, xp2::Type<"GameCore::Cache::Emergency::Manager::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x272e710
    void Uninitialize();
    // XP2 declaration 0x272e720
    void Update(const GameCore::Emergency::Manager * pkEmergencyManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x272e770
    // DWARF: static void Check(const GameCore::Emergency::Manager * pkEmergencyManager, const GameCore::Cache::Emergency::Manager::Values & kValues);
    static void Check(const GameCore::Emergency::Manager * pkEmergencyManager, const xp2::Type<"GameCore::Cache::Emergency::Manager::Values"> & kValues);
    // XP2 declaration 0x272e7c0
    void Update(const GameCore::Cache::Emergency::EventStream::ManagerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x272e7d0
    // DWARF: const GameCore::Cache::Emergency::Manager::Values & GetCacheValues() const;
    const xp2::Type<"GameCore::Cache::Emergency::Manager::Values"> & GetCacheValues() const;
private:
    xp2::Type<"GameCore::Cache::Emergency::Manager::Values"> m_kValues;  // 0x0
};

class Manager::EmergencyInfoCache {
public:
    // XP2 declaration 0x2729760
    ~EmergencyInfoCache();
    // XP2 declaration 0x272a740
    EmergencyInfoCache(Manager::EmergencyInfoCache &&);
    // XP2 declaration 0x272b310
    EmergencyInfoCache(const Manager::EmergencyInfoCache &);
    // XP2 declaration 0x272ed90
    EmergencyInfoCache();
    // XP2 declaration 0x2785f00
    Manager::EmergencyInfoCache & operator=(const Manager::EmergencyInfoCache &);
private:
    xp2::Type<"GameCore::Emergency::Reflection::Constants1"> typeCache;  // 0x0
    xp2::Type<"GameCore::Emergency::Reflection::DynamicData1"> dynamicsCache;  // 0x120
    xp2::Type<"GameCore::Emergency::Reflection::Status1"> statusCache;  // 0x188
};

class Manager::Values {
public:
    // XP2 declaration 0x2729610
    Values();
    // XP2 declaration 0x27298c0
    ~Values();
    // XP2 declaration 0x272a450
    Values(Manager::Values &&);
    // XP2 declaration 0x272b1e0
    Values(const Manager::Values &);
    // XP2 declaration 0x272e7f0
    Manager::Values & operator=(const Manager::Values &);
private:
    xp2::Type<"Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1, 0> >"> m_vkCurrentCache;  // 0x0
    xp2::Type<"Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, Types::LinearAlloc::Default<1, 0> >"> m_vkTentativeCache;  // 0x18
};

} // namespace xp2::GameCore::Cache::Emergency
