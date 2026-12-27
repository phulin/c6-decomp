#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementCollection.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_MODECollection.hpp"
#include "GameCore/Definition/Improvement_MODEReference.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitReferenceCollection.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/FixedPointBufferVector.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d97f20
static const GameCore::Definition::Improvement * GetImprovementReference(GameCore::ImprovementTypes eImprovementType) {
    const GameCore::HashID improvementID(static_cast<unsigned int>(eImprovementType));
    if (improvementID.IsIndex()) {
        return GameCore::Definitions::GetImprovementDefinitions().At(improvementID.ID);
    }
    if (improvementID.IsValid()) {
        return GameCore::Definitions::GetImprovementDefinitions().Find(improvementID.ID);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d97180
bool BuildImprovement::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    Serialization::operator<<(saveTo, eImprovementType);
    return true;
}

// Linux XP2 RVA 0x2d971c0
bool BuildImprovement::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    Serialization::operator>>(loadFrom, eImprovementType);
    return true;
}

// Linux XP2 RVA 0x2d97200
bool BuildImprovement::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    if (const auto * improvement = kParameters.FindVariant(0xcbcb6fb5u)) {
        eImprovementType = GameCore::Types::GetIndex(
            static_cast<GameCore::ImprovementTypes>(improvement->GetValue().m_iValue));
    } else {
        eImprovementType = static_cast<GameCore::ImprovementTypes>(-1);
    }
    return true;
}

// Linux XP2 RVA 0x2d97240
bool BuildImprovement::ClassParameters::Write(Data::TypedVariantMap & kParameters) const {
    kParameters.SetVariant(0xcbcb6fb5u, static_cast<unsigned int>(eImprovementType));
    return true;
}

// Linux XP2 RVA 0x2d97260
AutoVariableString BuildImprovement::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("improvement type: %d (%s), uiModifiers: %u", static_cast<int>(eImprovementType),
        GameCore::Types::GetName(eImprovementType), uiModifiers);
    return result;
}


// Linux XP2 RVA 0x2d970e0
void BuildImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d97110
BuildImprovement * BuildImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        53, 51, 0) BuildImprovement();
}

// Linux XP2 RVA 0x2d97150
UnitOperationTypes BuildImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d972c0
BuildImprovement::BuildImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d98520
ImprovementTypes BuildImprovement::GetRequestImprovementType(const Request & kOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(kOperationRequest.pkParameters.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}

// Linux XP2 RVA 0x2d98540
void BuildImprovement::SetAsRequestImprovementType(Request * pkOperationRequest, ImprovementTypes improvement) const {
    if (!pkOperationRequest) return;
    if (!pkOperationRequest->pkParameters) pkOperationRequest->pkParameters = MakeParameters();
    EditParameters(pkOperationRequest->pkParameters.get())->eImprovementType = improvement;
}

// Linux XP2 RVA 0x2d985d0
bool BuildImprovement::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovement *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetAsRequestImprovementType(pkRequest, improvement);
    return true;
}

