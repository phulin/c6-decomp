#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c00530
uint GreatWork::ms_uiTypeHash = 0x7b595c2d;

// Linux XP2 RVA 0x2c71af0
Types GreatWork::GetValueCategory() const { return Types::GREATWORK; }

// Linux XP2 RVA 0x2c71060
GreatWork::GreatWork()
    : m_iHeldGreatWork(GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
    SetGreatWorkIndex(GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM);
}

// Linux XP2 RVA 0x2c716b0
Instance& GreatWork::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

// Linux XP2 RVA 0x2c716f0
bool GreatWork::IsEquivalent(const Instance& kItem) const {
    if (Instance::IsEquivalent(kItem)) {
        if (GetGreatWorkIndex() == static_cast<const GreatWork&>(kItem).GetGreatWorkIndex()) return true;
    }
    return false;
}

} // namespace GameCore::Diplomacy::Deal::Item

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include <memory>
#include <utility>

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 1;
}

// Linux XP2 RVA 0x2c71ce0
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c71cf0
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c71d00
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleAmounts() const {
    return true;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c710b0
void GreatWork::SetGreatWorkIndex(GameCore::GreatWorkListIndex index) {
    SetValueType(Data::TypedVariant(static_cast<int>(index)));
}

// Linux XP2 RVA 0x2c71150
void GreatWork::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (GetParentType() == 0xd384eeb7u) return;
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;
    if (GetGreatWorkIndex() == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return;

    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    auto& cities = from.EditCities();
    auto city = cities.Begin();
    for (; city != cities.End(); ++city) {
        if (!city->GetBuildings().IsInCity(GetGreatWorkIndex())) continue;
        city->EditBuildings().RemoveGreatWork(GetGreatWorkIndex());
        if (!to.EditCulture().ReceiveGreatWork(GetGreatWorkIndex()))
            m_iHeldGreatWork = GetGreatWorkIndex();
        break;
    }
    SetGreatWorkIndex(GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM);
}

// Linux XP2 RVA 0x2c71300
void GreatWork::PostEnact(uint dealId) {
    Instance::PostEnact(dealId);
    if (GetParentType() != 0xd384eeb7u &&
        m_iHeldGreatWork != GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
        Player::Manager::GetInstance()
            .EditPlayer(m_eToPlayer)
            .EditCulture()
            .ReceiveGreatWork(m_iHeldGreatWork);
    }
}

// Linux XP2 RVA 0x2c71350
GameCore::Diplomacy::Deal::ValidationResult GreatWork::IsValid(
    const GameCore::Diplomacy::Deal::Instance* deal,
    GameCore::Diplomacy::Deal::ResultsType* results) const {
    auto eResult = Instance::IsValid(deal, results);
    const auto& kToPlayer = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);

    if (eResult == ValidationResult::VALID) {
        bool ownerHasGreatWork = false;
        auto& kFromPlayer = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
        for (auto itr = kFromPlayer.GetCities().Begin(); itr != kFromPlayer.GetCities().End(); ++itr) {
            if (itr->GetBuildings().IsInCity(GetGreatWorkIndex())) {
                ownerHasGreatWork = true;
                break;
            }
        }

        if (!ownerHasGreatWork) {
            if (results) {
                Localization::String szString =
                    Localization::Lookup("LOC_DEAL_GREAT_WORK_NOT_FOUND");
                Reporting::AddString(*results, 0x87150719u, szString);
            }
            return ValidationResult::INVALID;
        }

        if (GetParentType() != 0xd384eeb7u) {
            Player::Culture::GreatWorkList itemsToOpponent;
            Player::Culture::GreatWorkList itemsToMe;
            if (deal) {
                for (const auto& item : deal->GetItems()) {
                    if (item->GetType() == ms_uiTypeHash && !item->IsEquivalent(*this)) {
                        if (item->GetToPlayer() == m_eToPlayer) {
                            itemsToOpponent.push_back(static_cast<GameCore::GreatWorkListIndex>(
                                static_cast<int>(item->GetValueType())));
                        } else {
                            itemsToMe.push_back(static_cast<GameCore::GreatWorkListIndex>(
                                static_cast<int>(item->GetValueType())));
                        }
                    }
                }
            }

            if (!kToPlayer.GetCulture().HasSlotsForGreatWorks(
                    itemsToOpponent, itemsToMe,
                    static_cast<GameCore::GreatWorkListIndex>(static_cast<int>(GetValueType())))) {
                if (results) {
                    Localization::String szString =
                        Localization::Lookup("LOC_DEAL_NO_SLOT_TO_RECEIVE_WORK");
                    Reporting::AddString(*results, 0x87150719u, szString);
                }
                return ValidationResult::MISSING_DEPENDENCY;
            }
        }
    }
    return ValidationResult::VALID;
}

