#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace GameCore::City::Operations {

static const uint BuildClassParameters_CurrentVersion = 1;
static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2822950
void Build::ClassParameters::SetModifiers(uint value) { uiModifiers = value; }

// Linux XP2 RVA 0x28216f0
bool Build::ClassParameters::Read(::Serialization::IStream & loadFrom) {
    uint uiVersion;
    loadFrom >> uiVersion;
    loadFrom >> eBuildingType;
    loadFrom >> eUnitType;
    loadFrom >> eMilitaryFormationType;
    loadFrom >> eDistrictType;
    loadFrom >> eProjectType;
    loadFrom >> uiModifiers;
    loadFrom >> kLocation;
    return true;
}

// Linux XP2 RVA 0x2821770
bool Build::ClassParameters::Write(::Serialization::OStream & saveTo) const {
    saveTo << BuildClassParameters_CurrentVersion;
    saveTo << eBuildingType;
    saveTo << eUnitType;
    saveTo << eMilitaryFormationType;
    saveTo << eDistrictType;
    saveTo << eProjectType;
    saveTo << uiModifiers;
    saveTo << kLocation;
    return true;
}

// Linux XP2 RVA 0x28218c0
bool Build::ClassParameters::Write(::Data::TypedVariantMap &) const { return false; }

// Linux XP2 RVA 0x28217f0
bool Build::ClassParameters::Read(const ::Data::TypedVariantMap & kParameters) {
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x8ec26d13u))
        eUnitType = GameCore::Types::GetIndex(static_cast<GameCore::UnitTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x5fae19efu))
        eDistrictType = GameCore::Types::GetIndex(static_cast<GameCore::DistrictTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xb5361112u))
        eBuildingType = GameCore::Types::GetIndex(static_cast<GameCore::BuildingTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa803a54bu))
        eProjectType = GameCore::Types::GetIndex(static_cast<GameCore::ProjectTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x7ec3eadfu))
        eMilitaryFormationType = static_cast<GameCore::MilitaryFormationTypes>(static_cast<int>(*pkVariant));
    return true;
}

// Linux XP2 RVA 0x28218d0
AutoVariableString Build::ClassParameters::toString() const {
    AutoVariableString retValue;
    retValue.reserve(0x100);
    retValue.sprintf("unit type: %d (%s), district type: %d (%s), building type: %d (%s), project type: %d (%s), mil-formation type: %d, uiModifiers: %u",
        static_cast<int>(eUnitType), GameCore::Types::GetName(eUnitType),
        static_cast<int>(eDistrictType), GameCore::Types::GetName(eDistrictType),
        static_cast<int>(eBuildingType), GameCore::Types::GetName(eBuildingType),
        static_cast<int>(eProjectType), GameCore::Types::GetName(eProjectType),
        static_cast<int>(eMilitaryFormationType), uiModifiers);
    return retValue;
}

// Linux XP2 RVA 0x28219a0
void Build::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2821a10
Build::Build() {
    m_uiOperationTypeHash = 0x2c0f4a46u;
}

