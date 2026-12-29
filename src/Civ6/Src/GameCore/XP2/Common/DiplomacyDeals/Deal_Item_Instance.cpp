#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDealList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71d80
// Linux XP2 RVA 0x2c71da0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2c6db30
uint Instance::GetSubType() const { return m_uiSubType; }

// Linux XP2 RVA 0x2c72520
const char* Instance::GetSubTypeID(char* pszBuffer, size_t uiBufferSize) const {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72530
const char* Instance::GetSubTypeNameID(char* pszBuffer, size_t uiBufferSize) const {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c71ff0
void Instance::SetDuration(int iDuration) { m_iDuration = iDuration; }

// Linux XP2 RVA 0x2c71fc0
int Instance::GetAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fd0
int Instance::GetMaxAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fe0
int Instance::GetMinAmount() const { return 0; }

// Linux XP2 RVA 0x2c72540
const char* Instance::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72550
const char* Instance::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72510
Types Instance::GetValueCategory() const { return Types::NONE; }

// Linux XP2 RVA 0x2c72440
const Instance::ParameterSet& Instance::GetParameters() const { return m_kParameters; }

// Linux XP2 RVA 0x2c72450
Instance::ParameterSet& Instance::EditParameters() { return m_kParameters; }

// Linux XP2 RVA 0x2c71d10
Instance::Instance()
    : m_pkParentDeal(nullptr), m_id(0), m_uiParentID(0), m_eType(Types::NONE), m_uiSubType(0),
      m_iEnactTurn(-1), m_iDuration(0), m_eFromPlayer(PlayerTypes::NO_PLAYER),
      m_eToPlayer(PlayerTypes::NO_PLAYER), m_bFromRenewed(false), m_bToRenewed(false),
      m_bIsLocked(false), m_bIsUnacceptable(false) {
    m_kParameters.SetManager(&Manager::GetParameterManager());
}

// Linux XP2 RVA 0x2c71f20
uint Instance::GetParentType() const {
    const auto* parent = GetParent();
    return parent ? parent->GetType() : 0;
}

// Linux XP2 RVA 0x2c71dc0
PlayerTypes Instance::GetOtherPlayer(PlayerTypes ePlayer) const { return m_eFromPlayer == ePlayer ? m_eToPlayer : m_eFromPlayer; }

// Linux XP2 RVA 0x2c72010
void Instance::Enact(uint dealId) { m_iEnactTurn = Game::GetInstance().GetCurrentGameTurn(); }

// Linux XP2 RVA 0x2c71dd0
bool Instance::IsExpired() const {
    return Game::GetInstance().GetCurrentGameTurn() >= GetEndTurn() ||
           Game::DiplomaticRelations::Get().IsAtWar(m_eFromPlayer, m_eToPlayer);
}

// Linux XP2 RVA 0x2c725d0
void Instance::MakeAssociated(Deal::ItemArray& kList) const { kList.clear(); }

// Linux XP2 RVA 0x2c725e0
bool Instance::IsAssociatedWith(const Instance& kItem) const {
    if (kItem.GetParentID() == GetID() || GetParentID() == kItem.GetID())
        return true;
    return false;
}

// Linux XP2 RVA 0x2c72560
bool Instance::IsEquivalent(const Instance& kItem) const {
    if (GetType() == kItem.GetType() && m_eType == kItem.m_eType && m_uiSubType == kItem.m_uiSubType &&
        m_iEnactTurn == kItem.m_iEnactTurn && m_iDuration == kItem.m_iDuration &&
        m_eFromPlayer == kItem.m_eFromPlayer && m_eToPlayer == kItem.m_eToPlayer) return true;
    return false;
}

// Linux XP2 RVA 0x2c71f40
Instance& Instance::operator=(const Instance& rhs) {
    if (&rhs == this) return *this;
    m_id = rhs.m_id;
    m_uiParentID = rhs.m_uiParentID;
    m_eType = rhs.m_eType;
    m_uiSubType = rhs.m_uiSubType;
    m_iEnactTurn = rhs.m_iEnactTurn;
    m_iDuration = rhs.m_iDuration;
    m_eFromPlayer = rhs.m_eFromPlayer;
    m_eToPlayer = rhs.m_eToPlayer;
    m_bFromRenewed = rhs.m_bFromRenewed;
    m_bToRenewed = rhs.m_bToRenewed;
    m_bIsLocked = rhs.m_bIsLocked;
    m_bIsUnacceptable = rhs.m_bIsUnacceptable;
    m_kParameters = rhs.m_kParameters;
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Reconstruction/src/GameCore/Congress/TargetStreams.inl"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"

namespace Data {
Serialization::IStream & operator>>(Serialization::IStream &, TypedVariantMap &);
Serialization::OStream & operator<<(Serialization::OStream &, const TypedVariantMap &);
}

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 5;
const int CurrentParameterVersion = 1;
}

// Linux XP2 RVA 0x2c6e4d0
bool GameCore::Diplomacy::Deal::Item::Instance::IsBidirectional() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71e20
GameCore::Diplomacy::Deal::ValidationResult Instance::IsValid(
    const GameCore::Diplomacy::Deal::Instance *,
    GameCore::Diplomacy::Deal::ResultsType * pkResults) const {
    if (Player::Manager::GetInstance().IsAlive(m_eFromPlayer) &&
        Player::Manager::GetInstance().IsAlive(m_eToPlayer) &&
        m_eToPlayer != m_eFromPlayer)
        return GameCore::Diplomacy::Deal::ValidationResult::VALID;
    if (pkResults)
        Reporting::AddString(*pkResults, 0x87150719u,
                             Localization::Lookup("LOC_DEAL_INVALID_PLAYER"));
    return GameCore::Diplomacy::Deal::ValidationResult::INVALID;
}

// Linux XP2 RVA 0x2c72030
void Instance::Read(Serialization::IStream & kLoadFrom) {
    int version;
    kLoadFrom >> version;
    kLoadFrom >> m_id;
    Serialization::ReadVersioned(kLoadFrom, m_uiParentID, version, 5, 0);
    Serialization::EnumFromStream(kLoadFrom, m_eType);
    if (version >= 2) kLoadFrom >> m_uiSubType;
    kLoadFrom >> m_iEnactTurn;
    kLoadFrom >> m_iDuration;
    kLoadFrom >> m_eFromPlayer;
    kLoadFrom >> m_eToPlayer;
    kLoadFrom >> m_bFromRenewed;
    kLoadFrom >> m_bToRenewed;
    if (version >= 3) kLoadFrom >> m_bIsLocked;
    Serialization::ReadVersioned(kLoadFrom, m_bIsUnacceptable, version, 4, false);
    if (version >= 2) ReadParameters(kLoadFrom);
}

// Linux XP2 RVA 0x2c72150
void Instance::Write(Serialization::OStream & kSaveTo) {
    kSaveTo << CurrentVersion;
    kSaveTo << m_id;
    kSaveTo << m_uiParentID;
    Serialization::EnumToStream(kSaveTo, m_eType);
    kSaveTo << m_uiSubType;
    kSaveTo << m_iEnactTurn;
    kSaveTo << m_iDuration;
    kSaveTo << m_eFromPlayer;
    kSaveTo << m_eToPlayer;
    kSaveTo << m_bFromRenewed;
    kSaveTo << m_bToRenewed;
    kSaveTo << m_bIsLocked;
    kSaveTo << m_bIsUnacceptable;
    WriteParameters(kSaveTo);
}

// Linux XP2 RVA 0x2c72220
void Instance::ReadParameters(Serialization::IStream & kLoadFrom) {
    int version;
    kLoadFrom >> version;
    Data::operator>>(kLoadFrom, m_kParameters);
}

// Linux XP2 RVA 0x2c72250
void Instance::WriteParameters(Serialization::OStream & kSaveTo) {
    kSaveTo << CurrentParameterVersion;
    Data::operator<<(kSaveTo, m_kParameters);
}

// Linux XP2 RVA 0x2c72280
void Instance::SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer) {
    lua_pushinteger(L, GetType());
    lua_setfield(L, -2, "Type");

    lua_pushinteger(L, GetSubType());
    lua_setfield(L, -2, "SubType");

    lua_pushinteger(L, GetDuration());
    lua_setfield(L, -2, "Duration");

    lua_pushinteger(L, GetAmount());
    lua_setfield(L, -2, "MaxAmount");

    Data::TypedVariantMap results;
    const auto validationResult = IsValid(nullptr, &results);
    lua_pushboolean(L, validationResult == GameCore::Diplomacy::Deal::ValidationResult::VALID);
    lua_setfield(L, -2, "IsValid");

    lua_pushinteger(L, static_cast<int>(validationResult));
    lua_setfield(L, -2, "ValidationResult");

    auto * reason = results.FindVariant(0x87150719u);
    if (reason)
        lua_pushstring(L, static_cast<const char *>(*reason));
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "ValidationReason");

    if (aiPlayer != GameCore::PlayerTypes(-1)) {
        lua_pushinteger(L, static_cast<int>(
            Player::Manager::GetInstance().GetPlayer(aiPlayer).GetDiplomaticAI()
                .EvaluateDealItemDesirability(*this)));
        lua_setfield(L, -2, "AiDesirability");
    }
}

