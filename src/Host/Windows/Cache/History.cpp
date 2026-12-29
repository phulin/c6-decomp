#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameGreatPeople_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameHistoryManager_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/Localization/String.hpp"

namespace GameCore::Cache::Game {

const History::Manager::MomentVector* History::Manager::GetAllMoments() const {
    return &m_kValues.m_vkMoments;
}

Localization::String NationalParks::GetNationalParkName(PlotCoord location) const {
    const auto* park = FindPark(location);
    return Localization::String(park ? park->m_szName.c_str() : "");
}

} // namespace GameCore::Cache::Game

namespace GameCore::GameGreatPeople::Reflection {

// Linux XP2 RVA 0x27585a0
bool TimelineEntry1::operator==(const TimelineEntry1& rhs) const {
    return m_eIndividual == rhs.m_eIndividual && m_eClass == rhs.m_eClass && m_eEra == rhs.m_eEra &&
           m_iCost == rhs.m_iCost && m_eClaimant == rhs.m_eClaimant && m_iTurnGranted == rhs.m_iTurnGranted &&
           m_sActionNameText == rhs.m_sActionNameText && m_sActionUsageText == rhs.m_sActionUsageText &&
           m_sActionEffectText == rhs.m_sActionEffectText && m_sPassiveNameText == rhs.m_sPassiveNameText &&
           m_sPassiveEffectText == rhs.m_sPassiveEffectText;
}

bool TimelineEntry1::operator!=(const TimelineEntry1& rhs) const { return !(*this == rhs); }

} // namespace GameCore::GameGreatPeople::Reflection

namespace GameCore::GameHistoryManager::Reflection {

// Linux XP2 RVA 0x275ec40. The formatted description is excluded from the comparison.
bool Moment1::operator==(const Moment1& rhs) const {
    return m_iID == rhs.m_iID && m_iEraScore == rhs.m_iEraScore && m_eTypeHash == rhs.m_eTypeHash &&
           m_eActingPlayerID == rhs.m_eActingPlayerID && m_kActionPlot == rhs.m_kActionPlot &&
           m_iTurn == rhs.m_iTurn && m_eGameEra == rhs.m_eGameEra &&
           m_bHasEverBeenCommemorated == rhs.m_bHasEverBeenCommemorated && m_vExtraData == rhs.m_vExtraData;
}

bool Moment1::operator!=(const Moment1& rhs) const { return !(*this == rhs); }

} // namespace GameCore::GameHistoryManager::Reflection
