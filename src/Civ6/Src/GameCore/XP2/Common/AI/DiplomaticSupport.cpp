#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.inl"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
extern DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
extern DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
extern DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL;

extern DiplomaticStates INDEX_DIPLO_STATE_ALLIED;
extern DiplomaticStates INDEX_DIPLO_STATE_DECLARED_FRIEND;
extern DiplomaticStates INDEX_DIPLO_STATE_FRIENDLY;
extern DiplomaticStates INDEX_DIPLO_STATE_NEUTRAL;
extern DiplomaticStates INDEX_DIPLO_STATE_UNFRIENDLY;
extern DiplomaticStates INDEX_DIPLO_STATE_DENOUNCED;
extern DiplomaticStates INDEX_DIPLO_STATE_WAR;
extern DiplomaticStates INDEX_DIPLO_STATE_NO_INFLUENCE;
extern DiplomaticStates INDEX_DIPLO_STATE_INFLUENTIAL;
extern DiplomaticStates INDEX_DIPLO_STATE_MAX_INFLUENCE;
extern DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MINOR;
extern DiplomaticStates INDEX_DIPLO_STATE_AWARE;
extern DiplomaticStates INDEX_DIPLO_STATE_PATRON;
extern DiplomaticStates INDEX_DIPLO_STATE_PROTECTOR;
extern DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MAJOR;
extern DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR;
extern DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR_WAR;

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x209bab0
bool DiplomaticSupport::ReadyForWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return false;
}

// Linux XP2 RVA 0x209be50
bool DiplomaticSupport::DeclaredFriend(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return owner.GetDiplomacy().HasDeclaredFriendship(opponent.GetID());
}

// Linux XP2 RVA 0x209c900
bool DiplomaticSupport::OnWarDeclared(GameCore::Player::Instance & diplo, const GameCore::Player::Instance &) {
    return true;
}

// Linux XP2 RVA 0x209c910
void DiplomaticSupport::Uninitialize() {
    m_conditionFunctions.clear();
    m_transitionFunctions.clear();
}

// Linux XP2 RVA 0x209c930
void DiplomaticSupport::SetupFunctions(GameCore::AI::DiplomaticTransition & state) const {
    state.m_condition = nullptr;
    if (state.m_conditionHash != UINT32_MAX && m_conditionFunctions.count(state.m_conditionHash)) {
        state.m_condition = &m_conditionFunctions.find(state.m_conditionHash)->second;
    }

    state.m_transition = nullptr;
    if (state.m_transitionHash != UINT32_MAX && m_transitionFunctions.count(state.m_transitionHash)) {
        state.m_transition = &m_transitionFunctions.find(state.m_transitionHash)->second;
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x209ac70
void DiplomaticSupport::Initialize() {
#define SET_CONDITION(Name) \
    m_conditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash(#Name))] = \
        GameCore::Message::Slot(this, &DiplomaticSupport::Name)
#define SET_TRANSITION(Name) \
    m_transitionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash(#Name))] = \
        GameCore::Message::Slot(this, &DiplomaticSupport::Name)

    SET_CONDITION(AtWar);
    SET_CONDITION(AtPeace);
    SET_CONDITION(CanDenounce);
    SET_CONDITION(CanGoToWar);
    SET_CONDITION(ReadyForWar);
    SET_CONDITION(CanDeclareFriendship);
    SET_CONDITION(CanOfferAlliance);
    SET_CONDITION(DeclaredFriend);
    SET_CONDITION(HasMaxInfluence);
    SET_CONDITION(NotMaxInfluence);

    SET_TRANSITION(GoToWar);
    SET_TRANSITION(MakePeace);
    SET_TRANSITION(OnDenouncePlayer);
    SET_TRANSITION(OnDeclareFriendship);
    SET_TRANSITION(OnOfferAlliance);
    SET_TRANSITION(OnWarDeclared);

#undef SET_CONDITION
#undef SET_TRANSITION

#define SET_DIPLO_ACTION(Name, Index) \
    Index = GameCore::Types::GetIndex(static_cast<GameCore::AI::DiplomaticActions>( \
        GameCore::Utilities::MakeHash(#Name)))

    SET_DIPLO_ACTION(DIPLOACTION_RESIDENT_EMBASSY, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    SET_DIPLO_ACTION(DIPLOACTION_DEMAND_TRIBUTE, INDEX_DIPLOACTION_DEMAND_TRIBUTE);
    SET_DIPLO_ACTION(DIPLOACTION_OPEN_BORDERS, INDEX_DIPLOACTION_OPEN_BORDERS);
    SET_DIPLO_ACTION(DIPLOACTION_DEFENSIVE_PACT, INDEX_DIPLOACTION_DEFENSIVE_PACT);
    SET_DIPLO_ACTION(DIPLOACTION_JOINT_WAR, INDEX_DIPLOACTION_JOINT_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_THIRD_PARTY_WAR, INDEX_DIPLOACTION_THIRD_PARTY_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_RESEARCH_AGREEMENT, INDEX_DIPLOACTION_RESEARCH_AGREEMENT);
    SET_DIPLO_ACTION(DIPLOACTION_REQUEST_ASSISTANCE, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);
    SET_DIPLO_ACTION(DIPLOACTION_DENOUNCE, INDEX_DIPLOACTION_DENOUNCE);
    SET_DIPLO_ACTION(DIPLOACTION_MAKE_PEACE, INDEX_DIPLOACTION_MAKE_PEACE);
    SET_DIPLO_ACTION(DIPLOACTION_DIPLOMATIC_DELEGATION, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE, INDEX_DIPLOACTION_ALLIANCE);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_FRIENDSHIP, INDEX_DIPLOACTION_DECLARE_FRIENDSHIP);
    SET_DIPLO_ACTION(DIPLOACTION_GRANT_INFLUENCE_TOKEN, INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN);
    SET_DIPLO_ACTION(DIPLOACTION_GIFT_UNIT, INDEX_DIPLOACTION_GIFT_UNIT);
    SET_DIPLO_ACTION(DIPLOACTION_MILITARY_REQUEST, INDEX_DIPLOACTION_MILITARY_REQUEST);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_WAR_MINOR_CIV, INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_SURPRISE_WAR, INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_FORMAL_WAR, INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_HOLY_WAR, INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_LIBERATION_WAR, INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_RECONQUEST_WAR, INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_PROTECTORATE_WAR, INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_COLONIAL_WAR, INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_TERRITORIAL_WAR, INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_PROPOSE_TRADE, INDEX_DIPLOACTION_PROPOSE_TRADE);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_RESEARCH, INDEX_DIPLOACTION_ALLIANCE_RESEARCH);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_MILITARY, INDEX_DIPLOACTION_ALLIANCE_MILITARY);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_ECONOMIC, INDEX_DIPLOACTION_ALLIANCE_ECONOMIC);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_CULTURAL, INDEX_DIPLOACTION_ALLIANCE_CULTURAL);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_RELIGIOUS, INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_TEAMUP, INDEX_DIPLOACTION_ALLIANCE_TEAMUP);
    SET_DIPLO_ACTION(DIPLOACTION_VIEW_TRADE, INDEX_DIPLOACTION_VIEW_TRADE);
    SET_DIPLO_ACTION(DIPLOACTION_VIEW_DEMAND_TRIBUTE, INDEX_DIPLOACTION_VIEW_DEMAND);
    SET_DIPLO_ACTION(DIPLOACTION_USE_NUCLEAR_WEAPON, INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON);
    SET_DIPLO_ACTION(DIPLOACTION_LIBERATE_CITY, INDEX_DIPLOACTION_LIBERATE_CITY);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_SPY, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_CONVERT, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE, INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_DONT_ATTACK_ALLY, INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY);
    SET_DIPLO_ACTION(DIPLOACTION_PROPOSE_PEACE_DEAL, INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL);

#undef SET_DIPLO_ACTION

#define SET_DIPLO_STATE(Name) \
    INDEX_##Name = GameCore::Types::GetIndex(static_cast<GameCore::AI::DiplomaticStates>( \
        GameCore::Utilities::MakeHash(#Name)))

    SET_DIPLO_STATE(DIPLO_STATE_ALLIED);
    SET_DIPLO_STATE(DIPLO_STATE_DECLARED_FRIEND);
    SET_DIPLO_STATE(DIPLO_STATE_FRIENDLY);
    SET_DIPLO_STATE(DIPLO_STATE_NEUTRAL);
    SET_DIPLO_STATE(DIPLO_STATE_UNFRIENDLY);
    SET_DIPLO_STATE(DIPLO_STATE_DENOUNCED);
    SET_DIPLO_STATE(DIPLO_STATE_WAR);
    SET_DIPLO_STATE(DIPLO_STATE_NO_INFLUENCE);
    SET_DIPLO_STATE(DIPLO_STATE_INFLUENTIAL);
    SET_DIPLO_STATE(DIPLO_STATE_MAX_INFLUENCE);
    SET_DIPLO_STATE(DIPLO_STATE_WAR_WITH_MINOR);
    SET_DIPLO_STATE(DIPLO_STATE_AWARE);
    SET_DIPLO_STATE(DIPLO_STATE_PATRON);
    SET_DIPLO_STATE(DIPLO_STATE_PROTECTOR);
    SET_DIPLO_STATE(DIPLO_STATE_WAR_WITH_MAJOR);
    SET_DIPLO_STATE(DIPLO_STATE_MINOR_MINOR);
    SET_DIPLO_STATE(DIPLO_STATE_MINOR_MINOR_WAR);

#undef SET_DIPLO_STATE
}

// Linux XP2 RVA 0x209b870
bool DiplomaticSupport::AtWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return owner.IsAtWarWith(opponent.GetID());
}

