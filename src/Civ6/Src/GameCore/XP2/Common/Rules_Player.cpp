#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"

namespace GameCore::Rules::Players {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf12f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Player.cpp"),
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf1370
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf1380
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xe6f44243) return true;
    return false;
}

// Linux XP2 RVA 0x2bf13a0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe6f44243; }

// Linux XP2 RVA 0x2bf13e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf1400
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf1420
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf1450
void GameCore::Rules::Players::Instance::CityDestroyed(Player::Instance*, const City::Instance*) {
    WorldBuilder::Manager::GetInstance().IsActive();
}

// Linux XP2 RVA 0x2bf1460
void GameCore::Rules::Players::Instance::CityLiberated(
    GameCore::Player::Instance* pkPlayer, const GameCore::City::Instance* pkCity, int iReason) {
    if (!pkPlayer || !pkCity) return;
    if (pkPlayer->GetID() != pkCity->GetOwner()) return;
    if (pkPlayer->IsAlive()) return;
    if (!pkPlayer->WasEverAlive()) return;

    pkPlayer->SetAlive(true);
    if (auto* city = GameCore::City::CManager::EditCity(pkCity->GetComponentID())) {
        pkPlayer->EditCities().AddPalace(city);
        city->EditBuildQueue().CheckProduction();
    }

    GameCore::Reporting::Event::Type event(0xad6c0a71, iReason);
    GameCore::Reporting::Value value(0xf06a2af2, static_cast<int32>(pkPlayer->GetID()));
    GameCore::Reporting::Event::Send(event, value);
}

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf1580
bool Instance::CanSetOriginalCapital(const GameCore::Player::Instance* pkPlayer,
                                     const GameCore::City::Instance*) {
    if (pkPlayer) return pkPlayer->GetCities().GetOriginalCapitalCity() == nullptr;
    return false;
}

// Linux XP2 RVA 0x2bf15b0
void Instance::PlayerDefeated(GameCore::Player::Instance* pkPlayer, GameCore::PlayerTypes player,
                              GameCore::DefeatTypes) {
    if (player != pkPlayer->GetID()) return;

    pkPlayer->SetAlive(false);
    {
        GameCore::Player::Units& units = pkPlayer->EditUnits();
        auto unit = units.begin();
        const auto unitEnd = units.end();
        while (unit != unitEnd) {
            GameCore::Unit::Instance* current = &*unit;
            pkPlayer->EditUnits().DelayedDestroy(current);
            ++unit;
        }
    }

    const auto* parameters = GameCore::Context::Globals::GetParameters();
    if (!parameters->COMBAT_CITIES_OCCUPIED_FOREVER()) {
        const GameCore::Player::List& players = GameCore::Player::Manager::GetInstance().EditAliveMajors();
        auto playerIt = players.begin();
        const auto playerEnd = players.end();
        while (playerIt != playerEnd) {
            GameCore::Player::Instance* major = *playerIt;
            GameCore::Player::Cities& cities = major->EditCities();
            auto city = cities.Begin();
            while (city != cities.End()) {
                if (city->IsOccupied(true) && city->GetOwnerBeforeOccupation() == player) {
                    city->SetOccupied(false);
                    GameCore::City::Instance* liberated = cities.Find(city->GetID());
                    if (liberated) {
                        GameCore::Context::Globals::GetGame()->GetSignals().OnCityCeded.Dispatch(
                            player, liberated);
                    }
                }
                ++city;
            }
            ++playerIt;
        }
    }

    pkPlayer->EditEspionage().ReturnAllCapturedSpies();
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Dispatch(pkPlayer);
    GameCore::Player::Processor::SetTurnComplete(
        *pkPlayer, true,
        static_cast<GameCore::Events::TurnRequest::RequestSubTypes>(0xb6fa1284));
    if (pkPlayer->IsTurnActive()) GameCore::Game::GetInstance().Update();
}

// Linux XP2 RVA 0x2bf1820
bool Instance::CanRaze(const GameCore::City::Instance* pkCity, GameCore::PlayerTypes conqueror) {
    if (GameCore::Context::Globals::GetParameters()->COMBAT_RAZE_ANY_CITY()) return true;

    const GameCore::PlayerTypes original = pkCity->GetOriginalOwner();
    const GameCore::PlayerTypes previous = pkCity->GetOwnerBeforeOccupation();
    if (conqueror == static_cast<GameCore::PlayerTypes>(-1)) conqueror = pkCity->GetOwner();
    if (pkCity->IsOriginalCapital() && GameCore::Context::Globals::GetPlayer(original).IsMajor()) return false;
    if (original == conqueror || previous == conqueror) return false;

    const GameCore::Player::Instance* owner = &GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
    if (owner->GetDiplomacy().HasAllied(original)) return false;
    return !owner->GetDiplomacy().HasAllied(previous);
}