// Linux XP2 RVA 0x2821a30
void Build::Start(GameCore::City::Instance * pkCity, const Request & kOperation) {
    const auto *pkParameters = GetParameters(kOperation);
    if (!pkParameters) return;

    auto & kQueue = pkCity->EditBuildQueue();
    bool bCanStart = false;
    switch (kOperation.eDirective) {
    case 0:
        bCanStart = kQueue.CanTrain(pkParameters->GetUnitType(), false, nullptr,
            GameCore::MilitaryFormationTypes(0), false, false);
        break;
    case 1:
        bCanStart = kQueue.CanConstruct(pkParameters->GetBuildingType(), false,
            pkParameters->GetLocation(), nullptr, false, false, false, false, false);
        break;
    case 2:
        bCanStart = kQueue.CanZone(pkParameters->GetDistrictType(), false,
            pkParameters->GetLocation(), nullptr);
        break;
    case 3:
        bCanStart = kQueue.CanAdvance(pkParameters->GetProjectType(), false, nullptr, false);
        break;
    case 7:
    case 8:
    case 9:
        bCanStart = true;
        break;
    default:
        return;
    }
    if (bCanStart)
        kQueue.Add(kOperation, kOperation.eInsertMode,
            kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
}

// Linux XP2 RVA 0x2821b60
bool Build::CanStart(const GameCore::City::Instance * pkCity, const Operation & kRequest,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    const auto *pkParameters = GetParameters(kRequest);
    if (pkParameters) {
        const auto & kQueue = pkCity->GetBuildQueue();
        bool bCanStart = false;
        switch (kRequest.eDirective) {
        case 0:
            bCanStart = kQueue.CanTrain(pkParameters->GetUnitType(), bIsExclusionTest, pkResults,
                GameCore::MilitaryFormationTypes(0), false, false);
            break;
        case 1:
            bCanStart = kQueue.CanConstruct(pkParameters->GetBuildingType(), bIsExclusionTest,
                pkParameters->GetLocation(), pkResults, false, false, false, false, false);
            break;
        case 2:
            bCanStart = kQueue.CanZone(pkParameters->GetDistrictType(), bIsExclusionTest,
                pkParameters->GetLocation(), pkResults);
            break;
        case 3:
            bCanStart = kQueue.CanAdvance(pkParameters->GetProjectType(), bIsExclusionTest, pkResults, false);
            break;
        case 7:
        case 8:
        case 9:
            bCanStart = true;
            break;
        default:
            return false;
        }
        return bCanStart;
    }
    return false;
}

// Linux XP2 RVA 0x2821cb0
bool Build::MakeRequest(const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    bool bSuccess;
    BaseHandler::MakeRequest(kParameters, pkRequest);
    pkRequest->pkParameters = MakeParameters();
    ClassParameters & kRequestParameters = *Build::EditParameters(*pkRequest);
    const Data::TypedVariant *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x97b20a17u);
    if (pkVariant)
        kRequestParameters.SetModifiers(static_cast<uint>(*pkVariant));

    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xac2fdc09u);
    if (pkVariant) {
        if (0x1609071a == static_cast<int>(*pkVariant)) {
            pkRequest->eInsertMode = Request::APPEND;
        } else if (static_cast<int>(*pkVariant) == 0x39d9fbb1) {
            pkRequest->eInsertMode = Request::PREPEND;
        } else if (static_cast<int>(*pkVariant) == 0x97fea5c6) {
            pkRequest->eInsertMode = Request::EXCLUSIVE;
        } else if (static_cast<int>(*pkVariant) == 0x53d9d24d) {
            pkRequest->eInsertMode = Request::POP_BACK;
        } else if (static_cast<int>(*pkVariant) == 0xa7792282) {
            pkRequest->eInsertMode = Request::POP_FRONT;
        } else if (static_cast<int>(*pkVariant) == 0x6f471c0c) {
            pkRequest->eInsertMode = Request::CLEAR;
        } else if (static_cast<int>(*pkVariant) == 0xd3a03c77) {
            pkRequest->eInsertMode = Request::INSERT_AT;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x2ebeeed3u);
            if (!pkVariant) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
        } else if (static_cast<int>(*pkVariant) == 0x2b00ae42) {
            pkRequest->eInsertMode = Request::REMOVE_AT;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x2ebeeed3u);
            if (!pkVariant) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
        } else if (static_cast<int>(*pkVariant) == 0xb9dd137c) {
            pkRequest->eInsertMode = Request::SWAP;
            const auto* pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkQueueLocation);
            pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xd6587e0du);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueSourceLocation = static_cast<int>(*pkQueueLocation);
        } else if (static_cast<int>(*pkVariant) == 0xf65158f0) {
            pkRequest->eInsertMode = Request::MOVE_TO;
            const auto* pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkQueueLocation);
            pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xd6587e0du);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueSourceLocation = static_cast<int>(*pkQueueLocation);
        } else if (static_cast<int>(*pkVariant) == 0xad93938e) {
            pkRequest->eInsertMode = Request::REPLACE_AT;
            const auto* pkQueueLocation = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
            if (!pkQueueLocation) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkQueueLocation);
        } else {
            return false;
        }
    }

    if (pkRequest->eInsertMode == Request::POP_FRONT || pkRequest->eInsertMode == Request::POP_BACK ||
        pkRequest->eInsertMode == Request::REMOVE_AT) {
        pkRequest->eDirective = 7;
    } else if (pkRequest->eInsertMode == Request::SWAP) {
        pkRequest->eDirective = 8;
    } else if (pkRequest->eInsertMode == Request::MOVE_TO) {
        pkRequest->eDirective = 9;
    } else {
        pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xb5361112u);
        if (pkVariant) {
            pkRequest->eDirective = 1;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x8ec26d13u))) {
            pkRequest->eDirective = 0;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x5fae19efu))) {
            pkRequest->eDirective = 2;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa803a54bu))) {
            pkRequest->eDirective = 3;
        } else {
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x053af4aeu);
            if (!pkVariant) return false;
            pkRequest->eDirective = static_cast<uint>(-1);
        }

        if (pkRequest->eDirective == 1 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *building = GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(*pkVariant));
            if (building) {
                kRequestParameters.SetBuildingType(static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()));
                pkRequest->eDirective = 1;
            } else if (pkRequest->eDirective == 1) {
                return false;
            }
        }
        if (pkRequest->eDirective == 0 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *unit = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!unit) return false;
            kRequestParameters.SetUnitType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()));
            pkRequest->eDirective = 0;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x7ec3eadfu);
            if (pkVariant) {
                kRequestParameters.SetMilitaryFormationType(
                    static_cast<GameCore::MilitaryFormationTypes>(static_cast<int>(*pkVariant)));
            } else {
                kRequestParameters.SetMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(0));
            }
        }
        if (pkRequest->eDirective == 2 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *district = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!district) return false;
            kRequestParameters.SetDistrictType(static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex()));
            pkRequest->eDirective = 2;
        }
        if (pkRequest->eDirective == 3 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *project = GameCore::Definitions::GetProjectDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!project) return false;
            kRequestParameters.SetProjectType(static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex()));
            pkRequest->eDirective = 3;
        }
    }

    bSuccess = true;
    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x53777b05u);
    if (pkVariant) {
        GameCore::PlotCoord kLocation;
        kLocation.x = static_cast<int>(*pkVariant);
        pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x4a6c4a44u);
        if (pkVariant) {
            kLocation.y = static_cast<int>(*pkVariant);
            kRequestParameters.SetLocation(kLocation);
        }
    }
    return bSuccess;
}