// Linux XP2 RVA 0x209b890
bool DiplomaticSupport::AtPeace(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return !owner.IsAtWarWith(opponent.GetID());
}

// Linux XP2 RVA 0x209be80
bool DiplomaticSupport::HasMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return opponent.GetInfluence().GetSuzerain() == owner.GetID();
}

// Linux XP2 RVA 0x209beb0
bool DiplomaticSupport::NotMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return opponent.GetInfluence().GetSuzerain() != owner.GetID();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Initialize assigns these from the rules database.
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY;
DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
DiplomaticActions INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL;
DiplomaticStates INDEX_DIPLO_STATE_ALLIED;
DiplomaticStates INDEX_DIPLO_STATE_DECLARED_FRIEND;
DiplomaticStates INDEX_DIPLO_STATE_FRIENDLY;
DiplomaticStates INDEX_DIPLO_STATE_NEUTRAL;
DiplomaticStates INDEX_DIPLO_STATE_UNFRIENDLY;
DiplomaticStates INDEX_DIPLO_STATE_DENOUNCED;
DiplomaticStates INDEX_DIPLO_STATE_WAR;
DiplomaticStates INDEX_DIPLO_STATE_NO_INFLUENCE;
DiplomaticStates INDEX_DIPLO_STATE_INFLUENTIAL;
DiplomaticStates INDEX_DIPLO_STATE_MAX_INFLUENCE;
DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MINOR;
DiplomaticStates INDEX_DIPLO_STATE_AWARE;
DiplomaticStates INDEX_DIPLO_STATE_PATRON;
DiplomaticStates INDEX_DIPLO_STATE_PROTECTOR;
DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MAJOR;
DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR;
DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR_WAR;
DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;

// Linux XP2 RVA 0x209b8b0
bool DiplomaticSupport::CanDenounce(const Player::Instance& owner, const Player::Instance& opponent) {
    return !owner.IsHuman() &&
           owner.GetDiplomaticAI().GetActionDesirability(INDEX_DIPLOACTION_DENOUNCE) !=
               DiplomaticPreference::DISFAVORED &&
           owner.GetDiplomacy().IsDiplomaticActionValid(INDEX_DIPLOACTION_DENOUNCE, opponent.GetID(), false, false,
                                                        false, nullptr, true) &&
           owner.GetDiplomacy().CanDeclareWarOn(opponent.GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr);
}

// Linux XP2 RVA 0x209b980
bool DiplomaticSupport::CanGoToWar(const Player::Instance& owner, const Player::Instance& opponent) {
    if (owner.IsHuman() || owner.GetDiplomacy().NumMajorCivWars() >= 3 ||
        !owner.GetMilitaryAI().HasActiveOperationAgainst(opponent.GetID(), true, PlotCoord(), 5))
        return false;
    const Diplomatic& diplomaticAI = owner.GetDiplomaticAI();
    if (diplomaticAI.GetActionDesirability(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR) !=
               DiplomaticPreference::DISFAVORED &&
           diplomaticAI.DealValue(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent.GetID()) >= FixedPoint(0) &&
           owner.GetDiplomacy().CanDeclareWarOn(opponent.GetID(), WarTypes::FORMAL_WAR, false, false, -1, nullptr)) return true;
    return false;
}

// Linux XP2 RVA 0x209bac0
bool DiplomaticSupport::CanDeclareFriendship(const Player::Instance& owner, const Player::Instance& opponent) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, opponent.GetID(), false,
                                                      false, false, nullptr, true))
        return false;
    if (owner.GetDiplomaticAI().GetPartnerActionClosed(opponent.GetID(), INDEX_DIPLOACTION_DECLARE_FRIENDSHIP))
        return false;
    if (opponent.IsMajor()) {
        if (owner.GetDiplomacy().GetLastTurnOfferedDeal(opponent.GetID()) + Context::Globals::GetParameters()->AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() >
            Context::Globals::GetGame()->GetCurrentGameTurn())
            return false;
    }
    return !(owner.GetDiplomaticAI().GetDiploActionEvaluators()[static_cast<int>(opponent.GetID())].Desirability(
                 INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, nullptr, nullptr, DealDirection::FROM_A_TO_B) < FixedPoint(0));
}

