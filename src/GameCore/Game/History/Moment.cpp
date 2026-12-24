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
#include "GameCore/Game/History/Moment.inl"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Localization/Functions.hpp"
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

// Linux XP2 RVA 0x29dfe70
Localization::String Moment::GenerateInstanceDescription() const {
    const auto* const pkMomentInfo = Definitions::GetMomentDefinitions().Find(static_cast<uint>(GetType()));
    if (!pkMomentInfo) return Localization::String("");
    if (!pkMomentInfo->GetInstanceDescription()) return Localization::Lookup(pkMomentInfo->GetDescription());

    auto kDescription = Localization::Lookup(pkMomentInfo->GetInstanceDescription());
    const auto* const pkActingPlayer = Player::Manager::GetInstance().GetValidPlayer(GetActingPlayerID());
    if (pkActingPlayer) {
        kDescription << pkActingPlayer->GetName();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "ActingPlayerLeaderName");
        const auto& kActingPlayerConfig = pkActingPlayer->GetConfiguration();
        kDescription << kActingPlayerConfig.GetCivilizationShortDescription();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "ActingPlayerCivName");
    }
    if (m_kCityName.Compare("") != 0) {
        kDescription << m_kCityName.c_str();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "CityName");
    }
    if (m_kOtherCityName.Compare("") != 0) {
        kDescription << m_kOtherCityName.c_str();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "OtherCityName");
    }
    if (m_kUnitCitizenName.Compare("") != 0) {
        kDescription << m_kUnitCitizenName.c_str();
        kDescription.NameArgument(kDescription.GetArgumentCount(), "UnitCitizenName");
    }

    for (const auto kExtraDataPair : m_vExtraData) {
        if (kExtraDataPair.second == -1) continue;
        switch (kExtraDataPair.first) {
        case MomentDataTypes::MOMENT_DATA_BELIEF: {
            if (const auto* pkInfo = Definitions::GetBeliefDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "BeliefType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_BUILDING: {
            if (const auto* pkInfo = Definitions::GetBuildingDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "BuildingType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER: {
            if (const auto* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(
                    static_cast<PlayerTypes>(kExtraDataPair.second))) {
                kDescription << pkPlayer->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "CityStatePlayerLeaderName");
                const auto& kPlayerConfig = pkPlayer->GetConfiguration();
                kDescription << kPlayerConfig.GetCivilizationShortDescription();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "CityStatePlayerCivName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_CIVIC: {
            if (const auto* pkInfo = Definitions::GetCivicDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "CivicType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_CONTINENT: {
            if (const auto* pkInfo = Definitions::GetContinentDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetDescription();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ContinentName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_DISTRICT: {
            if (const auto* pkInfo = Definitions::GetDistrictDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "DistrictType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_EMERGENCY: {
            if (const auto* pkInfo = Definitions::GetEmergencyAllianceDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "EmergencyType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_FEATURE: {
            if (const auto* pkInfo = Definitions::GetFeatureDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "FeatureType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GOVERNMENT: {
            if (const auto* pkInfo = Definitions::GetGovernmentDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GovernmentType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GOVERNOR: {
            if (const auto* pkInfo = Definitions::GetGovernorDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GovernorName");
                kDescription << pkInfo->GetShortTitle();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GovernorShortTitle");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL: {
            if (const auto* pkInfo = Definitions::GetGreatPersonIndividualDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GreatPersonIndividualName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_GREAT_WORK: {
            if (const auto* pkInfo = Definitions::GetGreatWorkDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "GreatWorkName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_IMPROVEMENT: {
            if (const auto* pkInfo = Definitions::GetImprovementDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ImprovementType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_NAMED_RIVER: {
            if (const auto* pkInfo = Definitions::GetNamedRiverDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "RiverName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_NAMED_VOLCANO: {
            if (const auto* pkInfo = Definitions::GetNamedVolcanoDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "VolcanoName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_OLD_RELIGION: {
            if (Context::Globals::GetGame()) {
                if (const auto* pkReligion = Religion::Get().GetReligion(
                        static_cast<ReligionTypes>(kExtraDataPair.second))) {
                    kDescription << pkReligion->GetName().c_str();
                    kDescription.NameArgument(kDescription.GetArgumentCount(), "OldReligionName");
                }
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_PLAYER_ERA: {
            if (const auto* pkInfo = Definitions::GetEraDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "PlayerEraType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_PROJECT: {
            if (const auto* pkInfo = Definitions::GetProjectDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetShortName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ProjectShortName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RANDOM_EVENT: {
            if (const auto* pkInfo = Definitions::GetRandomEventDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ClimateChangeName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RELIGION: {
            if (Context::Globals::GetGame()) {
                if (const auto* pkReligion = Religion::Get().GetReligion(
                        static_cast<ReligionTypes>(kExtraDataPair.second))) {
                    kDescription << pkReligion->GetName().c_str();
                    kDescription.NameArgument(kDescription.GetArgumentCount(), "ReligionName");
                }
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RESOLUTION: {
            if (const auto* pkInfo = Definitions::GetResolutionDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ResolutionType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_RESOURCE: {
            if (const auto* pkInfo = Definitions::GetResourceDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "ResourceType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_TARGET_PLAYER: {
            if (const auto* pkPlayer = Player::Manager::GetInstance().GetValidPlayer(
                    static_cast<PlayerTypes>(kExtraDataPair.second))) {
                kDescription << pkPlayer->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetPlayerLeaderName");
                const auto& kPlayerConfig = pkPlayer->GetConfiguration();
                kDescription << kPlayerConfig.GetCivilizationShortDescription();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetPlayerCivName");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA: {
            if (const auto* pkInfo = Definitions::GetEraDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TargetPlayerEraType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_TECHNOLOGY: {
            if (const auto* pkInfo = Definitions::GetTechnologyDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "TechnologyType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_UNIT: {
            if (const auto* pkInfo = Definitions::GetUnitDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "UnitType");
            }
            break;
        }
        case MomentDataTypes::MOMENT_DATA_WAR: {
            const auto eWar = static_cast<WarTypes>(Types::GetHash(static_cast<WarTypes>(kExtraDataPair.second)));
            Localization::String kWarName;
            switch (eWar) {
            case WarTypes::SURPRISE_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_SURPRISE_WAR");
                break;
            case WarTypes::FORMAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_FORMAL_WAR");
                break;
            case WarTypes::HOLY_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_HOLY_WAR");
                break;
            case WarTypes::RECONQUEST_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_RECONQUEST_WAR");
                break;
            case WarTypes::LIBERATION_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_LIBERATION_WAR");
                break;
            case WarTypes::DEFENSIVE_PACT:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_DEFENSIVE_PACT");
                break;
            case WarTypes::JOINT_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_JOINT_WAR");
                break;
            case WarTypes::SUZERAIN_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_SUZERAIN_WAR");
                break;
            case WarTypes::PROTECTORATE_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_PROTECTORATE_WAR");
                break;
            case WarTypes::COLONIAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_COLONIAL_WAR");
                break;
            case WarTypes::TERRITORIAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_TERRITORIAL_WAR");
                break;
            case WarTypes::GOLDEN_AGE_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_GOLDEN_AGE_WAR");
                break;
            case WarTypes::EMERGENCY_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_EMERGENCY_WAR");
                break;
            case WarTypes::WAR_OF_RETRIBUTION:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_WAR_OF_RETRIBUTION");
                break;
            case WarTypes::IDEOLOGICAL_WAR:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_IDEOLOGICAL_WAR");
                break;
            default:
                kWarName = Localization::Lookup("LOC_MOMENT_DATA_WAR_SURPRISE_WAR");
                break;
            }
            kDescription << kWarName;
            kDescription.NameArgument(kDescription.GetArgumentCount(), "WarType");
            break;
        }
        case MomentDataTypes::MOMENT_DATA_HERO_CLASS: {
            if (const auto* pkInfo = Definitions::GetHeroClassDefinitions().Find(kExtraDataPair.second)) {
                kDescription << pkInfo->GetName();
                kDescription.NameArgument(kDescription.GetArgumentCount(), "HeroClassName");
            }
            break;
        }
        default:
            break;
        }
    }

    if (!kDescription.Compose(1))
        kDescription = Localization::Lookup(pkMomentInfo->GetDescription());
    return kDescription;
}

} // namespace GameCore::Game::History
