#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Game/EconomicManager.cpp.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Economic/PlayerIndustry.cpp.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/Serialization/GameCore/Game/Economic/PlayerCorporation.cpp.h"
#include "au/Serialization/GameCore/Game/Economic/Manager.cpp.h"
#include "Reconstruction/src/String/Base.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.parts/GreatWork_ImprovementType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Game/Economic/Manager.cpp.h"
#include <algorithm>
#include "au/GameCore/Game/Economic/ResourceMonopolySummary.cpp.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "au/GameCore/Game/Economic/PlayerIndustry.cpp.h"
#include "au/GameCore/Game/Economic/PlayerCorporation.cpp.h"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2646140
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::ResourceMonopolySummary& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x2646180
IStream& operator>>(IStream& stream, GameCore::Game::Economic::ResourceMonopolySummary& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x26461c0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerIndustry& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    return stream;
}

// Linux XP2 RVA 0x2646210
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerIndustry& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    return stream;
}

// Linux XP2 RVA 0x2646280
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerCorporation& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    stream << value.m_kLocation;
    stream << value.m_sName;
    return stream;
}

// Linux XP2 RVA 0x26462e0
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerCorporation& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    ReadVersioned(stream, value.m_kLocation, version, 2, GameCore::PlotCoord());
    ReadVersioned(stream, value.m_sName, version, 2, String::Base<String::UTF8>::EmptyString);
    return stream;
}

// Linux XP2 RVA 0x26463a0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_aPlayerControlledResources;
    stream << value.m_aResourceMonopolies;
    stream << value.m_aPlayerIndustries;
    stream << value.m_aPlayerCorporations;
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
extern GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
}

namespace GameCore::Game::Economic {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x26472b0
void Manager::DoTurn() { RecalculateValues(); }

// Linux XP2 RVA 0x2646480
GameCore::Game::Economic::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26464a0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2646e50
void Manager::Uninitialize() {
    m_aResourceMonopolies.edit().clear();
    m_aMapResources.edit().clear();
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2646520
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_EconomicManager.cpp"),
        156, 51, 0) Manager();
}

// Linux XP2 RVA 0x2646590
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Game::Economic::Manager"),
                    AutoVariable::GetSyncManager()),
      m_aResourceMonopolies(AutoVariableString("m_aResourceMonopolies"), m_syncArchive),
      m_aPlayerControlledResources(AutoVariableString("m_aPlayerControlledResources"), m_syncArchive),
      m_aPlayerIndustries(AutoVariableString("m_aPlayerIndustries"), m_syncArchive),
      m_aPlayerCorporations(AutoVariableString("m_aPlayerCorporations"), m_syncArchive) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_ECONOMIC).GetBits());
}

// Linux XP2 RVA 0x26469b0
void Manager::Initialize(GameCore::Game::IInstance * parent) {
    m_pkParent = parent;
    ::String::Basic logHeader("Turn, EventType, Resource, Amount, Player");
    Context::Globals::GetLogging()->SetLogFileName(
        GAME_ECONOMIC_LOGGING, L"Game_Economic.csv", 0, logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GAME_ECONOMIC_LOGGING, true);
    SubscribeToSignals();
    Reset();
}

// Linux XP2 RVA 0x2646a50
void Manager::SubscribeToSignals() {
    if (!IsActive()) return;
    GameCore::Game::Signals & signals = Context::Globals::GetGame()->GetSignals();
    m_kOnImprovementConstructedHandle = signals.OnImprovementConstructed.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementConstructed));
    m_kOnImprovementPillagedHandle = signals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementPillaged));
    m_kOnImprovementRepairedHandle = signals.OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementRepaired));
    m_kOnImprovementDestroyedHandle = signals.OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementDestroyed));
    m_kOnImprovementDestroyedByUnitHandle = signals.OnImprovementDestroyedByUnit.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementDestroyedByUnit));
    m_kOnTechResearchedHandle = signals.OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnTechResearched));
    m_kOnCityTransferredHandle = signals.OnCityTransferred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCityTransferred));
    m_kOnResourceVisibilityChanged = signals.OnTileResourceVisibilityChanged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnResourceVisibilityChanged));
}

// Linux XP2 RVA 0x2646f40
void Manager::Reset() {
    m_iNumResources = static_cast<int>(Definitions::GetResourceDefinitions().GetCount());
    m_aResourceMonopolies.edit().clear();
    m_aResourceMonopolies.edit().resize(static_cast<std::uint64_t>(m_iNumResources));
    auto&& r_ = m_aMapResources.edit();
    r_.clear();
    r_.resize(static_cast<unsigned int>(m_iNumResources));
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerControlledResources.edit().resize(64);
    for (uint i = 0; i < m_aPlayerControlledResources.get().size(); ++i)
        m_aPlayerControlledResources.edit()[i].resize(static_cast<unsigned int>(m_iNumResources));
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
}

