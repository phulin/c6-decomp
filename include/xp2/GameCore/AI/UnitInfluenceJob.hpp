#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class UnitInfluenceJob {
public:
    // XP2 declaration 0x2142af0
    UnitInfluenceJob();
    // XP2 declaration 0x2142b20
    void Intialize(GameCore::PlayerTypes eForPlayer, GameCore::AI::UnitVector * paUnits, GameCore::AI::AvailableUnitsVector * paAvailableUnits, GameCore::AI::InfluenceVector * paInfluence, GameCore::AI::InfluenceVector * paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock);
    // XP2 declaration 0x2142b40
    void ExecuteIndex(unsigned int uiIndex);
    // XP2 declaration 0x21434a0
    virtual ~UnitInfluenceJob();
    // XP2 declaration 0x21434c0
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2145220
    UnitInfluenceJob(GameCore::AI::UnitInfluenceJob &&);
private:
    GameCore::PlayerTypes m_eForPlayer;  // 0x28
    GameCore::AI::UnitVector * m_paUnits;  // 0x30
    GameCore::AI::AvailableUnitsVector * m_paAvailableUnits;  // 0x38
    GameCore::AI::InfluenceVector * m_paInfluence;  // 0x40
    GameCore::AI::InfluenceVector * m_paReligiousInfluence;  // 0x48
    Platform::CriticalSection * m_pkInfluenceLock;  // 0x50
};

} // namespace xp2::GameCore::AI
