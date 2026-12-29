#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ArtifactExtracted.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/BeliefAddedToReligionMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/BuildingConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityBuiltMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityChangesReligionMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPopulationChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPowerGeneratedFromResource.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityTransferredMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CivicCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CoastalFloodMitigated.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CombatOccurredMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DiplomaticVPChanged.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DisloyalCityKeptMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DistrictConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/EmergencyEndedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GameEraChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernmentEnactedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernorAppointedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernorPromotedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/HeroCreated.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/HeroExpired.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ImprovementConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/InquisitionLaunchedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/NationalParkCreatedDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ProjectCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RandomEventSeaLevelDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ReligionFoundedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ResourceMonopolyGained.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RiverFloodMitigated.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RouteChangedDispatched.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TechCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TradingPostChangedDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitArmyFormedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCorpsFormedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCreatedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitPromotedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitTourismBombMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionBidSuccessful.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionVoteSuccessful.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "au/GameCore/Game/History/IHistoricMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Reconstruction/inc/GameCore/Game/History/OnGreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Game/History/OnGreatPersonCreated/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnFindNewContinent/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/Game/History/OnFindNewContinent/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "au/GameCore/Game/History/OnFindWonder/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnPantheonFounded/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/Game/History/OnPantheonFounded/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "au/GameCore/Game/History/OnPlayerGaveInfluenceToken/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "au/GameCore/Game/History/OnPlayerLevyMilitary/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnPlayersMet/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "au/GameCore/Game/History/OnPlayersMet/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnWarDeclared/Functions.hpp"
#include "au/GameCore/Game/History/OnWarDeclared/Functions.cpp.h"
#include "Reconstruction/inc/GameCore/Game/History/OnWorldCircumnavigated/Functions.hpp"
#include "au/GameCore/Game/History/OnWorldCircumnavigated/Functions.cpp.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/ArtifactExtracted.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "au/GameCore/Game/History/BeliefAddedToReligionMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/BuildingConstructedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "au/GameCore/Game/History/CityBuiltMomentDispatcher.cpp.h"
#include "au/GameCore/Game/History/CityChangesReligionMomentDispatcher.cpp.h"
#include "au/GameCore/Game/History/CityPopulationChangedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "au/GameCore/Game/History/CombatOccurredMomentDispatcher.cpp.h"
#include "au/GameCore/Game/History/DiplomaticVPChanged.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/Game/History/DistrictConstructedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "au/GameCore/Game/History/EmergencyEndedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/History/GovernmentEnactedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "au/GameCore/Game/History/GovernorPromotedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "au/GameCore/Game/History/GovernorAppointedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Game/History/ImprovementConstructedMomentDispatcher.cpp.h"
#include "au/GameCore/Game/History/InquisitionLaunchedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "au/GameCore/Game/History/ProjectCompletedMomentDispatcher.cpp.h"
#include "au/GameCore/Game/History/RandomEventSeaLevelDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "au/GameCore/Game/History/TechCompletedMomentDispatcher.cpp.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "au/GameCore/Game/History/UnitPromotedMomentDispatcher.cpp.h"
#include "au/GameCore/Game/History/UnitArmyFormedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "au/GameCore/Game/History/UnitCreatedMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "au/GameCore/Game/History/UnitTourismBombMomentDispatcher.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "au/GameCore/Game/History/WorldCongressResolutionBidSuccessful.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "au/GameCore/Game/History/HeroCreated.cpp.h"
#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
#include "au/GameCore/Game/History/HeroExpired.cpp.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "au/GameCore/Game/History/Listen.cpp.h"
#include "au/GameCore/Game/History/ResourceMonopolyGained.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e1760
bool IHistoricMomentDispatcher::HasMoment(MomentTypes type, PlayerTypes player) const {
    for (const auto& moment : Manager::Get().GetMomentList()) {
        if (moment.GetType() == type &&
            (player == PlayerTypes::NO_PLAYER || moment.GetActingPlayerID() == player))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x29e17e0
bool IHistoricMomentDispatcher::HasMomentWithData(
        MomentTypes type, MomentDataTypes dataType, int value, PlayerTypes player) const {
    for (const auto& moment : Manager::Get().GetMomentList()) {
        if (moment.GetType() == type &&
            (player == PlayerTypes::NO_PLAYER || moment.GetActingPlayerID() == player) &&
            moment.GetExtraData(dataType) == value)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x29e1880
bool IHistoricMomentDispatcher::HasMomentWithActionPlot(
        MomentTypes type, PlotCoord plot, PlayerTypes player) const {
    for (const auto& moment : Manager::Get().GetMomentList()) {
        if (moment.GetType() == type &&
            (player == PlayerTypes::NO_PLAYER || moment.GetActingPlayerID() == player) &&
            moment.GetActionPlot().IsValid() && moment.GetActionPlot() == plot)
            return true;
    }
    return false;
}

IHistoricMomentDispatcher::~IHistoricMomentDispatcher() = default;

} // namespace GameCore::Game::History

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Game::History::OnGreatPersonCreated {

// Linux XP2 RVA 0x29e1950
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnGreatPersonCreated.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e19c0
void HandleSignal(const Unit::Instance* pkUnit,
                  GreatPersonIndividualTypes eIndividualType,
                  YieldTypes ePatronageYield,
                  int iPatronagePercent) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (!pkUnit) return;
    if (!pkUnit->GetGreatPerson().GetIndividualDefinition()) return;
    const auto* era = pkUnit->GetGreatPerson().GetIndividualDefinition()->GetEraReference();
    const auto* personClass = pkUnit->GetGreatPerson().GetIndividualDefinition()->GetGreatPersonClassReference();
    if (!era || !personClass) return;
    if (personClass->IsAvailableInTimeline()) {
        MomentTypes type;
        if (iPatronagePercent > 49 && ePatronageYield == YIELD_FAITH) {
            type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PATRONAGE_FAITH_OVER_HALF;
        } else if (iPatronagePercent > 49 && ePatronageYield == YIELD_GOLD) {
            type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PATRONAGE_GOLD_OVER_HALF;
        } else {
            const auto personEra = static_cast<EraTypes>(era->GetCollectionIndex());
            if (personEra != EraTypes::NO_ERA) {
                const auto current = Eras::Get().GetCurrentEra();
                type = Rules::Era::Get().GetMaxEra(current, personEra) == personEra
                           ? MomentTypes::MOMENT_GREAT_PERSON_CREATED_GAME_ERA
                           : MomentTypes::MOMENT_GREAT_PERSON_CREATED_PAST_ERA;
            } else {
                type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PAST_ERA;
            }
        }
        Moment moment(type, pkUnit->GetOwner(), pkUnit->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL, pkUnit->GetGreatPerson().GetIndividualDefinition()->GetCollectionIndex());
        history.HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History::OnGreatPersonCreated

namespace GameCore::Game::History::OnFindNewContinent {

// Linux XP2 RVA 0x29e1b90
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnFindNewContinent.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e1c00
void HandleSignal(PlayerTypes ePlayer, ContinentTypes eContinent) {
    if (!Context::Globals::GetPlayer(ePlayer).HasFoundAnyNewContinent()) return;
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (other && other->GetID() != ePlayer && other->HasFoundContinent(eContinent)) return;
    }
    Moment moment(MomentTypes::MOMENT_FIND_NEW_CONTINENT_FIRST_IN_WORLD, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CONTINENT, static_cast<int>(eContinent));
    history.HandleMoment(moment);
}

} // namespace GameCore::Game::History::OnFindNewContinent

namespace GameCore::Game::History::OnFindWonder {

// Linux XP2 RVA 0x29e1d50
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnFindWonder.Subscribe(&HandleSignal);
}

} // namespace GameCore::Game::History::OnFindWonder

#include "Reconstruction/inc/GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.cpp.h"

namespace GameCore::Game::History::OnImprovementDestroyedByUnit {

// Linux XP2 RVA 0x29e1f50
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e1fc0
void HandleSignal(ImprovementTypes eImprovementType, const Unit::Instance* pkUnit) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovementType));
    if (improvement->IsBarbarianCamp() && pkUnit) {
        const auto owner = pkUnit->GetOwner();
        const auto& player = Context::Globals::GetPlayer(owner);
        const auto* map = Context::Globals::GetMap();
        Player::CityID nearby;
        if (map) {
            // Linux XP2 RVA 0x29e84f0
            map->IterateNeighbors(pkUnit->GetLocation(), 6, [owner, &nearby](const Map::Plot::Instance* plot) {
                if (plot && plot->IsCity() && plot->GetOwner() == owner && nearby.IsInvalid())
                    nearby = plot->GetCityAttributes().GetOwningCity();
            });
        }
        if (nearby.IsValid()) {
            Moment moment(MomentTypes::MOMENT_BARBARIAN_CAMP_DESTROYED_NEAR_YOUR_CITY,
                          player.GetID(), pkUnit->GetLocation());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetEra()));
            const auto* city = City::CManager::GetCity(nearby);
            if (city) moment.SetCityName(city->GetName());
            history.HandleMoment(moment);
        } else {
            Moment moment(MomentTypes::MOMENT_BARBARIAN_CAMP_DESTROYED, player.GetID(), pkUnit->GetLocation());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetEra()));
            history.HandleMoment(moment);
        }
    }
}

} // namespace GameCore::Game::History::OnImprovementDestroyedByUnit

namespace GameCore::Game::History::OnPantheonFounded {

// Linux XP2 RVA 0x29e2260
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPantheonFounded.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e22d0
void HandleSignal(PlayerTypes ePlayer, BeliefTypes eBelief) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    auto type = MomentTypes::MOMENT_PANTHEON_FOUNDED_FIRST_IN_WORLD;
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        if (other && other->GetID() != ePlayer && other->GetReligion().HasCreatedPantheon()) {
            type = MomentTypes::MOMENT_PANTHEON_FOUNDED;
            break;
        }
    }
    Moment moment(type, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_BELIEF, static_cast<int>(eBelief));
    history.HandleMoment(moment);
}

} // namespace GameCore::Game::History::OnPantheonFounded

namespace GameCore::Game::History::OnPlayerGaveInfluenceToken {

// Linux XP2 RVA 0x29e2430
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e24a0
void HandleSignal(const Player::Instance* pkGivingPlayer,
                  const Player::Instance* pkReceivingPlayer,
                  int iNumTokens,
                  PlayerTypes eSuzerainBeforeChange,
                  bool bLevyActiveBeforeChange) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (!pkGivingPlayer || !pkReceivingPlayer || !pkGivingPlayer->IsAlive() || !pkReceivingPlayer->IsAlive())
        return;
    const auto suzerain = pkReceivingPlayer->GetInfluence().GetSuzerain();
    const bool levyActive = pkReceivingPlayer->GetInfluence().HasLevyActive();
    if (eSuzerainBeforeChange == suzerain) return;
    if (suzerain == pkGivingPlayer->GetID() && pkReceivingPlayer->GetInfluence().GetSuzerainChangedCount() == 1) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_BECAME_SUZERAIN_FIRST_IN_WORLD,
                      pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        history.HandleMoment(moment);
    }
    if (eSuzerainBeforeChange == PlayerTypes::NO_PLAYER) return;
    if (bLevyActiveBeforeChange && !levyActive && eSuzerainBeforeChange != pkGivingPlayer->GetID()) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_CANCELED_LEVY, pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(eSuzerainBeforeChange));
        history.HandleMoment(moment);
    }
    if (pkGivingPlayer->IsAtWarWith(eSuzerainBeforeChange)) {
        Moment moment(MomentTypes::MOMENT_PLAYER_GAVE_ENVOY_CANCELED_SUZERAIN_DURING_WAR,
                      pkGivingPlayer->GetID(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(pkReceivingPlayer->GetID()));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(eSuzerainBeforeChange));
        history.HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History::OnPlayerGaveInfluenceToken

namespace GameCore::Game::History::OnPlayerLevyMilitary {

// Linux XP2 RVA 0x29e2730
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlayerLevyMilitary.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e27a0
void HandleSignal(PlayerTypes eLevyingPlayer, PlayerTypes eProvidingPlayer) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (eLevyingPlayer == PlayerTypes::NO_PLAYER || eProvidingPlayer == PlayerTypes::NO_PLAYER) return;
    const auto& player = Context::Globals::GetPlayer(eLevyingPlayer);
    const auto* capital = Context::Globals::GetPlayer(eProvidingPlayer).GetCities().GetCapitalCity();
    if (!capital) return;
    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    auto enemy = PlayerTypes::NO_PLAYER;
    // Linux XP2 RVA 0x29e8620
    map->IterateNeighbors(capital->GetLocation(), 6, [&enemy, &player](const Map::Plot::Instance* plot) {
        if (plot && plot->IsCity() && player.IsAtWarWith(plot->GetOwner()) &&
            Context::Globals::GetPlayerManager().IsMajor(plot->GetOwner()))
            enemy = plot->GetOwner();
    });
    const bool noEnemy = enemy == PlayerTypes::NO_PLAYER;
    auto type = noEnemy ? MomentTypes::MOMENT_PLAYER_LEVIED_MILITARY
                        : MomentTypes::MOMENT_PLAYER_LEVIED_MILITARY_NEAR_ENEMY_CITY;
    Moment moment(type, eLevyingPlayer, capital->GetLocation());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(eProvidingPlayer));
    if (!noEnemy)
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(enemy));
    history.HandleMoment(moment);
}

} // namespace GameCore::Game::History::OnPlayerLevyMilitary