// Linux XP2 RVA 0x209bc10
bool DiplomaticSupport::CanOfferAlliance(const Player::Instance& owner, const Player::Instance& opponent) {
    if (opponent.IsMajor()) {
        if (owner.GetDiplomacy().GetLastTurnOfferedDeal(opponent.GetID()) + Context::Globals::GetParameters()->AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() >
            Context::Globals::GetGame()->GetCurrentGameTurn())
            return false;
    }
    DiplomaticActions action = static_cast<DiplomaticActions>(-1);
    for (const auto& alliance : Definitions::GetAllianceDefinitions()) {
        alliance->GetCollectionIndex();
        const auto& actions = alliance->GetActionCollection();
        const auto first = actions.begin();
        if (first != actions.end()) action = static_cast<DiplomaticActions>((*first)->GetCollectionIndex());
        if (action == static_cast<DiplomaticActions>(-1)) continue;
        if (!owner.GetDiplomacy().IsDiplomaticActionValid(action, opponent.GetID(), false, false, false, nullptr,
                                                          true))
            continue;
        if (opponent.IsHuman()) return true;
        const FixedPoint cost =
            opponent.GetDiplomaticAI().GetDiploActionEvaluators()[static_cast<int>(owner.GetID())].Cost(
                action, nullptr, nullptr, DealDirection::FROM_B_TO_A);
        const FixedPoint goldValue = ValueManager::NormalizeYields(FixedPoint(1), YIELD_GOLD, &owner);
        const FixedPoint gold = cost / goldValue;
        if (owner.GetEconomicAI().CanAfford(gold, Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f)))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x209bee0
bool DiplomaticSupport::GoToWar(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (owner.GetMilitaryAI().HasActiveOperationAgainst(other.GetID(), false, PlotCoord(), 5)) return false;
    ::Types::Vector<DiplomaticActions, ::Types::LinearAlloc::Default<1, 0> > warActions;
    warActions.reserve(20);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
    const DiplomaticActions action = owner.GetDiplomaticAI().GetBestAction(
        warActions, other.GetID(), true, false, nullptr);
    const WarTypes defaultType = owner.GetDiplomacy().CanDeclareWarOn(
        other.GetID(), WarTypes::FORMAL_WAR, false, false, -1, nullptr) ? WarTypes::FORMAL_WAR : WarTypes::SURPRISE_WAR;
    WarTypes warType;
    if (action == INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) warType = WarTypes::SURPRISE_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_FORMAL_WAR) warType = WarTypes::FORMAL_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_HOLY_WAR) warType = WarTypes::HOLY_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR) warType = WarTypes::LIBERATION_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR) warType = WarTypes::RECONQUEST_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR) warType = WarTypes::PROTECTORATE_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR) warType = WarTypes::COLONIAL_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR) warType = WarTypes::TERRITORIAL_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR) warType = WarTypes::GOLDEN_AGE_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION) warType = WarTypes::WAR_OF_RETRIBUTION;
    else if (action == INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR) warType = WarTypes::IDEOLOGICAL_WAR;
    else {
        Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
            owner.GetID(), other.GetID(), defaultType, false));
        return true;
    }
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), warType, false));
    return true;
}

// Linux XP2 RVA 0x209c1e0
bool DiplomaticSupport::MakePeace(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), WarTypes::NO_WAR, false));
    return true;
}

// Linux XP2 RVA 0x209c4a0
bool DiplomaticSupport::OnDeclareFriendship(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, other.GetID(), false, false, false, nullptr, true) &&
        !Diplomacy::Manager::HasPendingSessionStatements(
            owner.GetID(), other.GetID(), static_cast<Diplomacy::DiplomacyDirection>(2))) {
        Diplomacy::Manager::SendAction(
            Diplomacy::Action::SetFriend::Create(owner.GetID(), other.GetID(), true, false));
        owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
    }
    return false;
}

// Linux XP2 RVA 0x209c220
bool DiplomaticSupport::OnDenouncePlayer(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DENOUNCE, other.GetID(), false, false, false, nullptr, true) || Diplomacy::Manager::HasPendingSessionStatements(
            owner.GetID(), other.GetID(), static_cast<Diplomacy::DiplomacyDirection>(2))) return false;
    Diplomacy::AI::AiStateInformation info;
    info.iStatementReasonHash = Diplomacy::AI::AiReasonTypes::Type::MODIFIER;
    // Name the strongest complaint as the reason.
    FixedPoint worst(0);
    for (const auto & entry : owner.GetDiplomacy().GetBlackboard().GetAllDiplomaticModifiersFrom(other.GetID())) {
        if (info.iModifierHash == ~0u || entry.second.Value() < worst) {
            worst = entry.second.Value();
            const auto modifier = Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().GetModifier(entry.first);
            if (!modifier) continue;
            info.iModifierHash = Utilities::MakeHash(modifier->GetDefinition()->GetId().c_str());
        }
    }
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetDenounced::Create(owner.GetID(), other.GetID(), true, &info));
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
    return true;
}

// Linux XP2 RVA 0x209c580
bool DiplomaticSupport::OnOfferAlliance(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_ALLIANCE, other.GetID(), false, false, false, nullptr, true)) return false;
    if (Diplomacy::Manager::HasPendingSessionStatements(
            owner.GetID(), other.GetID(), static_cast<Diplomacy::DiplomacyDirection>(2))) return false;
    FixedPoint bestValue(0);
    DiplomaticActions bestAction = static_cast<DiplomaticActions>(-1);
    for (const auto & alliance : Definitions::GetAllianceDefinitions()) {
        alliance->GetCollectionIndex();
        DiplomaticActions action = static_cast<DiplomaticActions>(-1);
        for (const auto * definition : alliance->GetActionCollection()) {
            action = static_cast<DiplomaticActions>(definition->GetCollectionIndex());
            break;
        }
        if (action == static_cast<DiplomaticActions>(-1)) continue;
        if (!owner.GetDiplomacy().IsDiplomaticActionValid(
                action, other.GetID(), false, false, false, nullptr, true)) continue;
        if (other.IsHuman()) {
            const FixedPoint value = owner.GetDiplomaticAI().GetDiploActionEvaluators()[int(other.GetID())]
                .Desirability(action, nullptr, nullptr, DealDirection(0));
            if (value > bestValue) {
                bestValue = value;
                bestAction = action;
            }
        } else {
            const FixedPoint cost = other.GetDiplomaticAI().GetDiploActionEvaluators()[int(owner.GetID())]
                .Cost(action, nullptr, nullptr, DealDirection(1));
            const FixedPoint goldValue = ValueManager::NormalizeYields(FixedPoint(1), YIELD_GOLD, &owner);
            const FixedPoint gold = cost / goldValue;
            if (owner.GetEconomicAI().CanAfford(gold, Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f))) {
                const FixedPoint value = owner.GetDiplomaticAI().GetDiploActionEvaluators()[int(other.GetID())]
                    .Desirability(action, nullptr, nullptr, DealDirection(0));
                if (value > bestValue) {
                    bestValue = value;
                    bestAction = action;
                }
            }
        }
    }
    if (bestAction != static_cast<DiplomaticActions>(-1))
        owner.GetDiplomaticAI().EditDiploActionEvaluators()[int(other.GetID())].TakeAction(bestAction);
    return false;
}

} // namespace GameCore::AI

