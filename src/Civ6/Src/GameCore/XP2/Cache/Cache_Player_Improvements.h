#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerImprovements::EventStream { class Entry; }
namespace GameCore::Player { class Improvements; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Player {

class Improvements {
public:
    struct Values;
private:
    using ImprovementLocationArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct Values {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiImprovements;
    };
protected:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::Improvements::Values m_kValues;
public:
    // XP2 declaration 0x27dc9d0
    Improvements(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dc9e0
    ~Improvements();
    // XP2 declaration 0x27dc9f0
    void Initialize(const GameCore::Player::Improvements * pkPlayerImprovements);
    // XP2 declaration 0x27dca10
    void Uninitialize();
    // XP2 declaration 0x27dca00
    void Update(const GameCore::Player::Improvements * pkPlayerImprovements, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27dca60
    void Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry & kEventData);
    // XP2 declaration 0x27dca20
    static void Fill(const GameCore::Player::Improvements * pkPlayerImprovements, GameCore::Cache::Player::Improvements::Values & kValues);
    // XP2 declaration 0x27dca70
    void GetImprovementPlots(GameCore::Cache::Player::Improvements::ImprovementLocationArray & kImprovements) const;
};

} // namespace GameCore::Cache::Player