namespace GameCore::Game::History::OnPlayersMet {

// Linux XP2 RVA 0x29e2990
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlayersMet.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e2a00
void HandleSignal(const Player::Instance* pkFirstPlayer, const Player::Instance* pkSecondPlayer) {
    if (WorldBuilder::Manager::GetInstance().IsActive() || WorldBuilder::Manager::GetInstance().IsGenerating())
        return;
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (pkFirstPlayer && pkSecondPlayer && pkFirstPlayer->IsMajor() && pkSecondPlayer->IsMajor()) {
        auto firstType = MomentTypes::MOMENT_PLAYER_MET_MAJOR;
        auto secondType = MomentTypes::MOMENT_PLAYER_MET_MAJOR;
        bool firstMetAll = false;
        bool secondMetAll = false;
        bool anotherMetAll = false;
        for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!player) continue;
            bool metAll = true;
            for (auto id : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
                if (player->GetID() != id && !player->GetDiplomacy().HasMet(id)) {
                    metAll = false;
                    break;
                }
            }
            if (metAll) {
                if (player->GetID() == pkFirstPlayer->GetID())
                    firstMetAll = true;
                else if (player->GetID() == pkSecondPlayer->GetID())
                    secondMetAll = true;
                else
                    anotherMetAll = true;
            }
        }

        if (firstMetAll)
            firstType = anotherMetAll ? MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS
                                      : MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS_FIRST_IN_WORLD;
        if (secondMetAll)
            secondType = anotherMetAll ? MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS
                                       : MomentTypes::MOMENT_PLAYER_MET_ALL_MAJORS_FIRST_IN_WORLD;

        Moment first(firstType, pkFirstPlayer->GetID(), PlotCoord());
        first.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(pkSecondPlayer->GetID()));
        history.HandleMoment(first);
        Moment second(secondType, pkSecondPlayer->GetID(), PlotCoord());
        second.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(pkFirstPlayer->GetID()));
        history.HandleMoment(second);
    }
}

} // namespace GameCore::Game::History::OnPlayersMet

namespace GameCore::Game::History::OnUnitTriggerGoodyHut {

// Linux XP2 RVA 0x29e2d60
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnUnitTriggerGoodyHut.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e2dd0
void HandleSignal(const Unit::Instance* pkUnit, GoodyHutTypes eGoodyHutType) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    const auto* subType = Definitions::GetGoodyHutSubTypeDefinitions().Find(static_cast<uint>(eGoodyHutType));
    if (subType) {
        const auto* hut = Definitions::GetGoodyHutDefinitions().Find(subType->GetGoodyHut());
        if (hut && !hut->IsShowMoment()) return;
    }
    if (pkUnit) {
        const auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        Moment moment(MomentTypes::MOMENT_GOODY_HUT_TRIGGERED, player.GetID(), pkUnit->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetID()));
        history.HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History::OnUnitTriggerGoodyHut

namespace GameCore::Game::History::OnWarDeclared {

// Linux XP2 RVA 0x29e30e0
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnWarDeclared.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e3150
void HandleSignal(const Player::Instance* pkInitator,
                  const Player::Instance* pkRecipient,
                  WarTypes eWarType,
                  bool bIsJointWar) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (!pkInitator || !pkRecipient || !pkInitator->IsMajor() || !pkRecipient->IsMajor()) return;
    switch (eWarType) {
    case WarTypes::JOINT_WAR:
    case WarTypes::SURPRISE_WAR:
    case WarTypes::DEFENSIVE_PACT:
    case WarTypes::NO_WAR:
    case WarTypes::EMERGENCY_WAR:
    case WarTypes::SUZERAIN_WAR:
    case WarTypes::FORMAL_WAR:
        return;
    default:
        break;
    }
    Moment moment(MomentTypes::MOMENT_WAR_DECLARED_USING_CASUS_BELLI, pkInitator->GetID(), PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(pkRecipient->GetID()));
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_WAR, static_cast<int>(eWarType));
    history.HandleMoment(moment);
}

} // namespace GameCore::Game::History::OnWarDeclared

namespace GameCore::Game::History::OnWorldCircumnavigated {

// Linux XP2 RVA 0x29e32f0
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnWorldCircumnavigated.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e3360
void HandleSignal(PlayerTypes ePlayer, const PlotCoord& kLocation) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    auto type = MomentTypes::MOMENT_WORLD_CIRCUMNAVIGATED_FIRST_IN_WORLD;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAliveMajors()) {
        if (other && other->GetID() != ePlayer && other->HasCircumnavigatedWorld()) {
            type = MomentTypes::MOMENT_WORLD_CIRCUMNAVIGATED;
            break;
        }
    }
    Moment moment(type, ePlayer, kLocation);
    history.HandleMoment(moment);
}

} // namespace GameCore::Game::History::OnWorldCircumnavigated

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e39d0
bool ArtifactExtracted::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnArtifactExtracted,
               Message::Slot(this, &ArtifactExtracted::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3a40
void ArtifactExtracted::OnSignal(const GameCore::Unit::Instance* pkUnit,
                                 const GameCore::Map::Plot::Instance* pkPlot,
                                 GameCore::GreatWorkTypes eGreatWork) {
    if (!pkUnit || !pkPlot || eGreatWork == GameCore::GreatWorkTypes::NO_GREATWORK) return;

    GameCore::MomentTypes type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED;
    if (pkPlot->IsWater()) {
        type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST_IN_WORLD;
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED;
            if (!HasMoment(GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST_IN_WORLD,
                           pkUnit->GetOwner()) &&
                !HasMoment(GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST,
                           pkUnit->GetOwner())) {
                type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST;
            }
        }
    }

    Moment moment(type, pkUnit->GetOwner(), pkPlot->GetLocation());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_GREAT_WORK,
                        static_cast<int>(eGreatWork));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ArtifactExtracted> autoregArtifactExtracted;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3b60
bool BeliefAddedToReligionMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnBeliefAddedToReligion,
               Message::Slot(this, &BeliefAddedToReligionMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3bd0
void BeliefAddedToReligionMomentDispatcher::OnSignal(PlayerTypes ePlayer,
                                                     ReligionTypes eReligion,
                                                     BeliefTypes eBelief) {
    if (ePlayer == PlayerTypes::NO_PLAYER ||
        eReligion == ReligionTypes::NO_RELIGION ||
        eBelief == BeliefTypes::NO_BELIEF || !Context::Globals::GetGame()) {
        return;
    }

    if (!Game::Religion::Get().HasBeliefEachType(eReligion, ePlayer)) return;

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_BELIEF_ADDED_MAX_BELIEFS_REACHED_FIRST_IN_WORLD;
    MomentTypes eMoment = eFirstInWorld;
    if (HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)) {
        if (HasMoment(eFirstInWorld, ePlayer) ||
            HasMoment(MomentTypes::MOMENT_BELIEF_ADDED_MAX_BELIEFS_REACHED,
                      ePlayer)) {
            return;
        }
        eMoment = MomentTypes::MOMENT_BELIEF_ADDED_MAX_BELIEFS_REACHED;
    }

    Moment moment(eMoment, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RELIGION,
                        static_cast<int>(eReligion));
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_BELIEF,
                        static_cast<int>(eBelief));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::BeliefAddedToReligionMomentDispatcher> autoregBeliefAddedToReligionMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3ce0
bool BuildingConstructedMomentDispatcher::Initialize() {
    const auto & buildings = Definitions::GetBuildingDefinitions();
    const int airport = buildings.FindIndex("BUILDING_AIRPORT");
    const int militaryAcademy = buildings.FindIndex("BUILDING_MILITARY_ACADEMY");
    const int stadium = buildings.FindIndex("BUILDING_STADIUM");
    const int aquaticCenter = buildings.FindIndex("BUILDING_AQUATICS_CENTER");

    const auto & districts = Definitions::GetDistrictDefinitions();
    const int aerodrome = districts.FindIndex("DISTRICT_AERODROME");
    const int encampment = districts.FindIndex("DISTRICT_ENCAMPMENT");
    const int entertainmentComplex = districts.FindIndex("DISTRICT_ENTERTAINMENT_COMPLEX");
    const int waterEntertainmentComplex = districts.FindIndex("DISTRICT_WATER_ENTERTAINMENT_COMPLEX");

    if (auto * game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnBuildingConstructed,
               // Linux XP2 RVA 0x29e87d0
               [this, aerodrome, airport, encampment, militaryAcademy, entertainmentComplex, stadium,
                waterEntertainmentComplex, aquaticCenter](const City::Instance * city, BuildingTypes building,
                                                           int plot, bool constructed) {
                   if (!Context::Globals::EditGame()) return;
                   const auto * map = Context::Globals::GetMap();
                   if (!city || !map) return;

                   const auto * def = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
                   if (!def || !constructed) return;

                   const PlayerTypes owner = city->GetOwner();
                   if (def->IsIsWonder()) {
                       const auto era = Rules::Era::Get().GetEraOfPrereqs(building);
                       MomentTypes type = static_cast<MomentTypes>(0xd455d571);
                       if (era != static_cast<EraTypes>(-1)) {
                           const auto currentEra = Eras::Get().GetCurrentEra();
                           if (Rules::Era::Get().GetMaxEra(currentEra, era) == era)
                               type = static_cast<MomentTypes>(0xd26a4edd);
                       }
                       const PlayerTypes wonderOwner = city->GetOwner();
                       Moment moment(type, wonderOwner, city->GetLocation());
                       moment.SetExtraData(static_cast<MomentDataTypes>(0x66241e7b), static_cast<int>(building));
                       HandleMoment(moment);
                   }

                   if (def->GetTraitReference()) {
                       auto & player = Context::Globals::GetPlayer(owner);
                       const auto civilizationType = player.GetConfiguration().GetCivilizationTypeID();
                       const auto * civilization = Definitions::GetCivilizationDefinitions().Find(
                           static_cast<uint>(civilizationType));
                       const auto leaderType = player.GetConfiguration().GetLeaderTypeID();
                       const auto * leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(leaderType));
                       if (civilization && leader &&
                           (civilization->GetTraitCollection().Contains(def->GetTraitReference()) ||
                            leader->GetTraitCollection().Contains(def->GetTraitReference())) &&
                           !HasMomentWithData(static_cast<MomentTypes>(0x79fff832),
                                              static_cast<MomentDataTypes>(0x66241e7b),
                                              static_cast<int>(building), owner)) {
                           const auto * tile = map->GetPlot(plot);
                           PlotCoord actionLocation;
                           if (tile) actionLocation = tile->GetLocation();
                           Moment moment(static_cast<MomentTypes>(0x79fff832), owner, actionLocation);
                           moment.SetExtraData(static_cast<MomentDataTypes>(0x66241e7b), static_cast<int>(building));
                           HandleMoment(moment);
                       }
                   }

                   MomentTypes type;
                   if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(aerodrome), true, true) &&
                       Rules::Buildings::Get().AreSameOrReplacement(
                           building, static_cast<BuildingTypes>(airport))) {
                       type = static_cast<MomentTypes>(0x9376f9e6);
                   } else if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(encampment), true, true) &&
                              Rules::Buildings::Get().AreSameOrReplacement(
                                  building, static_cast<BuildingTypes>(militaryAcademy))) {
                       type = static_cast<MomentTypes>(0x64f5cebf);
                   } else if (city->GetDistricts().HasDistrict(
                                  static_cast<DistrictTypes>(entertainmentComplex), true, true) &&
                              Rules::Buildings::Get().AreSameOrReplacement(
                                  building, static_cast<BuildingTypes>(stadium))) {
                       type = static_cast<MomentTypes>(0xe749e024);
                   } else if (city->GetDistricts().HasDistrict(
                                  static_cast<DistrictTypes>(waterEntertainmentComplex), true, true) &&
                              Rules::Buildings::Get().AreSameOrReplacement(
                                  building, static_cast<BuildingTypes>(aquaticCenter))) {
                       type = static_cast<MomentTypes>(0xb7bfa65c);
                   } else {
                       return;
                   }

                   if (HasMoment(type, owner)) return;
                   const auto * tile = map->GetPlot(plot);
                   PlotCoord actionLocation;
                   if (tile) actionLocation = tile->GetLocation();
                   Moment moment(type, owner, actionLocation);
                   moment.SetExtraData(static_cast<MomentDataTypes>(0x66241e7b), static_cast<int>(building));
                   moment.SetCityName(LocalizationString(city->GetName()));
                   HandleMoment(moment);
               });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::BuildingConstructedMomentDispatcher> autoregBuildingConstructedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3ef0