namespace GameCore::AI {
DiplomaticSupport::DiplomaticSupport() = default;
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "CivTech/Libs/Types/Types_ptr64.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/Strategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

#include <algorithm>
#include <limits>
#include <map>
#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x209ca10
void CongressSupport::Initialize() {
    {
        auto slot = Message::Slot(this, &CongressSupport::BorderControlTarget);
        const uint hash = Utilities::MakeHash("BorderControlTarget");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::District);
        const uint hash = Utilities::MakeHash("District");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::FeatureType);
        const uint hash = Utilities::MakeHash("FeatureType");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::Government);
        const uint hash = Utilities::MakeHash("Government");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GreatPersonClass);
        const uint hash = Utilities::MakeHash("GreatPersonClass");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GreatPersonPatronage);
        const uint hash = Utilities::MakeHash("GreatPersonPatronage");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GreatWorkObjectType);
        const uint hash = Utilities::MakeHash("GreatWorkObjects");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GrievancesType);
        const uint hash = Utilities::MakeHash("GrievancesType");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::MigrationTarget);
        const uint hash = Utilities::MakeHash("MigrationTarget");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::MinorCivBonus);
        const uint hash = Utilities::MakeHash("MinorCivBonus");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::MostCommonLuxury);
        const uint hash = Utilities::MakeHash("MostCommonLuxury");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::PlayerOrDiploLeader);
        const uint hash = Utilities::MakeHash("PlayerOrDiploLeader");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::Policy);
        const uint hash = Utilities::MakeHash("Policy");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::PowerBuilding);
        const uint hash = Utilities::MakeHash("PowerBuilding");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::Project);
        const uint hash = Utilities::MakeHash("Project");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::ReligiousTarget);
        const uint hash = Utilities::MakeHash("ReligiousTarget");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::SpyOperation);
        const uint hash = Utilities::MakeHash("SpyOperationType");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::TradingPartners);
        const uint hash = Utilities::MakeHash("TradingPartners");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::UnitBuildYield);
        const uint hash = Utilities::MakeHash("UnitBuildYield");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        const uint hash = Utilities::MakeHash("UnitPromotionType");
        m_selectorFunctions[hash] = std::move(Message::Slot(this, &CongressSupport::UnitPromotionClass));
    }
}

// Linux XP2 RVA 0x209fdf0
void CongressSupport::Uninitialize() {
    m_selectorFunctions.clear();
}

// Linux XP2 RVA 0x209fe00
bool CongressSupport::FindTarget(uint hash, const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) const {
    return m_selectorFunctions.find(hash) != m_selectorFunctions.end() &&
           m_selectorFunctions.find(hash)->second(owner, option, output);
}

// Linux XP2 RVA 0x209e4f0
bool CongressSupport::MinorCivBonus(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    using BonusCounts = IndexList<int, Definition::DefinitionCollectionWithTypeIndex<Definition::MinorCivBonus>,
                                  &Definitions::GetMinorCivBonusDefinitions, void>;
    if (option == 1) {
        BonusCounts allMinors(0);
        BonusCounts ourMinors(0);
        for (const auto* pMinor : Player::Manager::GetInstance().GetAliveMinors()) {
            const int iBonus = static_cast<int>(pMinor->GetMinorCivBonus());
            if (allMinors.IsValidIndex(iBonus)) {
                ++allMinors[iBonus];
                if (pMinor->GetInfluence().GetSuzerain() == owner.GetID()) {
                    ++ourMinors[iBonus];
                }
            }
        }
        auto best = std::max_element(ourMinors.begin(), ourMinors.end());
        if (*best > 0) {
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(ourMinors.begin(), best));
        } else {
            best = std::max_element(allMinors.begin(), allMinors.end());
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(allMinors.begin(), best));
        }
    } else {
        BonusCounts allMinors(0);
        BonusCounts theirMinors(0);
        for (const auto* pMinor : Player::Manager::GetInstance().GetAliveMinors()) {
            const int iBonus = static_cast<int>(pMinor->GetMinorCivBonus());
            if (allMinors.IsValidIndex(iBonus)) {
                ++allMinors[iBonus];
                if (pMinor->GetInfluence().GetSuzerain() != owner.GetID()) {
                    ++theirMinors[iBonus];
                }
            }
        }
        auto best = std::max_element(theirMinors.begin(), theirMinors.end());
        if (*best > 0) {
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(theirMinors.begin(), best));
        } else {
            best = std::max_element(allMinors.begin(), allMinors.end());
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(allMinors.begin(), best));
        }
    }
    return true;
}

