#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e55e0
Religion::Religion(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer), m_FaithYield(true, 0, 0) {}

// Linux XP2 RVA 0x27e5880
void Religion::Update(const GameCore::Cache::PlayerReligion::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
    m_FaithYield = kEventData.m_FaithYield;
}

// Linux XP2 RVA 0x27e5920
GameCore::ReligionTypes Religion::GetReligionTypeCreated() const {
    return m_Variants.m_eReligion;
}

// Linux XP2 RVA 0x27e5930
GameCore::BeliefTypes Religion::GetPantheon() const {
    return m_Variants.m_ePantheonBelief;
}

// Linux XP2 RVA 0x27e5940
bool Religion::CanCreatePantheon() const {
    return m_Variants.m_bCanCreatePantheon;
}

// Linux XP2 RVA 0x27e5950
bool Religion::HasReligiousFoundingUnit() const {
    return m_Variants.m_bHasReligiousFoundingUnit;
}

// Linux XP2 RVA 0x27e5960
bool Religion::HasLaunchedInquisition() const {
    return m_Variants.m_bHasLaunchedInquisition;
}

// Linux XP2 RVA 0x27e5970
GameCore::ReligionTypes Religion::GetReligionInMajorityOfCities() const {
    return m_Variants.m_eReligionMajorityOfCities;
}

// Linux XP2 RVA 0x27e5980
int Religion::GetNumBeliefsEarned() const {
    return m_Variants.m_iGetNumBeliefsEarned;
}

// Linux XP2 RVA 0x27e5990
GameCore::Player::CityID Religion::GetHolyCityID() const {
    return m_Variants.m_iHolyCityID;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e58c0
GameCore::FixedPoint Religion::GetFaithYield() const {
    return m_FaithYield.Value();
}

// Linux XP2 RVA 0x27e5900
GameCore::FixedPoint Religion::GetFaithBalance() const {
    return m_Variants.m_xFaithBalance;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Religion::~Religion() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e58e0
std::string Religion::GetFaithYieldToolTip() const {
    return m_FaithYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Religion::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e59b0
bool Religion::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    GameCore::HashID hashID(eProductionHash);
    const auto indexT = GameCore::Types::GetIndexT<GameCore::BuildingTypes>(hashID);
    if (indexT != static_cast<GameCore::BuildingTypes>(-1)) {
        auto& religion = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetReligion();
        return religion.CanAffordBuilding(uiCityID, indexT);
    }
    const auto indexT2 = GameCore::Types::GetIndexT<GameCore::UnitTypes>(hashID);
    if (indexT2 != static_cast<GameCore::UnitTypes>(-1)) {
        auto& religion2 = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetReligion();
        return religion2.CanAffordUnit(uiCityID, indexT2, eMilitaryFormation);
    }
    const auto indexT3 = GameCore::Types::GetIndexT<GameCore::DistrictTypes>(hashID);
    if (indexT3 != static_cast<GameCore::DistrictTypes>(-1)) {
        auto& religion3 = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetReligion();
        return religion3.CanAffordDistrict(uiCityID, indexT3);
    }
    return false;
}

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e5670
void Religion::Initialize(const GameCore::Player::Religion* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27e5680
void Religion::Update(const GameCore::Player::Religion* pkReligion, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        const auto kFaithYield = pkReligion->CalculateFaithYield(true);
        const auto sOld = m_FaithYield.GenerateToolTip();
        const auto sNew = kFaithYield.GenerateToolTip();
        GameCore::PlayerReligion::Reflection::Variants1 kVariants;
        Fill(pkReligion, &kVariants);
    }
    Fill(pkReligion, &m_Variants);
    m_FaithYield = pkReligion->CalculateFaithYield(true);
}

// Linux XP2 RVA 0x27e5790
void Religion::Fill(const GameCore::Player::Religion* pkReligion, GameCore::PlayerReligion::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_xFaithYield = pkReligion->GetFaithYield();
    pkBuffer->m_xFaithBalance = pkReligion->GetFaithBalance();
    pkBuffer->m_eReligion = pkReligion->GetReligionTypeCreated();
    pkBuffer->m_ePantheonBelief = pkReligion->GetPantheon();
    pkBuffer->m_bHasReligiousFoundingUnit = pkReligion->HasReligiousFoundingUnit();
    pkBuffer->m_bHasLaunchedInquisition = pkReligion->HasLaunchedInquisition();
    pkBuffer->m_eReligionMajorityOfCities = pkReligion->GetReligionInMajorityOfCities();
    pkBuffer->m_iGetNumBeliefsEarned = pkReligion->GetNumBeliefsEarned();
    pkBuffer->m_bCanCreatePantheon = pkReligion->CanCreatePantheon(true);
    pkBuffer->m_iHolyCityID =
        pkReligion->GetHolyCity() ? pkReligion->GetHolyCity()->GetComponentID() : GameCore::Player::CityID();
}

} // namespace GameCore::Cache::Player