// Linux XP2 RVA 0x2647070
bool Manager::InitializeVisualState(GameCore::Game::Component::VisualStateSequence sequence) {
    return RestoreVisualState(sequence);
}

// Linux XP2 RVA 0x2647080
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence sequence) {
    if (IsActive()) {
        if (sequence != GameCore::Game::Component::VisualStateSequence::PostPlayer) return true;
        const GameCore::Map::Instance & kMap = Map::GetInstance();
        const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
        int iResourceCount;
        unsigned int iResourceHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
        int i;
        for (i = 0; i < m_iNumResources; ++i) {
            iResourceCount = kMap.GetResourceCount(static_cast<GameCore::ResourceTypes>(i));
            m_aMapResources.edit()[static_cast<unsigned int>(i)] = iResourceCount;
            if (iResourceCount <= 0) continue;
            const GameCore::Definition::Resource * resource =
                kResources.At(static_cast<unsigned int>(i));
            if (resource->GetResourceClassTypeHash() != iResourceHash) continue;
            HandleLogging(::String::Basic("Initial Resources"),
                          static_cast<GameCore::ResourceTypes>(i), iResourceCount,
                          GameCore::PlayerTypes(-1));
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x26472e0
void Manager::CalculatePlayerControlledResources() {
    GameCore::Player::Manager & playerManager = Context::Globals::GetPlayerManager();
    const GameCore::Map::Instance & map = Map::GetInstance();
    for (GameCore::Player::Instance * player : playerManager.GetAliveMajors()) {
        if (!player || !IsAllowedToUse(player->GetID())) continue;
        const unsigned int playerIndex = static_cast<unsigned int>(player->GetID());
        if (playerIndex < m_aPlayerControlledResources.get().size()) {
            eastl::vector<int, eastl::allocator> & controlled =
                m_aPlayerControlledResources.edit()[playerIndex];
            eastl::fill<int*, int>(controlled.begin(), controlled.end(), 0);
            const GameCore::Player::Resources & resources = player->GetResources();
            for (const GameCore::City::Instance & city : player->GetCities()) {
                const auto& cityPlots = map.GetCityPlots();
                GameCore::Map::CityPlotArray plots;
                GameCore::Player::CityID cityID(player->GetID(), city.GetID());
                cityPlots.GetPurchasedPlots(cityID, plots);
                for (int plotIndex : plots) {
                    const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
                    if (plot) {
                        const GameCore::ResourceTypes resource = plot->GetResourceType();
                        if (resource != GameCore::ResourceTypes::NO_RESOURCE && resources.IsResourceExtractableAt(plot)) {
                            const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                            if (resourceIndex < controlled.size()) ++controlled[resourceIndex];
                        }
                    }
                }
            }
            for (GameCore::Player::Instance * cityState : playerManager.GetAliveMinors()) {
                if (!cityState) continue;
                const GameCore::PlayerTypes suzerain = cityState->GetInfluence().GetSuzerain();
                if (suzerain == GameCore::PlayerTypes::NO_PLAYER || suzerain != player->GetID()) continue;
                const GameCore::Player::Resources & cityStateResources = cityState->GetResources();
                for (const GameCore::City::Instance & city : cityState->GetCities()) {
                    const auto& cityPlots = map.GetCityPlots();
                    GameCore::Map::CityPlotArray plots;
                    GameCore::Player::CityID cityID(cityState->GetID(), city.GetID());
                    cityPlots.GetPurchasedPlots(cityID, plots);
                    for (int plotIndex : plots) {
                        const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
                        if (!plot) continue;
                        const GameCore::ResourceTypes resource =
                            cityStateResources.GetVisibleResource(plot->GetResourceType());
                        const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                        if (resource != GameCore::ResourceTypes::NO_RESOURCE &&
                            resourceIndex < controlled.size() && controlled[resourceIndex] > 0)
                            ++controlled[resourceIndex];
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2647770
void Manager::CalculateResourceMonopolies() {
    GameCore::Player::Manager & playerManager = Context::Globals::GetPlayerManager();
    GameCore::Map::GetInstance();
    for (int i = 0; i < m_iNumResources; ++i) {
        for (GameCore::Player::Instance * player : playerManager.GetAliveMajors()) {
            if (!player) continue;
            const GameCore::PlayerTypes playerID = player->GetID();
            const int controlled = m_aPlayerControlledResources.get()[static_cast<unsigned int>(playerID)]
                [static_cast<unsigned int>(i)];
            if (HasResourceMonopolyOf(playerID, static_cast<GameCore::ResourceTypes>(i))) {
                const ::Types::Vector<ResourceMonopolySummary,
                    ::Types::LinearAlloc::Default<1, 0> > & summaries = m_aResourceMonopolies.get();
                if (static_cast<unsigned int>(i) >= summaries.size()) continue;
                if (static_cast<unsigned int>(playerID) >= m_aPlayerControlledResources.get().size()) continue;
                if (summaries[static_cast<std::uint64_t>(i)].m_ePlayer ==
                    GameCore::PlayerTypes::NO_PLAYER) {
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                    Context::Globals::GetGame()->GetSignals().OnResourceMonopolyGained.Dispatch(playerID,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Gained"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                } else if (summaries[static_cast<std::uint64_t>(i)].m_ePlayer != playerID) {
                    const GameCore::PlayerTypes previous =
                        summaries[static_cast<std::uint64_t>(i)].m_ePlayer;
                    GameCore::Game::Signals & gameSignals =
                        Context::Globals::GetGame()->GetSignals();
                    gameSignals.OnResourceMonopolyLost.Dispatch(previous,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Lost"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, previous);
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                    gameSignals.OnResourceMonopolyGained.Dispatch(playerID,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Gained"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                } else {
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                }
            } else if (m_aResourceMonopolies.get()[static_cast<std::uint64_t>(i)].m_ePlayer == playerID) {
                m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer =
                    GameCore::PlayerTypes::NO_PLAYER;
                m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = 0;
                // XP2 dispatches the gained signal here even though the log records a loss.
                Context::Globals::GetGame()->GetSignals().OnResourceMonopolyGained.Dispatch(playerID,
                    static_cast<GameCore::ResourceTypes>(i));
                HandleLogging(::String::Basic("Monopoly Lost"),
                    static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
            }
        }
    }
}

// Linux XP2 RVA 0x2647b60
void Manager::OnImprovementConstructed(
    GameCore::Map::Plot::Instance * plot,
    const GameCore::ImprovementInitializationParameters & parameters) {
    RecalculateValues();
    const auto eImprovement = parameters.m_eType;
    const auto& improvement = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
    if (!improvement) return;
    const auto& improvementModes = Definitions::GetImprovement_MODEDefinitions();
    const auto& mode = improvementModes.Find(improvement->GetTypeHash());
    if (mode && mode->IsIndustry()) {
        EstablishIndustry(parameters.m_eBuilder, plot->GetLocation());
        return;
    }
    if (mode && mode->IsCorporation()) {
        FoundCorporation(parameters.m_eBuilder, plot->GetLocation());
        return;
    }
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    const GameCore::Definition::Resource * resourceInfo =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
    if (CanHaveIndustry(parameters.m_eBuilder, resource, nullptr)) {
        Localization::String message;
        message = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_MESSAGE");
        Localization::String summary;
        summary = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_SUMMARY");
        summary << Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
        ::String::Basic icon("[ICON_");
        icon.Append(resourceInfo->GetTypeName());
        icon.AppendLiteral<2>("]");
        summary << icon.c_str();
        summary << resourceInfo->GetName();
        Reporting::Notification::Send(plot->GetOwner(),
            0xa31cad92u, plot->GetLocation(), message, summary);
    }
    if (!CanHaveCorporation(parameters.m_eBuilder, resource, nullptr)) return;
    const GameCore::PlayerTypes current = GetCorporationPlayer(resource);
    if (current != GameCore::PlayerTypes::NO_PLAYER) {
        const int currentControlled = GetNumControlledResources(current, resource);
        const int potentialControlled = GetNumControlledResources(parameters.m_eBuilder, resource);
        if (currentControlled < potentialControlled) {
            const auto* const takeoverResource = Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_TAKEOVER_MESSAGE");
            Localization::String summary;
            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_TAKEOVER_SUMMARY");
            ::String::Basic icon("[ICON_");
            icon.Append(takeoverResource->GetTypeName());
            icon.AppendLiteral<2>("]");
            summary << icon.c_str();
            summary << takeoverResource->GetName();
            Reporting::Notification::Send(parameters.m_eBuilder,
                0x013eb5b8u, message, summary, Data::TypedVariantVectorMap(nullptr));
        }
    } else {
        Localization::String message;
        message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_MESSAGE");
        Localization::String summary;
        summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_SUMMARY");
        summary << Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
        ::String::Basic icon("[ICON_");
        icon.Append(resourceInfo->GetTypeName());
        icon.AppendLiteral<2>("]");
        summary << icon.c_str();
        summary << resourceInfo->GetName();
        Reporting::Notification::Send(plot->GetOwner(),
            0x9f2162f6u, plot->GetLocation(), message, summary);
    }
}

// Linux XP2 RVA 0x2648580
void Manager::OnTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes tech) {
    if (!player) return;
    const unsigned int requiredIndustryTechHash = Utilities::MakeHash("TECH_CURRENCY");
    const unsigned int requiredCorporationTechHash = Utilities::MakeHash("TECH_CURRENCY");
    const GameCore::Definition::Technology * technology =
        Definitions::GetTechnologyDefinitions().At(static_cast<unsigned int>(tech));
    const GameCore::Definition::ResourceCollection & resources = Definitions::GetResourceDefinitions();
    const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
    if (!technology) return;
    if (technology->GetTypeHash() == requiredIndustryTechHash) {
        for (const GameCore::Definition::Resource * resource : resources) {
            if (resource->GetResourceClassTypeHash() != luxuryHash) continue;
            if (!CanHaveIndustry(player->GetID(),
                    static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), nullptr)) continue;
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_MESSAGE");
            Localization::String summary;
            summary = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_SUMMARY");
            summary << Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
            ::String::Basic icon("[ICON_");
            icon.Append(resource->GetTypeName());
            icon.AppendLiteral<2>("]");
            summary << icon.c_str();
            summary << resource->GetName();
            Reporting::Notification::Send(
                player->GetID(), 0xa31cad92u,
                message, summary, Data::TypedVariantVectorMap(nullptr));
        }
    }
    if (technology->GetTypeHash() == requiredCorporationTechHash) {
        for (const GameCore::Definition::Resource * resource : resources) {
            if (resource->GetResourceClassTypeHash() != luxuryHash) continue;
            if (!CanHaveCorporation(player->GetID(),
                    static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), nullptr)) continue;
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_MESSAGE");
            Localization::String summary;
            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_SUMMARY");
            summary << Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
            ::String::Basic icon("[ICON_");
            icon.Append(resource->GetTypeName());
            icon.AppendLiteral<2>("]");
            summary << icon.c_str();
            summary << resource->GetName();
            Reporting::Notification::Send(
                player->GetID(), 0x9f2162f6u,
                message, summary, Data::TypedVariantVectorMap(nullptr));
        }
    }
}

// Linux XP2 RVA 0x26471e0
void Manager::HandleLogging(::String::Basic eventType, GameCore::ResourceTypes resource, int amount,
                            GameCore::PlayerTypes player) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x3a65e180u);
    if (log && log->IsEnabled() && resource != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto* resourceInfo = Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
        log->Message("%d, %s, %s, %d, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     eventType.c_str(), resourceInfo->GetName(), amount,
                     GameCore::Player::Manager::GetInstance().GetCivilizationName(player));
    }
}

// Linux XP2 RVA 0x2648ce0
void Manager::FoundCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    if (player != GameCore::PlayerTypes::NO_PLAYER && location.IsValid()) {
        const GameCore::Map::Instance * map = Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
            for (auto* it = m_aPlayerCorporations.edit().begin(); it != m_aPlayerCorporations.edit().end();) {
                bool mustIncrementIterator = true;
                if (it->m_eResource == resource) {
                    const GameCore::PlayerTypes previousOwner = it->m_ePlayer;
                    GameCore::PlotCoord previousLocation = it->m_kLocation;
                    ::String::BasicU8 corporationName = it->m_sName;
                    const GameCore::ImprovementTypes improvement =
                        map->GetPlot(previousLocation)->GetImprovementType();
                    if (improvement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                        // The callback removes the current corporation.
                        mustIncrementIterator = false;
                        GameCore::Map::Improvement::Builder & builder =
                            Context::Globals::EditMap()->GetImprovementBuilder();
                        builder.SetImprovementType(previousLocation.x, previousLocation.y,
                                                   GameCore::ImprovementTypes::NO_IMPROVEMENT, previousOwner,
                                                   GameCore::DirectionTypes::NO_DIRECTION, false);
                        const int controlled = GetNumControlledResources(previousOwner, resource);
                        Reporting::Event::Send(0x92fe2b1fu,
                                               previousLocation, static_cast<int>(previousOwner),
                                               static_cast<int>(resource), controlled);
                        const GameCore::Definition::Resource * resourceInfo =
                            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
                        if (resourceInfo) {
                            Localization::String message;
                            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_LOST_MESSAGE");
                            Localization::String summary;
                            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_LOST_SUMMARY");
                            const GameCore::CivilizationTypes civilizationType =
                                Context::Globals::GetPlayer(player).GetCivilizationType();
                            const GameCore::Definition::Civilization * civilization =
                                Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned int>(civilizationType));
                            if (civilization) summary << civilization->GetName();
                            ::String::Basic resourceIcon("[ICON_");
                            resourceIcon.Append(resourceInfo->GetTypeName());
                            resourceIcon.AppendLiteral<2>("]");
                            summary << resourceIcon.c_str();
                            summary << resourceInfo->GetName();
                            summary << corporationName.c_str();
                            Reporting::Notification::Send(
                                previousOwner, 0x4e8a93d6u,
                                previousLocation, message, summary);
                        }
                    }
                }
                if (mustIncrementIterator) ++it;
            }
            PlayerCorporation corporation;
            corporation.m_ePlayer = player;
            corporation.m_eResource = resource;
            corporation.m_bDisabled = false;
            corporation.m_kLocation = location;
            m_aPlayerCorporations.edit().push_back(corporation);
            const int controlled = GetNumControlledResources(player, resource);
            Reporting::Event::Send(0xe5612b81u, location,
                                   static_cast<int>(player), static_cast<int>(resource), controlled);
        }
    }
}

// Linux XP2 RVA 0x2649140
bool Manager::CanHaveIndustry(GameCore::PlayerTypes player, GameCore::ResourceTypes resource,
                              GameCore::Unit::Operations::ResultsType * results) const {
    if (player != GameCore::PlayerTypes::NO_PLAYER && IsAllowedToUse(player)) {
        for (const PlayerIndustry industry : m_aPlayerIndustries.get()) {
            if (industry.m_ePlayer == player && industry.m_eResource == resource) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_RESOURCE_INDUSTRY");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        for (const PlayerCorporation corporation : m_aPlayerCorporations.get()) {
            if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_RESOURCE_CORPORATION");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        const auto& resourceInfo =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
        const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(player);
        const GameCore::Player::Techs & kPlayerTechs = kPlayer.GetTechs();
        const GameCore::Definition::TechnologyCollection & technologies =
            Definitions::GetTechnologyDefinitions();
        const unsigned int requiredIndustryTechHash = Utilities::MakeHash("TECH_CURRENCY");
        auto requiredTech = std::find_if(technologies.begin(), technologies.end(),
            [&requiredIndustryTechHash](const GameCore::Definition::Technology * const & technology) {
                return technology->GetTypeHash() == requiredIndustryTechHash;
            });
        bool bHasTech = false;
        if (requiredTech != technologies.end())
            bHasTech = kPlayerTechs.HasTech(
                static_cast<GameCore::TechTypes>((*requiredTech)->GetCollectionIndex()));
        if (!bHasTech) return false;
        if (resource != GameCore::ResourceTypes::NO_RESOURCE &&
            static_cast<int>(resource) < m_iNumResources) {
            // Reset sizes the player rows from the dense definition collection.
            const unsigned int playerIndex = static_cast<unsigned int>(player);
            if (playerIndex < m_aPlayerControlledResources.get().size()) {
                const auto& controlledResources = m_aPlayerControlledResources.get()[playerIndex];
                const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                if (resourceIndex < controlledResources.size()) {
                    const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
                    const unsigned int classHash = Utilities::MakeHash(resourceInfo->GetResourceClassType());
                    const int required = Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
                    if (controlledResources[resourceIndex] >= required && luxuryHash == classHash) return true;
                    if (results) {
                        if (luxuryHash == classHash) {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_RESOURCE_AMOUNT");
                            message << required;
                            message << controlledResources[resourceIndex];
                            Reporting::AddString(*results, 0x87150719u, message);
                        } else {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_RESOURCE_CLASS");
                            Reporting::AddString(*results, 0x87150719u, message);
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264a730
bool Manager::CanCreateIndustryAt(
    GameCore::PlayerTypes player, GameCore::ImprovementTypes improvementType,
    const GameCore::Map::Plot::Instance * plot,
    GameCore::Unit::Operations::ResultsType * results) const {
    if (!IsAllowedToUse(player)) return false;
    if (player != GameCore::PlayerTypes::NO_PLAYER && plot) {
        if (plot->GetOwner() != player) return false;
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (CanHaveIndustry(player, resource, results)) {
            const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(owningCity);
            if (improvementType != GameCore::ImprovementTypes::NO_IMPROVEMENT && city != nullptr) {
                const GameCore::Map::Instance & map = Map::GetInstance();
                const GameCore::Map::CityPlots & cityPlots = map.GetCityPlots();
                GameCore::Map::CityPlotArray plots;
                cityPlots.GetPurchasedPlots(owningCity, plots);
                for (int plotIndex : plots) {
                    const GameCore::Map::Plot::Instance * cityPlot = map.GetPlot(plotIndex);
                    if (cityPlot) {
                        GameCore::Player::CityID cityID = cityPlot->GetCityAttributes().GetOwningCity();
                        if (cityID.GetPlayer() != player || cityID.GetID() != city->GetID()) {
                            continue;
                        }
                        GameCore::ImprovementTypes cityImprovement = cityPlot->GetImprovementType();
                        if (cityImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                            continue;
                        }
                        const auto& cityDefinition =
                            Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(cityImprovement));
                        const auto& cityMode =
                            Definitions::GetImprovement_MODEDefinitions().Find(cityDefinition->GetTypeHash());
                        if (cityMode) {
                            if (cityMode->IsIndustry() || cityMode->IsCorporation()) {
                                if (results) {
                                    Localization::String message = Localization::Lookup(
                                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_CITY_INDUSTRY");
                                    Reporting::AddString(*results, 0x87150719u, message);
                                }
                                return false;
                            }
                        }
                    }
                }
                const auto& improvement =
                    Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
                const auto& mode =
                    Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
                if (mode && mode->IsIndustry()) {
                    const auto& validResources = improvement->GetValidResources();
                    for (const auto* validResource : validResources) {
                        const auto type = static_cast<GameCore::ResourceTypes>(
                            validResource->GetResourceReference()->GetCollectionIndex());
                        if (type == resource) return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264ad20
bool Manager::CanCreateNewProduct(
    GameCore::PlayerTypes, GameCore::ResourceTypes resourceType) const {
    const GameCore::Definition::Resource * resource =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType));
    const int resourceTypeHash = resource->GetTypeHash();
    const GameCore::Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & mappings =
        Definitions::GetGreatWork_ImprovementTypeDefinitions();
    int matchingProducts = 0;
    for (auto* const& greatWork : greatWorks) {
        if (GameCore::Definition::Utility::NameToGreatWorkObjectType(
                greatWork->GetGreatWorkObjectTypeHash()) !=
            GameCore::GREATWORKOBJECT_PRODUCT) continue;
        if (GameCore::Game::Culture::Get().HasGreatWorkBeenCreated(
                static_cast<GameCore::GreatWorkTypes>(greatWork->GetCollectionIndex()))) continue;
        const GameCore::Definition::GreatWork_ImprovementType * mapping =
            mappings.Find(greatWork->GetTypeHash());
        if (!mapping) continue;
        mapping->GetResourceTypeHash();
        matchingProducts += mapping->GetResourceTypeHash() == resourceTypeHash;
    }
    return matchingProducts > 0;
}

// Linux XP2 RVA 0x264b5d0
bool Manager::HasAvailableBuildingForProduct(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const GameCore::Player::Instance & playerInstance = Context::Globals::GetPlayer(player);
    const GameCore::Player::Cities & cities = playerInstance.GetCities();
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city = cities.begin();
    const RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator end = cities.end();
    for (; city != end; ++city) {
        const GameCore::City::Instance & cityInstance = *city;
        if (cityInstance.GetBuildings().GetNumFreeSlots(
                GameCore::GREATWORKSLOT_PRODUCT) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264ae20
bool Manager::GrantRandomProduct(
    GameCore::PlayerTypes actingPlayer, GameCore::City::Instance * origin,
    GameCore::ResourceTypes resourceType) {
    auto random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<int, 1> candidates;
    const uint32_t resourceTypeHash =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType))->GetTypeHash();
    [[maybe_unused]] const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    [[maybe_unused]] const auto& improvementModeDefinitions = Definitions::GetImprovement_MODEDefinitions();
    const GameCore::Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & mappings =
        Definitions::GetGreatWork_ImprovementTypeDefinitions();
    if (origin) {
        for (auto* const& greatWork : greatWorks) {
            if (GameCore::Definition::Utility::NameToGreatWorkObjectType(
                    greatWork->GetGreatWorkObjectTypeHash()) !=
                GameCore::GREATWORKOBJECT_PRODUCT) continue;
            if (GameCore::Game::Culture::Get().HasGreatWorkBeenCreated(
                    static_cast<GameCore::GreatWorkTypes>(greatWork->GetCollectionIndex()))) continue;
            const GameCore::Definition::GreatWork_ImprovementType * mapping =
                mappings.Find(greatWork->GetTypeHash());
            if (!mapping) continue;
            [[maybe_unused]] const uint32_t greatWorkResourceHash = mapping->GetResourceTypeHash();
            if (static_cast<uint32_t>(mapping->GetResourceTypeHash()) != resourceTypeHash) continue;
            candidates.push_back(static_cast<int>(greatWork->GetCollectionIndex()), 1);
        }
        if (candidates.size() > 0) {
            const int selected = candidates.ChooseAtRandom(&random, "Choosing a Corporation Product");
            ::String::Basic corporation("Corporation");
            const int greatWorkIndex = GameCore::Game::Culture::Edit().FindOrAddGreatWork(
                static_cast<GameCore::GreatWorkTypes>(selected));
            GameCore::BuildingTypes building = static_cast<GameCore::BuildingTypes>(-1);
            const GameCore::GreatWorkListIndex listIndex =
                static_cast<GameCore::GreatWorkListIndex>(greatWorkIndex);
            if (origin->GetBuildings().CanAddGreatWork(listIndex, &building)) {
                const int slot = origin->GetBuildings().GetFreeSlot(building);
                if (slot >= 0) {
                    GameCore::Game::Culture & culture = GameCore::Game::Culture::Edit();
                    const int index = culture.FindOrAddGreatWork(
                        static_cast<GameCore::GreatWorkTypes>(selected));
                    culture.SetGreatWorkPlayer(index, actingPlayer);
                    origin->EditBuildings().AddGreatWorkToSlot(
                        static_cast<GameCore::GreatWorkListIndex>(index), building, slot);
                    if (building != static_cast<GameCore::BuildingTypes>(-1)) {
                        auto& gameSignals = Context::Globals::GetGame()->GetSignals();
                        gameSignals.OnGreatWorkAdded.Dispatch(
                            origin, static_cast<GameCore::GreatWorkTypes>(selected));
                        const GameCore::Player::CityID cityID(actingPlayer, origin->GetID());
                        Reporting::Event::Send(
                            0x1a71e9f0u, cityID,
                            origin->GetLocation(), static_cast<int>(building), index);
                        const auto& works = Definitions::GetGreatWorkDefinitions();
                        const auto& buildings = Definitions::GetBuildingDefinitions();
                        Localization::String summary;
                        summary = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_SUMMARY");
                        summary << works.At(static_cast<uint>(selected))->GetName();
                        summary << buildings.At(static_cast<uint>(building))->GetName();
                        summary << origin->GetName();
                        Localization::String message;
                        message = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_MESSAGE");
                        Reporting::Notification::Send(
                            origin->GetOwner(), 0x3fa86954u,
                            message, summary, Data::TypedVariantVectorMap(nullptr));
                        return true;
                    }
                }
            }
            GameCore::Player::Instance & player = Context::Globals::EditPlayer(origin->GetOwner());
            for (GameCore::City::Instance & cityInstance : player.EditCities()) {
                if (cityInstance.GetID() == origin->GetID()) continue;
                if (cityInstance.GetBuildings().CanAddGreatWork(listIndex, &building)) {
                    const int slot = cityInstance.GetBuildings().GetFreeSlot(building);
                    if (slot >= 0) {
                        cityInstance.EditBuildings().AddGreatWorkToSlot(listIndex, building, slot);
                        if (building != static_cast<GameCore::BuildingTypes>(-1)) {
                            auto& gameSignals = Context::Globals::GetGame()->GetSignals();
                            gameSignals.OnGreatWorkAdded.Dispatch(
                                &cityInstance, static_cast<GameCore::GreatWorkTypes>(selected));
                            const GameCore::Player::CityID cityID(actingPlayer, cityInstance.GetID());
                            Reporting::Event::Send(
                                0x1a71e9f0u, cityID,
                                cityInstance.GetLocation(), static_cast<int>(building), greatWorkIndex);
                            const auto& works = Definitions::GetGreatWorkDefinitions();
                            const auto& buildings = Definitions::GetBuildingDefinitions();
                            Localization::String summary;
                            summary = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_SUMMARY");
                            summary << works.At(static_cast<uint>(selected))->GetName();
                            summary << buildings.At(static_cast<uint>(building))->GetName();
                            // The notification still names the originating city.
                            summary << origin->GetName();
                            Localization::String message;
                            message = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_MESSAGE");
                            Reporting::Notification::Send(
                                origin->GetOwner(), 0x3fa86954u,
                                message, summary, Data::TypedVariantVectorMap(nullptr));
                            return true;
                        }
                    }
                    break;
                }
            }
        }
    }
    return false;
}

} // namespace GameCore::Game::Economic

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::Economic {
Manager::~Manager() {}
}

namespace GameCore::Game::Economic {

void Manager::UnsubscribeFromSignals() {
    m_kOnImprovementConstructedHandle.Unsubscribe();
    m_kOnImprovementPillagedHandle.Unsubscribe();
    m_kOnImprovementRepairedHandle.Unsubscribe();
    m_kOnImprovementDestroyedHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnTechResearchedHandle.Unsubscribe();
    m_kOnCityTransferredHandle.Unsubscribe();
    m_kOnResourceVisibilityChanged.Unsubscribe();
}

int Manager::GetNumControlledResources(GameCore::PlayerTypes player,
                                       GameCore::ResourceTypes resource) const {
    return m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)]
        [static_cast<unsigned int>(resource)];
}

void Manager::GetMapResources(eastl::vector<int, eastl::allocator> & buffer) const {
    for (int i = 0; i < m_iNumResources; ++i) {
        int resource = m_aMapResources.get()[static_cast<unsigned int>(i)];
        buffer.push_back(std::move(resource));
    }
}

void Manager::GetResourceMonopolies(
    eastl::vector<ResourceMonopolySummary, eastl::allocator> & buffer) const {
    for (unsigned int i = 0; i < m_aResourceMonopolies.get().size(); ++i)
        buffer.push_back(m_aResourceMonopolies.get()[i]);
}

GameCore::PlayerTypes Manager::GetCorporationPlayer(GameCore::ResourceTypes resource) {
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_eResource == resource) player = corporation.m_ePlayer;
    return player;
}

bool Manager::HasIndustryOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player && industry.m_eResource == resource) return true;
    return false;
}

void Manager::EstablishIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        industry.m_bDisabled = false;
        m_aPlayerIndustries.edit().push_back(industry);
    }
    HandleLogging(::String::Basic("Industry Established"), resource, 2, player);
}

void Manager::DeactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = true;
            return;
        }
    }
}

void Manager::ReactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = false;
            return;
        }
    }
}

void Manager::RemoveIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerIndustries.edit().begin();
         iterator != m_aPlayerIndustries.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerIndustries.edit().erase(iterator);
            return;
        }
    }
}

void Manager::RemoveCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerCorporations.edit().begin();
         iterator != m_aPlayerCorporations.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerCorporations.edit().erase(iterator);
            return;
        }
    }
}

