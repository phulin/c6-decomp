#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "Platform/CriticalSection.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2142af0
UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}

} // namespace GameCore::AI