// Linux XP2 RVA 0x209e890
bool CongressSupport::MostCommonLuxury(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        int iThreshold = 0;
        for (const auto& pResource : Definitions::GetResourceDefinitions()) {
            if (pResource->GetResourceClassTypeHash() == Utilities::MakeHash("RESOURCECLASS_LUXURY")) {
                const int iAmount = owner.GetResources().GetResourceAmount(
                    static_cast<ResourceTypes>(pResource->GetCollectionIndex()), static_cast<ResourceOwnershipTypes>(0), true);
                if (iAmount > iThreshold) {
                    output.Resource = static_cast<ResourceTypes>(pResource->GetCollectionIndex());
                    iThreshold = iAmount;
                }
            }
        }
        return true;
    }
    if (option == 2) {
        int iThreshold = -1;
        for (const auto& pResource : Definitions::GetResourceDefinitions()) {
            if (pResource->GetResourceClassTypeHash() == Utilities::MakeHash("RESOURCECLASS_LUXURY") &&
                owner.GetResources().GetResourceAmount(static_cast<ResourceTypes>(pResource->GetCollectionIndex()),
                                                       static_cast<ResourceOwnershipTypes>(0), true) == 0) {
                int iAmount = 0;
                for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
                    if (ePlayer != owner.GetID() && !owner.GetDiplomacy().HasAllied(ePlayer)) {
                        iAmount += Player::Manager::GetInstance().GetPlayer(ePlayer).GetResources().GetResourceAmount(
                            static_cast<ResourceTypes>(pResource->GetCollectionIndex()), static_cast<ResourceOwnershipTypes>(0), true);
                    }
                }
                if (iAmount > iThreshold) {
                    output.Resource = static_cast<ResourceTypes>(pResource->GetCollectionIndex());
                    iThreshold = iAmount;
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209f6d0
bool CongressSupport::ReligiousTarget(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.Religion = static_cast<ReligionTypes>(-1);
    int iThreshold = 0;
    for (const auto& religion : Game::Religion::Get().GetReligions()) {
        if (religion.m_eFounder == owner.GetID() && option == 1) {
            output.Religion = religion.m_eReligion;
        } else if (option == 2 && religion.m_eFounder != owner.GetID()) {
            const int iCities =
                Context::Globals::GetPlayer(religion.m_eFounder).GetStats().GetNumCitiesFollowingReligion(true);
            if (iCities > iThreshold) {
                iThreshold = iCities;
                output.Religion = religion.m_eReligion;
            }
        }
    }
    return output.Religion != static_cast<ReligionTypes>(-1);
}

// Linux XP2 RVA 0x209dfc0
bool CongressSupport::GreatWorkObjectType(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatWorkObject = static_cast<GreatWorkObjectTypes>(-1);
    std::map<GreatWorkObjectTypes, int> gwObjectTypesCount;
    for (const auto& city : owner.GetCities()) {
        for (auto* greatWorkObject : Definitions::GetGreatWorkObjectTypeDefinitions()) {
            GreatWorkObjectTypes eType =
                static_cast<GreatWorkObjectTypes>(greatWorkObject->GetCollectionIndex());
            int iNumGWObjects = city.GetBuildings().GetNumGreatWorks(eType);
            gwObjectTypesCount[eType] += iNumGWObjects;
        }
    }
    if (option == 1) {
        int iThreshold = -1;
        for (auto itr = gwObjectTypesCount.begin(); itr != gwObjectTypesCount.end(); ++itr) {
            if (itr->second > iThreshold) {
                output.GreatWorkObject = itr->first;
                iThreshold = itr->second;
            }
        }
    } else {
        int iThreshold = 0x7fffffff;
        for (auto itr = gwObjectTypesCount.begin(); itr != gwObjectTypesCount.end(); ++itr) {
            if (itr->second < iThreshold) {
                output.GreatWorkObject = itr->first;
                iThreshold = itr->second;
            }
        }
    }
    return output.GreatWorkObject != static_cast<GreatWorkObjectTypes>(-1);
}

// Linux XP2 RVA 0x209ec30
bool CongressSupport::Policy(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    output.Policy = static_cast<PolicyTypes>(-1);
    if (owner.GetCulture().GetNumPolicySlots() > 0) {
        int slot = 0;
        int iThreshold = -1;
        do {
            const PolicyTypes ePolicy = owner.GetCulture().GetSlotPolicy(slot);
            if (ePolicy != static_cast<PolicyTypes>(-1)) {
                const auto* pPrereqCivic =
                    Definitions::GetPolicyDefinitions().At(static_cast<uint>(ePolicy))->GetPrereqCivicReference();
                if (pPrereqCivic && pPrereqCivic->GetCost() > iThreshold) {
                    iThreshold = pPrereqCivic->GetCost();
                    output.Policy = ePolicy;
                }
            }
            ++slot;
        } while (slot < owner.GetCulture().GetNumPolicySlots());
    }
    return output.Policy != static_cast<PolicyTypes>(-1);
}

// Linux XP2 RVA 0x209d700
bool CongressSupport::Government(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        output.Government = owner.GetCulture().GetCurrentGovernment();
    } else if (option == 2) {
        const GovernmentTypes eOurGovernment = owner.GetCulture().GetCurrentGovernment();
        IndexList<int, Definition::DefinitionCollectionWithTypeIndex<Definition::Government>,
                  &Definitions::GetGovernmentDefinitions, void> governmentScores;
        governmentScores.Reset(0);
        for (const auto* pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer != &owner && !owner.GetDiplomacy().HasAllied(pPlayer->GetID()) &&
                pPlayer->GetCulture().GetCurrentGovernment() != eOurGovernment) {
                if (pPlayer->GetCulture().GetCurrentGovernment() != static_cast<GovernmentTypes>(-1)) {
                    governmentScores[static_cast<int>(pPlayer->GetCulture().GetCurrentGovernment())] += (owner.GetDiplomacy().IsAtWarWith(pPlayer->GetID()) ? 2 : 1);
                }
            }
        }
        const auto best = std::max_element(governmentScores.begin(), governmentScores.end());
        if (best != governmentScores.end()) {
            output.Government = static_cast<GovernmentTypes>(std::distance(governmentScores.begin(), best));
        }
    }
    return output.Government != static_cast<GovernmentTypes>(-1);
}

// Linux XP2 RVA 0x209f000
bool CongressSupport::Project(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    int iScienceStrategy = -1;
    int iConquestStrategy = -1;
    for (const auto* pStrategy : Definitions::GetStrategyDefinitions()) {
        if (pStrategy->GetVictoryReference()) {
            const uint uiVictory = pStrategy->GetVictoryReference()->GetVictoryTypeHash();
            if (uiVictory == Utilities::MakeHash("VICTORY_CONQUEST")) {
                iConquestStrategy = pStrategy->GetCollectionIndex();
            } else if (uiVictory == Utilities::MakeHash("VICTORY_TECHNOLOGY")) {
                iScienceStrategy = pStrategy->GetCollectionIndex();
            }
        }
    }
    const bool bPursuingScience =
        iScienceStrategy != -1 && owner.GetGrandStrategicAI().IsPursuingStrategy(iScienceStrategy);
    const bool bPursuingConquest =
        iConquestStrategy != -1 && owner.GetGrandStrategicAI().IsPursuingStrategy(iConquestStrategy);
    output.Project = static_cast<ProjectTypes>(-1);
    int iThreshold = 0;
    if (option == 1) {
        if (bPursuingScience) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsSpaceRace() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto& city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                            output.Project = eProject;
                            iThreshold = pProject->GetCost();
                        }
                    }
                }
            }
        } else if (bPursuingConquest) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsWMD() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto& city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                            output.Project = eProject;
                            iThreshold = pProject->GetCost();
                        }
                    }
                }
            }
        }
    } else if (option == 2) {
        if (!bPursuingScience) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsSpaceRace() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto* pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (pPlayer->GetID() != owner.GetID()) {
                            for (const auto& city : pPlayer->GetCities()) {
                                if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                                    output.Project = eProject;
                                    iThreshold = pProject->GetCost();
                                }
                            }
                        }
                    }
                }
            }
        } else if (!bPursuingConquest) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsWMD() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto* pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (pPlayer->GetID() != owner.GetID()) {
                            for (const auto& city : pPlayer->GetCities()) {
                                if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                                    output.Project = eProject;
                                    iThreshold = pProject->GetCost();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return output.Project != static_cast<ProjectTypes>(-1);
}

// Linux XP2 RVA 0x209d160
bool CongressSupport::District(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.District = static_cast<DistrictTypes>(-1);
    const int iNumDistricts = static_cast<int>(Definitions::GetDistrictDefinitions().GetCount());
    IndexList<int, Definition::DistrictCollection, &Definitions::GetDistrictDefinitions, void> districtScores(0);
    for (const auto* pDistrict : Definitions::GetDistrictDefinitions()) {
        if (!pDistrict->IsInternalOnly() && !pDistrict->GetTraitReference()) {
            for (const auto* pBuilding : Definitions::GetBuildingDefinitions()) {
                if (pBuilding->GetPrereqDistrictReference() &&
                    pBuilding->GetPrereqDistrictReference()->GetTypeHash() == pDistrict->GetTypeHash()) {
                    for (const auto& city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanConstruct(
                                static_cast<BuildingTypes>(pBuilding->GetCollectionIndex()), false, PlotCoord(), nullptr,
                                false, false, false, false, false)) {
                            const bool bCityCenter = pDistrict->IsCityCenter();
                            int& iScore = districtScores[pDistrict->GetCollectionIndex()];
                            iScore = iScore + (bCityCenter ? 1 : 6);
                        }
                    }
                }
            }
        }
    }
    if (option == 1) {
        int iThreshold = 0;
        for (uint i = 0; i < iNumDistricts; ++i) {
            if (districtScores[i] > iThreshold) {
                output.District = static_cast<DistrictTypes>(i);
                iThreshold = districtScores[i];
            }
        }
    } else if (option == 2) {
        int iThreshold = std::numeric_limits<int>::max();
        for (int i = 0; i < iNumDistricts; ++i) {
            const auto* pDistrict = Definitions::GetDistrictDefinitions().At(i);
            if (pDistrict && !pDistrict->IsInternalOnly() && !pDistrict->GetTraitReference() &&
                districtScores[i] < iThreshold) {
                output.District = static_cast<DistrictTypes>(i);
                iThreshold = districtScores[i];
            }
        }
    }
    return output.District != static_cast<DistrictTypes>(-1);
}

