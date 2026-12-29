#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.inl"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace Serialization {
IStream& operator>>(IStream&, GameCore::Player::NotificationID&);
OStream& operator<<(OStream&, const GameCore::Player::NotificationID&);
IStream& operator>>(IStream&, GameCore::Notifications::Types&);
OStream& operator<<(OStream&, const GameCore::Notifications::Types&);
IStream& operator>>(IStream&, GameCore::Notifications::Severity::Types&);
OStream& operator<<(OStream&, const GameCore::Notifications::Severity::Types&);
IStream& operator>>(IStream&, GameCore::PlotCoord&);
OStream& operator<<(OStream&, const GameCore::PlotCoord&);
IStream& operator>>(IStream&, GameCore::Player::ComponentID&);
OStream& operator<<(OStream&, const GameCore::Player::ComponentID&);
IStream& operator>>(IStream&, Localization::String&);
OStream& operator<<(OStream&, const Localization::String&);
}

namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantVectorMap&);
}

// Linux XP2 RVA 0x2d29200
bool GameCore::Reporting::Notification::Instance::IsValidForPhase() const { return true; }

// Linux XP2 RVA 0x2d2e2c0
bool GameCore::Reporting::Notification::Instance::CanUserDismiss() const { return m_bCanUserDismiss; }

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;
static const int CurrentVersion = 5;

// Linux XP2 RVA 0x2d2d6a0
Instance::Instance(Notifications::Types eType) : m_eType(eType), m_eSeverity(Notifications::Severity::Types::LOW),
      m_eGroup(Notifications::Group::Types(0xb6fa1284)), m_pkParent(nullptr),
      m_iAddedOnTurn(-1), m_iExpireOnTurnDelta(0), m_iCount(-1), m_iLockCount(0),
      m_bDismissed(false), m_bCanUserDismiss(true), m_bBlocksTurnAdvancement(false),
      m_bIsExpired(false), m_bIsAutoActivate(false), m_bHasBeenActivated(false) {}

// Linux XP2 RVA 0x2d2e1e0
const Player::Instance& Instance::GetPlayer() const {
    return Context::Globals::GetPlayer(GetPlayerID());
}

// Linux XP2 RVA 0x2d2e1f0
bool Instance::IsAutoActivate() const {
    if (m_bHasBeenActivated) return true;
    if (!Context::Globals::GetConfiguration()->IsNetworkMultiplayer()) {
        const auto* row = Definitions::GetNotificationDefinitions().Find(uint(m_eType));
        if (row && !row->IsShowIconSinglePlayer()) return true;
    }
    return m_bIsAutoActivate;
}

// Linux XP2 RVA 0x2d2e4d0
int Instance::GetLock() const {
    return ++const_cast<Instance*>(this)->m_iLockCount;
}

// Linux XP2 RVA 0x2d2e4e0
int Instance::ReleaseLock() const {
    auto& count = const_cast<Instance*>(this)->m_iLockCount;
    count = count > 1 ? count - 1 : 0;
    return count;
}

// Linux XP2 RVA 0x2d2de80
Instance& Instance::operator=(const Instance& rhs) {
    m_ID = rhs.m_ID;
    m_eType = rhs.m_eType;
    m_eSeverity = rhs.m_eSeverity;
    m_szMessage = rhs.m_szMessage;
    m_szSummary = rhs.m_szSummary;
    m_kLocation = rhs.m_kLocation;
    m_kTarget = rhs.m_kTarget;
    m_iAddedOnTurn = rhs.m_iAddedOnTurn;
    m_iExpireOnTurnDelta = rhs.m_iExpireOnTurnDelta;
    m_bDismissed = rhs.m_bDismissed;
    m_bCanUserDismiss = rhs.m_bCanUserDismiss;
    m_bBlocksTurnAdvancement = rhs.m_bBlocksTurnAdvancement;
    m_bIsExpired = rhs.m_bIsExpired;
    m_bIsAutoActivate = rhs.m_bIsAutoActivate;
    m_bHasBeenActivated = rhs.m_bHasBeenActivated;
    return *this;
}

// Linux XP2 RVA 0x2d2de30
void Instance::Release() {
    if (m_pkParent) {
        m_pkParent->push_back(this);
        m_pkParent = nullptr;
    } else {
        delete this;
    }
}

// Linux XP2 RVA 0x2d2e250
bool Instance::IsExpired() const {
    return AutoExpires() &&
        Context::Globals::GetGame()->GetCurrentGameTurn() >= m_iAddedOnTurn + m_iExpireOnTurnDelta;
}

