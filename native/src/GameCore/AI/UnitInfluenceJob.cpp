#include "GameCore/AI/UnitInfluenceJob.inl"

extern "C" int _InterlockedCompareExchange(volatile int * destination, int exchange, int comparand);

namespace GameCore::AI {

// Linux XP2 RVA 0x2142af0
UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}

// Linux XP2 RVA 0x2142b20
void UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, UnitVector * paUnits,
                                 AvailableUnitsVector * paAvailableUnits, InfluenceVector * paInfluence,
                                 InfluenceVector * paReligiousInfluence,
                                 Platform::CriticalSection * pkInfluenceLock) {
    m_eForPlayer = eForPlayer;
    m_paUnits = paUnits;
    m_paAvailableUnits = paAvailableUnits;
    m_paInfluence = paInfluence;
    m_paReligiousInfluence = paReligiousInfluence;
    m_pkInfluenceLock = pkInfluenceLock;
}

// Linux XP2 RVA 0x21434c0
void UnitInfluenceJob::Execute(const uint32) {
    const uint uiCount = m_paAvailableUnits->size();
    for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
        if (_InterlockedCompareExchange(
                reinterpret_cast<volatile int *>(&m_paAvailableUnits->at(uiIndex)), 1, 0) == 0)
            ExecuteIndex(uiIndex);
    }
}

} // namespace GameCore::AI