// Linux XP2 RVA 0x209d920
bool CongressSupport::GreatPersonClass(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatPersonClass = static_cast<GreatPersonClassTypes>(-1);
    GameCore::FixedPoint xThreshold(0);
    for (auto* kGreatPersonClassDef : Definitions::GetGreatPersonClassDefinitions()) {
        const GreatPersonClassTypes eGreatPersonClass =
            static_cast<GreatPersonClassTypes>(kGreatPersonClassDef->GetCollectionIndex());
        const GameCore::FixedPoint xPPT =
            owner.GetGreatPeoplePoints().GetCachedPointsPerTurn(eGreatPersonClass);
        if (xPPT > xThreshold) {
            xThreshold = xPPT;
            output.GreatPersonClass = eGreatPersonClass;
        }
    }
    return output.GreatPersonClass != static_cast<GreatPersonClassTypes>(-1);
}

// Linux XP2 RVA 0x209d9f0
bool CongressSupport::GreatPersonPatronage(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatPersonClass = static_cast<GreatPersonClassTypes>(-1);
    const auto& greatPeople = Game::GreatPeople::Get();
    GreatPersonClassTypes eBestClass = static_cast<GreatPersonClassTypes>(-1);
    if (option == 1) {
        GameCore::FixedPoint xThreshold(0);
        bool bBestIsLast = false;
        for (const auto& pClass : Definitions::GetGreatPersonClassDefinitions()) {
            const GreatPersonClassTypes eClass = static_cast<GreatPersonClassTypes>(pClass->GetCollectionIndex());
            if (greatPeople.IsClassAvailable(eClass)) {
                const GameCore::FixedPoint xOurPoints = owner.GetGreatPeoplePoints().GetCachedPointsPerTurn(eClass);
                GameCore::FixedPoint xLargestLead(0);
                bool bIsLast = true;
                for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                    if (pPlayer->GetID() != owner.GetID()) {
                        const GameCore::FixedPoint xLead =
                            xOurPoints - pPlayer->GetGreatPeoplePoints().GetCachedPointsPerTurn(eClass);
                        xLargestLead = std::max(xLargestLead, xLead);
                        if (xLead < 0) {
                            bIsLast = false;
                        }
                    }
                }
                if (xLargestLead > xThreshold || (!bBestIsLast && bIsLast)) {
                    xThreshold = xLargestLead;
                    bBestIsLast = bIsLast;
                    eBestClass = eClass;
                }
            }
        }
    } else if (option == 2) {
        GameCore::FixedPoint xNeutralThreshold(0);
        GameCore::FixedPoint xEnemyThreshold(0);
        GreatPersonClassTypes eNeutralClass = static_cast<GreatPersonClassTypes>(-1);
        GreatPersonClassTypes eEnemyClass = static_cast<GreatPersonClassTypes>(-1);
        const auto& available = Game::GreatPeople::Get();
        for (const auto& pClass : Definitions::GetGreatPersonClassDefinitions()) {
            const GreatPersonClassTypes eClass = static_cast<GreatPersonClassTypes>(pClass->GetCollectionIndex());
            if (greatPeople.IsClassAvailable(eClass)) {
                const GreatPersonIndividualTypes eIndividual = available.GetAvailablePersonByClass(eClass);
                if (eIndividual != static_cast<GreatPersonIndividualTypes>(-1)) {
                    const GameCore::FixedPoint xOurTotal = owner.GetGreatPeoplePoints().GetPointsTotal(eClass);
                    const GameCore::FixedPoint xOurPerTurn =
                        owner.GetGreatPeoplePoints().GetPointsEarnedThisTurn(eClass);
                    bool bBehindInTotal = false;
                    bool bBehindPerTurn = false;
                    for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (pPlayer->GetID() != owner.GetID() && !owner.GetDiplomacy().HasAllied(pPlayer->GetID())) {
                            const GameCore::FixedPoint xTotal = pPlayer->GetGreatPeoplePoints().GetPointsTotal(eClass);
                            const GameCore::FixedPoint xPerTurn =
                                pPlayer->GetGreatPeoplePoints().GetPointsEarnedThisTurn(eClass);
                            if (xTotal > xOurTotal) {
                                bBehindInTotal = true;
                            }
                            if (xPerTurn > xOurPerTurn) {
                                bBehindPerTurn = true;
                            }
                        }
                    }
                    if (bBehindInTotal && bBehindPerTurn) {
                        for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                            if (pPlayer->GetID() != owner.GetID() &&
                                !owner.GetDiplomacy().HasAllied(pPlayer->GetID())) {
                                const GameCore::FixedPoint xRemaining =
                                    GameCore::FixedPoint(available.GetRecruitCost(pPlayer->GetID(), eIndividual)) -
                                    pPlayer->GetGreatPeoplePoints().GetPointsTotal(eClass);
                                if (owner.GetDiplomacy().IsAtWarWith(pPlayer->GetID())) {
                                    if (xRemaining < xEnemyThreshold || eEnemyClass == static_cast<GreatPersonClassTypes>(-1)) {
                                        xEnemyThreshold = xRemaining;
                                        eEnemyClass = eClass;
                                    }
                                } else if (xRemaining < xNeutralThreshold ||
                                           eNeutralClass == static_cast<GreatPersonClassTypes>(-1)) {
                                    xNeutralThreshold = xRemaining;
                                    eNeutralClass = eClass;
                                }
                            }
                        }
                    }
                }
            }
        }
        eBestClass = eEnemyClass != static_cast<GreatPersonClassTypes>(-1) ? eEnemyClass : eNeutralClass;
    }
    output.GreatPersonClass = eBestClass;
    return output.GreatPersonClass != static_cast<GreatPersonClassTypes>(-1);
}

