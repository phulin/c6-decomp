#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

static const int CurrentVersion = 8;

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "EASTL/algorithm.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

namespace Serialization {

using StringAllocator = Platform::StaticHeapAllocator<5, 0>;

// Linux XP2 RVA 0x29df6f0
OStream& operator<<(OStream& stream, const GameCore::Game::History::Moment& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eTypeHash);
    stream << value.m_iTurn;
    stream << value.m_kActionPlot;
    stream << value.m_eActingPlayerID;
    stream << value.m_iID;
    stream << value.m_bHasEverBeenCommemorated;
    stream << value.m_eGameEra;
    stream << value.m_vExtraData;
    stream << value.m_kCityName;
    stream << value.m_kUnitCitizenName;
    stream << value.m_kOtherCityName;
    stream << value.m_iEraScore;
    return stream;
}

// Linux XP2 RVA 0x29df7b0
IStream& operator>>(IStream& stream, GameCore::Game::History::Moment& value) {
    int iVersion;
    stream >> iVersion;
    GameCore::EraTypes eOldActingPlayerEra = static_cast<GameCore::EraTypes>(-1);
    GameCore::PlayerTypes eOldTargetPlayer = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::EraTypes eOldTargetPlayerEra = static_cast<GameCore::EraTypes>(-1);
    EnumFromStream(stream, value.m_eTypeHash);
    stream >> value.m_iTurn;
    stream >> value.m_kActionPlot;
    stream >> value.m_eActingPlayerID;

    if (iVersion < 4) {
        stream >> eOldActingPlayerEra;
        stream >> eOldTargetPlayer;
        stream >> eOldTargetPlayerEra;
    }

    ReadVersioned(stream, value.m_iID, iVersion, 2, -1);
    ReadVersioned(stream, value.m_bHasEverBeenCommemorated, iVersion, 5, false);
    ReadVersioned(stream, value.m_eGameEra, iVersion, 3,
                  static_cast<GameCore::EraTypes>(-1));
    ReadVersioned(stream, value.m_vExtraData, iVersion, 4, value.m_vExtraData);
    ReadVersioned(stream, value.m_kCityName, iVersion, 6, value.m_kCityName);
    ReadVersioned(stream, value.m_kUnitCitizenName, iVersion, 6,
                  value.m_kUnitCitizenName);
    ReadVersioned(stream, value.m_kOtherCityName, iVersion, 7,
                  value.m_kOtherCityName);
    ReadVersioned(stream, value.m_iEraScore, iVersion, 8, 0);

    if (eOldActingPlayerEra != static_cast<GameCore::EraTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                           static_cast<int>(eOldActingPlayerEra));
    if (eOldTargetPlayer != static_cast<GameCore::PlayerTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                           static_cast<int>(eOldTargetPlayer));
    if (eOldTargetPlayerEra != static_cast<GameCore::EraTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                           static_cast<int>(eOldTargetPlayerEra));

    if (iVersion < 8) {
        const GameCore::Definition::Moment* const pkMomentInfo =
            GameCore::Definitions::GetMomentDefinitions().Find(
                static_cast<unsigned int>(value.m_eTypeHash));
        if (pkMomentInfo && pkMomentInfo->GetEraScore().IsValid())
            value.m_iEraScore = pkMomentInfo->GetEraScore().Get();
    }
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x29dfba0
AutoVariableString Moment::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTypeHash = %i, m_eActingPlayerID = %i, m_kActionPlot.x = %i, m_kActionPlot.y = %i, m_iTurn = %i, m_eGameEra = %i, m_iID = %i, m_iEraScore = %i, m_bHasEverBeenCommemorated = %d, m_kCityName = %s, m_kOtherCityName = %s, m_kUnitCitizenName = %s, ",
        m_eTypeHash, m_eActingPlayerID, m_kActionPlot.x, m_kActionPlot.y, m_iTurn, m_eGameEra,
        m_iID, m_iEraScore, m_bHasEverBeenCommemorated, m_kCityName.c_str(),
        m_kOtherCityName.c_str(), m_kUnitCitizenName.c_str());
    text.append("m_vExtraData={");
    for (auto it = m_vExtraData.begin(); it != m_vExtraData.end(); ++it) {
        if (it != m_vExtraData.begin()) text.append(",");
        text.append_sprintf("(%d,%d)", it->first, it->second);
    }
    text.append("}");
    return text;
}

// Linux XP2 RVA 0x29dfd30
void Moment::SetGameData(const GameCore::Game::Instance * pkGame) {
    if (!pkGame) return;
    m_iTurn = pkGame->GetCurrentGameTurn();
    m_eGameEra = Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x29dfd60
void Moment::SetID(int iID) {
    m_iID = iID;
}

} // namespace GameCore::Game::History

namespace Serialization {

template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::ASCII>&);

template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::UTF8>&);

template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::ASCII>&);

template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::UTF8>&);

} // namespace Serialization

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29dfd70
void Moment::SetEraScore(int iEraScore) {
    m_iEraScore = iEraScore;
}

} // namespace GameCore::Game::History

// Linux XP2 RVA 0x29dfd80
void GameCore::Game::History::Moment::SetHasEverBeenCommemorated(bool bEverCommemorated) {
    this->m_bHasEverBeenCommemorated = bEverCommemorated;
}

namespace GameCore::Game::History {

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
        if (kExtraDataPair.second != -1) {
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
    }

    if (!kDescription.Compose(1))
        kDescription = Localization::Lookup(pkMomentInfo->GetDescription());
    return kDescription;
}

} // namespace GameCore::Game::History

// Linux XP2 RVA 0x29e10c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::History::Moment & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
