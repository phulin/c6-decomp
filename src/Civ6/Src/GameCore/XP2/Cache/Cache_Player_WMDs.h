#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerWMDs::EventStream { class Entry; }
namespace GameCore::Player { class WMDs; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Player {

class WMDs {
public:
    struct Values;
    struct Values {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiWMDs;
    };
protected:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::WMDs::Values m_kValues;
public:
    // XP2 declaration 0x27f6260
    WMDs(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6270
    ~WMDs();
    // XP2 declaration 0x27f6280
    void Initialize(const GameCore::Player::WMDs * pkPlayerWMDs);
    // XP2 declaration 0x27f62a0
    void Uninitialize();
    // XP2 declaration 0x27f6290
    void Update(const GameCore::Player::WMDs * pkPlayerWMDs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f62f0
    void Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry & kEventData);
    // XP2 declaration 0x27f62b0
    static void Fill(const GameCore::Player::WMDs * pkPlayerWMDs, GameCore::Cache::Player::WMDs::Values & kValues);
    // XP2 declaration 0x27f6300
    int GetWeaponCount(GameCore::WMDTypes eType) const;
    // XP2 declaration 0x27f6320
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
};

} // namespace GameCore::Cache::Player
