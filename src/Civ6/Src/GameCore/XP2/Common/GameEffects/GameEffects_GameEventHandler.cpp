#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_EntryEvent.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.parts/GoodyHutSubType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.parts/GoodyHutSubType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.parts/GovernorCannotAssign.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/Moment.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include <sstream>
#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x23de2b0
GameEventHandler::GameEventHandler(Instance& gameEffects) : m_GameEffects(gameEffects) {
    auto& worldBuilder = GameCore::Context::Globals::GetContext()->GetWorldBuilder();
    if (worldBuilder.IsActive()) return;

    auto& signals = GameCore::Context::Globals::GetGame()->GetSignals();
    m_UnitMovedRouterHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2419f20
        [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            if (!unit) return;
            auto it = m_UnitMovedSignals.find(unit->GetComponentID());
            if (it != m_UnitMovedSignals.end()) it->second.Dispatch(unit, from, to);
        });
    m_PlayerUnitMovedRouterHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x241a060
        [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            if (!unit) return;
            auto it = m_PlayerUnitMovedSignals.find(unit->GetOwner());
            if (it != m_PlayerUnitMovedSignals.end()) it->second.Dispatch(unit, from, to);
        });

    Listen(signals.OnBeliefAddedToReligion.Subscribe(
        Slot(this, &GameEventHandler::OnBeliefAddedToReligion_AttachGameEffects, &MakeBeliefReference, "Events::BeliefAddedToReligion")));
    Listen(signals.OnBeliefAddedToPantheon.Subscribe(
        Slot(this, &GameEventHandler::OnBeliefChosenForPantheon_AttachGameEffects, &MakeBeliefReference, "Events::BeliefAddedToPantheon")));
    Listen(signals.OnBuildingConstructed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnBuildingConstructed_AttachGameEffects)));
    Listen(signals.OnBuildingDestroyed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnBuildingDestroyed_DetachGameEffects)));
    Listen(signals.OnBuildingPillageChanged.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnBuildingPillageChanged_UpdateGameEffects)));
    Listen(signals.OnProjectAdvancedInCity.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnProjectCompleted_AttachGameEffects)));
    Listen(signals.OnCivicCulturevated.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnCivicCulturevated_AttachGameEffects)));
    Listen(signals.OnImprovementConstructed.Subscribe(
        Slot(this, &GameEventHandler::OnImprovementConstructed_AttachGameEffects, &ImprovementReference::Create, "Events::ImprovementCreated")));
    Listen(signals.OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnImprovementDestroyed_DetachGameEffects)));
    Listen(signals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnImprovementPillaged_DetatchGameEffects)));
    Listen(signals.OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnImprovementRepaired_AttachGameEffects)));
    Listen(signals.OnCityDestroyed.Subscribe(
        Slot(this, &GameEventHandler::OnCityDestroyed_DetachGameEffects, &MakeCityReference, "Events::CityDestroyed")));
    Listen(signals.OnDistrictConstructed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnDistrictConstructed_AttachGameEffects)));
    Listen(signals.OnDistrictDestroyed.Subscribe(
        Slot(this, &GameEventHandler::OnDistrictDestroyed_DetachGameEffects, &MakeDistrictReference, "Events::DistrictDestroyed")));
    Listen(signals.OnDistrictPillaged.Subscribe(
        Slot(this, &GameEventHandler::OnDistrictPillaged_DetachGameEffects, &MakeDistrictReference, "Events::DistrictPillaged")));
    Listen(signals.OnDistrictRepaired.Subscribe(
        Slot(this, &GameEventHandler::OnDistrictRepaired_AttachGameEffects, &MakeDistrictReference, "Events::DistrictRepaired")));
    Listen(signals.OnPlayerInitialized.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPlayerInitialized_AttachGameEffects)));
    Listen(signals.OnPlayerAgendaAdded.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPlayerAgendaAdded_AttachGameEffects)));
    Listen(signals.OnPolicyEnacted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPolicyEnacted_AttachGameEffects)));
    Listen(signals.OnPolicyRetracted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPolicyRetracted_DetachGameEffects)));
    Listen(signals.OnPolicyObsoleted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPolicyRetracted_DetachGameEffects)));
    Listen(signals.OnGameStarted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGameStarted_AttachGameEffects)));
    Listen(signals.OnGovernmentEnacted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernmentEnacted_AttachGameEffects)));
    Listen(signals.OnGovernmentRetracted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernmentRetracted_DetachGameEffects)));
    Listen(signals.OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnTechnologyResearched_AttachGameEffects)));
    Listen(signals.OnUnitDestroyed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitDestroyed_DetachGameEffects)));
    Listen(signals.OnUnitAbilityEarned.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitAbilityEarned_AttachGameEffects)));
    Listen(signals.OnUnitAbilityRevoked.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitAbilityRevoked_DetachGameEffects)));
    Listen(signals.OnUnitPromotionEarned.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitPromotionEarned_AttachGameEffects)));
    Listen(signals.OnUnitPromotionRevoked.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnUnitPromotionRevoked_DetachGameEffects)));
    Listen(signals.OnUnitTriggerGoodyHut.Subscribe(
        Slot(this, &GameEventHandler::OnUnitGoodyHutTriggered_AttachGameEffects, &UnitGoodyHutReference::Create, "Events::UnitTriggerGoodyHut")));
    Listen(signals.OnPlotTriggerGoodyHut.Subscribe(
        Slot(this, &GameEventHandler::OnPlotGoodyHutTriggered_AttachGameEffects, &PlotGoodyHutReference::Create, "Events::PlotTriggerGoodyHut")));
    Listen(signals.OnGreatPersonCreated.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatPersonCreated_AttachGameEffects)));
    Listen(signals.OnGreatPersonActivated.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatPersonActivated_AttachGameEffects)));
    Listen(signals.OnGovernorEstablished.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernorEstablished_AttachGameEffects)));
    Listen(signals.OnGovernorRemovedFromCity.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernorRemovedFromCity_DetachGameEffects)));
    Listen(signals.OnGovernorPromoted.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGovernorPromoted_AttachGameEffects)));
    Listen(signals.OnAllianceDeclared.Subscribe(
        Slot(this, &GameEventHandler::OnAllianceStarted_AttachGameEffects, &MakeAllianceReference, "Events::DeclareAlliance")));
    Listen(signals.OnAllianceEnded.Subscribe(
        Slot(this, &GameEventHandler::OnAllianceEnded_DetachGameEffects, &MakeAllianceReference, "Events::EndedAlliance")));
    Listen(signals.OnAllianceLeveled.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnAllianceLeveled_ReapplyGameEffects)));
    Listen(signals.OnCommemorationBegun.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnCommemorationBegun_AttachGameEffects)));
    Listen(signals.OnCommemorationEnded.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnCommemorationEnded_DetachGameEffects)));
    Listen(signals.OnPrideMomentComplimented.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPrideMomentComplimented_AttachGameEffects)));
    Listen(signals.OnPlotAnnexed.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnPlotAnnexed_ReapplyGameEffects)));
    Listen(signals.OnGreatWorkAdded.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatWorkAdded_AttachGameEffects)));
    Listen(signals.OnGreatWorkRemoved.Subscribe(
        GameCore::Message::Slot(this, &GameEventHandler::OnGreatWorkRemoved_DetachGameEffects)));
}