// Linux XP2 RVA 0x2649e50
void Manager::OnPlotAnnexed(GameCore::PlayerTypes player, GameCore::City::Instance *,
                            GameCore::Map::Plot::Instance * plot, GameCore::Player::CityID) {
    if (player == GameCore::PlayerTypes::NO_PLAYER || !plot) return;
    const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
    if (owningCity.GetPlayer() == player) return;
    const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
    if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode || !mode->IsIndustry() || !HasIndustryOf(player, plot->GetResourceType())) return;
    return Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
        plot->GetLocation().x, plot->GetLocation().y,
        GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
        GameCore::DirectionTypes::NO_DIRECTION, false);
}

// Linux XP2 RVA 0x264a470
bool Manager::HasResourceMonopoly(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator> & controlled =
        m_aPlayerControlledResources.get();
    const unsigned int playerIndex = static_cast<unsigned int>(player);
    if (playerIndex >= controlled.size()) return false;
    const eastl::vector<int, eastl::allocator> & resources = controlled[playerIndex];
    for (unsigned int i = 0; i < resources.size(); ++i) {
        if (i >= m_aMapResources.get().size()) continue;
        const FixedPointT<8> worldAmount(m_aMapResources.get()[i]);
        if (!(worldAmount > FixedPointT<8>(0))) continue;
        int requiredAmount = 1;
        if (worldAmount > FixedPointT<8>(1)) {
            const float requiredPercent = static_cast<float>(
                Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
            requiredAmount = (worldAmount * FixedPointT<8>(requiredPercent)).AsInt();
        }
        if (resources[i] >= requiredAmount) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264abb0
bool Manager::HasIndustry(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) return true;
    return false;
}

// Linux XP2 RVA 0x264ac00
bool Manager::HasCorporation(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) return true;
    return false;
}

// Linux XP2 RVA 0x264acc0
bool Manager::CityHasImprovementType(const GameCore::City::Instance * city,
                                     GameCore::ImprovementTypes improvement) const {
    const int count = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < count; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::ImprovementTypes plotImprovement = plot->GetImprovementType();
        if (plotImprovement == improvement)
            if (plotImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264b860
bool Manager::IsResourceMonopoly(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size() &&
        m_aResourceMonopolies.get()[index].m_ePlayer != GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x264b8a0
GameCore::PlayerTypes Manager::GetResourceMonopolyPlayer(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size()
        ? m_aResourceMonopolies.get()[index].m_ePlayer : GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x264bbe0
const ::String::BasicU8 Manager::GetCorporationName(GameCore::PlayerTypes player,
                                                    GameCore::ResourceTypes resource) const {
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource &&
            corporation.m_sName != String::Base<String::UTF8>::EmptyString)
            return corporation.m_sName;
    return ::String::BasicU8(String::Base<String::UTF8>::EmptyString);
}

} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bd80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::ResourceMonopolySummary & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x264be20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game::Economic {

PlayerCorporation::PlayerCorporation()
    : m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_eResource(GameCore::ResourceTypes::NO_RESOURCE),
      m_bDisabled(false),
      m_kLocation(),
      m_sName(String::Base<String::UTF8>::EmptyString) {}
}
#include "Reconstruction/src/AutoVariable/ToString.inl"
namespace GameCore::Game::Economic {
inline AutoVariableString PlayerCorporation::toString() const {
    AutoVariableString text;
    text += "m_ePlayer: ";
    text << m_ePlayer;
    text += "m_eResource: ";
    text << m_eResource;
    text += "m_bDisabled: ";
    text << m_bDisabled;
    text += "m_kLocation: ";
    text << m_kLocation;
    text += "m_sName: ";
    text += m_sName.c_str();
    return text;
}

} // namespace GameCore::Game::Economic
