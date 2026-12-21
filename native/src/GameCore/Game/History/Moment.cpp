#include "GameCore/Game/Eras.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/DiplomaticVPChanged.hpp"
#include "GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"
#include "GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/TechCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Localization/String.hpp"
#include "EASTL/algorithm.h"

// Linux XP2 RVA 0x29dfd80
void GameCore::Game::History::Moment::SetHasEverBeenCommemorated(bool bEverCommemorated) {
    this->m_bHasEverBeenCommemorated = bEverCommemorated;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfa60
Moment::Moment()
    : m_eTypeHash(static_cast<GameCore::MomentTypes>(-1)),
      m_eActingPlayerID(static_cast<GameCore::PlayerTypes>(-1)),
      m_kActionPlot(), m_iTurn(-1), m_eGameEra(EraTypes::NO_ERA), m_iID(-1),
      m_iEraScore(0),
      m_bHasEverBeenCommemorated(false) {}

// Linux XP2 RVA 0x29dfb00
Moment::Moment(MomentTypes eTypeHash, PlayerTypes eActingPlayerID, PlotCoord kActionPlot)
    : m_eTypeHash(eTypeHash), m_eActingPlayerID(eActingPlayerID), m_kActionPlot(kActionPlot),
      m_iTurn(-1), m_eGameEra(EraTypes::NO_ERA), m_iID(-1), m_iEraScore(0),
      m_bHasEverBeenCommemorated(false) {}

// Linux XP2 RVA 0x2961170
GameCore::MomentTypes Moment::GetType() const {
    return m_eTypeHash;
}

// Linux XP2 RVA 0x29613e0
GameCore::PlayerTypes Moment::GetActingPlayerID() const {
    return m_eActingPlayerID;
}

// Linux XP2 RVA 0x2961180
GameCore::PlotCoord Moment::GetActionPlot() const {
    return m_kActionPlot;
}

// Linux XP2 RVA 0x299e4c0
int Moment::GetTurn() const {
    return m_iTurn;
}

// Linux XP2 RVA 0x29dddd0
GameCore::EraTypes Moment::GetGameEra() const {
    return m_eGameEra;
}

// Linux XP2 RVA 0x29dfd30
void Moment::SetGameData(const GameCore::Game::Instance * pkGame) {
    if (!pkGame) return;
    m_iTurn = pkGame->GetCurrentGameTurn();
    m_eGameEra = Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x29db620
int Moment::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x29dfd60
void Moment::SetID(int iID) {
    m_iID = iID;
}

// Linux XP2 RVA 0x29dfd70
void Moment::SetEraScore(int iEraScore) {
    m_iEraScore = iEraScore;
}

// Linux XP2 RVA 0x29dfd90
int Moment::GetExtraData(GameCore::MomentDataTypes eDataType) const {
    const auto it = eastl::find_if(m_vExtraData.begin(), m_vExtraData.end(),
        [eDataType](const eastl::pair<GameCore::MomentDataTypes, int>& item) {
            return item.first == eDataType;
        });
    if (it && it != m_vExtraData.end()) return it->second;
    return -1;
}

// Linux XP2 RVA 0x29dfa10
void Moment::SetExtraData(GameCore::MomentDataTypes eDataType, int iData) {
    if (eDataType != static_cast<MomentDataTypes>(-1) && GetExtraData(eDataType) == -1)
        m_vExtraData.push_back(eastl::make_pair(eDataType, iData));
}

// Linux XP2 RVA 0x29db750
GameCore::LocalizationString Moment::GetCityName() const {
    return m_kCityName;
}

// Linux XP2 RVA 0x29dfe40
void Moment::SetCityName(const GameCore::LocalizationString & kData) {
    m_kCityName = kData;
}

// Linux XP2 RVA 0x29dfe50
void Moment::SetOtherCityName(const GameCore::LocalizationString & kData) {
    m_kOtherCityName = kData;
}

// Linux XP2 RVA 0x29dfe60
void Moment::SetUnitCitizenName(const GameCore::Unit::Experience::NameString & kData) {
    m_kUnitCitizenName = kData;
}

} // namespace GameCore::Game::History
