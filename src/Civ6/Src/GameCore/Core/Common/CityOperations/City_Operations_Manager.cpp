#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

// Linux XP2 RVA 0x2822b30
const GameCore::City::Operations::Manager& GameCore::City::Operations::Manager::Get() {
    return *static_cast<const Manager*>(GameCore::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2822b50
GameCore::City::Operations::Manager& GameCore::City::Operations::Manager::Edit() {
    return *static_cast<Manager*>(GameCore::Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2822b70
void GameCore::City::Operations::Manager::RegisterComponent(
    const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2822bf0
GameCore::City::Operations::Manager* GameCore::City::Operations::Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON_CITY_OPERATIONS("City_Operations_Manager.cpp"),
        28, 51, 0) Manager();
}

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x2822cd0
void Manager::Initialize(GameCore::Game::IInstance*) {
    Uninitialize();
    m_aHandlers.reserve(1);
    RegisterParameters();
    RegisterOperations();
}

// Linux XP2 RVA 0x2822d10
void Manager::Uninitialize() {
    UnregisterOperations();
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it) {
        if (*it) delete *it;
    }
    m_aHandlers.clear();
    m_kHandlerMap.clear();
}

// Linux XP2 RVA 0x2822db0
BaseHandler * Manager::GetHandler(CityOperationTypes eOperation) {
    return m_aHandlers[static_cast<uint>(eOperation)];
}

// Linux XP2 RVA 0x2822dc0
const BaseHandler * Manager::GetHandler(CityOperationTypes eOperation) const {
    return m_aHandlers[static_cast<uint>(eOperation)];
}

// Linux XP2 RVA 0x2822dd0
BaseHandler * Manager::GetHandlerFromHash(Types::TypeHash hOperation) {
    const auto type = GetHandlerIDFromHash(hOperation);
    if (type != CityOperationTypes::NO_CITY_OPERATION) return GetHandler(type);
    return nullptr;
}

// Linux XP2 RVA 0x2822e00
const BaseHandler * Manager::GetHandlerFromHash(Types::TypeHash hOperation) const {
    const auto type = GetHandlerIDFromHash(hOperation);
    if (type != CityOperationTypes::NO_CITY_OPERATION) return GetHandler(type);
    return nullptr;
}

// Linux XP2 RVA 0x2822e30
CityOperationTypes Manager::GetHandlerIDFromHash(Types::TypeHash hOperation) const {
    const auto it = m_kHandlerMap.find(hOperation);
    if (it != m_kHandlerMap.end()) return (*it).second;
    return CityOperationTypes::NO_CITY_OPERATION;
}

// Linux XP2 RVA 0x2822e90
Types::TypeHash Manager::GetHash(CityOperationTypes eOperation) const {
    if (static_cast<uint>(eOperation) < m_aHandlers.size()) {
        return static_cast<Types::TypeHash>(m_aHandlers[static_cast<uint>(eOperation)]->GetHash());
    }
    const auto it = m_kHandlerMap.find(static_cast<uint>(eOperation));
    return static_cast<Types::TypeHash>(it != m_kHandlerMap.end() ? static_cast<uint>(eOperation) : ~0u);
}

// Linux XP2 RVA 0x2822f10
void Manager::Add(GameCore::City::Instance* pkCity, const Request& kRequest, Request::InsertMode) {
    if (!CanStart(pkCity, kRequest, false, nullptr)) return;
    if (auto* handler = GetHandler(kRequest.eOperation)) handler->Start(pkCity, kRequest);
}

// Linux XP2 RVA 0x2822f60
bool Manager::CanStart(const GameCore::City::Instance* pkCity, const Operation& kOperation,
                       bool bIsExclusionTest, ResultsType* pkResults) const {
    auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
    if (!bIsExclusionTest && kPlayer.IsTurnActive() &&
        !GameCore::Phase::Processor::IsAllowStrategicCommands(pkCity->GetOwner())) return false;
    const auto& kGame = GameCore::Game::GetInstance();
    if (!bIsExclusionTest && kPlayer.IsHuman() && kGame.IsPaused()) return false;
    const auto* pkHandler = GetHandler(kOperation.eOperation);
    return pkHandler->CanStart(pkCity, kOperation, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2823110
void Manager::Register(BaseHandler* pkHandler) {
    uint index = 0;
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it, ++index) {
        if ((*it)->GetHash() == pkHandler->GetHash()) {
            if (*it) delete *it;
            *it = pkHandler;
            pkHandler->Register(static_cast<CityOperationTypes>(index));
            return;
        }
    }
    const auto id = static_cast<CityOperationTypes>(m_aHandlers.size());
    pkHandler->Register(id);
    m_aHandlers.push_back(pkHandler);
    m_kHandlerMap[static_cast<const uint&>(pkHandler->GetHash())] = id;
}

// Linux XP2 RVA 0x2823200
void Manager::RegisterParameters() {
    using GameCore::Utilities::RegisterAlias;
    RegisterAlias(0xc65a8ea6, 0x353b9141);
    RegisterAlias(0x97b20a17, 0xa5a7832f);
    RegisterAlias(0xb5361112, 0x1e69f64f);
    RegisterAlias(0x5fae19ef, 0x532632cb);
    RegisterAlias(0x8ec26d13, 0x7293d51a);
    RegisterAlias(0xa803a54b, 0x8a9f4b26);
    RegisterAlias(0x7ec3eadf, 0xa155e5a5);
    RegisterAlias(0x053af4ae, 0xf89ea4e0);
    RegisterAlias(0x9d2d8804, 0x82cea4b3);
    RegisterAlias(0xac2fdc09, 0x4d2ec9a8);
    RegisterAlias(0x2ebeeed3, 0x7da325d4);
    RegisterAlias(0xd6587e0d, 0x54a00937);
    RegisterAlias(0xa03d9c9a, 0xf0f31c16);
    RegisterAlias(0x7d835547, 0x4f96dc7f);
    RegisterAlias(0x53777b05, 0xea9d0af0);
    RegisterAlias(0x53777b05, 0x484dc9b4);
    RegisterAlias(0x53777b05, 0x7323e97c);
    RegisterAlias(0x4a6c4a44, 0xf3863bb1);
    RegisterAlias(0x4a6c4a44, 0x3f4af922);
    RegisterAlias(0x4a6c4a44, 0x0424d9ea);
    RegisterAlias(0x24704b93, 0x9d9a3a66);
    RegisterAlias(0x3d6b7ad2, 0x84810b27);
    RegisterAlias(0xd6ee6f87, 0x112f164d);
    RegisterAlias(0xd6ee6f87, 0x2e1d11eb);
    RegisterAlias(0x438a2440, 0x9c78a6ae);
    RegisterAlias(0x438a2440, 0x71a007f4);
    RegisterAlias(0x1a446f19, 0x662826db);
    RegisterAlias(0xfb364325, 0xeb7f9638);
    RegisterAlias(0x3fefdf17, 0x733ab34b);
    RegisterAlias(0x3fefdf17, 0xe6a5c8b7);
    RegisterAlias(0x7b21f796, 0xef69b40c);
    RegisterAlias(0x7b21f796, 0xbca42673);
    RegisterAlias(0xf345df89, 0x043d83dd);
    RegisterAlias(0xc39d90f3, 0x986e849a);
}

// Linux XP2 RVA 0x2823020
bool Manager::MakeRequest(Types::TypeHash hOperation, const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    pkRequest->eOperation = GetHandlerIDFromHash(hOperation);
    if (pkRequest->eOperation != CityOperationTypes::NO_CITY_OPERATION) {
        const auto *handler = GetHandler(pkRequest->eOperation);
        if (handler) return handler->MakeRequest(kParameters, pkRequest);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2823070
bool Manager::MakeParameters(Operation * pkOperation) const {
    if (pkOperation->eOperation != CityOperationTypes::NO_CITY_OPERATION) {
        const auto *handler = GetHandler(pkOperation->eOperation);
        if (!handler) return false;
        pkOperation->pkParameters = handler->MakeParameters();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28230f0
bool Manager::MakeParameters(CityOperationTypes hOperationType, Operation * pkOperation) const {
    if (pkOperation) {
        pkOperation->eOperation = hOperationType;
        return MakeParameters(pkOperation);
    }
    return false;
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c03aa4
uint Manager::ms_uiComponentID;

Manager::~Manager() = default;
}

// Linux XP2 RVA 0x2822d80
void GameCore::City::Operations::Manager::Reset() {
}

// Linux XP2 RVA 0x2822d90
void GameCore::City::Operations::Manager::RegisterOperations() {
}

// Linux XP2 RVA 0x2822da0
void GameCore::City::Operations::Manager::UnregisterOperations() {
}