bool CityBuiltMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityBuilt,
               Message::Slot(this, &CityBuiltMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3f60
void CityBuiltMomentDispatcher::OnSignal(const GameCore::City::Instance* city,
                                         bool transfer) {
    auto* game = Context::Globals::EditGame();
    if (!city || !game || transfer) return;

    const auto owner = city->GetOwner();
    auto* ownerPlayer = &Context::Globals::GetPlayer(owner);
    const int cityCount = ownerPlayer->GetCities().GetCount();
    int largestCityCount = 0;
    auto largestPlayer = GameCore::PlayerTypes::NO_PLAYER;
    const auto& aliveMajors = Context::Globals::GetPlayerManager().GetAliveMajors();
    for (const auto* player : aliveMajors) {
        if (!player || player->GetID() == ownerPlayer->GetID())
            continue;
        const int otherCityCount = player->GetCities().GetCount();
        if (otherCityCount > largestCityCount) {
            largestPlayer = player->GetID();
            largestCityCount = otherCityCount;
        }
    }

    if (largestPlayer != GameCore::PlayerTypes::NO_PLAYER &&
        cityCount - 3 >= largestCityCount &&
        !HasMoment(GameCore::MomentTypes::MOMENT_CITY_BUILT_BECAME_LARGEST_CIV_BY_MARGIN,
                   ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_BECAME_LARGEST_CIV_BY_MARGIN,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(largestPlayer));
        HandleMoment(moment);
    }

    const auto* center = city->GetPlot();
    const auto* map = Context::Globals::GetMap();
    if (!center || !map) return;

    int wonder = -1;
    // Linux XP2 RVA 0x29e8d70
    map->IterateNeighbors(center, 2, [&wonder](const GameCore::Map::Plot::Instance* plot) {
        if (plot && plot->IsNaturalWonder())
            wonder = static_cast<int>(plot->GetFeatureType());
    });
    if (wonder != -1 &&
        !HasMomentWithData(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_NATURAL_WONDER,
                           static_cast<GameCore::MomentDataTypes>(0x536178f1), wonder,
                           ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_NATURAL_WONDER,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x536178f1), wonder);
        HandleMoment(moment);
    }

    GameCore::Player::CityID nearby;
    // Linux XP2 RVA 0x29e8e70
    map->IterateNeighbors(center, 5, [&nearby, owner](const GameCore::Map::Plot::Instance* plot) {
        if (!plot || !plot->IsCity()) return;
        const auto plotOwnerType = plot->GetOwner();
        if (plotOwnerType == owner) return;
        if (!Context::Globals::GetPlayer(owner)
                 .GetVisibility().IsRevealed(plot->GetLocation()))
            return;
        const auto& plotOwner = Context::Globals::GetPlayer(plot->GetOwner());
        if (!plotOwner.IsMajor() || !plotOwner.GetDiplomacy().HasMet(owner)) return;
        if (nearby.IsInvalid()) nearby = plot->GetCityAttributes().GetOwningCity();
    });
    if (nearby.IsValid()) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_OTHER_CIV_CITY,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(nearby.GetOwner()));
        moment.SetCityName(city->GetName());
        const auto* const other = GameCore::City::CManager::GetCity(nearby);
        if (other)
            moment.SetOtherCityName(other->GetName());
        HandleMoment(moment);
    }

    int river = -1;
    auto& rivers = GameCore::Map::River::Manager::Get();
    // Linux XP2 RVA 0x29e9020
    map->IterateNeighbors(center, 2, [&river, &rivers](const GameCore::Map::Plot::Instance* plot) {
        if (plot && rivers.CanBeFlooded(plot->GetIndex()))
            river = static_cast<int>(rivers.GetRiverForFloodplain(plot->GetIndex()));
    });
    if (river != -1 &&
        !HasMoment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_FLOODABLE_RIVER,
                   ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_FLOODABLE_RIVER,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x26009007), river);
        moment.SetCityName(city->GetName());
        HandleMoment(moment);
    }

    int volcano = -1;
    auto& features = GameCore::Map::Feature::Manager::Get();
    // Linux XP2 RVA 0x29e9140
    map->IterateNeighbors(center, 2, [&volcano, &features](const GameCore::Map::Plot::Instance* plot) {
        if (plot && features.IsVolcano(plot->GetIndex()))
            volcano = static_cast<int>(features.GetVolcanoType(plot->GetIndex()));
    });
    if (volcano != -1 &&
        !HasMoment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_VOLCANO,
                   ownerPlayer->GetID())) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEAR_VOLCANO,
                      ownerPlayer->GetID(), city->GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x49a17d1), volcano);
        moment.SetCityName(city->GetName());
        HandleMoment(moment);
    }

    const auto continent = center->GetContinentType();
    if (continent != GameCore::ContinentTypes::NO_CONTINENT &&
        ownerPlayer->GetCities().GetCount() >= 2) {
        const auto& cities = ownerPlayer->GetCities().GetList();
        bool bNewContinent = true;
        for (const auto& other : cities) {
            if (other.GetComponentID() != city->GetComponentID()) {
                const auto* otherPlot = other.GetPlot();
                if (otherPlot && otherPlot->GetContinentType() == continent) {
                    bNewContinent = false;
                    break;
                }
            }
        }
        if (bNewContinent) {
            Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_NEW_CONTINENT,
                          ownerPlayer->GetID(), center->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xc345363f),
                                static_cast<int>(continent));
            HandleMoment(moment);
        }
    }

    if (center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(6) ||
        center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(7)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_ON_DESERT,
                      ownerPlayer->GetID(), center->GetLocation());
        HandleMoment(moment);
    }
    if (center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(12) ||
        center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(13)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_ON_SNOW,
                      ownerPlayer->GetID(), center->GetLocation());
        HandleMoment(moment);
    }
    if (center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(9) ||
        center->GetTerrainType() == static_cast<GameCore::TerrainTypes>(10)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_BUILT_ON_TUNDRA,
                      ownerPlayer->GetID(), center->GetLocation());
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityBuiltMomentDispatcher> autoregCityBuiltMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e48a0
bool CityChangesReligionMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityChangesReligion,
               Message::Slot(this, &CityChangesReligionMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4910
void CityChangesReligionMomentDispatcher::OnSignal(
    const GameCore::City::Instance * pkCity,
    GameCore::ReligionTypes eOldReligion,
    GameCore::ReligionTypes eNewReligion) {
    auto * game = GameCore::Context::Globals::EditGame();
    if (pkCity && eNewReligion != eOldReligion &&
        eNewReligion != GameCore::ReligionTypes::NO_RELIGION && game) {
        const auto & religion = GameCore::Game::Religion::Get();
        const auto * newReligion = religion.GetReligion(eNewReligion);
        if (!newReligion) return;

        const auto founder = newReligion->m_eFounder;
        if (founder == GameCore::PlayerTypes::NO_PLAYER) return;

        auto & founderPlayer = GameCore::Context::Globals::GetPlayer(founder);

        {
            auto & ownerPlayer = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
            if (founderPlayer.GetDiplomacy().IsAtWarWith(pkCity->GetOwner()) &&
                !ownerPlayer.IsFreeCities()) {
                const auto momentType = static_cast<GameCore::MomentTypes>(0x3590dca3);
                if (!HasMomentWithActionPlot(momentType, pkCity->GetLocation(), founder)) {
                    GameCore::Game::History::Moment moment(momentType, founder, pkCity->GetLocation());
                    moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x971e8b56),
                                        static_cast<int>(eNewReligion));
                    moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                                        static_cast<int>(pkCity->GetOwner()));
                    HandleMoment(moment);
                }
            }
        }

        const auto otherHolyCityType = static_cast<GameCore::MomentTypes>(0x3c7d7917);
        for (const auto & otherReligion : religion.GetReligions()) {
            if (otherReligion.m_eReligion == eNewReligion) continue;
            if (!(otherReligion.m_kHolyCityCoord == pkCity->GetLocation())) continue;
            const auto oldReligion = otherReligion.m_eReligion;
            if (!HasMomentWithData(otherHolyCityType,
                                   static_cast<GameCore::MomentDataTypes>(0xc49926ac),
                                   static_cast<int>(oldReligion), founder)) {
                GameCore::Game::History::Moment moment(otherHolyCityType, founder, pkCity->GetLocation());
                moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x971e8b56),
                                    static_cast<int>(eNewReligion));
                moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xc49926ac),
                                    static_cast<int>(oldReligion));
                HandleMoment(moment);
                break;
            }
        }
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityChangesReligionMomentDispatcher> autoregCityChangesReligionMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4b80
bool CityPopulationChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPopulationChanged,
               Message::Slot(this, &CityPopulationChangedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4bf0
void CityPopulationChangedMomentDispatcher::OnSignal(const City::Instance* city, int iChange) {
    const int population = city->GetPopulation();
    const int previousPopulation = population - iChange;
    const auto owner = city->GetOwner();

    MomentTypes type;
    if (population >= 25 && previousPopulation <= 24) {
        type = MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST, owner)) return;
        }
    } else if (population >= 20 && previousPopulation <= 19) {
        type = MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST, owner)) return;
        }
    } else if (population >= 15 && previousPopulation <= 14) {
        type = MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST, owner)) return;
        }
    } else if (population >= 10 && previousPopulation <= 9) {
        type = MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST, owner)) return;
        }
    } else {
        return;
    }
    Moment moment(type, owner, PlotCoord());
    if (city) moment.SetCityName(city->GetName());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityPopulationChangedMomentDispatcher> autoregCityPopulationChangedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPowerGeneratedFromResource.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/CityPowerGeneratedFromResource.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4de0
bool CityPowerGeneratedFromResource::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPowerGeneratedFromResource,
               Message::Slot(this, &CityPowerGeneratedFromResource::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4e50
void CityPowerGeneratedFromResource::OnSignal(const GameCore::City::Instance* pkCity,
                                               GameCore::ResourceTypes eResource) {
    if (!pkCity || eResource == GameCore::ResourceTypes::NO_RESOURCE) return;
    if (!GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource))) return;

    GameCore::MomentTypes type = GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST_IN_WORLD;
    if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
        if (HasMoment(type, pkCity->GetOwner()) ||
            HasMoment(GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST,
                      pkCity->GetOwner()))
            return;
        type = GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST;
    }

    Moment moment(type, pkCity->GetOwner(), pkCity->GetLocation());
    moment.SetCityName(pkCity->GetName());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOURCE, static_cast<int>(eResource));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityPowerGeneratedFromResource> autoregCityPowerGeneratedFromResource;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityTransferredMomentDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Game/History/CityTransferredMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4fa0
