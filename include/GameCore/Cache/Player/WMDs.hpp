#pragma once

#include "xp2/types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::Player {

class WMDs {
public:
    class Values {
    public:
        Values();
        ~Values();
        WMDs::Values & operator=(const WMDs::Values &);
        Values(WMDs::Values &&);
        Values(const WMDs::Values &);

        Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_aiWMDs;  // 0x0
    };

    WMDs(GameCore::Cache::Player::Instance * pkPlayer);
    ~WMDs();
    // XP2 declaration 0x27f6280
    void Initialize(const GameCore::Player::WMDs * pkPlayerWMDs);
    // XP2 declaration 0x27f6290
    void Update(const GameCore::Player::WMDs * pkPlayerWMDs, bool bUpdateChildObjects, bool bSyncCheck);
    void Uninitialize();
    // XP2 declaration 0x27f62b0
    // DWARF: static void Fill(const GameCore::Player::WMDs * pkPlayerWMDs, GameCore::Cache::Player::WMDs::Values & kValues);
    static void Fill(const GameCore::Player::WMDs * pkPlayerWMDs, Values & kValues);
    void Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry & kEventData);
    int GetWeaponCount(GameCore::WMDTypes eType) const;
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
protected:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::Player