// Linux XP2 RVA 0x2c72460
const Instance::ValueType & Instance::GetValueType() const {
    if (const auto * value = m_kParameters.FindVariant(0x234988cfu)) return *value;
    static const ValueType ms_kEmpty(-1);
    return ms_kEmpty;
}

// Linux XP2 RVA 0x2c724f0
void Instance::SetValueType(const ValueType & kValue) {
    m_kParameters.SetVariant(0x234988cfu, kValue);
}

// Linux XP2 RVA 0x2c725c0
bool Instance::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance &) const { return false; }

// Linux XP2 RVA 0x2c72620
bool Instance::ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance &) const { return true; }

// Linux XP2 RVA 0x2c72630
bool Instance::ValidateAssociated(GameCore::Diplomacy::Deal::ItemPtrArray & kList) const {
    bool valid = true;
    for (auto * item : kList)
        if (item) valid &= ValidateAssociated(*item);
    return valid;
}

// Linux XP2 RVA 0x2c726a0
void Instance::MakeLoggingDescription(char* pszBuffer, uint uiBufferSize) {
    if (!pszBuffer || !uiBufferSize) return;

    String::Buffer<128, String::ASCII> szSubTypeID;
    GetSubTypeID(szSubTypeID.GetBufferWriter(), szSubTypeID.GetBufferSize());
    String::Buffer<128, String::ASCII> szValueTypeID;
    GetValueTypeID(szValueTypeID.GetBufferWriter(), szValueTypeID.GetBufferSize());
    String::Buffer<256, String::ASCII> szDescription;
    ItemDescription(szDescription.GetBufferWriter(), szDescription.GetBufferSize());
    String::Buffer<512, String::ASCII> szCompose;
    szCompose.Format("ID %d, from player %d, to player %d, type %s, subType %d (%s), "
                     "value type %s, amount %d, duration %d",
                     static_cast<int>(GetID()), static_cast<int>(GetFromPlayer()),
                     static_cast<int>(GetToPlayer()), szDescription.c_str(),
                     static_cast<int>(GetSubType()), szSubTypeID.c_str(), szValueTypeID.c_str(),
                     GetAmount(), GetDuration());
    Platform::strncpy(pszBuffer, szCompose.c_str(), uiBufferSize);
    pszBuffer[uiBufferSize - 1] = '\0';
}

// Linux XP2 RVA 0x2c71db0
void Instance::SetSubType(uint uiSubType) { m_uiSubType = uiSubType; }

// Linux XP2 RVA 0x2c71ec0
void Instance::SetParent(const Instance* pkParent) { m_uiParentID = pkParent ? pkParent->GetID() : 0; }

// Linux XP2 RVA 0x2c71ee0
const Instance* Instance::GetParent() const { return m_uiParentID && m_pkParentDeal ? m_pkParentDeal->GetItemByID(m_uiParentID) : nullptr; }

// Linux XP2 RVA 0x2c71f00
Instance* Instance::EditParent() { return m_uiParentID && m_pkParentDeal ? m_pkParentDeal->EditItemByID(m_uiParentID) : nullptr; }

// Linux XP2 RVA 0x2c72000
void Instance::SetAmount(int iAmount) {}

} // namespace GameCore::Diplomacy::Deal::Item