// Linux XP2 RVA 0x2c71740
void GreatWork::Read(Serialization::IStream& stream) {
    Instance::Read(stream);
    int version;
    stream >> version;
}

// Linux XP2 RVA 0x2c71760
void GreatWork::Write(Serialization::OStream& stream) {
    Instance::Write(stream);
    stream << CurrentVersion;
}

// Linux XP2 RVA 0x2c71780
GreatWork* GreatWork::Create() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_GreatWork.cpp"),
                226, 51, 0)
        GreatWork();
}

// Linux XP2 RVA 0x2c717f0
void GreatWork::CreatePossible(
    const GameCore::Diplomacy::Deal::Instance*, GameCore::PlayerTypes fromPlayer,
    GameCore::PlayerTypes toPlayer, uint,
    GameCore::Diplomacy::Deal::ItemArray& items) {
    if (!Player::Manager::GetInstance().IsAlive(fromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(toPlayer))
        return;

    const auto& from = Player::Manager::GetInstance().GetPlayer(fromPlayer);
    for (auto city = from.GetCities().Begin(); city != from.GetCities().End(); ++city) {
        auto buildings = city->GetBuildings().GetGreatWorkBuildings();
        for (auto& building : buildings) {
            // Deal_Item_GreatWork.cpp:241 constructs this list for each building.
            eastl::vector<unsigned int> aCreatorNameHashes;
            for (auto& slot : building.m_kSlots) {
                if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                    continue;
                auto* item = Create();
                item->SetPlayers(fromPlayer, toPlayer);
                item->SetGreatWorkIndex(slot.m_eGreatWorkIndex);
                items.push_back(std::unique_ptr<Instance>(item));
            }
        }
    }
}

// Linux XP2 RVA 0x2c71a30
void GreatWork::SetPossibleTableItems(lua_State* state, GameCore::PlayerTypes player) {
    Instance::SetPossibleTableItems(state, player);
    lua_pushinteger(state, static_cast<int>(GetGreatWorkIndex()));
    lua_setfield(state, -2, "ForType");

    const auto workType = Game::Culture::Get().GetGreatWorks()[
        static_cast<unsigned int>(GetGreatWorkIndex())].m_eType;
    if (workType != static_cast<GameCore::GreatWorkTypes>(-1)) {
        const auto* definition = Definitions::GetGreatWorkDefinitions().At(
            static_cast<unsigned int>(workType));
        lua_pushstring(state, definition->GetName());
    } else {
        lua_pushnil(state);
    }
    lua_setfield(state, -2, "ForTypeName");

    lua_pushinteger(state, static_cast<int>(workType));
    lua_setfield(state, -2, "ForTypeDescriptionID");
}

// Linux XP2 RVA 0x2c71b00
void GreatWork::SetValueType(const Instance::ValueType& value) {
    const uint valueType = static_cast<uint>(static_cast<int>(value));
    const auto translated = TranslateValueType(GetSubType(), valueType);
    m_kParameters.SetVariant(0x234988cfu, static_cast<int>(translated));
}

// Linux XP2 RVA 0x2c71730
bool GreatWork::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsEquivalent(other);
}

// Linux XP2 RVA 0x2c71b40
const char* GreatWork::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (!pszBuffer) return pszBuffer;
    *pszBuffer = '\0';
    if (GetGreatWorkIndex() == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return pszBuffer;
    const auto workType = Game::Culture::Get().GetGreatWorks()[
        static_cast<unsigned int>(GetGreatWorkIndex())].m_eType;
    const char* pszName = GameCore::Types::GetName(workType);
    if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
    return pszBuffer;
}

// Linux XP2 RVA 0x2c71bc0
const char* GreatWork::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) <= 0) return pszBuffer;
    *pszBuffer = '\0';
    const auto workType = Game::Culture::Get().GetGreatWorks()[
        static_cast<unsigned int>(GetGreatWorkIndex())].m_eType;
    const char* pszName = GameCore::Types::GetDisplayName(workType);
    if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
    return pszBuffer;
}

// Linux XP2 RVA 0x2c71c30
const char* GreatWork::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        Platform::strcpy_s(pszBuffer, uiBufferSize, "GreatWork");
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c71140
void GreatWork::DoTurn(uint dealId) {}

} // namespace GameCore::Diplomacy::Deal::Item
