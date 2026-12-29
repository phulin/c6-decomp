#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class ManagerEntry; }
namespace GameCore::Emergency { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_EmergencyManager_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_EmergencyManager_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_EmergencyManager_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Emergency {

class Manager {
public:
    struct EmergencyInfoCache;
    struct Values;
    struct EmergencyInfoCache {
        GameCore::Emergency::Reflection::Constants1 typeCache;
        GameCore::Emergency::Reflection::DynamicData1 dynamicsCache;
        GameCore::Emergency::Reflection::Status1 statusCache;
    };
    struct Values {
        ::Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, ::Types::LinearAlloc::Default<1, 0> > m_vkCurrentCache;
        ::Types::Vector<GameCore::Cache::Emergency::Manager::EmergencyInfoCache, ::Types::LinearAlloc::Default<1, 0> > m_vkTentativeCache;
    };
protected:
    GameCore::Cache::Emergency::Manager::Values m_kValues;
public:
    // XP2 declaration 0x272ccb0
    Manager();
    // XP2 declaration 0x272ccc0
    ~Manager();
    // XP2 declaration 0x272ccd0
    void Initialize(const GameCore::Emergency::Manager * pkEmergencyManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x272e710
    void Uninitialize();
    // XP2 declaration 0x272e720
    void Update(const GameCore::Emergency::Manager * pkEmergencyManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x272e7c0
    void Update(const GameCore::Cache::Emergency::EventStream::ManagerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x272e7d0
    const GameCore::Cache::Emergency::Manager::Values & GetCacheValues() const;
    // XP2 declaration 0x272cce0
    static void Fill(const GameCore::Emergency::Manager * pkEmergencyManager, GameCore::Cache::Emergency::Manager::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x272e770
    static void Check(const GameCore::Emergency::Manager * pkEmergencyManager, const GameCore::Cache::Emergency::Manager::Values & kValues);
};

} // namespace GameCore::Cache::Emergency
