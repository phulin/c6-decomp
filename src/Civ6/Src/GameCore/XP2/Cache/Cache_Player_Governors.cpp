#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetGovernorDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7800
Governors::Governors(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27d7850
void Governors::Uninitialize() {
    m_kValues.m_aPlayerGovernors.clear();
    m_kValues.m_iGovernorPoints = 0;
    m_kValues.m_iGovernorPointsSpent = 0;
    m_kValues.m_iBaseTurnsToEstablish = -1;
    m_kValues.m_bCanAppoint = false;
    m_kValues.m_bCanPromote = false;
}

// Linux XP2 RVA 0x27d79b0
void Governors::Update(const GameCore::Cache::PlayerGovernors::EventStream::Entry & kEventData) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27d7e80
bool Governors::GetGovernorList(eastl::vector<const GameCore::Cache::Governor::Instance *, eastl::allocator> * pGovernorList) const {
    const auto& governors = m_kValues.m_aPlayerGovernors;
    for (auto it = governors.begin(); it != governors.end(); ++it) pGovernorList->push_back(it);
    return pGovernorList->size() != 0;
}

Governors::~Governors() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7f00
bool Governors::HasTitleBeenConsidered() const {
    return GameCore::Player::Governors::Get(m_pkPlayer->GetID()).HasTitleBeenConsidered();
}

// Linux XP2 RVA 0x27d7c90
const GameCore::Cache::City::Instance * Governors::GetAssignedCity(GameCore::Cache::Governor::Instance * pkGovernor) const {
    if (pkGovernor) {
        auto* city = GameCore::Cache::City::Manager::GetCity(pkGovernor->GetAssignedCityID());
        if (!city) return nullptr;
        return city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27d7cc0
int Governors::GetTurnsToEstablish(GameCore::HashID eGovernorHash) const {
    const auto baseTurnsUntilEstablished = GetBaseTurnsUntilEstablished();
    auto& governorDefinitions = GameCore::Definitions::GetGovernorDefinitions();
    auto* value = governorDefinitions.Find(static_cast<unsigned int>(eGovernorHash));
    if (value) return (baseTurnsUntilEstablished * 100) / value->GetTransitionStrength();
    return -1;
}

// Linux XP2 RVA 0x27d7f20
void Governors::SetTitleConsidered(bool bConsidered) {
    GameCore::Player::Governors::Edit(m_pkPlayer->GetID()).SetTitleConsidered(bConsidered);
}

// Linux XP2 RVA 0x27d7a20
bool Governors::CanAppointGovernor(GameCore::HashID eGovernorHash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    auto& instance = GameCore::Player::Manager::GetInstance();
    auto& value = GameCore::Player::Governors::Get(instance.GetPlayer(m_pkPlayer->GetID()));
    const auto appointGovernor = value.CanAppointGovernor(indexT);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return appointGovernor;
}

// Linux XP2 RVA 0x27d7b70
bool Governors::CanEarnPromotion(GameCore::HashID eGovernorHash, GameCore::HashID ePromotionHash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    const auto indexT2 = GameCore::Types::GetIndexT<GameCore::GovernorPromotionTypes>(ePromotionHash);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return indexT2 != static_cast<GameCore::GovernorPromotionTypes>(-1) && GameCore::Player::Governors::Get(GameCore::Player::Manager::GetInstance().GetPlayer(m_pkPlayer->GetID())).CanEarnPromotion(indexT, indexT2);
}

// Linux XP2 RVA 0x27d7a90
bool Governors::CanEverAppointGovernor(GameCore::HashID eGovernorHash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    auto& instance = GameCore::Player::Manager::GetInstance();
    auto& value = GameCore::Player::Governors::Get(instance.GetPlayer(m_pkPlayer->GetID()));
    const auto everAppointGovernor = value.CanEverAppointGovernor(indexT);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return everAppointGovernor;
}

// Linux XP2 RVA 0x27d7e20
const GameCore::Cache::Governor::Instance * Governors::GetGovernor(GameCore::HashID eGovernorHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    GameCore::Cache::Governor::Instance * it2 = const_cast<GameCore::Cache::Governor::Instance *>(m_kValues.m_aPlayerGovernors.begin());
    while (it2 != m_kValues.m_aPlayerGovernors.end()) {
        if (it2->GetType() == indexT) return it2;
        ++it2;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27d79c0
bool Governors::HasGovernor(GameCore::HashID eGovernorHash) const {
    const auto indexT = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    for (auto& playerGovernor : m_kValues.m_aPlayerGovernors) {
        if (playerGovernor.GetType() == indexT) return true;
    }
    return false;
}

// Linux XP2 RVA 0x27d7c00
const GameCore::Cache::Governor::Instance * Governors::GetAssignedGovernor(GameCore::Cache::City::Instance * pkCity) const {
    for (GameCore::Cache::Governor::Instance * it2 = const_cast<GameCore::Cache::Governor::Instance *>(m_kValues.m_aPlayerGovernors.begin()); it2 != m_kValues.m_aPlayerGovernors.end(); ++it2) {
        if (it2->GetAssignedCityID() == pkCity->GetComponentID()) return it2;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27d7d20
bool Governors::CanAssignGovernor(GameCore::HashID eGovernorHash, GameCore::Cache::City::Instance * pkCity, GameCore::Player::Operations::ResultsType * pkResults) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    const auto governorType = GameCore::Types::GetIndexT<GameCore::GovernorTypes>(eGovernorHash);
    for (auto it = m_kValues.m_aPlayerGovernors.begin(); it != m_kValues.m_aPlayerGovernors.end(); ++it) {
        if (it->GetType() == governorType && pkCity) {
            if (GameCore::Player::Governors::Get(m_pkPlayer->GetID()).CanAssignGovernor(governorType, pkCity->GetComponentID(), pkResults)) result = true;
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Cache::Player {

HashID Governors::GetSecretSociety() const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto society = GameCore::Player::Governors::Get(m_pkPlayer->GetID()).GetSecretSociety();
    const HashID result(GameCore::Types::GetHashT<SecretSocietyTypes>(HashID(static_cast<int>(society))));
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

bool Governors::IsAwareOfSecretSociety(HashID hash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto society = GameCore::Types::GetIndexT<SecretSocietyTypes>(hash);
    const bool aware = GameCore::Player::Governors::Get(m_pkPlayer->GetID()).IsAwareOfSecretSociety(society);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return aware;
}

} // namespace GameCore::Cache::Player
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

bool Governors::CanPromoteGovernor(HashID hash) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    const auto type = GameCore::Types::GetIndexT<GovernorTypes>(hash);
    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(m_pkPlayer->GetID());
    if (GameCore::Player::Governors::Get(player).CanPromoteGovernor(type)) result = true;
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

} // namespace GameCore::Cache::Player
#endif

#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d7820
void Governors::Initialize(const GameCore::Player::Governors* pkSource, bool bInitializeChildObjects) { Update(pkSource, bInitializeChildObjects, false); }

// Linux XP2 RVA 0x27d7830
void Governors::Update(const GameCore::Player::Governors* pkGovernors, bool bUpdateChildObjects, bool) { Fill(pkGovernors, m_kValues, bUpdateChildObjects); }

// Linux XP2 RVA 0x27d7890
void Governors::Fill(const GameCore::Player::Governors* pkGovernors, Values& kValues, bool) {
    kValues.m_aPlayerGovernors.clear();
    const auto& kGovernors = pkGovernors->m_aPlayerGovernors;
    for (auto it = kGovernors.Begin(); it != kGovernors.End(); it++) {
        Governor::Instance kGovernor;
        kGovernor.Initialize(&*it, true);
        kValues.m_aPlayerGovernors.push_back(kGovernor);
    }
    kValues.m_iGovernorPoints = pkGovernors->GetGovernorPoints();
    kValues.m_iGovernorPointsSpent = pkGovernors->GetGovernorPointsSpent();
    kValues.m_bCanAppoint = pkGovernors->CanAppoint();
    kValues.m_bCanPromote = pkGovernors->CanPromote();
    kValues.m_iBaseTurnsToEstablish = pkGovernors->GetBaseTurnsUntilEstablished();
}

// Linux XP2 RVA 0x27d7880
void Governors::Check(const GameCore::Player::Governors*, const Values&) {}

} // namespace GameCore::Cache::Player