// Linux XP2 RVA 0x2d2e290
bool Instance::IsNeeded() const {
    if (m_bBlocksTurnAdvancement) {
        if (IsExpired()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2e2b0
bool Instance::AutoExpires() const {
    return m_iExpireOnTurnDelta > 0;
}

// Linux XP2 RVA 0x2d2e3b0
EndTurnBlockingTypes Instance::GetEndTurnBlocking() const {
    return m_bDismissed || IsExpired() ? EndTurnBlockingTypes::NO_ENDTURN_BLOCKING
                                      : m_eDefaultEndTurnBlockingType;
}

// Linux XP2 RVA 0x2d2e2d0
bool Instance::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() != kCompareTo.GetType() || !(GetLocation() == kCompareTo.GetLocation()) ||
        !(GetTarget() == kCompareTo.GetTarget())) return false;
    const auto* unique = m_kParameters.FindVariant(0x42fc7f19);
    if (unique && bool(*unique)) return false;
    const auto* subtype = m_kParameters.FindVariant(0x55c7a3f8);
    const auto* other = kCompareTo.m_kParameters.FindVariant(0x55c7a3f8);
    if (subtype != nullptr && other != nullptr) {
        return int(*subtype) == int(*other);
    }
    if (subtype == nullptr && other == nullptr) return true;
    return false;
}

// Linux XP2 RVA 0x2d2dd10
void Instance::InitializeText() {
    const auto* row = Definitions::GetNotificationDefinitions().Find(uint(m_eType));
    if (!row) return;
    if (row->GetMessageA()) m_szMessage = row->GetMessageA();
    if (row->GetSummary()) m_szSummary = row->GetSummary();
}

// Linux XP2 RVA 0x2d2dd80
void Instance::Activate(bool bByUser) {
    m_bHasBeenActivated = true;
    Event::Send(0x25f6cfd, Value(0xeab69e5a, GetID()), Value(0x78a2f946, bByUser));
}

// Linux XP2 RVA 0x2d2e660
void Instance::UnregisterDefault() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2e630
Instance* Instance::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Create([](Notifications::Types eNewType) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_CORE_COMMON_NOTIFICATIONS("Notification_Instance.cpp"),
            744, 51, 0) Instance(eNewType);
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2e5b0
Instance* Instance::Create(Instance *(* fnCreator)(Notifications::Types), PoolType* pkPool, Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance* entry;
    if (pkPool->size()) {
        entry = pkPool->back();
        pkPool->pop_back();
    } else {
        entry = fnCreator(eType);
    }
    entry->Initialize(eType, ePlayer, bIsAuto, pkParameters);
    entry->SetPool(pkPool);
    return entry;
}

// Linux XP2 RVA 0x2d2e450
void Instance::Dismiss() {
    m_bDismissed = true;
    Event::Send(0x9ad1c020, GetID());
}

// Linux XP2 RVA 0x2d2dd00
void Instance::SetPlayerID(PlayerTypes ePlayer) {
    m_ID.SetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2d2e3e0
void Instance::SetID(PlayerTypes ePlayer, uint uiID) {
    m_ID.SetPlayer(ePlayer);
    m_ID.SetID(uiID);
}

// Linux XP2 RVA 0x2d2e410
void Instance::SetAddedTurn() {
    m_iAddedOnTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2d2d7e0
void Instance::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAutoNotify,
                          const ::Data::TypedVariantKeyedContainer* pkParameters) {
    m_eType = eType;
    m_bIsAutoNotify = bIsAutoNotify;
    m_eSeverity = Notifications::Severity::Types::LOW;
    m_eGroup = Notifications::Group::Types(0xb6fa1284);
    m_bDismissed = false;
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = false;
    m_iAddedOnTurn = -1;
    m_iExpireOnTurnDelta = 0;
    m_pkParent = nullptr;
    m_szMessage = Localization::String::Empty;
    m_szSummary = Localization::String::Empty;
    m_kLocation.x = -9999;
    m_kLocation.y = -9999;
    m_iCount = 1;
    m_iLockCount = 0;
    m_bIsExpired = false;
    m_bIsAutoActivate = false;
    m_bHasBeenActivated = false;
    m_kTarget.Reset();
    m_kParameters.Clear(nullptr);
    if (pkParameters) m_kParameters = *pkParameters;

    if (const auto* location = GameCore::Utilities::FindVariant(m_kParameters, 0x8c468e3c)) {
        if (const auto* nested = static_cast<const ::Data::TypedVariantKeyedContainer*>(*location)) {
            PlotCoord coordinate;
            if (const auto* x = GameCore::Utilities::FindVariant(*nested, 0x7323e97c))
                coordinate.x = static_cast<int>(*x);
            if (const auto* y = GameCore::Utilities::FindVariant(*nested, 0x0424d9ea))
                coordinate.y = static_cast<int>(*y);
            if (coordinate.IsValid()) m_kLocation = coordinate;
        } else if (const auto* coordinate = location->GetAs<PlotCoord>()) {
            m_kLocation = *coordinate;
        } else {
            if (location->GetType() == Data::VariantValueType::dvt_UInt32 ||
                location->GetType() == Data::VariantValueType::dvt_Int32) {
                const int index = static_cast<int>(*location);
                m_kLocation = GameCore::Map::Get().GetPlotXY(index);
            }
        }
    }

    if (const auto* target = GameCore::Utilities::FindVariant(m_kParameters, 0x79677747)) {
        if (const auto* nested = static_cast<const ::Data::TypedVariantKeyedContainer*>(*target)) {
            GameCore::Player::ComponentID id;
            if (const auto* player = GameCore::Utilities::FindVariant(*nested, 0x67e6859a))
                id.SetPlayer(PlayerTypes(static_cast<int>(*player)));
            if (const auto* type = GameCore::Utilities::FindVariant(*nested, 0x7321a8d6))
                id.SetType(static_cast<GameCore::Player::ComponentID::Type>(static_cast<int>(*type)));
            if (const auto* number = GameCore::Utilities::FindVariant(*nested, 0x40c698af))
                id.SetID(static_cast<unsigned int>(*number));
        } else if (const auto* id = target->GetAs<GameCore::Player::ComponentID>()) {
            m_kTarget = *id;
        }
    }

    if (ePlayer != PlayerTypes(-1)) SetPlayerID(ePlayer);
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes(0);

    const auto* row = Definitions::GetNotificationDefinitions().Find(static_cast<uint>(eType));
    if (row) {
        if (row->GetSeverityType()) {
            const auto severity = GetSeverityTypeFromHash(row->GetSeverityTypeHash());
            if (severity != Notifications::Severity::Types::NO_SEVERITY) m_eSeverity = severity;
        }
        if (row->GetGroupType()) m_eGroup = Notifications::Group::Types(row->GetGroupTypeHash());
        if (row->IsAutoActivate()) m_bIsAutoActivate = true;
        if (!bIsAutoNotify) InitializeText();
        if (row->IsExpiresEndOfTurn()) {
            m_iExpireOnTurnDelta = 1;
        } else if (row->IsExpiresEndOfNextTurn()) {
            m_iExpireOnTurnDelta = 2;
        }
    }

    const auto* autoActivate = GameCore::Utilities::FindVariant(m_kParameters, 0xf6d3eebb);
    if (!autoActivate) autoActivate = GameCore::Utilities::FindVariant(m_kParameters, 0xc362976f);
    if (autoActivate) m_bIsAutoActivate = static_cast<bool>(*autoActivate);
    if (const auto* message = GameCore::Utilities::FindVariant(m_kParameters, 0xc4d568d1)) {
        if (const auto* text = static_cast<const char*>(*message)) m_szMessage = text;
    }
    if (const auto* summary = GameCore::Utilities::FindVariant(m_kParameters, 0xd0aca1c8)) {
        if (const auto* text = static_cast<const char*>(*summary)) m_szSummary = text;
    }
    if (const auto* group = GameCore::Utilities::FindVariant(m_kParameters, 0x9f1b74c8))
        m_eGroup = Notifications::Group::Types(GameCore::Utilities::GetNumberOrHash(group));
    if (const auto* severity = GameCore::Utilities::FindVariant(m_kParameters, 0x6d9142a6)) {
        const auto type = GetSeverityTypeFromHash(GameCore::Utilities::GetNumberOrHash(severity));
        if (type != Notifications::Severity::Types::NO_SEVERITY) m_eSeverity = type;
    }
    if (const auto* blocks = GameCore::Utilities::FindVariant(m_kParameters, 0x49ded3a6))
        m_bBlocksTurnAdvancement = static_cast<bool>(*blocks);
    if (const auto* expiry = GameCore::Utilities::FindVariant(m_kParameters, 0xe43a0cf2)) {
        if (!expiry->IsArray()) {
            const int delta = static_cast<int>(*expiry);
            if (delta >= 1) m_iExpireOnTurnDelta = delta;
        }
    }
    if (const auto* expiresThisTurn = GameCore::Utilities::FindVariant(m_kParameters, 0x7e843212)) {
        if (static_cast<bool>(*expiresThisTurn)) m_iExpireOnTurnDelta = 1;
    }
    if (const auto* expiresNextTurn = GameCore::Utilities::FindVariant(m_kParameters, 0x9595d793)) {
        if (static_cast<bool>(*expiresNextTurn)) m_iExpireOnTurnDelta = 2;
    }
    if (const auto* canDismiss = GameCore::Utilities::FindVariant(m_kParameters, 0x8f15b501))
        m_bCanUserDismiss = static_cast<bool>(*canDismiss);

    if (ePlayer != PlayerTypes(-1) && m_iExpireOnTurnDelta > 0) {
        auto& player = Player::Manager::GetInstance().GetPlayer(ePlayer);
        if (Player::Processor::PreviouslyActiveThisTurn(player)) ++m_iExpireOnTurnDelta;
    }
}

// Linux XP2 RVA 0x2d2df60
bool Instance::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> m_ID;
    loadFrom >> m_eType;
    loadFrom >> m_eSeverity;
    loadFrom >> m_szMessage;
    loadFrom >> m_szSummary;
    loadFrom >> m_kLocation;
    loadFrom >> m_kTarget;
    loadFrom >> m_iAddedOnTurn;
    loadFrom >> m_iExpireOnTurnDelta;
    loadFrom >> m_bDismissed;
    loadFrom >> m_bCanUserDismiss;
    loadFrom >> m_bBlocksTurnAdvancement;
    if (version < 2) return true;
    loadFrom >> m_iCount;
    if (version < 3) return true;
    loadFrom >> m_bIsAutoNotify;
    if (version < 4) return true;
    loadFrom >> m_bIsExpired;
    Data::operator>>(loadFrom, m_kParameters);
    if (version < 5) return true;
    loadFrom >> m_bIsAutoActivate;
    loadFrom >> m_bHasBeenActivated;
    return true;
}

// Linux XP2 RVA 0x2d2e0b0
bool Instance::Write(Serialization::OStream& writeTo) const {
    writeTo << CurrentVersion;
    writeTo << m_ID;
    writeTo << m_eType;
    writeTo << m_eSeverity;
    writeTo << m_szMessage;
    writeTo << m_szSummary;
    writeTo << m_kLocation;
    writeTo << m_kTarget;
    writeTo << m_iAddedOnTurn;
    writeTo << m_iExpireOnTurnDelta;
    writeTo << m_bDismissed;
    writeTo << m_bCanUserDismiss;
    writeTo << m_bBlocksTurnAdvancement;
    writeTo << m_iCount;
    writeTo << m_bIsAutoNotify;
    writeTo << m_bIsExpired;
    m_kParameters.Serialize(writeTo, Data::VariantSerializationOptions(1));
    writeTo << m_bIsAutoActivate;
    writeTo << m_bHasBeenActivated;
    return true;
}

Instance::~Instance() = default;
}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2e550
bool Instance::IsIconDisplayable() const {
    auto* variant = m_kParameters.FindVariant(0xaf9f0e98);
    if (variant) return static_cast<bool>(*variant);
    if (!GameCore::Context::Globals::GetConfiguration()->IsNetworkMultiplayer()) {
        auto* value = GameCore::Definitions::GetNotificationDefinitions().Find(static_cast<unsigned int>(m_eType));
        if (value) return value->IsShowIconSinglePlayer();
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x2d2e500
bool Instance::IsVisibleInUI() const {
    auto* variant = m_kParameters.FindVariant(0x7c60c60f);
    if (variant) return static_cast<bool>(*variant);
    auto* value = GameCore::Definitions::GetNotificationDefinitions().Find(static_cast<unsigned int>(m_eType));
    if (value) return value->IsVisibleInUI();
    return true;
}

// Linux XP2 RVA 0x2cd0490
int Instance::GetExpireTurn() const {
    return m_iExpireOnTurnDelta + m_iAddedOnTurn;
}

// Linux XP2 RVA 0x2cd04f0
GameCore::Notifications::Group::Types Instance::GetGroup() const {
    return m_eGroup;
}

// Linux XP2 RVA 0x2cd0640
bool Instance::IsAutoNotify() const {
    return m_bIsAutoNotify;
}

// Linux XP2 RVA 0x2cd0650
bool Instance::IsLocationValid() const {
    return m_kLocation.IsValid();
}

// Linux XP2 RVA 0x2d2e670
void PoolType::Clear() {
    for (auto it = begin(); it != end(); ++it) delete *it;
    clear();
}

// Linux XP2 RVA 0x2d2d640
Notifications::Severity::Types GetSeverityTypeFromHash(uint hash) {
    using Severity = Notifications::Severity::Types;
    switch (hash) {
    case 0xfbd0c5d4: return Severity::LOW;
    case 0x28f649bb: return Severity::MEDIUM;
    case 0x386ff61e: return Severity::HIGH;
    case 0xba9f3062: return Severity::VERY_HIGH;
    case 0x6e897878: return Severity::CRITICAL;
    default: return hash < 5 ? Severity(hash) : Severity::NO_SEVERITY;
    }
}

} // namespace GameCore::Reporting::Notification

// Linux XP2 RVA 0x2d2e4b0
void GameCore::Reporting::Notification::Instance::OnAdd() {}

// Linux XP2 RVA 0x2d2e4c0
void GameCore::Reporting::Notification::Instance::ExpireIfSupersededBy(const GameCore::Reporting::Notification::Instance &) {}

// Linux XP2 RVA 0x2d2e650
void GameCore::Reporting::Notification::Instance::RegisterDefault() {
}
