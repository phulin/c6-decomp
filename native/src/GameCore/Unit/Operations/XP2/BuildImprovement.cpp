#include "GameCore/Definition/ImprovementDefense.inl"
#include "GameCore/Unit/Operations/XP2/BuildImprovement.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"

namespace GameCore::Unit::Operations::XP2 {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2dc3150
static const GameCore::Definition::Improvement * GetImprovementReference(GameCore::ImprovementTypes improvement) {
    const GameCore::HashID key{static_cast<uint>(improvement)};
    if (key.IsIndex()) return GameCore::Definitions::GetImprovementDefinitions().At(key.ID);
    if (!key.IsValid()) return nullptr;
    return GameCore::Definitions::GetImprovementDefinitions().Find(key.ID);
}

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc2020
void BuildImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc2050
BuildImprovement * BuildImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovement.cpp",
        56, 51, 0) BuildImprovement();
}

// Linux XP2 RVA 0x2dc2090
UnitOperationTypes BuildImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc2200
BuildImprovement::BuildImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc3740
ImprovementTypes BuildImprovement::GetRequestImprovementType(const Request & kOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(kOperationRequest.pkParameters.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}

// Linux XP2 RVA 0x2dc3760
void BuildImprovement::SetAsRequestImprovementType(Request * pkOperationRequest, ImprovementTypes improvement) const {
    if (!pkOperationRequest) return;
    if (!pkOperationRequest->pkParameters) pkOperationRequest->pkParameters = MakeParameters();
    EditParameters(pkOperationRequest->pkParameters.get())->eImprovementType = improvement;
}

// Linux XP2 RVA 0x2dc37f0
bool BuildImprovement::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovement *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetAsRequestImprovementType(pkRequest, improvement);
    return true;
}

// Linux XP2 RVA 0x2dc38b0
SharedParameters::InstanceRef BuildImprovement::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovement.cpp",
        754, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dc3a30
BuildImprovement::ClassParameters * BuildImprovement::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dc3a40
const BuildImprovement::ClassParameters * BuildImprovement::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dc20c0
bool BuildImprovement::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eImprovementType;
    return true;
}

// Linux XP2 RVA 0x2dc2100
bool BuildImprovement::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eImprovementType;
    return true;
}

// Linux XP2 RVA 0x2dc2140
bool BuildImprovement::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    if (const auto * improvement = kParameters.FindVariant(0xcbcb6fb5u))
        eImprovementType = GameCore::Types::GetIndex(
            static_cast<GameCore::ImprovementTypes>(improvement->GetValue().m_iValue));
    else
        eImprovementType = GameCore::ImprovementTypes{-1};
    return true;
}

// Linux XP2 RVA 0x2dc2180
bool BuildImprovement::ClassParameters::Write(Data::TypedVariantMap & kParameters) const {
    kParameters.SetVariant(0xcbcb6fb5u, static_cast<unsigned>(eImprovementType));
    return true;
}

// Linux XP2 RVA 0x2dc21a0
AutoVariableString BuildImprovement::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("improvement type: %d (%s), uiModifiers: %u", static_cast<int>(eImprovementType),
        GameCore::Types::GetName(eImprovementType), uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2dc31b0
ImprovementTypes BuildImprovement::GetBestValidImprovement(const GameCore::Map::Plot::Instance * pkPlot,
    const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer) {
    if (pkPlot->GetImprovementType() != ImprovementTypes{-1}) return ImprovementTypes{-1};
    if (pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes{-1})
        return ImprovementTypes{-1};

    const auto * const & city = GameCore::City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    if (!city) return ImprovementTypes{-1};
    if (city->HasCityBuildAI()) {
        const auto & cityAi = city->GetCityBuildAI();
        const auto location = pkPlot->GetLocation();
        const auto bestImprovement = cityAi.GetBestImprovementFor(location, pkUnit, true);
        if (bestImprovement != ImprovementTypes{-1}) return bestImprovement;
    }

    const auto & builder = GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
    const int improvementCount = GameCore::Definitions::GetImprovementDefinitions().GetCount();
    if (improvementCount <= 0) return ImprovementTypes{-1};
    for (int i = 0; i < improvementCount; ++i) {
        const auto * improvement = GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<unsigned>(i));
        if (improvement->IsBuildable() &&
            builder.CanHaveImprovement(pkPlot,
                static_cast<ImprovementTypes>(improvement->GetCollectionIndex()), ePlayer, false))
            return static_cast<ImprovementTypes>(improvement->GetCollectionIndex());
    }
    return ImprovementTypes{-1};
}