// Linux XP2 RVA 0x2822180
bool Build::MakeRequest(GameCore::BuildingTypes eBuildingType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetBuildingType(eBuildingType);
        pkRequest->eDirective = 1;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822230
bool Build::MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetBuildingType(eBuildingType);
        EditParameters(*pkRequest)->SetLocation(kLocation);
        pkRequest->eDirective = 1;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822300
bool Build::MakeRequest(GameCore::UnitTypes eUnitType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetUnitType(eUnitType);
        EditParameters(*pkRequest)->SetMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(0));
        pkRequest->eDirective = 0;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28223d0
bool Build::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eFormation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetUnitType(eUnitType);
        EditParameters(*pkRequest)->SetMilitaryFormationType(eFormation);
        pkRequest->eDirective = 0;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28224a0
bool Build::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        EditParameters(*pkRequest)->SetDistrictType(eDistrictType);
        EditParameters(*pkRequest)->SetLocation(kLocation);
        pkRequest->eDirective = 2;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2822570
bool Build::MakeRequest(GameCore::ProjectTypes eProjectType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetProjectType(eProjectType);
    pkRequest->eDirective = 3;
    return true;
}

// Linux XP2 RVA 0x2822620
bool Build::Write(::Serialization::OStream & saveTo, const Operation & kOperation) const {
    saveTo << CurrentVersion;
    saveTo << kOperation.eOperation;
    saveTo << kOperation.eDirective;
    saveTo << kOperation.iFlags;

    const auto *pkParameters = GetParameters(kOperation.pkParameters.get());
    switch (kOperation.eDirective) {
    case 0:
        saveTo << pkParameters->GetUnitType();
        saveTo << pkParameters->GetMilitaryFormationType();
        break;
    case 1:
        saveTo << pkParameters->GetBuildingType();
        break;
    case 2:
        saveTo << pkParameters->GetDistrictType();
        break;
    case 3:
        saveTo << pkParameters->GetProjectType();
        break;
    default:
        break;
    }
    saveTo << pkParameters->uiModifiers;
    saveTo << pkParameters->kLocation;
    return true;
}

// Linux XP2 RVA 0x2822740
bool Build::Read(::Serialization::IStream & loadFrom, Operation & kOperation) {
    int32_t iVersion;
    loadFrom >> iVersion;
    loadFrom >> kOperation.eOperation;
    loadFrom >> kOperation.eDirective;
    loadFrom >> kOperation.iFlags;

    kOperation.pkParameters = MakeParameters();
    auto *pkParameters = EditParameters(kOperation.pkParameters.get());
    switch (kOperation.eDirective) {
    case 0: {
        GameCore::UnitTypes eUnitType;
        loadFrom >> eUnitType;
        pkParameters->SetUnitType(eUnitType);
        if (iVersion >= 2) {
            GameCore::MilitaryFormationTypes eMilitaryFormation;
            loadFrom >> eMilitaryFormation;
            pkParameters->SetMilitaryFormationType(eMilitaryFormation);
        }
        break;
    }
    case 2: {
        GameCore::DistrictTypes eDistrictType;
        loadFrom >> eDistrictType;
        pkParameters->SetDistrictType(eDistrictType);
        break;
    }
    case 3: {
        GameCore::ProjectTypes eProjectType;
        loadFrom >> eProjectType;
        pkParameters->SetProjectType(eProjectType);
        break;
    }
    case 1: {
        GameCore::BuildingTypes eBuildingType;
        loadFrom >> eBuildingType;
        pkParameters->SetBuildingType(eBuildingType);
        break;
    }
    default:
        break;
    }
    loadFrom >> pkParameters->uiModifiers;
    loadFrom >> pkParameters->kLocation;
    return true;
}

// Linux XP2 RVA 0x28228c0
GameCore::SharedParameters::InstanceRef Build::MakeParameters() const {
    return GameCore::SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_OPERATIONS("City_Operations_Build.cpp"),
        645, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x28219d0
GameCore::City::Operations::Build * Build::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_OPERATIONS("City_Operations_Build.cpp"),
        103, 51, 0) Build();
}

// Linux XP2 RVA 0x2821c80
GameCore::CityOperationTypes Build::GetOperationType() {
    const auto *pkHandler = Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u));
    return pkHandler ? pkHandler->GetType() : static_cast<GameCore::CityOperationTypes>(-1);
}

} // namespace GameCore::City::Operations