// Linux XP2 RVA 0x2bf18f0
Localization::String Instance::GetWarmongerLevel(int iWarmongerPoints) {
    Localization::String result;
    const auto& eras = GameCore::Definitions::GetEraDefinitions();
    for (const GameCore::Definition::Era* current : eras) {
        if (current->GetWarmongerPoints() >= iWarmongerPoints) {
            return current->GetWarmongerLevelDescription();
        }
        result = current->GetWarmongerLevelDescription();
    }
    return result;
}

// Linux XP2 RVA 0x2bf19d0
bool Instance::IsAllowedToWorkFallout(GameCore::PlayerTypes ePlayer, int iPlotIndex) {
    const auto& fallout = GameCore::Game::Fallout::Manager::GetInstance();
    if (!fallout.GetFalloutPreventsWork(iPlotIndex)) return true;

    const GameCore::Player::Instance* player = GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
    if (!player) return false;

    if (!player->GetDynamicProperties().GetVariant(0x231d1d4e) &&
        player->GetDynamicProperties().GetVariant(0xb88c66f5)) {
        const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
        if (plot) plot->GetImprovementType();
    }
    return true;
}

// Linux XP2 RVA 0x2bf1a80
void Instance::OnPlotVisibilityChanged(const GameCore::Map::Plot::Instance* pkPlot,
                                       const GameCore::Player::Instance* pkPlayer,
                                       GameCore::Player::ComponentID kRevealedBy,
                                       GameCore::PlayerTypes, bool) {
    if (!pkPlayer || !pkPlayer->IsMajor()) return;

    const int player = static_cast<int>(pkPlayer->GetID());
    const GameCore::CivilizationTypes civilization = pkPlayer->GetCivilizationType();
    const int plotIndex = pkPlot->GetIndex();
    GameCore::Unit::Instance* unit = nullptr;
    if (kRevealedBy.GetType() == GameCore::Player::ComponentID::UNIT) {
        unit = GameCore::Unit::CManager::EditUnit(kRevealedBy);
    }

    if (GameCore::Map::Feature::Manager::Get().IsVolcano(plotIndex)) {
        const GameCore::CivilizationTypes discoverer = pkPlayer->GetCivilizationType();
        GameCore::Map::Feature::Manager::Edit().DiscoverVolcano(plotIndex, discoverer);
        if (unit) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnUnitDiscoveredVolcano.Dispatch(unit, plotIndex);
        }
        GameCore::Reporting::Event::Send(
            0x7d35ca0c, pkPlot->GetLocation(), player);
    }

    const auto* feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS_GRASSLAND"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                0xee846031, pkPlot->GetLocation(), player);
        }
    }

    feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS_PLAINS"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                0xee846031, pkPlot->GetLocation(), player);
        }
    }

    feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                0xee846031, pkPlot->GetLocation(), player);
        }
    }

    if (pkPlot->GetFeatureType() == static_cast<GameCore::FeatureTypes>(0x52b57726)) {
        GameCore::Reporting::Event::Send(
            0xee846031, pkPlot->GetLocation(), player);
    }

    feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_GEOTHERMAL_FISSURE"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                0x8bed8ec4, pkPlot->GetLocation(), player);
        }
    }

    if (pkPlot->IsRiver()) {
        GameCore::Map::River::Manager::Edit().DiscoverRiver(plotIndex, civilization);
    }

    GameCore::Map::Territory::Instance* territory =
        GameCore::Map::Territory::Container::Edit().EditAtPlot(pkPlot->GetLocation());
    if (territory && territory->GetName().IsEmpty()) {
        GameCore::Map::Terrain::Manager::Edit().DiscoverTerritory(territory, plotIndex, civilization);
    }
}

// Linux XP2 RVA 0x2bf13b0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf13f0
void GameCore::Rules::Players::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bf1410
void GameCore::Rules::Players::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf1de0
void Instance::PlayerIntroduced(GameCore::PlayerTypes ePlayer, GameCore::PlayerIntroductionTypes eReason) {
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        {
            GameCore::Reporting::Event::Type event(0xa4b6c9d5, static_cast<uint>(eReason));
            GameCore::Reporting::Value value(0xf06a2af2, static_cast<int32>(ePlayer));
            GameCore::Reporting::Event::Send(event, value);
        }
        const GameCore::Player::Instance* player =
            GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
        if (player) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Dispatch(player, eReason);
        }
    }
}

} // namespace GameCore::Rules::Players