// Linux XP2 RVA 0x2dc2230
bool BuildImprovement::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0 || !pkUnit->CanMove()) return false;

    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(
            pkPlot->GetOwner(), pkPlot->GetIndex()))
        return false;

    const auto * parameters = static_cast<const ClassParameters *>(kRequest.pkParameters.get());
    const auto improvementType = parameters ? parameters->eImprovementType : ImprovementTypes{-1};
    const auto * improvement = improvementType == ImprovementTypes{-1}
        ? nullptr : GetImprovementReference(improvementType);
    const auto * improvementXP2 = improvement
        ? GameCore::Definitions::GetImprovement_XP2Definitions().Find(improvement->GetTypeHash())
        : nullptr;
    const bool canBuildOnThisPlot = !improvementXP2 || !improvementXP2->IsBuildOnAdjacentPlot();
    if (improvement && !canBuildOnThisPlot) return false;
    if (bIsExclusionTest) return improvement != nullptr;

    const GameCore::Game::Climate::Manager & kClimateManager = GameCore::Game::Climate::Manager::Get();
    GameCore::RandomEventTypes eEvent =
        kClimateManager.GetDroughtModel().GetActiveDroughtTypeAtPlot(pkPlot->GetIndex());
    if (eEvent != GameCore::RandomEventTypes{-1} &&
        kClimateManager.GetDroughtModel().IsDroughtRelatedImprovement(eEvent, improvementType)) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATION_IMPROVEMENT_BLOCKED_BY_DROUGHT");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }

    if (!improvement) {
        if (!pkResults) return false;
        const auto owner = pkUnit->GetOwner();
        const auto * where = pkPlot ? pkPlot : pkUnit->GetPlot();
        eastl::fixed_vector<int, 64, true, eastl::allocator> canBuildList;
        if (where) {
            const auto & definitions = GameCore::Definitions::GetImprovementDefinitions();
            for (auto itr = definitions.begin(); itr != definitions.end(); ++itr) {
                const auto * candidate = *itr;
                const auto * tech = candidate->GetPrereqTechReference();
                if (tech && !GameCore::Player::Manager::GetInstance().GetPlayer(owner).GetTechs().HasTech(
                    static_cast<GameCore::TechTypes>(tech->GetCollectionIndex()))) continue;
                const auto * civic = candidate->GetPrereqCivicReference();
                if (civic && !GameCore::Player::Manager::GetInstance().GetPlayer(owner).GetCulture().HasCivic(
                    static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex()))) continue;

                bool unitCanBuild = false;
                const auto & validBuildUnits = candidate->GetValidBuildUnits();
                for (const auto * validBuildUnit : validBuildUnits) {
                    if (validBuildUnit->GetUnitReference()->GetUnitTypeHash() ==
                        pkUnit->GetDefinition()->GetTypeHash()) {
                        unitCanBuild = true;
                    }
                }
                const auto * candidateXP2 = GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                    candidate->GetImprovementTypeHash());
                if (candidateXP2 && candidateXP2->IsBuildOnAdjacentPlot()) continue;
                const auto candidateType = candidate->GetCollectionIndex();
                if (unitCanBuild && GameCore::Map::Improvement::Builder::CanBuildImprovement(
                    static_cast<ImprovementTypes>(candidateType), owner, pkUnit->GetType(), false))
                    canBuildList.base_type::push_back(static_cast<int>(candidateType));
            }
        }
        const auto best = GetBestValidImprovement(pkPlot, pkUnit, owner);
        pkResults->SetVariant(0x85339de1u, &canBuildList.front(), canBuildList.size());
        pkResults->SetVariant(0xab9bf27cu, static_cast<int>(best));
        return canBuildList.size() != 0;
    }

    if (pkResults) {
        const auto & yieldDefinitions = GameCore::Definitions::GetYieldDefinitions();
        for (auto * const & yieldDefinition : yieldDefinitions) {
            GameCore::Map::Improvement::Yields::YieldContributionsList contributions;
            const auto yieldType = static_cast<GameCore::YieldTypes>(yieldDefinition->GetCollectionIndex());
            const int yieldAmount = GameCore::Context::Globals::GetMap()->GetImprovementYields().GetYieldFrom(
                improvementType, yieldType, pkPlot, &contributions);
            if (yieldAmount > 0) {
                auto text = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELDS");
                text << yieldAmount;
                text << yieldDefinition->GetIconString();
                text << yieldDefinition->GetName();
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }
        }

        const auto & playerResources = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetResources();
        const auto resourceType = pkPlot->GetResourceType();
        const auto visibleResource = playerResources.GetVisibleResource(resourceType);
        if (visibleResource != GameCore::ResourceTypes{-1}) {
            const auto * resource = GameCore::Definitions::GetResourceDefinitions().At(
                static_cast<unsigned>(visibleResource));
            if (resource) {
                const auto * prereqTech = resource->GetPrereqTechReference();
                const bool hasTech = !prereqTech || GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner())
                    .GetTechs().HasTech(static_cast<GameCore::TechTypes>(prereqTech->GetCollectionIndex()));
                const auto * consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
                    resource->GetTypeHash());
                if (hasTech && consumption && GameCore::Context::Globals::GetMap()->GetImprovementBuilder()
                    .CanHaveImprovement(pkPlot, improvementType, pkUnit->GetOwner(), false)) {
                    const int extractionRate = consumption->GetImprovedExtractionRate();
                    if (extractionRate > 0) {
                        auto text = Localization::Lookup("LOC_RESOURCE_ACCUMULATION_BUILD_IMPROVEMENT");
                        text << extractionRate;
                        String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> icon("[ICON_");
                        icon.Append(resource->GetTypeName());
                        icon.AppendLiteral("]");
                        text << icon.c_str();
                        text << resource->GetName();
                        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
                    }
                }
            }
        }

        if (improvement->GetYieldFromAppealReference()) {
            const auto yieldType = static_cast<GameCore::YieldTypes>(
                improvement->GetYieldFromAppealReference()->GetCollectionIndex());
            if (yieldType != GameCore::YieldTypes{-1}) {
                const FixedPointT<8> appeal{pkPlot->GetAppeal()};
                const FixedPointT<8> percent{improvement->GetYieldFromAppealPercent()};
                const FixedPointT<8> hundred{100};
                const int yieldAmount = (appeal * percent / hundred).AsInt();
                if (yieldAmount > 0) {
                    const auto * yield = GameCore::Definitions::GetYieldDefinitions().At(
                        static_cast<unsigned>(yieldType));
                    if (yield) {
                        auto text = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELD_FROM_APPEAL");
                        text << yieldAmount;
                        text << yield->GetIconString();
                        text << yield->GetName();
                        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
                    }
                }
            }
        }

        const int housing = improvement->GetHousing();
        if (housing > 0) {
            auto text = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_HOUSING");
            if (improvement->GetTilesRequired() > 0)
                text << (static_cast<float>(housing) / static_cast<float>(improvement->GetTilesRequired()));
            else text << housing;
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }
        const int defenseModifier = improvement->GetDefenseModifier();
        if (defenseModifier > 0) {
            auto text = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_DEFENSE");
            text << defenseModifier;
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }
        const int fortification = improvement->GetGrantFortification();
        if (fortification != 0) {
            auto text = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_FORTIFICATION");
            text << defenseModifier;
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }
        if (improvement->GetAirSlots() > 0) {
            auto text = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_AIR_BASE");
            text << improvement->GetAirSlots();
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }

        const auto * mode = GameCore::Definitions::GetImprovement_MODEDefinitions().Find(
            improvement->GetTypeHash());
        if (mode && mode->IsIndustry()) {
            const auto * resource = GameCore::Definitions::GetResourceDefinitions().At(
                static_cast<unsigned>(pkPlot->GetResourceType()));
            const auto * industry = resource
                ? GameCore::Definitions::GetResourceIndustryDefinitions().Find(resource->GetTypeHash())
                : nullptr;
            if (industry) {
                auto text = Localization::Lookup(industry->GetResourceEffectTExt());
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }
        }
        if (mode && mode->IsCorporation()) {
            const auto * resource = GameCore::Definitions::GetResourceDefinitions().At(
                static_cast<unsigned>(pkPlot->GetResourceType()));
            const auto * corporation = resource
                ? GameCore::Definitions::GetResourceCorporationDefinitions().Find(resource->GetTypeHash())
                : nullptr;
            if (corporation) {
                auto text = Localization::Lookup(corporation->GetResourceEffectTExt());
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }
        }
    }

    if (const auto * prereqTech = improvement->GetPrereqTechReference()) {
        const auto tech = static_cast<GameCore::TechTypes>(prereqTech->GetCollectionIndex());
        if (!GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetTechs().HasTech(tech)) {
            if (pkResults) {
                auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_TECH");
                text << GameCore::Definitions::GetTechnologyDefinitions().At(
                    static_cast<unsigned>(tech))->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }
    }
    if (const auto * prereqCivic = improvement->GetPrereqCivicReference()) {
        const auto civic = static_cast<GameCore::CivicTypes>(prereqCivic->GetCollectionIndex());
        if (!GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetCulture().HasCivic(civic)) {
            if (pkResults) {
                auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_CIVIC");
                text << GameCore::Definitions::GetCivicDefinitions().At(
                    static_cast<unsigned>(civic))->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }
    }
    if (pkUnit->IsGreatPerson()) {
        if (pkUnit->GetGreatPerson().HasUsedActionCharges()) {
            if (pkResults) {
                auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_NO_GREAT_PERSON_ACTIVATION");
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }
        if (pkResults) {
            auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_GREAT_PERSON_WILL_RETIRE");
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }
    }

    const auto * mode = GameCore::Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (mode && GameCore::Game::Economic::Manager::Edit().IsAllowedToUse(pkUnit->GetOwner())) {
        if (mode->IsIndustry() && !GameCore::Game::Economic::Manager::Edit().CanCreateIndustryAt(
            pkUnit->GetOwner(), improvementType, pkPlot, pkResults)) return false;
        if (mode->IsCorporation() && !GameCore::Game::Economic::Manager::Edit().CanFoundCorporationAt(
            pkUnit->GetOwner(), improvementType, pkPlot, pkResults)) {
            bool isIndustry = false;
            const auto currentType = pkPlot->GetImprovementType();
            if (currentType != ImprovementTypes{-1}) {
                const auto * const plotImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<unsigned>(currentType));
                (void)plotImprovementInfo;
                const auto * currentMode = GameCore::Definitions::GetImprovement_MODEDefinitions().Find(
                    improvement->GetTypeHash());
                isIndustry = currentMode && currentMode->IsIndustry();
            }
            if (!isIndustry) {
                if (pkResults) {
                    auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_NEED_INDUSTRY_TILE");
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return false;
            }
        }
    }

    const GameCore::Map::Improvement::Builder & kBuilder =
        GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
    const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
        improvement->GetValidBuildUnits();
    bool unitCanBuild = false;
    for (const auto * validBuildUnit : kValidBuildUnits) {
        if (validBuildUnit->GetUnitReference()->GetUnitTypeHash() == pkUnit->GetDefinition()->GetTypeHash())
            unitCanBuild = true;
    }
    const auto eImprovement = static_cast<ImprovementTypes>(improvement->GetCollectionIndex());
    return unitCanBuild && kBuilder.CanHaveImprovement(pkPlot, eImprovement, pkUnit->GetOwner(), false);
}

// Linux XP2 RVA 0x2dc32f0
void BuildImprovement::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node & kNode,
    GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xb6b48d9cu),
            pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * parameters = static_cast<const ClassParameters *>(kNode.pkParameters.get());
    const GameCore::Definition::ImprovementReference pkImprovement =
        GetImprovementReference(parameters->eImprovementType);
    if (pkImprovement) {
        GameCore::ImprovementTypes eImprovement =
            static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex());
        GameCore::Map::Improvement::Builder & kBuilder =
            GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
        kBuilder.SetImprovementType(GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()),
            eImprovement, pkUnit->GetOwner(),
            GameCore::DirectionTypes{-1}, false);

        bool bCaptureOwned;
        if (kPlayer.GetCulture().IsCultureBombTrigger(eImprovement, &bCaptureOwned)) {
            GameCore::Rules::Economic::Get().DoCultureBombAt(pkUnit->GetLocation(), bCaptureOwned);
        }

        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(), static_cast<int>(eImprovement));

        const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        if (bVisible) {
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x981a9186u, 0xe74dc69du),
                pkUnit->GetComponentID());
        }

        const GameCore::Player::Resources & kPlayerResources = kPlayer.GetResources();
        GameCore::ResourceTypes eResource = pkUnit->GetPlot()->GetResourceType();
        kPlayerResources.GetVisibleResource(eResource);
        if (pkImprovement->GetGrantFortification() > 0) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::PlotCoord & kLocation = pkUnit->GetLocation();
            const GameCore::Map::ComponentIDFixedVector & kPlotUnits = pkMap->GetUnits().GetUnits(kLocation, 0u);
            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kPlotUnits.begin();
                itr != kPlotUnits.end(); ++itr) {
                GameCore::Unit::Instance * pkOtherUnit = GameCore::Unit::CManager::EditUnit(*itr);
                pkOtherUnit->SetFortifyTurns(pkImprovement->GetGrantFortification());
                GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xf90fc0ebu),
                    pkOtherUnit->GetComponentID());
            }
        }

        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::PlotCoord & kLocation = pkUnit->GetLocation();
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kLocation);
        if (pkPlot) {
            GameCore::City::Instance * pCity = GameCore::City::CManager::EditCity(
                pkPlot->GetCityAttributes().GetOwningCity());
            if (pCity) {
                pCity->EditCitizens().ReallocateCitizens();
                GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xe808a01eu),
                    pCity->GetComponentID());
            }
        }

        const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
            pkImprovement->GetValidBuildUnits();
        bool bUnitCanBuildFree = false;
        for (const auto & pValidUnit : kValidBuildUnits) {
            if (pValidUnit->GetUnitReference()->GetUnitTypeHash() == pkUnit->GetDefinition()->GetTypeHash()) {
                bUnitCanBuildFree = !pValidUnit->IsConsumesCharge();
                break;
            }
        }
        if (!bUnitCanBuildFree) pkUnit->ChangeBuildCharges(-1);

        if (pkUnit->GetBuildCharges() > 0) {
            pkUnit->FinishMoves();
        } else if (pkUnit->IsEmbarked() || !pkUnit->IsCombat()) {
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xc1300ee7u),
                pkUnit->GetComponentID(), 0);
            kPlayer.EditUnits().DelayedDestroy(pkUnit);
        } else {
            pkUnit->FinishMoves();
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

} // namespace GameCore::Unit::Operations::XP2