// Linux XP2 RVA 0x2d98690
SharedParameters::InstanceRef BuildImprovement::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        686, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d98940
BuildImprovement::ClassParameters * BuildImprovement::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d98950
const BuildImprovement::ClassParameters * BuildImprovement::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d972f0
bool BuildImprovement::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (!pkUnit->CanMove()) return false;

    bool bCanWorkFallout = true;
    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex())) {
        bCanWorkFallout = GameCore::Rules::Players::Get().IsAllowedToWorkFallout(
            pkPlot->GetOwner(), pkPlot->GetIndex());
    }
    if (!bCanWorkFallout) return false;
    if (bIsExclusionTest) return true;

    GameCore::ImprovementTypes eImprovement = kRequest.pkParameters
        ? static_cast<const ClassParameters *>(kRequest.pkParameters.get())->eImprovementType
        : static_cast<GameCore::ImprovementTypes>(-1);
    const GameCore::Definition::ImprovementReference pkImprovement =
        eImprovement != static_cast<GameCore::ImprovementTypes>(-1) ? GetImprovementReference(eImprovement) : nullptr;
    if (pkImprovement) {
        if (pkResults) {
            const GameCore::Map::Improvement::Yields & mapYields = GameCore::Context::Globals::GetMap()->GetImprovementYields();
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & yieldDefinitions =
                GameCore::Definitions::GetYieldDefinitions();
            for (const auto & yieldDefinition : yieldDefinitions) {
                GameCore::YieldTypes eLoopYield = static_cast<GameCore::YieldTypes>(yieldDefinition->GetCollectionIndex());
                Map::Improvement::Yields::YieldContributionsList contributions;
                int iYieldAmount = mapYields.GetYieldFrom(eImprovement, eLoopYield, pkPlot, &contributions);
                if (iYieldAmount > 0) {
                    auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELDS");
                    szString << iYieldAmount;
                    szString << yieldDefinition->GetIconString();
                    szString << yieldDefinition->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                }
            }

            const GameCore::YieldTypes eYieldFromAppeal = pkImprovement->GetYieldFromAppealReference()
                ? static_cast<GameCore::YieldTypes>(pkImprovement->GetYieldFromAppealReference()->GetCollectionIndex())
                : static_cast<GameCore::YieldTypes>(-1);
            if (eYieldFromAppeal != static_cast<GameCore::YieldTypes>(-1)) {
                const int iAppeal = pkPlot->GetAppeal();
                int iYieldFromAppeal = (GameCore::FixedPoint(iAppeal) *
                    GameCore::FixedPoint(pkImprovement->GetYieldFromAppealPercent()) /
                    GameCore::FixedPoint(100)).AsInt();
                if (iYieldFromAppeal > 0) {
                    const GameCore::Definition::Yield * const pkYieldDefinition =
                        GameCore::Definitions::GetYieldDefinitions().At(static_cast<unsigned int>(eYieldFromAppeal));
                    if (pkYieldDefinition) {
                        auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELD_FROM_APPEAL");
                        szString << iYieldFromAppeal;
                        szString << pkYieldDefinition->GetIconString();
                        szString << pkYieldDefinition->GetName();
                        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                    }
                }
            }

            int iHousing = pkImprovement->GetHousing();
            if (iHousing > 0) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_HOUSING");
                if (pkImprovement->GetTilesRequired() > 0) {
                    szString << (static_cast<float>(iHousing) / static_cast<float>(pkImprovement->GetTilesRequired()));
                } else {
                    szString << iHousing;
                }
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            int iDefenseModifier = pkImprovement->GetDefenseModifier();
            if (iDefenseModifier > 0) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_DEFENSE");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            if (pkImprovement->GetGrantFortification()) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_FORTIFICATION");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            if (pkImprovement->GetAirSlots() > 0) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_AIR_BASE");
                szString << pkImprovement->GetAirSlots();
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            const GameCore::Definition::Improvement_MODECollection & improvementModeCollection =
                GameCore::Definitions::GetImprovement_MODEDefinitions();
            const GameCore::Definition::Improvement_MODEReference & improvementModeDef =
                improvementModeCollection.Find(pkImprovement->GetTypeHash());
            if (improvementModeDef) {
                if (improvementModeDef->IsIndustry()) {
                    const GameCore::ResourceTypes plotResource = pkPlot->GetResourceType();
                    const GameCore::Definition::Resource * const plotResourceDef =
                        GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(plotResource));
                    if (plotResourceDef) {
                        const GameCore::Definition::ResourceIndustry * const kResourceIndustry =
                            GameCore::Definitions::GetResourceIndustryDefinitions().Find(plotResourceDef->GetTypeHash());
                        if (kResourceIndustry) {
                            auto szString = Localization::Lookup(kResourceIndustry->GetResourceEffectTExt());
                            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                        }
                    }
                }
                if (improvementModeDef->IsCorporation()) {
                    const GameCore::ResourceTypes plotResource = pkPlot->GetResourceType();
                    const GameCore::Definition::Resource * const plotResourceDef =
                        GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(plotResource));
                    if (plotResourceDef) {
                        const GameCore::Definition::ResourceCorporation * const kResourceCorporation =
                            GameCore::Definitions::GetResourceCorporationDefinitions().Find(plotResourceDef->GetTypeHash());
                        if (kResourceCorporation) {
                            auto szString = Localization::Lookup(kResourceCorporation->GetResourceEffectTExt());
                            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                        }
                    }
                }
            }
        }

        const GameCore::Definition::Technology * const preReqTech = pkImprovement->GetPrereqTechReference();
        if (preReqTech) {
            GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
            if (!kPlayer.GetTechs().HasTech(eTech)) {
                if (pkResults) {
                    auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_TECH");
                    szString << GameCore::Definitions::GetTechnologyDefinitions().At(
                        static_cast<unsigned int>(eTech))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        const GameCore::Definition::Civic * const preReqCivic = pkImprovement->GetPrereqCivicReference();
        if (preReqCivic) {
            GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
            if (!kPlayer.GetCulture().HasCivic(eCivic)) {
                if (pkResults) {
                    auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_CIVIC");
                    szString << GameCore::Definitions::GetCivicDefinitions().At(
                        static_cast<unsigned int>(eCivic))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        if (pkUnit->IsGreatPerson()) {
            if (pkUnit->GetGreatPerson().HasUsedActionCharges()) {
                if (pkResults) {
                    auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_NO_GREAT_PERSON_ACTIVATION");
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
            if (pkResults) {
                auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_GREAT_PERSON_WILL_RETIRE");
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
        }

        const GameCore::Definition::Improvement_MODE * const pkImprovementMode =
            GameCore::Definitions::GetImprovement_MODEDefinitions().Find(pkImprovement->GetTypeHash());
        if (pkImprovementMode) {
            const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
            if (GameCore::Game::Economic::Manager::Edit().IsAllowedToUse(ePlayer)) {
                if (pkImprovementMode->IsIndustry()) {
                    if (!GameCore::Game::Economic::Manager::Edit().CanCreateIndustryAt(
                        ePlayer, eImprovement, pkPlot, pkResults)) return false;
                } else if (pkImprovementMode->IsCorporation() && !GameCore::Game::Economic::Manager::Edit().CanFoundCorporationAt(
                    ePlayer, eImprovement, pkPlot, pkResults)) {
                    GameCore::ImprovementTypes ePlotImprovement = pkPlot->GetImprovementType();
                    bool bPlotHasIndustry = false;
                    if (ePlotImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
                        const GameCore::Definition::Improvement * const plotImprovementInfo =
                            GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(ePlotImprovement));
                        (void)plotImprovementInfo;
                        const GameCore::Definition::Improvement_MODE * const plotImprovementMODE =
                            GameCore::Definitions::GetImprovement_MODEDefinitions().Find(pkImprovement->GetTypeHash());
                        if (plotImprovementMODE && plotImprovementMODE->IsIndustry()) {
                            bPlotHasIndustry = true;
                        }
                    }
                    if (pkResults && !bPlotHasIndustry) {
                        auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_NEED_INDUSTRY_TILE");
                        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                    }
                    return false;
                }
            }
        }

        const GameCore::Map::Improvement::Builder & kBuilder =
            GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
        const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
            pkImprovement->GetValidBuildUnits();
        bool bUnitCanBuild = false;
        for (const auto & pValidUnit : kValidBuildUnits) {
            if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                pkUnit->GetDefinition()->GetTypeHash()) {
                bUnitCanBuild = true;
            }
        }
        const GameCore::ImprovementTypes eImprovement = static_cast<GameCore::ImprovementTypes>(
            pkImprovement->GetCollectionIndex());
        if (!bUnitCanBuild || !kBuilder.CanHaveImprovement(pkPlot, eImprovement, pkUnit->GetOwner(), false)) {
            return false;
        }
        return true;
    } else if (pkResults) {
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        const Map::Plot::Instance * pkWhere = pkPlot;
        if (!pkWhere) pkWhere = pkUnit->GetPlot();
        eastl::fixed_vector<int, 64, true, eastl::allocator> aCanBuildList;
        if (pkWhere) {
            const GameCore::Definition::ImprovementCollection & kImprovementDefinitions =
                GameCore::Definitions::GetImprovementDefinitions();
            for (auto itr = kImprovementDefinitions.begin(); itr != kImprovementDefinitions.end(); ++itr) {
                const GameCore::Definition::Technology * const preReqTech = (*itr)->GetPrereqTechReference();
                if (preReqTech) {
                    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
                    const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
                    if (!kPlayer.GetTechs().HasTech(eTech)) continue;
                }
                const GameCore::Definition::Civic * const preReqCivic = (*itr)->GetPrereqCivicReference();
                if (preReqCivic) {
                    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
                    const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
                    if (!kPlayer.GetCulture().HasCivic(eCivic)) continue;
                }

                const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
                    (*itr)->GetValidBuildUnits();
                bool bUnitCanBuild = false;
                for (const auto & pValidUnit : kValidBuildUnits) {
                    if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                        pkUnit->GetDefinition()->GetTypeHash()) {
                        bUnitCanBuild = true;
                    }
                }
                const GameCore::ImprovementTypes eImprovement = static_cast<GameCore::ImprovementTypes>(
                    (*itr)->GetCollectionIndex());
                if (bUnitCanBuild && Map::Improvement::Builder::CanBuildImprovement(
                    eImprovement, ePlayer, pkUnit->GetType(), false)) {
                    aCanBuildList.base_type::push_back(static_cast<int>(eImprovement));
                }
            }
        }

        GameCore::ImprovementTypes eBestValidImprovement = GetBestValidImprovement(pkPlot, pkUnit, ePlayer);
        pkResults->SetVariant(0x85339de1u, &aCanBuildList.front(), static_cast<unsigned int>(aCanBuildList.size()));
        pkResults->SetVariant(0xab9bf27cu, static_cast<unsigned int>(eBestValidImprovement));
        return aCanBuildList.size() != 0;
    }
    return false;
}

// Linux XP2 RVA 0x2d97f80
GameCore::ImprovementTypes BuildImprovement::GetBestValidImprovement(const Map::Plot::Instance * pkPlot,
    const Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer) {
    if (pkPlot && pkPlot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) {
        if (pkPlot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1)) {
            const GameCore::City::Instance * const & city = GameCore::City::CManager::GetCity(
                pkPlot->GetCityAttributes().GetOwningCity());
            if (!city) return static_cast<GameCore::ImprovementTypes>(-1);
            if (city->HasCityBuildAI()) {
                const GameCore::AI::CityBuild & cityAi = city->GetCityBuildAI();
                const GameCore::ImprovementTypes bestImprovement =
                    cityAi.GetBestImprovementFor(pkPlot->GetLocation(), pkUnit, true);
                if (bestImprovement != static_cast<GameCore::ImprovementTypes>(-1)) return bestImprovement;
            }

            const GameCore::Map::Improvement::Builder & kBuilder =
                GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
            const int iImprovementCount = static_cast<int>(
                GameCore::Definitions::GetImprovementDefinitions().GetCount());
            for (int iI = 0; iI < iImprovementCount; ++iI) {
                const GameCore::Definition::ImprovementReference pkImprovement =
                    GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(iI));
                if (pkImprovement->IsBuildable() && kBuilder.CanHaveImprovement(pkPlot,
                    static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex()), ePlayer, false)) {
                    return static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex());
                }
            }
        }
    }
    return static_cast<GameCore::ImprovementTypes>(-1);
}

// Linux XP2 RVA 0x2d980d0
void BuildImprovement::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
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
        GameCore::Map::Improvement::Builder & kBuilder = GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
        kBuilder.SetImprovementType(GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), eImprovement,
            pkUnit->GetOwner(), static_cast<GameCore::DirectionTypes>(-1), false);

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

} // namespace GameCore::Unit::Operations