bool CityTransferredMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityTransferred,
               Message::Slot(this, &CityTransferredMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5010
void CityTransferredMomentDispatcher::OnSignal(
        const GameCore::City::Instance* pkCity, GameCore::PlayerTypes eNewOwner,
        GameCore::CityTransferTypes eTransfer) {
    if (!pkCity || eNewOwner == GameCore::PlayerTypes::NO_PLAYER) return;

    const auto owner = pkCity->GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    const auto originalOwner = pkCity->GetOriginalOwner();
    if (eTransfer != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY &&
        originalOwner == eNewOwner &&
        !HasMomentWithActionPlot(
            GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
            pkCity->GetLocation(), eNewOwner)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
                      eNewOwner, pkCity->GetLocation());
        HandleMoment(moment);
    }

    if (player.IsMajor()) {
        auto type = GameCore::MomentTypes::NO_MOMENT;
        if (pkCity->IsOriginalCapital() && pkCity->GetOriginalOwner() == owner &&
            pkCity->GetOriginalOwner() != eNewOwner) {
            type = GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_FOREIGN_CAPITAL;
        }
        if (player.GetCities().GetCount() <= 1) {
            type = GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_PLAYER_DEFEATED;
        }
        if (type == GameCore::MomentTypes::NO_MOMENT) return;

        Moment moment(type, eNewOwner, pkCity->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(owner));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityTransferredMomentDispatcher> autoregCityTransferredMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CivicCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "au/GameCore/Game/History/CivicCompletedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e51c0
bool CivicCompletedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCivicCulturevated,
               Message::Slot(this, &CivicCompletedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5230
void CivicCompletedMomentDispatcher::OnSignal(Player::Instance* player, CivicTypes civicType) {
    if (!player || civicType == static_cast<CivicTypes>(-1)) return;

    const PlayerTypes playerID = player->GetID();
    const auto* civic = Definitions::GetCivicDefinitions().At(static_cast<uint32_t>(civicType));
    if (!civic) return;

    const auto* era = civic->GetEraReference();
    if (!era) return;
    const EraTypes eEra = static_cast<EraTypes>(era->GetEraTypeHash());

    const auto* configuration = Context::Globals::GetConfiguration();
    if (!configuration) return;
    const EraTypes startEra = configuration->GetStartEra();
    if (startEra == eEra) return;
    if (Rules::Era::Get().GetMaxEra(startEra, eEra) == startEra) return;

    bool firstInWorld = true;
    bool completedOnce = false;
    Player::Manager& playerManager = Player::Manager::GetInstance();
    const auto& players = playerManager.GetWasEverAlive();
    for (Player::Instance *const& current : players) {
        int completed = current->GetStats().GetNumCivicsCulturevatedPerEra(eEra);
        if (current->GetID() == playerID) {
            completedOnce = completed == 1;
        } else if (completed > 0) {
            firstInWorld = false;
        }
    }

    firstInWorld = completedOnce && firstInWorld;

    MomentTypes momentType = MomentTypes::NO_MOMENT;
    if (firstInWorld) {
        momentType = MomentTypes::MOMENT_CIVIC_CULTURVATED_IN_ERA_FIRST_IN_WORLD;
    } else if (completedOnce == true) {
        momentType = MomentTypes::MOMENT_CIVIC_CULTURVATED_IN_ERA_FIRST;
    }

    if (momentType != MomentTypes::NO_MOMENT) {
        Moment moment(momentType, playerID, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(eEra));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CIVIC, static_cast<int>(civicType));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CivicCompletedMomentDispatcher> autoregCivicCompletedMomentDispatcher;
}

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CoastalFloodMitigated.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Game/History/CoastalFloodMitigated.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5410
bool CoastalFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCoastalFloodMitigated,
               Message::Slot(this, &CoastalFloodMitigated::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5480
void CoastalFloodMitigated::OnSignal(GameCore::Player::CityID kMitigatingCity,
                                     GameCore::CoastalLowlandTypes eCoastalLowland) {
    if (!kMitigatingCity.IsValid() ||
        eCoastalLowland == GameCore::CoastalLowlandTypes::NO_COASTAL_LOWLAND) {
        return;
    }

    const auto* city = GameCore::City::CManager::GetCity(kMitigatingCity);
    if (!city) return;

    const auto owner = city->GetOwner();
    const auto type = GameCore::MomentTypes::MOMENT_MITIGATED_COASTAL_FLOOD;
    if (HasMoment(type, owner)) return;

    Moment moment(type, city->GetOwner(), city->GetLocation());
    moment.SetCityName(city->GetName());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CoastalFloodMitigated> autoregCoastalFloodMitigated;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5580
bool CombatOccurredMomentDispatcher::Initialize() {
    const auto & units = Definitions::GetUnitDefinitions();
    const auto & abilities = Definitions::GetUnitAbilityDefinitions();
    const int generalUnit = units.FindIndex("UNIT_GREAT_GENERAL");
    const int admiralUnit = units.FindIndex("UNIT_GREAT_ADMIRAL");
    const int comandanteUnit = units.FindIndex("UNIT_COMANDANTE_GENERAL");
    const int generalAbility = abilities.FindIndex("ABILITY_GREAT_GENERAL_STRENGTH");
    const int comandanteAbility = abilities.FindIndex("ABILITY_COMANDANTE_AOE_STRENGTH");

    if (auto * game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCombatOccurred,
            // Linux XP2 RVA 0x29e92b0
            [=](const Combat::Results & results) {
                const Combat::Member * const attackerMember =
                    results.GetCombatMember(Combat::MEMBER_ATTACKER);
                const Combat::Member * const defenderMember =
                    results.GetCombatMember(Combat::MEMBER_DEFENDER);
                if (!attackerMember || !defenderMember) return;

                auto & playerManager = Player::Manager::GetInstance();
                if (!playerManager.IsValid(defenderMember->GetPlayer())) return;

                const Player::Instance & attackerPlayer =
                    Context::Globals::GetPlayer(attackerMember->GetPlayer());
                const Player::Instance & defenderPlayer =
                    Context::Globals::GetPlayer(defenderMember->GetPlayer());
                Unit::Instance * const attacker = results.GetUnit(Combat::MEMBER_ATTACKER);
                Unit::Instance * const defender = results.GetUnit(Combat::MEMBER_DEFENDER);
                if (attacker && defender && defenderMember->GetFinalDamageTo() >= 100) {
                    const MilitaryFormationTypes attackerFormation = attacker->GetMilitaryFormation();
                    const MilitaryFormationTypes defenderFormation = defender->GetMilitaryFormation();
                    MomentTypes award = MomentTypes::NO_MOMENT;
                    if (attackerFormation != MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                        defenderFormation != MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                        ((attackerFormation == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION &&
                          defenderFormation != MilitaryFormationTypes::STANDARD_MILITARY_FORMATION) ||
                         (attackerFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION &&
                          defenderFormation == MilitaryFormationTypes::ARMY_MILITARY_FORMATION))) {
                        award = MomentTypes::MOMENT_UNIT_KILLED_UNDERDOG_MILITARY_FORMATION;
                    }

                    if (attacker->GetExperience().GetLevel() + 2 <= defender->GetExperience().GetLevel())
                        award = MomentTypes::MOMENT_UNIT_KILLED_UNDERDOG_PROMOTIONS;

                    const Map::Instance * const map = Context::Globals::GetMap();
                    const PlotCoord location = attacker->GetLocation();
                    const PlayerTypes attackerOwner = attacker->GetOwner();
                    const PlayerTypes defenderOwner = defender->GetOwner();
                    GreatPersonIndividualTypes individual =
                        GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL;
                    if (map && location.IsValid()) {
                        if (attacker->HasAbility(static_cast<UnitAbilityTypes>(abilities.FindIndex("ABILITY_GREAT_ADMIRAL_STRENGTH")))) {
                            int nearest = 3;
                            const Player::Instance & attackingPlayer =
                                Context::Globals::GetPlayer(attackerOwner);
                            for (const Unit::Instance & candidate : attackingPlayer.GetUnits()) {
                                if (candidate.GetType() == static_cast<UnitTypes>(admiralUnit) &&
                                    candidate.GetLocation().IsValid()) {
                                    const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                    const GreatPersonIndividualTypes value =
                                        candidate.GetGreatPerson().GetIndividual();
                                    if (distance < nearest &&
                                        !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_ADMIRAL,
                                            MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                            static_cast<int>(value), attackerOwner)) {
                                        nearest = distance;
                                        individual = value;
                                    }
                                }
                            }
                            if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                                award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_ADMIRAL;
                        }
                        if (attacker->HasAbility(static_cast<UnitAbilityTypes>(generalAbility))) {
                            int nearest = 3;
                            const Player::Instance & attackingPlayer =
                                Context::Globals::GetPlayer(attackerOwner);
                            for (const Unit::Instance & candidate : attackingPlayer.GetUnits()) {
                                if (candidate.GetType() == static_cast<UnitTypes>(generalUnit) &&
                                    candidate.GetLocation().IsValid()) {
                                    const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                    const GreatPersonIndividualTypes value =
                                        candidate.GetGreatPerson().GetIndividual();
                                    if (distance < nearest &&
                                        !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL,
                                            MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                            static_cast<int>(value), attackerOwner)) {
                                        nearest = distance;
                                        individual = value;
                                    }
                                }
                            }
                            if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                                award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL;
                        } else if (attacker->HasAbility(static_cast<UnitAbilityTypes>(comandanteAbility))) {
                            int nearest = 3;
                            const Player::Instance & attackingPlayer =
                                Context::Globals::GetPlayer(attackerOwner);
                            for (const Unit::Instance & candidate : attackingPlayer.GetUnits()) {
                                if (candidate.GetType() == static_cast<UnitTypes>(comandanteUnit) &&
                                    candidate.GetLocation().IsValid()) {
                                    const int distance = map->GetPlotDistance(location, candidate.GetLocation());
                                    const GreatPersonIndividualTypes value =
                                        candidate.GetGreatPerson().GetIndividual();
                                    if (distance < nearest &&
                                        !HasMomentWithData(MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL,
                                            MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                            static_cast<int>(value), attackerOwner)) {
                                        nearest = distance;
                                        individual = value;
                                    }
                                }
                            }
                            if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                                award = MomentTypes::MOMENT_UNIT_KILLED_ASSISTED_BY_GENERAL;
                        }
                    }

                    if (award != MomentTypes::NO_MOMENT) {
                        Moment moment(award, attackerOwner, location);
                        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                            static_cast<int>(attacker->GetType()));
                        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                            static_cast<int>(defenderOwner));
                        if (individual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL)
                            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
                                                static_cast<int>(individual));
                        HandleMoment(moment);
                    }
                }

                const Map::Instance * const map = Context::Globals::GetMap();
                const Map::Plot::Instance * const plot = map->GetPlot(results.GetLocation());
                if (plot->IsWater() &&
                    (defenderMember->GetFinalDamageTo() >= 100 ||
                     attackerMember->GetFinalDamageTo() >= 100)) {
                    Moment moment(MomentTypes::MOMENT_SHIP_SUNK,
                                  attackerPlayer.GetID(), results.GetLocation());
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                                        static_cast<int>(attackerPlayer.GetEra()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                        static_cast<int>(defenderPlayer.GetID()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                                        static_cast<int>(defenderPlayer.GetEra()));
                    HandleMoment(moment);
                } else {
                    Moment moment(MomentTypes::MOMENT_BATTLE_FOUGHT,
                                  attackerPlayer.GetID(), results.GetLocation());
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                                        static_cast<int>(attackerPlayer.GetEra()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                        static_cast<int>(defenderPlayer.GetID()));
                    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                                        static_cast<int>(defenderPlayer.GetEra()));
                    HandleMoment(moment);
                }
            });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CombatOccurredMomentDispatcher> autoregCombatOccurredMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5740
bool DiplomaticVPChanged::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDiplomaticVPChanged,
               Message::Slot(this, &DiplomaticVPChanged::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e57b0
void DiplomaticVPChanged::OnSignal(PlayerTypes ePlayer, int iChange, bool bVictoryResolution) {
    if (ePlayer == PlayerTypes::NO_PLAYER || iChange < 1 || !bVictoryResolution) return;

    Moment moment(MomentTypes::MOMENT_PLAYER_EARNED_DIPLOMATIC_VICTORY_POINT,
                  ePlayer, PlotCoord());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DiplomaticVPChanged> autoregDiplomaticVPChanged;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DisloyalCityKeptMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/DisloyalCityKeptMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5820
bool DisloyalCityKeptMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDisloyalCityKept,
               Message::Slot(this, &DisloyalCityKeptMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5890
void DisloyalCityKeptMomentDispatcher::OnSignal(
        GameCore::PlayerTypes eNewOwner, const GameCore::City::Instance* pkCity) {
    if (!pkCity) return;

    if (pkCity->GetOriginalOwner() == eNewOwner &&
        !HasMomentWithActionPlot(
            GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
            pkCity->GetLocation(), eNewOwner)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
                      eNewOwner, pkCity->GetLocation());
        HandleMoment(moment);
    }

    Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_DISLOYAL_FREE_CITY,
                  eNewOwner, pkCity->GetLocation());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DisloyalCityKeptMomentDispatcher> autoregDisloyalCityKeptMomentDispatcher;
}

namespace GameCore {
extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_PRODUCTION, YIELD_SCIENCE;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e59a0
bool DistrictConstructedMomentDispatcher::Initialize() {
    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    const int campus = definitions.FindIndex("DISTRICT_CAMPUS");
    const int commercial_hub = definitions.FindIndex("DISTRICT_COMMERCIAL_HUB");
    const int harbor = definitions.FindIndex("DISTRICT_HARBOR");
    const int holy_site = definitions.FindIndex("DISTRICT_HOLY_SITE");
    const int industrial_zone = definitions.FindIndex("DISTRICT_INDUSTRIAL_ZONE");
    const int neighborhood = definitions.FindIndex("DISTRICT_NEIGHBORHOOD");
    const int theater = definitions.FindIndex("DISTRICT_THEATER");
    const int canal = definitions.FindIndex("DISTRICT_CANAL");

    // Linux XP2 RVA 0x29e9c00
    auto handler = [this, campus, commercial_hub, harbor, holy_site, industrial_zone, theater, neighborhood, canal]
    (const GameCore::District::Instance* district, bool built) {
        if (!district || !built) return;

        const int type = static_cast<int>(district->GetType());
        const auto* definition = GameCore::Definitions::GetDistrictDefinitions().Find(
            static_cast<uint32_t>(type));
        if (!definition) return;

        const auto owner = district->GetOwner();
        if (definition->GetTraitReference()) {
            auto& player = GameCore::Context::Globals::GetPlayer(owner);
            const auto civilization_type = player.GetConfiguration().GetCivilizationTypeID();
            const auto* civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
                static_cast<uint32_t>(civilization_type));
            const auto leader_type = player.GetConfiguration().GetLeaderTypeID();
            const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(
                static_cast<uint32_t>(leader_type));
            if (civilization && leader &&
                (civilization->GetTraitCollection().Contains(definition->GetTraitReference()) ||
                    leader->GetTraitCollection().Contains(definition->GetTraitReference())) &&
                !HasMomentWithData(static_cast<GameCore::MomentTypes>(0x0ee0af24),
                    static_cast<GameCore::MomentDataTypes>(0xb68a2b28), type, owner)) {
                Moment moment(static_cast<GameCore::MomentTypes>(0x0ee0af24), owner,
                    district->GetLocation());
                moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xb68a2b28), type);
                if (district->GetCity())
                    moment.SetCityName(district->GetCity()->GetName());
                HandleMoment(moment);
            }
        }

        GameCore::MomentTypes moment_type;
        if (type == campus && district->GetAdjacencyYield(GameCore::YIELD_SCIENCE, false) > 2)
            moment_type = static_cast<GameCore::MomentTypes>(0x675dbc7a);
        else if (type == commercial_hub && district->GetAdjacencyYield(GameCore::YIELD_GOLD, false) > 3)
            moment_type = static_cast<GameCore::MomentTypes>(0x7369db2b);
        else if (type == harbor && district->GetAdjacencyYield(GameCore::YIELD_GOLD, false) > 3)
            moment_type = static_cast<GameCore::MomentTypes>(0xdd68b623);
        else if (type == holy_site && district->GetAdjacencyYield(GameCore::YIELD_FAITH, false) > 2)
            moment_type = static_cast<GameCore::MomentTypes>(0xfff1742e);
        else if (type == industrial_zone && district->GetAdjacencyYield(GameCore::YIELD_PRODUCTION, false) > 3)
            moment_type = static_cast<GameCore::MomentTypes>(0x6a0af64d);
        else if (type == theater && district->GetAdjacencyYield(GameCore::YIELD_CULTURE, false) > 2)
            moment_type = static_cast<GameCore::MomentTypes>(0xd286dae5);
        else if (type == neighborhood) {
            moment_type = static_cast<GameCore::MomentTypes>(0x9e852eed);
            if (HasMoment(moment_type, static_cast<GameCore::PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner)) return;
                moment_type = static_cast<GameCore::MomentTypes>(0x21bc8721);
                if (HasMoment(static_cast<GameCore::MomentTypes>(0x21bc8721), owner)) return;
            }
        } else if (type == canal &&
            !HasMoment(static_cast<GameCore::MomentTypes>(0x47cb51a0), owner))
            moment_type = static_cast<GameCore::MomentTypes>(0x47cb51a0);
        else
            return;

        if (!HasMoment(moment_type, owner)) {
            Moment moment(moment_type, owner, district->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xb68a2b28), type);
            if (district->GetCity())
                moment.SetCityName(district->GetCity()->GetName());
            HandleMoment(moment);
        }
    };
    if (auto* game = GameCore::Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDistrictConstructed, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DistrictConstructedMomentDispatcher> autoregDistrictConstructedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5ba0
bool EmergencyEndedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnEmergencyEnded,
               Message::Slot(this, &EmergencyEndedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5c10
void EmergencyEndedMomentDispatcher::OnSignal(
        GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency,
        int iStartingTurn) {
    if (!Context::Globals::GetGame()) return;

    auto&& v_ = Emergency::Manager::Get();
    const auto* emergency = v_.GetEmergency(
        eTarget, eEmergency, iStartingTurn);
    if (!emergency) return;

    const auto* alliance = Definitions::GetEmergencyAllianceDefinitions().Find(
        static_cast<uint32_t>(eEmergency));
    if (!alliance) return;

    const auto* xp2Alliance = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        alliance->GetEmergencyTypeHash());
    if (!xp2Alliance || !xp2Alliance->IsHostile()) return;

    if (!emergency->IsGoalCompleted()) {
        Moment moment(MomentTypes::MOMENT_EMERGENCY_WON_AS_TARGET,
                      emergency->GetTarget(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_EMERGENCY,
                            static_cast<int>(eEmergency));
        HandleMoment(moment);
    } else {
        for (auto member = emergency->GetMemberPlayers();
             member != emergency->GetMemberPlayersEnd(); ++member) {
            if (!member) continue;

            Moment moment(MomentTypes::MOMENT_EMERGENCY_WON_AS_MEMBER,
                          *member, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_EMERGENCY,
                                static_cast<int>(eEmergency));
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                static_cast<int>(emergency->GetTarget()));
            HandleMoment(moment);
        }
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::EmergencyEndedMomentDispatcher> autoregEmergencyEndedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GameEraChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "au/GameCore/Game/History/GameEraChangedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5dd0
bool GameEraChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGameEraChanged,
               Message::Slot(this, &GameEraChangedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5e40
void GameEraChangedMomentDispatcher::OnSignal(GameCore::EraTypes,
                                               GameCore::EraTypes eNewEra) {
    if (!GameCore::Context::Globals::GetGame()) return;

    const auto* configuration = GameCore::Context::Globals::GetConfiguration();
    if (!configuration) return;
    if (eNewEra == GameCore::Types::GetIndex(configuration->GetStartEra())) return;

    for (GameCore::PlayerTypes ePlayer :
         GameCore::Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        GameCore::MomentTypes eMoment;
        if (GameCore::Game::Eras::Get().HasHeroicGoldenAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_HEROIC_AGE;
        } else if (GameCore::Game::Eras::Get().HasGoldenAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_GOLDEN_AGE;
        } else if (GameCore::Game::Eras::Get().HasDarkAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_DARK_AGE;
        } else {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_NORMAL_AGE;
        }

        GameCore::Game::History::Moment moment(eMoment, ePlayer, GameCore::PlotCoord());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                            static_cast<int>(eNewEra));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GameEraChangedMomentDispatcher> autoregGameEraChangedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5f90
bool GovernmentEnactedMomentDispatcher::Initialize() {
    GameCore::Definitions::GetGovernmentTierDefinitions();

    const auto tier1 = GameCore::Utilities::MakeHash("Tier1");
    const auto tier2 = GameCore::Utilities::MakeHash("Tier2");
    const auto tier3 = GameCore::Utilities::MakeHash("Tier3");
    const auto tier4 = GameCore::Utilities::MakeHash("Tier4");

    // Linux XP2 RVA 0x29ea130
    auto handler = [tier1, self = this, tier2, tier3, tier4](const GameCore::Player::Instance* player,
                                                           GameCore::GovernmentTypes government) {
        const auto* definition = GameCore::Definitions::GetGovernmentDefinitions().Find(
            static_cast<unsigned int>(government));
        if (!player || !definition) return;

        const auto owner = player->GetID();
        if (!definition->GetTier()) return;
        const auto tier = GameCore::Utilities::MakeHash(definition->GetTier());

        MomentTypes type;
        if (tier == tier1) {
            type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST_IN_WORLD;
            if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                if (self->HasMoment(type, owner)) return;
                type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_1_FIRST;
                if (self->HasMoment(type, owner)) return;
            }
        } else if (tier == tier2) {
            type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST_IN_WORLD;
            if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                if (self->HasMoment(type, owner)) return;
                type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_2_FIRST;
                if (self->HasMoment(type, owner)) return;
            }
        } else if (tier == tier3) {
            type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST_IN_WORLD;
            if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                if (self->HasMoment(type, owner)) return;
                type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_3_FIRST;
                if (self->HasMoment(type, owner)) return;
            }
        } else if (tier == tier4) {
            type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST_IN_WORLD;
            if (self->HasMoment(type, PlayerTypes::NO_PLAYER)) {
                if (self->HasMoment(type, owner)) return;
                type = MomentTypes::MOMENT_GOVERNMENT_ENACTED_TIER_4_FIRST;
                if (self->HasMoment(type, owner)) return;
            }
        } else {
            return;
        }
        Moment moment(type, owner, GameCore::PlotCoord());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_GOVERNMENT,
                            static_cast<int>(government));
        self->HandleMoment(moment);
    };
    if (auto* game = GameCore::Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernmentEnacted, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernmentEnactedMomentDispatcher> autoregGovernmentEnactedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6100
bool GovernorPromotedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernorPromoted,
               Message::Slot(this, &GovernorPromotedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6170
void GovernorPromotedMomentDispatcher::OnSignal(const Governor::Instance* governor,
                                                GovernorPromotionTypes promotion) {
    if (!governor) return;
    const auto& currentGovernor = *governor;

    const auto governorType = currentGovernor.GetType();
    const auto* governorDefinition = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(governorType));
    if (!governorDefinition) return;

    const auto& restrictions = Definitions::GetGovernorCannotAssignDefinitions();
    for (const auto* restriction : restrictions) {
        if (restriction &&
            restriction->GetGovernorTypeHash() == governorDefinition->GetGovernorTypeHash() &&
            restriction->IsCannotAssign()) {
            return;
        }
    }

    const auto& promotions = Definitions::GetGovernorPromotionDefinitions();
    auto promotionIterator = promotions.begin();
    const auto promotionEnd = promotions.end();
    if (promotionIterator != promotionEnd) {
        do {
            const auto& eligibleGovernors = (*promotionIterator)->GetGovernorCollection();
            auto eligibleGovernor = eligibleGovernors.begin();
            const auto eligibleGovernorEnd = eligibleGovernors.end();
            if (eligibleGovernor != eligibleGovernorEnd) {
                do {
                    if (static_cast<uint>(governorType) == (*eligibleGovernor)->GetCollectionIndex() &&
                        !currentGovernor.HasPromotion(static_cast<GovernorPromotionTypes>(
                            (*promotionIterator)->GetCollectionIndex()))) {
                        return;
                    }
                } while (++eligibleGovernor != eligibleGovernorEnd);
            }
        } while (++promotionIterator != promotionEnd);
    }

    const auto player = currentGovernor.GetOwner();
    constexpr MomentTypes momentType = MomentTypes::MOMENT_GOVERNOR_FULLY_PROMOTED_FIRST;
    if (HasMoment(momentType, player)) return;

    Moment moment(momentType, player, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GOVERNOR, static_cast<int>(governorType));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernorPromotedMomentDispatcher> autoregGovernorPromotedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6340
bool GovernorAppointedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGovernorAppointed,
               Message::Slot(this, &GovernorAppointedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e63b0
void GovernorAppointedMomentDispatcher::OnSignal(const Governor::Instance* governor) {
    if (!governor) return;

    const PlayerTypes player = governor->GetOwner();
    const auto& definitions = Definitions::GetGovernorDefinitions();
    const auto& playerGovernors = Player::Governors::Get(player);

    for (const auto* definition : definitions) {
        const auto governorType = static_cast<GovernorTypes>(definition->GetCollectionIndex());
        bool cannotAssign = false;
        for (const auto* restriction : Definitions::GetGovernorCannotAssignDefinitions()) {
            if (restriction && restriction->GetGovernorTypeHash() == definition->GetGovernorTypeHash() &&
                restriction->IsCannotAssign()) {
                cannotAssign = true;
                break;
            }
        }

        if (cannotAssign) continue;
        if (playerGovernors.CanEverAppointGovernor(governorType) &&
            !playerGovernors.HasGovernor(governorType)) {
            return;
        }
    }

    const auto momentType = MomentTypes::MOMENT_GOVERNOR_ALL_APPOINTED_FIRST;
    if (HasMoment(momentType, player)) return;

    Moment moment(momentType, player, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GOVERNOR,
                        static_cast<int>(governor->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GovernorAppointedMomentDispatcher> autoregGovernorAppointedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6550
bool ImprovementConstructedMomentDispatcher::Initialize() {
    const int beach_resort = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_BEACH_RESORT");
    const int mountain_tunnel = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_MOUNTAIN_TUNNEL");
    const int geothermal_plant = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_GEOTHERMAL_PLANT");
    const int solar_farm = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_SOLAR_FARM");
    const int wind_farm = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_WIND_FARM");
    const int offshore_wind_farm = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_OFFSHORE_WIND_FARM");
    const int industry = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_INDUSTRY");
    const int corporation = Definitions::GetImprovementDefinitions().FindIndex("IMPROVEMENT_CORPORATION");

    // Linux XP2 RVA 0x29ea460
    auto handler = [this, beach_resort, mountain_tunnel, geothermal_plant, solar_farm,
                    wind_farm, offshore_wind_farm, industry, corporation](
        Map::Plot::Instance* plot, const ImprovementInitializationParameters& params) {
        if (!plot) return;
        const int type = static_cast<int>(params.m_eType);
        if (type == -1) return;

        const auto* improvement = Definitions::GetImprovementDefinitions().At(
            static_cast<unsigned int>(type));
        if (!improvement) return;

        const PlayerTypes owner = plot->GetImprovementOwner();
        if (owner == static_cast<PlayerTypes>(-1) || params.m_bFromCityTransfer) return;

        if (improvement->GetTraitReference()) {
            const auto& player = Context::Globals::GetPlayer(owner);
            const auto civilization_type = player.GetConfiguration().GetCivilizationTypeID();
            const auto* civilization = Definitions::GetCivilizationDefinitions().Find(
                static_cast<unsigned int>(civilization_type));
            const auto leader_type = player.GetConfiguration().GetLeaderTypeID();
            const auto* leader = Definitions::GetLeaderDefinitions().Find(
                static_cast<unsigned int>(leader_type));
            if (civilization && leader &&
                (civilization->GetTraitCollection().Contains(improvement->GetTraitReference()) ||
                 leader->GetTraitCollection().Contains(improvement->GetTraitReference())) &&
                !HasMomentWithData(static_cast<MomentTypes>(0x72f5bd20), static_cast<MomentDataTypes>(0x52ab403e),
                                   type, owner)) {
                Moment moment(static_cast<MomentTypes>(0x72f5bd20), owner, plot->GetLocation());
                moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
                HandleMoment(moment);
            }
        }

        const auto& features = Map::Feature::Manager::Get();
        const auto& yields = Definitions::GetYieldDefinitions();
        auto yield = yields.begin();
        const auto yield_end = yields.end();
        while (yield != yield_end) {
            const auto* yield_definition = *yield;
            if (yield_definition) {
                const auto yield_type = yield_definition->GetCollectionIndex();
                const auto plot_index = plot->GetIndex();
                if (features.GetPlotYield(plot_index, static_cast<YieldTypes>(static_cast<int>(yield_type))) > 0) {
                    if (!HasMoment(static_cast<MomentTypes>(0xd2b63f0d), owner)) {
                        const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
                        if (const auto* city = City::CManager::GetCity(owning_city)) {
                            Moment moment(static_cast<MomentTypes>(0xd2b63f0d), owner, plot->GetLocation());
                            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
                            moment.SetCityName(city->GetName());
                            HandleMoment(moment);
                        }
                    }
                    break;
                }
            }
            ++yield;
        }

        if (type == beach_resort) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xd9ebdae2);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x8e32c7f4), owner)) return;
                moment_type = static_cast<MomentTypes>(0x8e32c7f4);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owning_city);
            if (city)
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else if (type == mountain_tunnel) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xe43edfed);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0xeb9d972e), owner)) return;
                moment_type = static_cast<MomentTypes>(0xeb9d972e);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
            HandleMoment(moment);
            return;
        } else if (type == geothermal_plant || type == solar_farm ||
                   type == wind_farm || type == offshore_wind_farm) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xa23b6cb2);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x5a4512e7), owner)) return;
                moment_type = static_cast<MomentTypes>(0x5a4512e7);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            moment.SetExtraData(static_cast<MomentDataTypes>(0x52ab403e), type);
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owning_city);
            if (city)
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else if (type == industry) {
            MomentTypes moment_type = static_cast<MomentTypes>(0xc0690881);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x9463a5fd), owner)) return;
                moment_type = static_cast<MomentTypes>(0x9463a5fd);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            const ResourceTypes resource_type = plot->GetResourceType();
            if (resource_type != static_cast<ResourceTypes>(-1))
                moment.SetExtraData(static_cast<MomentDataTypes>(0x3bda8bb9), static_cast<int>(resource_type));
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owning_city);
            if (city)
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else if (type == corporation) {
            MomentTypes moment_type = static_cast<MomentTypes>(0x8cfaa979);
            if (HasMoment(moment_type, static_cast<PlayerTypes>(-1))) {
                if (HasMoment(moment_type, owner) ||
                    HasMoment(static_cast<MomentTypes>(0x1a433746), owner)) return;
                moment_type = static_cast<MomentTypes>(0x1a433746);
            }
            Moment moment(moment_type, owner, plot->GetLocation());
            const ResourceTypes resource_type = plot->GetResourceType();
            if (resource_type != static_cast<ResourceTypes>(-1))
                moment.SetExtraData(static_cast<MomentDataTypes>(0x3bda8bb9), static_cast<int>(resource_type));
            const Player::CityID owning_city = plot->GetCityAttributes().GetOwningCity();
            if (const auto* city = City::CManager::GetCity(owning_city))
                moment.SetCityName(city->GetName());
            HandleMoment(moment);
            return;
        } else {
            return;
        }
    };
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnImprovementConstructed, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ImprovementConstructedMomentDispatcher> autoregImprovementConstructedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6770
bool InquisitionLaunchedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnInquisitionLaunched,
               Message::Slot(this, &InquisitionLaunchedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e67e0
void InquisitionLaunchedMomentDispatcher::OnSignal(PlayerTypes ePlayer,
                                                    ReligionTypes eReligion) {
    if (ePlayer == PlayerTypes::NO_PLAYER ||
        eReligion == ReligionTypes::NO_RELIGION) {
        return;
    }

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_INQUISITION_LAUNCHED_FIRST_IN_WORLD;
    const MomentTypes eMoment =
        HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)
            ? MomentTypes::MOMENT_INQUISITION_LAUNCHED
            : eFirstInWorld;
    Moment moment(eMoment, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RELIGION,
                        static_cast<int>(eReligion));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::InquisitionLaunchedMomentDispatcher> autoregInquisitionLaunchedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/NationalParkCreatedDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/NationalParkCreatedDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6890
bool NationalParkCreatedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnNationalParkConstructed,
               Message::Slot(this, &NationalParkCreatedDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6900
void NationalParkCreatedDispatcher::OnSignal(PlayerTypes ePlayer,
                                              PlotCoord kLocation) {
    if (ePlayer == PlayerTypes::NO_PLAYER || !kLocation.IsValid()) return;

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_NATIONAL_PARK_CREATED_FIRST_IN_WORLD;
    const MomentTypes eMoment =
        HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)
            ? MomentTypes::MOMENT_NATIONAL_PARK_CREATED
            : eFirstInWorld;
    Moment moment(eMoment, ePlayer, kLocation);
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::NationalParkCreatedDispatcher> autoregNationalParkCreatedDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e69a0
bool ProjectCompletedMomentDispatcher::Initialize() {
    const auto& definitions = Definitions::GetProjectDefinitions();
    const auto manhattan = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_MANHATTAN_PROJECT"));
    const auto ivy = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_OPERATION_IVY"));
    const auto satellite = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_EARTH_SATELLITE"));
    const auto moon = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_MOON_LANDING"));
    const auto mars = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_MARS_BASE"));
    const auto exoplanet = static_cast<ProjectTypes>(definitions.FindIndex("PROJECT_LAUNCH_EXOPLANET_EXPEDITION"));

    // Linux XP2 RVA 0x29ead00
    auto handler = [manhattan, ivy, satellite, moon, mars, exoplanet, this](
        City::Instance* city, ProjectTypes project) {
        if (manhattan != project && ivy != project &&
            satellite != project && moon != project &&
            mars != project && exoplanet != project)
            return;

        const PlayerTypes owner = city->GetOwner();
        bool firstInWorld = true;
        bool firstForOwner = false;
        Player::Manager& playerManager = Player::Manager::GetInstance();
        const auto& players = playerManager.GetWasEverAlive();
        for (const auto& player : players) {
            const int count = player->GetStats().GetNumProjectsAdvanced(project);
            if (player->GetID() == owner)
                firstForOwner = count == 1;
            else if (count > 0)
                firstInWorld = false;
        }

        const bool worldFirst = firstForOwner && firstInWorld;
        if (worldFirst) {
            MomentTypes worldType = MomentTypes::NO_MOMENT;
            if (project == satellite)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH_FIRST_IN_WORLD;
            else if (project == moon)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING_FIRST_IN_WORLD;
            else if (project == mars)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS_FIRST_IN_WORLD;
            else if (project == exoplanet)
                worldType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET_FIRST_IN_WORLD;

            if (worldType != MomentTypes::NO_MOMENT) {
                Moment moment(worldType, owner, PlotCoord());
                moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT, static_cast<int>(project));
                HandleMoment(moment);
            }
        }

        if (!firstForOwner) return;
        MomentTypes personalType = MomentTypes::NO_MOMENT;
        if (project == manhattan)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MANHATTEN;
        else if (project == ivy)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_OPERATION_IVY;
        else if (project == satellite && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_SATELLITE_LAUNCH;
        else if (project == moon && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MOON_LANDING;
        else if (project == mars && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_MARS;
        else if (project == exoplanet && !worldFirst)
            personalType = MomentTypes::MOMENT_PROJECT_FOUNDED_EXOPLANET;

        if (personalType != MomentTypes::NO_MOMENT) {
            Moment moment(personalType, owner, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PROJECT,
                                static_cast<int>(project));
            HandleMoment(moment);
        }
    };
    if (manhattan != ProjectTypes::NO_PROJECT || ivy != ProjectTypes::NO_PROJECT ||
        satellite != ProjectTypes::NO_PROJECT || moon != ProjectTypes::NO_PROJECT ||
        mars != ProjectTypes::NO_PROJECT || exoplanet != ProjectTypes::NO_PROJECT) {
        if (auto* game = Context::Globals::EditGame()) {
            Listen(game->GetSignals().OnProjectAdvancedInCity, handler);
        }
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ProjectCompletedMomentDispatcher> autoregProjectCompletedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6b80
bool RandomEventSeaLevelDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRandomEventSeaLevel,
               Message::Slot(this, &RandomEventSeaLevelDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6bf0
void RandomEventSeaLevelDispatcher::OnSignal(GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == GameCore::RandomEventTypes::NO_RANDOM_EVENT) return;

    for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        Moment moment(MomentTypes::MOMENT_CLIMATE_CHANGE_PHASE, ePlayer, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RANDOM_EVENT,
                            static_cast<int>(eRandomEvent));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RandomEventSeaLevelDispatcher> autoregRandomEventSeaLevelDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ReligionFoundedMomentDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/Game/History/ReligionFoundedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6cb0
bool ReligionFoundedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnReligionFounded,
               Message::Slot(this, &ReligionFoundedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6d20
void ReligionFoundedMomentDispatcher::OnSignal(PlayerTypes ePlayer,
                                                ReligionTypes eReligion) {
    auto* game = Context::Globals::EditGame();
    if (ePlayer == PlayerTypes::NO_PLAYER || !game) return;

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_RELIGION_FOUNDED_FIRST_IN_WORLD;
    const MomentTypes eMoment =
        HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)
            ? MomentTypes::MOMENT_RELIGION_FOUNDED
            : eFirstInWorld;
    Moment moment(eMoment, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RELIGION,
                        static_cast<int>(eReligion));
    moment.SetExtraData(
        MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
        static_cast<int>(Context::Globals::GetPlayer(ePlayer).GetReligion().GetGreatPersonFounder()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ReligionFoundedMomentDispatcher> autoregReligionFoundedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RiverFloodMitigated.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/RiverFloodMitigated.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6e00
bool RiverFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRiverFloodMitigated,
               Message::Slot(this, &RiverFloodMitigated::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6e70
void RiverFloodMitigated::OnSignal(PlayerTypes eMitigatingPlayer,
                                   NamedRiverTypes eFloodingRiver,
                                   RandomEventTypes) {
    if (eMitigatingPlayer == PlayerTypes::NO_PLAYER ||
        eFloodingRiver == NamedRiverTypes::NO_NAMED_RIVER) {
        return;
    }

    const MomentTypes eMoment = MomentTypes::MOMENT_MITIGATED_RIVER_FLOOD;
    if (HasMoment(eMoment, eMitigatingPlayer)) return;

    Moment moment(eMoment, eMitigatingPlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_NAMED_RIVER,
                        static_cast<int>(eFloodingRiver));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RiverFloodMitigated> autoregRiverFloodMitigated;
}

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#endif
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "au/GameCore/Game/History/RouteChangedDispatched.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6f00
bool RouteChangedDispatched::Initialize() {
    const auto railroad = static_cast<RouteTypes>(
        Definitions::GetRouteDefinitions().FindIndex("ROUTE_RAILROAD"));
    auto* dispatcher = this;
    // Linux XP2 RVA 0x29eb070
    auto handler = [dispatcher, railroad](const PlotCoord& location, RouteTypes route, PlayerTypes player) {
        if (!location.IsValid()) return;
        if (route == RouteTypes::NO_ROUTE || player == PlayerTypes::NO_PLAYER) return;

        MomentTypes moment_type = static_cast<MomentTypes>(0x7dbce35d);
        if (dispatcher->HasMoment(moment_type, PlayerTypes::NO_PLAYER)) {
            if (dispatcher->HasMoment(moment_type, player)) return;
            moment_type = static_cast<MomentTypes>(0x435e2210);
            if (dispatcher->HasMoment(moment_type, player)) return;
        }

        const auto* map = Context::Globals::GetMap();
        if (!map) return;

        eastl::pair<PlotCoord, PlotCoord> cities;
        const auto& builder = map->GetRouteBuilder();
        if (!builder.HasTwoCitiesConnectedByRoute(location, railroad, player, cities)) return;

        const auto* first = City::CManager::GetCityAt(cities.first);
        const auto* second = City::CManager::GetCityAt(cities.second);
        if (!first || !second) return;

        Moment moment(moment_type, player, location);
        {
            LocalizationString city_name(first->GetName());
            moment.SetCityName(city_name);
        }
        {
            LocalizationString city_name(second->GetName());
            moment.SetOtherCityName(city_name);
        }
        dispatcher->HandleMoment(moment);
    };
    if (railroad != RouteTypes::NO_ROUTE) {
        if (auto* game = Context::Globals::EditGame()) {
            Listen(game->GetSignals().OnRouteChanged, handler);
        }
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RouteChangedDispatched> autoregRouteChangedDispatched;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6ff0
bool TechCompletedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTechnologyResearched,
               Message::Slot(this, &TechCompletedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e7060
void TechCompletedMomentDispatcher::OnSignal(Player::Instance* player, TechTypes technology) {
    if (!player || technology == static_cast<TechTypes>(-1)) return;

    const PlayerTypes playerId = player->GetID();
    const auto* definition = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(technology));
    if (!definition) return;

    const auto* era = definition->GetEraReference();
    if (!era) return;
    const EraTypes eEra = static_cast<EraTypes>(era->GetEraTypeHash());

    const auto* configuration = Context::Globals::GetConfiguration();
    if (!configuration) return;
    const EraTypes startEra = configuration->GetStartEra();
    if (startEra == eEra) return;
    if (Rules::Era::Get().GetMaxEra(startEra, eEra) == startEra) return;

    bool firstInWorld = true;
    bool firstTechnologyForPlayer = false;
    Player::Manager& playerManager = Player::Manager::GetInstance();
    const auto& players = playerManager.GetWasEverAlive();
    for (const auto& otherPlayer : players) {
        int count = otherPlayer->GetStats().GetNumTechnologiesResearchedPerEra(eEra);
        if (otherPlayer->GetID() == playerId) {
            firstTechnologyForPlayer = count == 1;
        } else if (count > 0) {
            firstInWorld = false;
        }
    }

    firstInWorld = firstTechnologyForPlayer && firstInWorld;

    MomentTypes momentType = MomentTypes::NO_MOMENT;
    if (firstInWorld) {
        momentType = MomentTypes::MOMENT_TECH_RESEARCHED_IN_ERA_FIRST_IN_WORLD;
    } else if (firstTechnologyForPlayer == true) {
        momentType = MomentTypes::MOMENT_TECH_RESEARCHED_IN_ERA_FIRST;
    }

    if (momentType != MomentTypes::NO_MOMENT) {
        Moment moment(momentType, playerId, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(eEra));
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TECHNOLOGY, static_cast<int>(technology));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::TechCompletedMomentDispatcher> autoregTechCompletedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TradingPostChangedDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "au/GameCore/Game/History/TradingPostChangedDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7240
bool TradingPostChangedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTradingPostChanged,
               Message::Slot(this, &TradingPostChangedDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e72b0
void TradingPostChangedDispatcher::OnSignal(const GameCore::City::Instance& city,
                                            GameCore::PlayerTypes player,
                                            bool constructed) {
    if (!constructed || player == city.GetOwner() || city.IsCityState()) return;

    {
        auto other = Context::Globals::GetPlayer(city.GetOwner()).GetCities().begin();
        const auto end = Context::Globals::GetPlayer(city.GetOwner()).GetCities().end();
        for (; other != end; ++other) {
            const auto& otherCity = *other;
            if (otherCity.GetComponentID() != city.GetComponentID() &&
                (otherCity.GetTrade().HasActiveTradingPost(player) ||
                 otherCity.GetTrade().HasInactiveTradingPost(player))) {
                return;
            }
        }
    }

    bool complete = false;
    for (const auto* candidate : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (!candidate) continue;

        bool all = true;
        for (const auto opponent : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (candidate->GetID() != opponent &&
                !candidate->GetTrade().HasTradingPostInOpponentCity(opponent, false)) {
                all = false;
                break;
            }
        }
        if (all && candidate->GetID() == player) complete = true;
    }

    if (complete) {
        const auto type = static_cast<GameCore::MomentTypes>(0x1859a943);
        if (!HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
            Moment moment(type, player, city.GetLocation());
            HandleMoment(moment);
        } else {
            if (HasMoment(type, player) ||
                HasMoment(static_cast<GameCore::MomentTypes>(0x53fd2135), player)) {
                return;
            }

            Moment moment(static_cast<GameCore::MomentTypes>(0x53fd2135), player,
                          city.GetLocation());
            HandleMoment(moment);
        }
    } else {
        if (HasMomentWithData(static_cast<GameCore::MomentTypes>(0x8c22ce24),
                              static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                              static_cast<int>(city.GetOwner()), player)) {
            return;
        }

        Moment moment(static_cast<GameCore::MomentTypes>(0x8c22ce24), player,
                      city.GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                            static_cast<int>(city.GetOwner()));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::TradingPostChangedDispatcher> autoregTradingPostChangedDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7650
bool UnitPromotedMomentDispatcher::Initialize() {
    const int spy = Definitions::GetUnitDefinitions().FindIndex("UNIT_SPY");
    // Linux XP2 RVA 0x29eb350
    auto handler = [spy, this](const Unit::Instance* unit, int level) {
        if (!unit) return;

        const int type = static_cast<int>(unit->GetType());
        const auto player = unit->GetOwner();
        const int spyType = spy;
        if (level == 5 && type != spyType) {
            constexpr MomentTypes initial = MomentTypes::MOMENT_UNIT_HIGH_LEVEL_FIRST;
            constexpr MomentTypes repeat = MomentTypes::MOMENT_UNIT_HIGH_LEVEL;
            Moment moment(HasMoment(initial, player) ? repeat : initial,
                          player, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                static_cast<int>(unit->GetType()));
            HandleMoment(moment);
        } else if (level == 4 && type == spyType) {
            constexpr MomentTypes initial = MomentTypes::MOMENT_SPY_MAX_LEVEL_FIRST;
            constexpr MomentTypes repeat = MomentTypes::MOMENT_SPY_MAX_LEVEL;
            Moment moment(HasMoment(initial, player) ? repeat : initial,
                          player, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                static_cast<int>(unit->GetType()));

            const auto& name = unit->GetExperience().GetVeteranName();
            if (name.Compare("") != 0) moment.SetUnitCitizenName(name);
            HandleMoment(moment);
        }
    };
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitPromoted, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitPromotedMomentDispatcher> autoregUnitPromotedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7740
bool UnitArmyFormedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitArmyFormed,
               Message::Slot(this, &UnitArmyFormedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e77b0
void UnitArmyFormedMomentDispatcher::OnSignal(const GameCore::Unit::Instance* unit) {
    if (!unit) return;

    const GameCore::PlayerTypes owner = unit->GetOwner();
    GameCore::MomentTypes momentType;
    if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMADA_FIRST_IN_WORLD;
        if (HasMoment(momentType, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(momentType, owner)) return;
            momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMADA_FIRST;
            if (HasMoment(momentType, owner)) return;
        }
    } else {
        momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMY_FIRST_IN_WORLD;
        if (HasMoment(momentType, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(momentType, owner)) return;
            momentType = GameCore::MomentTypes::MOMENT_FORMATION_ARMY_FIRST;
            if (HasMoment(momentType, owner)) return;
        }
    }

    Moment moment(momentType, unit->GetOwner(), GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(unit->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitArmyFormedMomentDispatcher> autoregUnitArmyFormedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCorpsFormedMomentDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/UnitCorpsFormedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e78d0
bool UnitCorpsFormedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitCorpsFormed,
               Message::Slot(this, &UnitCorpsFormedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e7940
void UnitCorpsFormedMomentDispatcher::OnSignal(const GameCore::Unit::Instance* unit) {
    if (!unit) return;

    const auto player = unit->GetOwner();
    GameCore::MomentTypes type;
    if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        type = static_cast<GameCore::MomentTypes>(0x789f7c18);
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, player)) return;
            type = static_cast<GameCore::MomentTypes>(0x660e4c26);
            if (HasMoment(type, player)) return;
        }
    } else {
        type = static_cast<GameCore::MomentTypes>(0x21c8f156);
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, player)) return;
            type = static_cast<GameCore::MomentTypes>(0xc533751e);
            if (HasMoment(type, player)) return;
        }
    }

    Moment moment(type, unit->GetOwner(), GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(unit->GetType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitCorpsFormedMomentDispatcher> autoregUnitCorpsFormedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7a60
bool UnitCreatedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitCreated,
               Message::Slot(this, &UnitCreatedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e7ad0
void UnitCreatedMomentDispatcher::OnSignal(const GameCore::Unit::Instance* unit,
                                             const GameCore::City::Instance*) {
    auto* game = GameCore::Context::Globals::EditGame();
    if (!unit) return;
    if (!game) return;

    auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    if (player.IsScratch() || unit->IsLevied() || unit->IsHero()) return;

    const int type = static_cast<int>(unit->GetType());
    const auto* definition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned int>(type));
    if (!definition) return;

    if (definition->GetTraitReference()) {
        const auto civilizationType = player.GetConfiguration().GetCivilizationTypeID();
        auto&& v_ = GameCore::Definitions::GetCivilizationDefinitions();
        const auto* civilization = v_.Find(
            static_cast<unsigned int>(civilizationType));
        const auto leaderType = player.GetConfiguration().GetLeaderTypeID();
        const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(
            static_cast<unsigned int>(leaderType));
        if (civilization && leader &&
            (civilization->GetTraitCollection().Contains(definition->GetTraitReference()) ||
             leader->GetTraitCollection().Contains(definition->GetTraitReference())) &&
            !HasMomentWithData(static_cast<GameCore::MomentTypes>(0x69770679),
                               static_cast<GameCore::MomentDataTypes>(0xa136e882), type, player.GetID())) {
            Moment moment(static_cast<GameCore::MomentTypes>(0x69770679), player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            HandleMoment(moment);
        }
    }

    if (definition->GetStrategicResourceReference() &&
        player.GetUnits().CanEverTrain(static_cast<GameCore::UnitTypes>(type))) {
        const int index = static_cast<int>(
            definition->GetStrategicResourceReference()->GetCollectionIndex());
        const auto world = static_cast<GameCore::MomentTypes>(0x60c5d5f2);
        const auto personal = static_cast<GameCore::MomentTypes>(0xdcff48fb);
        const auto resourceData = static_cast<GameCore::MomentDataTypes>(0x3bda8bb9);
        const bool previous = HasMomentWithData(world, resourceData, index,
                                                static_cast<GameCore::PlayerTypes>(-1));
        auto momentType = world;
        bool create = true;
        if (previous) {
            if (HasMomentWithData(world, resourceData, index, player.GetID())) {
                create = false;
            } else if (HasMomentWithData(personal, resourceData, index, player.GetID())) {
                create = false;
            } else {
                momentType = personal;
            }
        }
        if (create) {
            Moment moment(momentType, player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            moment.SetExtraData(resourceData, index);
            HandleMoment(moment);
        }
    }

    const auto domain = unit->GetDomain();
    if (domain == static_cast<GameCore::DomainTypes>(0)) {
        const auto world = static_cast<GameCore::MomentTypes>(0x1269d6e0);
        const auto personal = static_cast<GameCore::MomentTypes>(0x08ac7f62);
        const bool previous = HasMoment(world, static_cast<GameCore::PlayerTypes>(-1));
        auto momentType = world;
        bool create = true;
        if (previous) {
            if (HasMoment(world, player.GetID())) {
                create = false;
            } else if (HasMoment(personal, player.GetID())) {
                create = false;
            } else {
                momentType = personal;
            }
        }
        if (create) {
            Moment moment(momentType, player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x4de4292b),
                                static_cast<int>(player.GetEra()));
            HandleMoment(moment);
        }
    } else if (domain == static_cast<GameCore::DomainTypes>(1)) {
        const auto world = static_cast<GameCore::MomentTypes>(0x34c90daf);
        const auto personal = static_cast<GameCore::MomentTypes>(0x3f0506ae);
        const bool previous = HasMoment(world, static_cast<GameCore::PlayerTypes>(-1));
        auto momentType = world;
        bool create = true;
        if (previous) {
            if (HasMoment(world, player.GetID())) {
                create = false;
            } else if (HasMoment(personal, player.GetID())) {
                create = false;
            } else {
                momentType = personal;
            }
        }
        if (create) {
            Moment moment(momentType, player.GetID(), unit->GetLocation());
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa136e882), type);
            moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0x4de4292b),
                                static_cast<int>(player.GetEra()));
            HandleMoment(moment);
        }
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitCreatedMomentDispatcher> autoregUnitCreatedMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7f90
bool UnitTourismBombMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitTourismBomb,
               Message::Slot(this, &UnitTourismBombMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8000
void UnitTourismBombMomentDispatcher::OnSignal(const GameCore::Unit::Instance* pkUnit,
                                               const GameCore::PlotCoord& kLocation,
                                               int,
                                               GameCore::RockBandResultTypes) {
    if (!pkUnit || !kLocation.IsValid()) return;

    auto type = GameCore::MomentTypes::MOMENT_UNIT_TOURISM_BOMB_FIRST_IN_WORLD;
    if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
        if (HasMoment(type, pkUnit->GetOwner())) return;
        type = GameCore::MomentTypes::MOMENT_UNIT_TOURISM_BOMB;
        if (HasMoment(type, pkUnit->GetOwner())) return;
    }

    const auto player = pkUnit->GetOwner();
    Moment moment(type, player, kLocation);
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(pkUnit->GetType()));

    if (const auto* map = GameCore::Context::Globals::GetMap()) {
        if (const auto* plot = map->GetPlot(kLocation)) {
            const auto& owningCity = plot->GetCityAttributes().GetOwningCity();
            if (owningCity.IsValid()) {
                if (const auto* city = GameCore::City::CManager::GetCity(owningCity)) {
                    GameCore::LocalizationString cityName(city->GetName());
                    moment.SetCityName(cityName);
                }
            }
        }
    }

    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitTourismBombMomentDispatcher> autoregUnitTourismBombMomentDispatcher;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e81a0
bool WorldCongressResolutionBidSuccessful::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnWorldCongressResolutionBidSuccessful,
               Message::Slot(this, &WorldCongressResolutionBidSuccessful::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8210
void WorldCongressResolutionBidSuccessful::OnSignal(
    GameCore::Congress::Manager &, const GameCore::Congress::Resolution & kResolution,
    GameCore::PlayerTypes eWinningPlayer) {
    const auto momentType = GameCore::MomentTypes::MOMENT_WORLD_CONGRESS_RESOLUTION_BID_SUCCESSFUL;
    if (eWinningPlayer == GameCore::PlayerTypes::NO_PLAYER || HasMoment(momentType, eWinningPlayer))
        return;

    GameCore::Game::History::Moment moment(momentType, eWinningPlayer, GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOLUTION,
                        static_cast<int>(kResolution.GetResolutionType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::WorldCongressResolutionBidSuccessful> autoregWorldCongressResolutionBidSuccessful;
}

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionVoteSuccessful.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/WorldCongressResolutionVoteSuccessful.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e82b0
bool WorldCongressResolutionVoteSuccessful::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnWorldCongressResolutionVoteSuccessful,
               Message::Slot(this, &WorldCongressResolutionVoteSuccessful::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8320
void WorldCongressResolutionVoteSuccessful::OnSignal(
    GameCore::Congress::Manager &, const GameCore::Congress::Resolution & kResolution) {
    GameCore::PlayerTypes eVoter = GameCore::PlayerTypes::NO_PLAYER;
    const auto & aPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs();
    for (const GameCore::PlayerTypes ePlayer : aPlayers) {
        if (kResolution.GetPlayerVotes(ePlayer) > 0) {
            if (eVoter != GameCore::PlayerTypes::NO_PLAYER)
                return;
            eVoter = ePlayer;
        }
    }

    const auto momentType = GameCore::MomentTypes::MOMENT_WORLD_CONGRESS_RESOLUTION_VOTE_SUCCESSFUL_AS_ONLY_VOTER;
    if (eVoter == GameCore::PlayerTypes::NO_PLAYER || HasMoment(momentType, eVoter))
        return;

    GameCore::Game::History::Moment moment(momentType, eVoter, GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOLUTION,
                        static_cast<int>(kResolution.GetResolutionType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::WorldCongressResolutionVoteSuccessful> autoregWorldCongressResolutionVoteSuccessful;
}

namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::HeroCreated> autoregHeroCreated;
}

namespace GameCore::Game::History {

bool HeroCreated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroCreated,
               Message::Slot(this, &HeroCreated::OnSignal));
    }
    return true;
}

} // namespace GameCore::Game::History

namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::HeroExpired> autoregHeroExpired;
}

namespace GameCore::Game::History {

bool HeroExpired::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnHeroExpired,
               Message::Slot(this, &HeroExpired::OnSignal));
    }
    return true;
}

using DefaultCollector = Message::SignalBase::CollectorDefault<void>;

template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, HeroClassTypes), DefaultCollector>&,
    std::function<void (Unit::Instance *, HeroClassTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, ResourceTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, ResourceTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, Map::Plot::Instance *, GreatWorkTypes), DefaultCollector>&,
    std::function<void (const Unit::Instance *, const Map::Plot::Instance *, GreatWorkTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, ReligionTypes, BeliefTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, ReligionTypes, BeliefTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (City::Instance *, bool), DefaultCollector>&,
    std::function<void (const City::Instance *, bool)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (City::Instance *, ReligionTypes, ReligionTypes), DefaultCollector>&,
    std::function<void (const City::Instance *, ReligionTypes, ReligionTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance *, int), DefaultCollector>&,
    std::function<void (const City::Instance *, int)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance *, ResourceTypes), DefaultCollector>&,
    std::function<void (const City::Instance *, ResourceTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance *, PlayerTypes, CityTransferTypes), DefaultCollector>&,
    std::function<void (const City::Instance *, PlayerTypes, CityTransferTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Player::Instance *, CivicTypes), DefaultCollector>&,
    std::function<void (Player::Instance *, CivicTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Player::CityID, CoastalLowlandTypes), DefaultCollector>&,
    std::function<void (Player::CityID, CoastalLowlandTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, int, bool), DefaultCollector>&,
    std::function<void (PlayerTypes, int, bool)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, const City::Instance *), DefaultCollector>&,
    std::function<void (PlayerTypes, const City::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, EmergencyTypes, int), DefaultCollector>&,
    std::function<void (PlayerTypes, EmergencyTypes, int)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (EraTypes, EraTypes), DefaultCollector>&,
    std::function<void (EraTypes, EraTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const Governor::Instance *, GovernorPromotionTypes), DefaultCollector>&,
    std::function<void (const Governor::Instance *, GovernorPromotionTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const Governor::Instance *), DefaultCollector>&,
    std::function<void (const Governor::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, ReligionTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, ReligionTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, PlotCoord), DefaultCollector>&,
    std::function<void (PlayerTypes, PlotCoord)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (RandomEventTypes), DefaultCollector>&,
    std::function<void (RandomEventTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, NamedRiverTypes, RandomEventTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, NamedRiverTypes, RandomEventTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Player::Instance *, TechTypes), DefaultCollector>&,
    std::function<void (Player::Instance *, TechTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance &, PlayerTypes, bool), DefaultCollector>&,
    std::function<void (const City::Instance &, PlayerTypes, bool)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const Unit::Instance *), DefaultCollector>&,
    std::function<void (const Unit::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, const City::Instance *), DefaultCollector>&,
    std::function<void (const Unit::Instance *, const City::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, const PlotCoord &, int, RockBandResultTypes), DefaultCollector>&,
    std::function<void (const Unit::Instance *, const PlotCoord &, int, RockBandResultTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Congress::Manager &, const Congress::Resolution &, PlayerTypes), DefaultCollector>&,
    std::function<void (Congress::Manager &, const Congress::Resolution &, PlayerTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Congress::Manager &, const Congress::Resolution &), DefaultCollector>&,
    std::function<void (Congress::Manager &, const Congress::Resolution &)>);

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ResourceMonopolyGained> autoregResourceMonopolyGained;
}
