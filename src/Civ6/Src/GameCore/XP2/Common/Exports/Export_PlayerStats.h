#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Stats; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerStats.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerStats : public GameCore::Interfaces::IPlayerStats1 {
    uint m_uiRefCount;
public:
    const GameCore::Player::Stats & m_Stats;
    // XP2 declaration 0x2c90380
    PlayerStats(const GameCore::Player::Stats & stats);
    ~PlayerStats();
    // XP2 declaration 0x2c903b0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c90420
    virtual int GetTotalCitiesLostToDisloyalty() const;
    // XP2 declaration 0x2c90430
    virtual int GetTotalCitiesGainedFromDisloyalty() const;
    // XP2 declaration 0x2c90440
    virtual int GetTotalNumberOfAlliancesFormed() const;
    // XP2 declaration 0x2c90450
    virtual int GetTotalNumberOfEmergencyAlliancesFormed() const;
    // XP2 declaration 0x2c90460
    virtual int GetTotalGovernorsAppointed() const;
    // XP2 declaration 0x2c90470
    virtual int GetTotalGovernorAssignments() const;
    // XP2 declaration 0x2c90480
    virtual int GetFertilityAddedByDroughts() const;
    // XP2 declaration 0x2c90490
    virtual int GetTilesDamagedByDroughts() const;
    // XP2 declaration 0x2c904a0
    virtual int GetPopulationLostByDroughts() const;
    // XP2 declaration 0x2c904b0
    virtual int GetUnitsKilledByDroughts() const;
    // XP2 declaration 0x2c904c0
    virtual int GetFertilityAddedByFloods() const;
    // XP2 declaration 0x2c904d0
    virtual int GetTilesDamagedByFloods() const;
    // XP2 declaration 0x2c904e0
    virtual int GetPopulationLostByFloods() const;
    // XP2 declaration 0x2c904f0
    virtual int GetUnitsKilledByFloods() const;
    // XP2 declaration 0x2c90500
    virtual int GetFertilityAddedByStorms() const;
    // XP2 declaration 0x2c90510
    virtual int GetTilesDamagedByStorms() const;
    // XP2 declaration 0x2c90520
    virtual int GetPopulationLostByStorms() const;
    // XP2 declaration 0x2c90530
    virtual int GetUnitsKilledByStorms() const;
    // XP2 declaration 0x2c90540
    virtual int GetFertilityAddedByVolcanos() const;
    // XP2 declaration 0x2c90550
    virtual int GetTilesDamagedByVolcanos() const;
    // XP2 declaration 0x2c90560
    virtual int GetPopulationLostByVolcanos() const;
    // XP2 declaration 0x2c90570
    virtual int GetUnitsKilledByVolcanos() const;
protected:
    // XP2 declaration 0x2c90410
    virtual void Destroy();
    // XP2 declaration 0x2c905a0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c905b0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c90360
    static void operator delete(void * p);
    // XP2 declaration 0x2c90370
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int PlayerStats::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerStats::~PlayerStats() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905a0
inline unsigned int PlayerStats::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
