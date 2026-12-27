#pragma once

#include "Libraries.hpp"

namespace Platform { class CriticalSection; }

#include "GameCore/AI/AvailableUnitsVector.hpp"
#include "GameCore/AI/InfluenceVector.hpp"
#include "GameCore/AI/UnitVector.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/Job.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class UnitInfluenceJob : public ::Platform::Job {
    GameCore::PlayerTypes m_eForPlayer;
    GameCore::AI::UnitVector * m_paUnits;
    GameCore::AI::AvailableUnitsVector * m_paAvailableUnits;
    GameCore::AI::InfluenceVector * m_paInfluence;
    GameCore::AI::InfluenceVector * m_paReligiousInfluence;
    ::Platform::CriticalSection * m_pkInfluenceLock;
public:
    // XP2 declaration 0x2142af0
    UnitInfluenceJob();
    // XP2 declaration 0x2142b20
    void Intialize(GameCore::PlayerTypes eForPlayer, GameCore::AI::UnitVector * paUnits, GameCore::AI::AvailableUnitsVector * paAvailableUnits, GameCore::AI::InfluenceVector * paInfluence, GameCore::AI::InfluenceVector * paReligiousInfluence, ::Platform::CriticalSection * pkInfluenceLock);
    // XP2 declaration 0x21434c0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2142b40
    void ExecuteIndex(uint uiIndex);
};

} // namespace GameCore::AI