// Linux XP2 RVA 0x23dfe20
void GameEventHandler::Listen(GameCore::Message::Handle&& handle) {
    m_Handles.push_back(std::move(handle));
}

// Linux XP2 RVA 0x23e7cf0
GameEventHandler::~GameEventHandler() {
    m_PlayerUnitMovedRouterHandle.Unsubscribe();
    m_UnitMovedRouterHandle.Unsubscribe();
    for (auto& handle : m_Handles) handle.Unsubscribe();
    m_PlayerUnitMovedSignals.clear();
    m_UnitMovedSignals.clear();
}

// Linux XP2 RVA 0x238c0a0
GameCore::Message::Handle GameEventHandler::WhenUnitMoves(
    GameCore::Player::ComponentID unitId,
    std::function<void(GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&)> func) {
    return m_UnitMovedSignals[unitId].Subscribe(func);
}

// Linux XP2 RVA 0x23e7dd0
GameCore::Message::Handle GameEventHandler::WhenPlayerUnitMoves(
    GameCore::PlayerTypes player,
    std::function<void(GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&)> func) {
    return m_PlayerUnitMovedSignals[player].Subscribe(func);
}

// Linux XP2 RVA 0x23dfe50
void GameEventHandler::OnBeliefAddedToReligion_AttachGameEffects(const GameEffects::BeliefReference& belief) {
    const auto type = std::get<0>(belief);
    const auto religionReference = std::get<1>(belief);
    const auto player = std::get<0>(religionReference);
    const auto religion = std::get<1>(religionReference);
    if (type == GameCore::BeliefTypes::NO_BELIEF || player == GameCore::PlayerTypes::NO_PLAYER
        || religion == GameCore::ReligionTypes::NO_RELIGION) return;
    const auto* definition = GameCore::Definitions::GetBeliefDefinitions().At(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from BeliefModifiers where BeliefType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetBeliefType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(belief);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Belief Added to Religion - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e0120
void GameEventHandler::OnBeliefChosenForPantheon_AttachGameEffects(const GameEffects::BeliefReference& belief) {
    const auto type = std::get<0>(belief);
    const auto religionReference = std::get<1>(belief);
    const auto player = std::get<0>(religionReference);
    const auto religion = std::get<1>(religionReference);
    if (type == GameCore::BeliefTypes::NO_BELIEF || player == GameCore::PlayerTypes::NO_PLAYER
        || religion == GameCore::ReligionTypes::NO_RELIGION) return;
    const auto* definition = GameCore::Definitions::GetBeliefDefinitions().Find(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from BeliefModifiers where BeliefType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetBeliefType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(belief);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Belief Chosen For Pantheon - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e10e0
void GameEventHandler::OnCivicCulturevated_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::CivicTypes civic) {
    if (!player || civic == GameCore::CivicTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from CivicModifiers where CivicType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetCivicType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, civic);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Civic Researched - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e2fc0
void GameEventHandler::OnPolicyEnacted_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::PolicyTypes policy) {
    if (!player || policy == GameCore::PolicyTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from PolicyModifiers where PolicyType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetPolicyType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, policy);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Policy Enacted - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e3290
void GameEventHandler::OnPolicyRetracted_DetachGameEffects(const GameCore::Player::Instance* player, GameCore::PolicyTypes policy) {
    if (!player || GameCore::PolicyTypes(-1) == policy) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(player, policy);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Policy Retracted - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e3700
void GameEventHandler::OnGovernmentEnacted_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::GovernmentTypes government) {
    if (!player || government == GameCore::GovernmentTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGovernmentDefinitions().At(static_cast<unsigned>(government));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GovernmentModifiers where GovernmentType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetGovernmentType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, government);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Government Enacted - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e39d0
void GameEventHandler::OnGovernmentRetracted_DetachGameEffects(const GameCore::Player::Instance* player, GameCore::GovernmentTypes government) {
    if (!player || GameCore::GovernmentTypes(-1) == government) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(player, government);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Government Retracted - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e3bd0
void GameEventHandler::OnTechnologyResearched_AttachGameEffects(const GameCore::Player::Instance* player, GameCore::TechTypes tech) {
    if (!player || tech == GameCore::TechTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(tech));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from TechnologyModifiers where TechnologyType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetTechnologyType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(player, tech);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Technology Researched - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4180
void GameEventHandler::OnUnitAbilityEarned_AttachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitAbilityTypes ability) {
    if (!unit || ability == GameCore::UnitAbilityTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetUnitAbilityDefinitions().At(static_cast<unsigned>(ability));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from UnitAbilityModifiers where UnitAbilityType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetUnitAbilityType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(unit, ability);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Unit Ability Earned - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4450
void GameEventHandler::OnUnitAbilityRevoked_DetachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitAbilityTypes ability) {
    if (!unit || ability == GameCore::UnitAbilityTypes(-1)) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(unit, ability);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Unit Ability Revoked - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e4650
void GameEventHandler::OnUnitPromotionEarned_AttachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitPromotionTypes promotion) {
    if (!unit || promotion == GameCore::UnitPromotionTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetUnitPromotionDefinitions().At(static_cast<unsigned>(promotion));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from UnitPromotionModifiers where UnitPromotionType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetUnitPromotionType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(unit, promotion);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Unit Promotion Earned - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4920
void GameEventHandler::OnUnitPromotionRevoked_DetachGameEffects(const GameCore::Unit::Instance* unit, GameCore::UnitPromotionTypes promotion) {
    if (!unit || promotion == GameCore::UnitPromotionTypes(-1)) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(unit, promotion);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Unit Promotion Revoked - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e0e20
void GameEventHandler::OnProjectCompleted_AttachGameEffects(GameCore::City::Instance* city, GameCore::ProjectTypes project) {
    if (!city || project == GameCore::ProjectTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetProjectDefinitions().At(static_cast<unsigned>(project));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ProjectCompletionModifiers where ProjectType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetProjectType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(city);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Project Completed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e13b0
void GameEventHandler::OnImprovementConstructed_AttachGameEffects(const GameEffects::ImprovementReference& improvement) {
    const auto type = improvement.eImprovement;
    if (type == GameCore::ImprovementTypes(-1) || improvement.PlotIndex == -1) return;
    const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetImprovementType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(improvement);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Improvement Constructed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e1670
void GameEventHandler::OnImprovementDestroyed_DetachGameEffects(GameCore::Map::Plot::Instance* pkPlot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes eImprovement, bool) {
    const ImprovementReference improvement(pkPlot, eImprovement, ePreviousOwner);
    if (improvement.PlotIndex == -1 || improvement.eImprovement == GameCore::ImprovementTypes(-1)) return;

    auto object = MakeObject(improvement);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Improvement Destroyed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e1890
void GameEventHandler::OnImprovementPillaged_DetatchGameEffects(GameCore::Map::Plot::Instance* pkPlot, GameCore::ImprovementTypes eImprovement) {
    const ImprovementReference improvement(pkPlot, eImprovement);
    if (improvement.PlotIndex == -1 || improvement.eImprovement == GameCore::ImprovementTypes(-1)) return;

    auto object = MakeObject(improvement);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Improvement Pillaged - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ClearModifiers(object);
}

// Linux XP2 RVA 0x23e1ab0
void GameEventHandler::OnImprovementRepaired_AttachGameEffects(GameCore::Map::Plot::Instance* pkPlot, GameCore::ImprovementTypes eImprovement) {
    const ImprovementReference improvement(pkPlot, eImprovement);
    if (improvement.PlotIndex == -1 || improvement.eImprovement == GameCore::ImprovementTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(eImprovement));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetImprovementType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(improvement);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Improvement Repaired - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e2080
void GameEventHandler::OnDistrictConstructed_AttachGameEffects(const GameEffects::DistrictReference& district, bool) {
    const auto* definition = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned>(district->GetType()));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from DistrictModifiers where DistrictType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetDistrictType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(district);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "District Constructed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e25e0
void GameEventHandler::OnDistrictPillaged_DetachGameEffects(const GameEffects::DistrictReference& district) {
    if (!district) return;

    auto object = MakeObject(district);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "District Pillaged - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ClearModifiers(object);
}

// Linux XP2 RVA 0x23e27d0
void GameEventHandler::OnDistrictRepaired_AttachGameEffects(const GameEffects::DistrictReference& district) {
    const auto* definition = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned>(district->GetType()));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from DistrictModifiers where DistrictType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetDistrictType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(district);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "District Repaired - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e3490
void GameEventHandler::OnGameStarted_AttachGameEffects() {
    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GameModifiers ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query);
    if (modifiers.size() > 0) {
        auto object = MakeGameObject(GameSubType::Base, 0);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Game Started - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e4b20
void GameEventHandler::OnUnitGoodyHutTriggered_AttachGameEffects(const GameEffects::UnitGoodyHutReference& goodyHut) {
    if (!goodyHut.Unit || goodyHut.eGoodyHut == GameCore::GoodyHutTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGoodyHutSubTypeDefinitions().At(static_cast<unsigned>(goodyHut.eGoodyHut));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GoodyHutSubTypes where SubTypeGoodyHut = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetSubTypeGoodyHut());
    if (modifiers.size() > 0) {
        auto object = MakeObject(goodyHut.Unit);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Goody Hut Triggered - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e68c0
void GameEventHandler::OnAllianceEnded_DetachGameEffects(const GameEffects::AllianceReference& alliance) {
    const auto& c6b31 = alliance; auto& first = std::get<0>(c6b31); (void)first; auto& second = std::get<1>(c6b31); (void)second; auto& type = std::get<2>(c6b31); (void)type;
    if (second == GameCore::PlayerTypes::NO_PLAYER || first == GameCore::PlayerTypes::NO_PLAYER
        || type == GameCore::AllianceTypes(-1)) return;

    auto object = MakeObject(alliance);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Alliance ended - Detaching modifiers from <" << object << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e6b20
void GameEventHandler::OnCommemorationBegun_AttachGameEffects(GameCore::CommemorationTypes commemorationType, GameCore::PlayerTypes player) {
    if (commemorationType == GameCore::CommemorationTypes(-1) || player == GameCore::PlayerTypes::NO_PLAYER) return;
    const auto* definition = GameCore::Definitions::GetCommemorationTypeDefinitions().Find(static_cast<unsigned>(commemorationType));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from CommemorationModifiers where CommemorationType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetCommemorationType());
    if (modifiers.size() > 0) {
        auto& owner = GameCore::Context::Globals::GetPlayer(player);
        auto object = MakeObject(&owner, commemorationType);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Commemoration Begun - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e6df0
void GameEventHandler::OnCommemorationEnded_DetachGameEffects(GameCore::CommemorationTypes commemorationType, GameCore::PlayerTypes player) {
    if (commemorationType == GameCore::CommemorationTypes(-1) || player == GameCore::PlayerTypes::NO_PLAYER) return;

    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(&GameCore::Context::Globals::GetPlayer(player), commemorationType);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Commemoration Ended - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e6ff0
void GameEventHandler::OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient) {
    if (momentID == -1 || momentType == GameCore::MomentTypes(-1)
        || player == GameCore::PlayerTypes::NO_PLAYER || recipient == GameCore::PlayerTypes::NO_PLAYER) return;
    const auto* definition = GameCore::Definitions::GetMomentDefinitions().Find(static_cast<unsigned>(momentType));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ComplimentModifiers where CommemorationType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetCommemorationType());
    if (modifiers.size() > 0) {
        auto& owner = GameCore::Context::Globals::GetPlayer(player);
        auto object = MakeObject(&owner);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Pride Moment Complimented - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e03f0
void GameEventHandler::OnBuildingConstructed_AttachGameEffects(const GameCore::City::Instance* city, GameCore::BuildingTypes building, int, bool originalConstruction) {
    if (!city || building == GameCore::BuildingTypes(-1)) return;
    const auto& buildings = city->GetBuildings();
    const auto& districts = city->GetDistricts();
    const auto* district = districts.GetDistrictAt(buildings.GetBuildingLocation(building));
    const auto* definition = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from BuildingModifiers where BuildingType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetBuildingType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(district, building);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Building Constructed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) {
            if (originalConstruction || !modifier->IsRunOnce()) system.AttachModifier(object, modifier, true);
        }
    }
}

// Linux XP2 RVA 0x23e0710
void GameEventHandler::OnBuildingDestroyed_DetachGameEffects(const GameCore::City::Instance* city, GameCore::BuildingTypes building, int, bool) {
    if (!city || building == GameCore::BuildingTypes(-1)) return;
    const auto& buildings = city->GetBuildings();
    const auto& districts = city->GetDistricts();
    const auto* district = districts.GetDistrictAt(buildings.GetBuildingLocation(building));

    auto object = MakeObject(district, building);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Building Destroyed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e4dd0
void GameEventHandler::OnPlotGoodyHutTriggered_AttachGameEffects(const GameEffects::PlotGoodyHutReference& goodyHut) {
    if (!goodyHut.Plot || goodyHut.eGoodyHut == GameCore::GoodyHutTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGoodyHutSubTypeDefinitions().At(static_cast<unsigned>(goodyHut.eGoodyHut));
    if (!definition) return;

    if (goodyHut.Plot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return;
    GameCore::Context::Globals::GetPlayer(goodyHut.Plot->GetOwner());
    auto* city = GameCore::City::CManager::EditCity(goodyHut.Plot->GetCityAttributes().GetOwningCity());

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GoodyHutSubTypes where SubTypeGoodyHut = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetSubTypeGoodyHut());
    if (modifiers.size() > 0 && city) {
        auto object = MakeObject(city);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Goody Hut Triggered - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e50c0
void GameEventHandler::OnGreatPersonCreated_AttachGameEffects(GameCore::Unit::Instance* unit, GameCore::GreatPersonIndividualTypes greatPerson, GameCore::YieldTypes, int) {
    const auto person = GreatPersonIndividualReference::Create(unit, greatPerson);
    if (!person.Unit || person.eGreatPersonIndividual == GameCore::GreatPersonIndividualTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned>(person.eGreatPersonIndividual));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GreatPersonIndividualBirthModifiers where GreatPersonIndividualType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetGreatPersonIndividualType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(person.Unit);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Great Person Created - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e6580
void GameEventHandler::OnAllianceStarted_AttachGameEffects(const GameEffects::AllianceReference& alliance) {
    const auto second = std::get<1>(alliance);
    const auto first = std::get<0>(alliance);
    const auto type = std::get<2>(alliance);
    if (second == GameCore::PlayerTypes::NO_PLAYER || first == GameCore::PlayerTypes::NO_PLAYER
        || type == GameCore::AllianceTypes(-1)) return;
    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from AllianceEffects where AllianceType = ? AND LevelRequirement <= ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    const auto& player = GameCore::Context::Globals::GetPlayer(first);
    ::String::Basic level;
    level.Format("%d", player.GetDiplomacy().GetAllianceLevelWithPlayer(second));
    auto modifiers = database.GetModifierDefinitions(query,
        GameCore::Definitions::GetAllianceDefinitions().Find(static_cast<unsigned>(type))->GetAllianceType(),
        level.c_str());
    if (modifiers.size() > 0) {
        auto object = MakeObject(alliance);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Alliance begun - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e77a0
void GameEventHandler::OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance* pkCity, GameCore::GreatWorkTypes eGreatWork) {
    if (!pkCity || eGreatWork == GameCore::GreatWorkTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGreatWorkDefinitions().At(static_cast<unsigned>(eGreatWork));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GreatWorkModifiers where GreatWorkType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetGreatWorkType());
    if (modifiers.size() > 0) {
        auto object = MakeObject(pkCity, CitySubType::GreatWork, definition->GetTypeHash());
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Great Work Added - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e7a70
void GameEventHandler::OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance* pkCity, GameCore::GreatWorkTypes eGreatWork) {
    if (!pkCity || eGreatWork == GameCore::GreatWorkTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGreatWorkDefinitions().At(static_cast<unsigned>(eGreatWork));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from GreatWorkModifiers where GreatWorkType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetGreatWorkType());

    auto object = MakeObject(pkCity, CitySubType::GreatWork, definition->GetTypeHash());
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Great Work Removed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e6aa0
void GameEventHandler::OnAllianceLeveled_ReapplyGameEffects(GameCore::Player::Instance& playera,
                                                          GameCore::Player::Instance& playerb, int) {
    const auto type = GameCore::Game::DiplomaticRelations::Get().GetAllianceType(playera.GetID(), playerb.GetID());
    if (type == GameCore::AllianceTypes::NO_ALLIANCE) return;
    const auto alliance = MakeAllianceReference(&playera, &playerb, type);
    OnAllianceEnded_DetachGameEffects(alliance);
    OnAllianceStarted_AttachGameEffects(alliance);
}

// Linux XP2 RVA 0x23e1d90
void GameEventHandler::OnCityDestroyed_DetachGameEffects(const CityReference& city) {
    if (!city) return;
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        auto object = MakeObject(city);
        std::stringstream message;
        message << "City Destroyed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }

    auto* pool = GetObjectPool();
    if (pool) {
        auto objects = pool->GetObjects();
        for (auto& entry : objects) {
            if (auto candidate = std::get<1>(entry).lock()) {
                if (auto* owner = candidate->TryQueryInterface<ICityInterface>()) {
                    if (owner->GetCityComponentId() == city->GetComponentID()) {
                        system.ObjectDestroyed(candidate);
                    }
                }
            }
        }
        pool->Trim();
    }
}

// Linux XP2 RVA 0x23e2330
void GameEventHandler::OnDistrictDestroyed_DetachGameEffects(const DistrictReference& district) {
    if (!district) return;
    auto object = MakeObject(district);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "District Destroyed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }

    auto objects = GetObjectPool()->GetObjects();
    for (const auto& entry : objects) {
        auto candidate = std::get<1>(entry).lock();
        if (candidate && candidate->GetPrimaryObject() == object) system.ObjectDestroyed(candidate);
    }
    GetObjectPool()->Trim();
}

// Linux XP2 RVA 0x23e3ea0
void GameEventHandler::OnUnitDestroyed_DetachGameEffects(const UnitReference& unit) {
    if (!unit) return;
    auto& system = m_GameEffects.GetModifierSystem();
    auto object = MakeObject(unit);
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Unit Destroyed - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }

    auto* pool = GetObjectPool();
    if (pool) {
        auto objects = pool->GetObjects();
        for (auto& entry : objects) {
            if (auto candidate = std::get<1>(entry).lock()) {
                if (auto* owner = candidate->TryQueryInterface<IUnitInterface>()) {
                    if (owner->GetUnitComponentId() == unit->GetComponentID()) {
                        system.ObjectDestroyed(candidate);
                    }
                }
            }
        }
        pool->Trim();
    }
}

// Linux XP2 RVA 0x23e0940
void GameEventHandler::OnBuildingPillageChanged_UpdateGameEffects(const GameCore::City::Instance* city,
                                                               GameCore::BuildingTypes building, bool pillageState) {
    if (!city || building == GameCore::BuildingTypes(-1)) return;
    const auto& buildings = city->GetBuildings();
    const auto& districts = city->GetDistricts();
    const int buildingLocation = buildings.GetBuildingLocation(building);
    const auto* district = districts.GetDistrictAt(buildingLocation);
    if (!district) return;

    auto& system = m_GameEffects.GetModifierSystem();
    if (pillageState) {
        auto object = MakeObject(district, building);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Building Pillaged - Detaching modifiers from <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        system.ClearModifiers(object);
    } else {
        auto& database = m_GameEffects.GetDatabaseUtility();
        const char* query = "SELECT ModifierId from BuildingModifiers where BuildingType = ? ORDER BY ModifierId;";
        const auto* definition = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
        if (!definition) return;

        auto modifiers = database.GetModifierDefinitions(query, definition->GetBuildingType());
        if (modifiers.size() > 0) {
            auto object = MakeObject(district, building);
            if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
                std::stringstream message;
                message << "Building Repaired from Pillage state - Attaching modifiers to <" << object->ToString() << ">.";
                Logging::LogMessage(message.str());
            }
            for (auto& modifier : modifiers) {
                if (!modifier->IsRunOnce()) system.AttachModifier(object, modifier, true);
            }
        }
    }
}

// Linux XP2 RVA 0x23e5ee0
void GameEventHandler::OnGovernorRemovedFromCity_DetachGameEffects(const GameCore::Governor::Instance* governor,
                                                                const GameCore::City::Instance* city) {
    if (!governor || !city) return;
    auto object = MakeObject(governor, GovernorSubType::Base, 0);
    auto& system = m_GameEffects.GetModifierSystem();
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
        std::stringstream message;
        message << "Governor Removed From City - Detaching modifiers from <" << object->ToString() << ">.";
        Logging::LogMessage(message.str());
    }
    system.ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23e72c0
void GameEventHandler::OnPlotAnnexed_ReapplyGameEffects(GameCore::PlayerTypes, GameCore::City::Instance*,
                                                      GameCore::Map::Plot::Instance* plot, GameCore::Player::CityID oldCityId) {
    const auto type = plot->GetImprovementType();
    if (type == GameCore::ImprovementTypes(-1)) return;
    {
        const ImprovementReference previous(oldCityId, plot, type);
        auto object = MakeObject(previous);
        auto& system = m_GameEffects.GetModifierSystem();
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Improved Plot Changing Owners - Detaching modifiers from <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        system.ObjectDestroyed(object);
    }

    const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(type));
    if (!definition) return;

    auto& database = m_GameEffects.GetDatabaseUtility();
    const char* query = "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
    auto& system = m_GameEffects.GetModifierSystem();
    auto modifiers = database.GetModifierDefinitions(query, definition->GetImprovementType());
    if (modifiers.size() > 0) {
        const ImprovementReference improvement(plot, type);
        auto object = MakeObject(improvement);
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
            std::stringstream message;
            message << "Improvement Constructed - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e2a80
void GameEventHandler::OnPlayerInitialized_AttachGameEffects(const PlayerReference& player) {
    if (!player || !player->WasEverAlive()) return;
    const auto& config = GameCore::Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<unsigned>(player->GetID()));
    const auto civilizationType = config.GetCivilizationTypeID();
    const auto leaderType = GameCore::AI::GlobalAi::GetLeaderType(player);
    const auto* leader = leaderType == GameCore::LeaderTypes(-1) ? nullptr
        : GameCore::Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leaderType));
    const auto* civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
        static_cast<unsigned>(civilizationType));
    const char* leaderName = leader ? leader->GetLeaderType() : "";
    const char* civilizationName = civilization ? civilization->GetCivilizationType() : "";

    auto& database = m_GameEffects.GetDatabaseUtility();
    auto& system = m_GameEffects.GetModifierSystem();
    const char* query =
        "WITH RECURSIVE Leader_Tree(leaderName) AS ( \tVALUES(?) UNION \tSELECT InheritFrom FROM "
        "Leaders, Leader_Tree WHERE Leaders.LeaderType = Leader_Tree.leaderName \t) SELECT "
        "TraitModifiers.ModifierId FROM TraitModifiers LEFT JOIN LeaderTraits ON "
        "LeaderTraits.TraitType = TraitModifiers.TraitType LEFT JOIN CivilizationTraits ON "
        "CivilizationTraits.TraitType = TraitModifiers.TraitType WHERE LeaderTraits.LeaderType IN "
        "Leader_Tree OR CivilizationTraits.CivilizationType = ? ORDER BY TraitModifiers.ModifierId";
    auto modifiers = database.GetModifierDefinitions(query, leaderName, civilizationName);
    auto object = MakeObject(player);
    if (modifiers.size() > 0) {
        if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
            std::stringstream message;
            message << "Player Initialized - Attaching modifiers to <" << object->ToString() << ">.";
            Logging::LogMessage(message.str());
        }
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
    }
}

// Linux XP2 RVA 0x23e5ae0
void GameEventHandler::OnGovernorEstablished_AttachGameEffects(const GameCore::Governor::Instance* governor,
                                                              const GameCore::City::Instance* city) {
    if (!governor || !city) return;
    const auto type = governor->GetType();
    if (type == GameCore::GovernorTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGovernorDefinitions().At(static_cast<unsigned>(type));
    if (definition) {
        ModifierDefinitionReferenceList modifiers;
        auto& system = m_GameEffects.GetModifierSystem();
        const auto& definitions = GameCore::Definitions::GetGovernorPromotionModifierDefinitions();
        modifiers.reserve(definitions.size());
        for (const auto& entry : definitions) {
            const auto* promotion = entry->GetGovernorPromotionReference();
            if (promotion) {
                const auto promotionType = static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex());
                if (governor->HasPromotion(promotionType)) {
                    auto modifier = system.GetModifierDefinition(entry->GetModifierId());
                    if (modifier) modifiers.push_back(modifier);
                }
            }
        }
        if (modifiers.size() > 0) {
            auto object = MakeObject(governor, GovernorSubType::Base, 0);
            if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
                std::stringstream message;
                message << "Governor Established - Attaching modifiers to <" << object->ToString() << ">.";
                Logging::LogMessage(message.str());
            }
            for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
        }
    }
}

// Linux XP2 RVA 0x23e60e0
void GameEventHandler::OnGovernorPromoted_AttachGameEffects(const GameCore::Governor::Instance* governor,
                                                           GameCore::GovernorPromotionTypes ePromotion) {
    if (!governor || ePromotion == GameCore::GovernorPromotionTypes(-1)) return;
    const auto type = governor->GetType();
    if (type == GameCore::GovernorTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGovernorDefinitions().At(static_cast<unsigned>(type));
    if (!definition) return;

    bool established = governor->IsEstablished();
    for (const auto* entry : GameCore::Definitions::GetGovernorCannotAssignDefinitions()) {
        if (entry && definition->GetGovernorTypeHash() == entry->GetGovernorTypeHash() && entry->IsCannotAssign()) {
            established = true;
            break;
        }
    }
    if (established) {
        ModifierDefinitionReferenceList modifiers;
        auto& system = m_GameEffects.GetModifierSystem();
        const auto& definitions = GameCore::Definitions::GetGovernorPromotionModifierDefinitions();
        modifiers.reserve(definitions.size());
        for (const auto& entry : definitions) {
            const auto* promotion = entry->GetGovernorPromotionReference();
            if (promotion) {
                const auto promotionType = static_cast<GameCore::GovernorPromotionTypes>(promotion->GetCollectionIndex());
                if (governor->HasPromotion(promotionType) && promotionType == ePromotion) {
                    auto modifier = system.GetModifierDefinition(entry->GetModifierId());
                    if (modifier) modifiers.push_back(modifier);
                }
            }
        }
        if (modifiers.size() > 0) {
            auto object = MakeObject(governor, GovernorSubType::Base, 0);
            if (Logging::GetLogPriority() >= Logging::LogPriority::Normal && modifiers.size() > 0) {
                std::stringstream message;
                message << "Governor Established - Attaching modifiers to <" << object->ToString() << ">.";
                Logging::LogMessage(message.str());
            }
            for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
        }
    }
}

// Linux XP2 RVA 0x23e2db0
void GameEventHandler::OnPlayerAgendaAdded_AttachGameEffects(const PlayerReference& player,
                                                            GameCore::AgendaTypes agenda,
                                                            GameCore::DiplomaticVisibilityTypes visibility) {
    if (player && player->WasEverAlive()) {
        auto object = MakeObject(player);
        auto& database = m_GameEffects.GetDatabaseUtility();
        auto& system = m_GameEffects.GetModifierSystem();
        const auto* definition = GameCore::Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda));
        const char* name = definition ? definition->GetAgendaType() : "";
        ArgumentList arguments;
        auto reasonVisibility = std::to_string(static_cast<int>(visibility));
        arguments.emplace_back("ReasonVisibility", reasonVisibility);

        const char* query =
            "SELECT TraitModifiers.ModifierId FROM TraitModifiers LEFT JOIN AgendaTraits ON "
            "AgendaTraits.TraitType = TraitModifiers.TraitType WHERE AgendaTraits.AgendaType = ? ORDER "
            "BY TraitModifiers.ModifierId";
        auto modifiers = database.GetModifierDefinitions(query, name);
        for (auto& modifier : modifiers) system.AttachModifier(object, modifier, arguments, true);
    }
}

// Linux XP2 RVA 0x23e5370
void GameEventHandler::OnGreatPersonActivated_AttachGameEffects(GameCore::Unit::Instance* unit,
                                                              GameCore::GreatPersonIndividualTypes greatPerson) {
    using Target = GameCore::GreatPersonActionAttachmentTargetTypes;
    using GameCore::Context::Globals;
    const auto person = GreatPersonIndividualReference::Create(unit, greatPerson);
    if (!person.Unit || person.eGreatPersonIndividual == GameCore::GreatPersonIndividualTypes(-1)) return;
    const auto* definition = GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(
        static_cast<unsigned>(person.eGreatPersonIndividual));
    if (!definition) return;
    auto& database = m_GameEffects.GetDatabaseUtility();
    auto& system = m_GameEffects.GetModifierSystem();
    const char* query = "SELECT ModifierId, AttachmentTargetType from GreatPersonIndividualActionModifiers "
                        "where GreatPersonIndividualType = ? AND AttachmentTargetType = ? ORDER BY ModifierId;";
    for (int i = 0; i < static_cast<int>(Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_MAX); ++i) {
        const auto target = static_cast<Target>(i);
        auto modifiers = database.GetModifierDefinitions(query, definition->GetGreatPersonIndividualType(),
            GameCore::Definition::Utility::GreatPersonActionAttachmentTargetTypeToName(target));
        if (modifiers.size() > 0) {
            ModifierObjectReference object;
            switch (target) {
            case Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_PLAYER:
            default: {
                auto& player = Globals::EditPlayer(person.Unit->GetOwner());
                object = MakeObject(&player);
                break;
            }
            case Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_GREATPERSON:
                object = MakeObject(person.Unit);
                break;
            case Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_IN_TILE: {
                const auto* required = definition->GetActionRequiresCompletedDistrictReference();
                const auto* plot = person.Unit->GetPlot();
                if (!required || !plot) break;
                const auto& districts = Globals::GetPlayer(person.Unit->GetOwner()).GetDistricts();
                const auto type = districts.GetBuildDistrict(static_cast<GameCore::DistrictTypes>(required->GetCollectionIndex()));
                if (type != plot->GetCityAttributes().GetDistrictType()) break;
                auto* district = GameCore::City::CManager::EditDistrict(plot->GetCityAttributes().GetDistrict());
                if (district) object = MakeObject(district);
                break;
            }
            case Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_WONDER_IN_TILE: {
                const auto* plot = person.Unit->GetPlot();
                if (!plot || plot->GetCityAttributes().IsWonderComplete()) break;
                auto* district = GameCore::City::CManager::EditDistrict(plot->GetCityAttributes().GetDistrict());
                // XP2 reads the district type before checking the pointer.
                const auto index = static_cast<GameCore::DistrictTypes>(district->GetDefinition()->GetCollectionIndex());
                const auto* wonder = GameCore::Definitions::GetDistrictDefinitions().Find(
                    static_cast<unsigned>(GameCore::DistrictTypes::DISTRICT_WONDER));
                if (district && index == static_cast<GameCore::DistrictTypes>(wonder->GetCollectionIndex()))
                    object = MakeObject(district);
                break;
            }
            case Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_DOMAIN_MILITARY_IN_TILE: {
                const auto domain = definition->GetActionRequiresMilitaryUnitDomain()
                    ? GameCore::Definition::Utility::NameToDomainType(definition->GetActionRequiresMilitaryUnitDomainHash())
                    : GameCore::DomainTypes::DOMAIN_LAND;
                const auto* map = Globals::GetMap();
                if (!map) break;
                for (const auto id : map->GetUnits().GetUnits(person.Unit->GetLayeredLocation())) {
                    const auto* candidate = GameCore::Unit::CManager::GetUnit(id);
                    if (candidate && candidate->IsCombat() && candidate->GetDomain() == domain) {
                        object = MakeObject(candidate);
                        break;
                    }
                }
                break;
            }
            case Target::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_CITY: {
                const auto* plot = person.Unit->GetPlot();
                if (!plot) break;
                const auto city = plot->GetCityAttributes().GetOwningCity();
                if (city.IsValid()) {
                    const auto& player = Globals::GetPlayer(city.GetOwner());
                    object = MakeObject(player.GetCities().Find(city.GetID()));
                }
                break;
            }
            }

            if (!object) continue;
            if (Logging::GetLogPriority() >= Logging::LogPriority::Normal) {
                std::stringstream message;
                message << "Great Person Activated - Attaching modifiers to <" << object->ToString() << ">.";
                Logging::LogMessage(message.str());
            }
            for (auto& modifier : modifiers) system.AttachModifier(object, modifier, true);
        }
    }
}

} // namespace GameEffects