// Linux XP2 RVA 0x209fb50
bool CongressSupport::UnitPromotionClass(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    IndexList<int, Definition::DefinitionCollectionWithTypeIndex<Definition::UnitPromotionClass>,
              &Definitions::GetUnitPromotionClassDefinitions, void> classScores(0);
    for (const PlayerTypes& ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (ePlayer == owner.GetID() || owner.GetDiplomacy().IsAtWarWith(ePlayer)) {
            const auto& army = owner.GetTargets().GetKnowledgeBase().GetArmyKnowledge(ePlayer);
            for (const auto& pUnit : Definitions::GetUnitDefinitions()) {
                if (pUnit->GetPromotionClassReference()) {
                    const int iCount = army[pUnit->GetCollectionIndex()];
                    if (ePlayer == owner.GetID()) {
                        classScores[pUnit->GetPromotionClassReference()->GetCollectionIndex()] += iCount;
                    } else if (owner.GetDiplomacy().IsAtWarWith(ePlayer)) {
                        classScores[pUnit->GetPromotionClassReference()->GetCollectionIndex()] -= iCount;
                    }
                }
            }
        }
    }
    output.UnitPromotionClass = static_cast<UnitPromotionClassTypes>(
        std::distance(classScores.begin(), option == 1 ? std::max_element(classScores.begin(), classScores.end())
                                                       : std::min_element(classScores.begin(), classScores.end())));
    return output.UnitPromotionClass != UnitPromotionClassTypes::NO_PROMOTION_CLASS;
}

// Linux XP2 RVA 0x209d4c0
bool CongressSupport::FeatureType(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    int iForests = 0;
    int iJungles = 0;
    int iMarshes = 0;
    const auto& features = Definitions::GetFeatureDefinitions();
    for (const auto& city : owner.GetCities()) {
        const int iNumPlots = static_cast<int>(City::CityHexspace::GetNumPlots());
        for (int i = 0; i < iNumPlots; ++i) {
            const auto* pPlot = City::CityHexspace::GetPlotFromCityIndex(&city, i);
            if (pPlot && pPlot->GetCityAttributes().GetOwningCity().GetOwner() == city.GetOwner() &&
                pPlot->GetCityAttributes().GetOwningCity().GetID() == city.GetID()) {
                const FeatureTypes eFeature = pPlot->GetFeatureType();
                if (eFeature != static_cast<FeatureTypes>(-1)) {
                    switch (static_cast<FeatureTypes>(
                        features.At(static_cast<uint>(eFeature))->GetFeatureTypeHash())) {
                    case FeatureTypes::FEATURE_FOREST:
                        ++iForests;
                        break;
                    case FeatureTypes::FEATURE_JUNGLE:
                        ++iJungles;
                        break;
                    case FeatureTypes::FEATURE_MARSH:
                        iMarshes += city.GetGrowth().GetHousing() > city.GetPopulation() + 1 ? 3 : 1;
                        break;
                    }
                }
            }
        }
    }
    if (iForests > iJungles && iForests > iMarshes) {
        output.Feature = FeatureTypes::FEATURE_FOREST;
    } else if (iJungles > iMarshes) {
        output.Feature = FeatureTypes::FEATURE_JUNGLE;
    } else {
        output.Feature = FeatureTypes::FEATURE_MARSH;
    }
    return output.Feature != static_cast<FeatureTypes>(-1);
}

// Linux XP2 RVA 0x209ed00
bool CongressSupport::PowerBuilding(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    const uint uiHash = Utilities::MakeHash("DISTRICT_INDUSTRIAL_ZONE");
    const auto* pIndustrialZone = Definitions::GetDistrictDefinitions().Find(uiHash);
    if (pIndustrialZone) {
        const DistrictTypes eDistrict = owner.GetDistricts().GetBuildDistrict(
            static_cast<DistrictTypes>(pIndustrialZone->GetCollectionIndex()));
        const auto& buildings = Definitions::GetBuildingDefinitions();
        for (const auto& district : owner.GetDistricts()) {
            if (district.GetType() == eDistrict) {
                const auto* pCity = district.GetCity();
                GameCore::City::BuildingTypeArray kBuildings;
                pCity->GetBuildings().GetBuildingsAtLocation(district.GetPlot()->GetIndex(), kBuildings);
                for (const BuildingTypes& eBuilding : kBuildings) {
                    const auto* pBaseBuilding = buildings.At(static_cast<uint>(eBuilding));
                    const auto* pBuilding =
                        Definitions::GetBuilding_XP2Definitions().Find(pBaseBuilding->GetBuildingTypeHash());
                    if (pBuilding) {
                        pBuilding->GetResourceTypeConvertedToPowerReference();
                    }
                }
            }
        }
    }
    GameCore::FixedPoint xThreshold(-1);
    for (const auto& pBuilding : Definitions::GetBuilding_XP2Definitions()) {
        if (pBuilding->GetResourceTypeConvertedToPowerReference()) {
            const BuildingTypes eBuilding =
                static_cast<BuildingTypes>(pBuilding->GetBuildingReference()->GetCollectionIndex());
            const ResourceTypes eResource = static_cast<ResourceTypes>(
                pBuilding->GetResourceTypeConvertedToPowerReference()->GetCollectionIndex());
            if (owner.GetResources().IsResourceVisible(eResource)) {
                const GameCore::FixedPoint xAccumulation =
                    owner.GetResources().GetResourceAccumulationPerTurn(eResource);
                if (xThreshold < 0 || (option == 1 && xAccumulation < xThreshold) ||
                    (option == 2 && xAccumulation > xThreshold)) {
                    output.Building = eBuilding;
                    xThreshold = xAccumulation;
                }
            }
        }
    }
    return output.Building != static_cast<BuildingTypes>(-1);
}

// Linux XP2 RVA 0x209d040
bool CongressSupport::BorderControlTarget(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        output.Opponent = owner.GetID();
        return true;
    }
    if (option == 2) {
        const int iThreshold = std::numeric_limits<int>::max();
        for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer != &owner && owner.GetDiplomacy().HasMet(pPlayer->GetID()) &&
                !owner.GetDiplomacy().AreAdjacentEmpires(pPlayer->GetID()) &&
                pPlayer->GetStats().GetPopulation() < iThreshold) {
                output.Opponent = pPlayer->GetID();
                pPlayer->GetStats().GetPopulation();
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209e220
bool CongressSupport::GrievancesType(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        int iThreshold = 0;
        const auto& diplomacy = owner.GetDiplomacy();
        for (const PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (ePlayer != owner.GetID() && (diplomacy.IsAtWarWith(ePlayer) || diplomacy.HasDenounced(ePlayer))) {
                const int iGrievances = diplomacy.GetGrievancesFromPlayer(ePlayer);
                if (iGrievances > iThreshold) {
                    output.Opponent = ePlayer;
                    iThreshold = iGrievances;
                }
            }
        }
    } else if (option == 2) {
        output.Opponent = owner.GetID();
    }
    return output.Opponent != static_cast<PlayerTypes>(-1);
}

// Linux XP2 RVA 0x209e310
bool CongressSupport::MigrationTarget(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        if (GetNumCitiesWithLoyaltyIssues(owner) < 1 &&
            GetNumCitiesWithHousingRoom(owner) * 2 > static_cast<int>(owner.GetCities().GetCount())) {
            output.Opponent = owner.GetID();
            return true;
        }
        int iThreshold = -10000;
        for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            const auto& player = Context::Globals::GetPlayer(ePlayer);
            if (owner.GetDiplomacy().HasAllied(ePlayer) || owner.GetDiplomacy().HasDeclaredFriendship(ePlayer)) {
                const int iHousingRoom = GetNumCitiesWithHousingRoom(player);
                const int iScore = iHousingRoom - GetNumCitiesWithLoyaltyIssues(player) * 3;
                if (iScore > iThreshold) {
                    output.Opponent = ePlayer;
                    iThreshold = iScore;
                }
            }
        }
        return true;
    }
    if (option == 2) {
        if (GetNumCitiesWithLoyaltyIssues(owner) > 0) {
            output.Opponent = owner.GetID();
            return true;
        }
        int iThreshold = -10000;
        for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            const auto& player = Context::Globals::GetPlayer(ePlayer);
            if (owner.GetDiplomacy().HasAllied(ePlayer) || owner.GetDiplomacy().HasDeclaredFriendship(ePlayer)) {
                const int iScore = GetNumCitiesWithLoyaltyIssues(player);
                if (iScore > iThreshold) {
                    output.Opponent = ePlayer;
                    iThreshold = iScore;
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209eae0
bool CongressSupport::PlayerOrDiploLeader(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        output.Opponent = owner.GetID();
        return true;
    }
    if (option == 2) {
        int iThreshold = -1;
        for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer != &owner && owner.GetDiplomacy().HasMet(pPlayer->GetID()) &&
                pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt() > iThreshold) {
                output.Opponent = pPlayer->GetID();
                iThreshold = pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209f7d0
bool CongressSupport::SpyOperation(const GameCore::Player::Instance & owner, int, GameCore::AI::GameModifierAnalysis & output) {
    output.UnitOperation = owner.GetEspionageAI().GetMostUsedSpyMission();
    return output.UnitOperation != static_cast<UnitOperationTypes>(-1);
}

// Linux XP2 RVA 0x209f7f0
bool CongressSupport::TradingPartners(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.Opponent = static_cast<PlayerTypes>(-1);
    GameCore::FixedPoint xThreshold(0);
    for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (ePlayer == owner.GetID() || !owner.GetDiplomacy().HasMet(ePlayer)) {
            continue;
        }
        const GameCore::FixedPoint xModifier = owner.GetDiplomacy().GetBlackboard().GetDiplomaticModifier(ePlayer, static_cast<DiplomaticVisibilityTypes>(-1));
        if (option == 1 && (owner.GetDiplomacy().IsAtWarWith(ePlayer) || xModifier < xThreshold)) {
            continue;
        }
        if (option == 2 && (owner.GetDiplomacy().HasAllied(ePlayer) || xModifier > xThreshold)) {
            continue;
        }
        xThreshold = xModifier;
        output.Opponent = ePlayer;
    }
    return output.Opponent != static_cast<PlayerTypes>(-1);
}

// Linux XP2 RVA 0x209f950
bool CongressSupport::UnitBuildYield(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    struct YieldPerTurn {
        YieldPerTurn(GameCore::YieldTypes eYield, GameCore::FixedPoint xAmount) : m_eYield(eYield), m_xAmount(xAmount) {}

        GameCore::YieldTypes m_eYield;
        GameCore::FixedPoint m_xAmount;
    };

    output.Yield = static_cast<YieldTypes>(-1);
    ::Types::Vector<YieldPerTurn, ::Types::LinearAlloc::Default<1, 0>> yields;
    yields.push_back(YieldPerTurn(static_cast<YieldTypes>(1), owner.GetStats().GetYield(static_cast<YieldTypes>(1), true)));
    yields.push_back(YieldPerTurn(static_cast<YieldTypes>(2), owner.GetYieldRate(static_cast<YieldTypes>(2))));
    yields.push_back(YieldPerTurn(static_cast<YieldTypes>(5), owner.GetYieldRate(static_cast<YieldTypes>(5))));
    YieldPerTurn* pBest = nullptr;
    if (option == 1) {
        pBest = std::max_element(yields.begin(), yields.end(), [](const YieldPerTurn& lhs, const YieldPerTurn& rhs) {
            return lhs.m_xAmount > rhs.m_xAmount;
        });
    } else if (option == 2) {
        pBest = std::min_element(yields.begin(), yields.end(), [](const YieldPerTurn& lhs, const YieldPerTurn& rhs) {
            return lhs.m_xAmount > rhs.m_xAmount;
        });
    }
    if (pBest && pBest != yields.end()) {
        output.Yield = pBest->m_eYield;
    }
    return output.Yield != static_cast<YieldTypes>(-1);
}

// Linux XP2 RVA 0x209fea0
int CongressSupport::GetNumCitiesWithLoyaltyIssues(const GameCore::Player::Instance& owner) const {
    int iCount = 0;
    for (const auto& city : owner.GetCities()) {
        if (city.GetCulturalIdentity().GetConversionOutcome() == IdentityConversionOutcome::LOSING_LOYALTY) {
            ++iCount;
        }
    }
    return iCount;
}

// Linux XP2 RVA 0x209ff40
int CongressSupport::GetNumCitiesWithHousingRoom(const GameCore::Player::Instance& owner) const {
    int iCount = 0;
    for (const auto& city : owner.GetCities()) {
        if (city.GetGrowth().GetHousing() > city.GetPopulation() + 1) {
            ++iCount;
        }
    }
    return iCount;
}

} // namespace GameCore::AI
