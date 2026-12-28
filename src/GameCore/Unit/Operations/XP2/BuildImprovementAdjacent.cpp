#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Improvement_XP2.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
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
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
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
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.cpp.h"

namespace GameCore {
inline bool operator==(int iValue, ImprovementTypes eValue) {
    return iValue == static_cast<int>(eValue);
}
} // namespace GameCore

namespace GameCore::Unit::Operations::XP2 {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2dc4690
static const GameCore::Definition::Improvement * GetImprovementReference(
    GameCore::ImprovementTypes improvement) {
    const GameCore::HashID key{static_cast<uint>(improvement)};
    if (key.IsIndex())
        return GameCore::Definitions::GetImprovementDefinitions().At(key.ID);
    if (!key.IsValid()) return nullptr;
    return GameCore::Definitions::GetImprovementDefinitions().Find(key.ID);
}

// Linux XP2 RVA 0x2dc3ab0
void BuildImprovementAdjacent::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc3ae0
BuildImprovementAdjacent * BuildImprovementAdjacent::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.cpp",
        49, 51, 0) BuildImprovementAdjacent();
}

// Linux XP2 RVA 0x2dc3b20
UnitOperationTypes BuildImprovementAdjacent::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc3cc0
BuildImprovementAdjacent::BuildImprovementAdjacent() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc3b50
bool BuildImprovementAdjacent::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eImprovementType;
    saveTo << kLocation0;
    return true;
}

// Linux XP2 RVA 0x2dc3ba0
bool BuildImprovementAdjacent::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> uiModifiers;
    loadFrom >> eImprovementType;
    loadFrom >> kLocation0;
    return true;
}

// Linux XP2 RVA 0x2dc3bf0
bool BuildImprovementAdjacent::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    const Data::TypedVariant * pkVariant = kParameters.FindVariant(0xcbcb6fb5u);
    if (pkVariant) {
        eImprovementType = GameCore::Types::GetIndex(
            static_cast<GameCore::ImprovementTypes>(pkVariant->GetValue().m_iValue));
    } else {
        eImprovementType = static_cast<GameCore::ImprovementTypes>(-1);
    }
    SharedParameters::SingleLocation::Read(kParameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    return true;
}

// Linux XP2 RVA 0x2dc3cf0
bool BuildImprovementAdjacent::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (!pkUnit->CanMove()) return false;

    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(pkPlot->GetOwner(), pkPlot->GetIndex()))
        return false;

    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return false;

    const auto * const parameters =
        static_cast<const ClassParameters *>(kRequest.pkParameters.get());
    GameCore::ImprovementTypes eImprovement =
        parameters ? parameters->eImprovementType : static_cast<GameCore::ImprovementTypes>(-1);
    const GameCore::Definition::ImprovementReference pkSpecifiedImprovement =
        eImprovement == static_cast<GameCore::ImprovementTypes>(-1)
            ? nullptr : GetImprovementReference(eImprovement);
    GameCore::PlotCoord kSpecifiedLocation =
        kRequest.pkParameters ? static_cast<const ClassParameters *>(kRequest.pkParameters.get())->AsLocation()
                              : GameCore::PlotCoord();

    if (pkSpecifiedImprovement && bIsExclusionTest) {
        const auto * const pkSpecifiedImprovementXP2 =
            GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                pkSpecifiedImprovement->GetImprovementTypeHash());
        if (!pkSpecifiedImprovementXP2) return false;
        return pkSpecifiedImprovementXP2->IsBuildOnAdjacentPlot();
    }

    if (pkSpecifiedImprovement && kSpecifiedLocation.IsValid()) {
        const GameCore::Map::Plot::Instance * const pkImprovementPlot =
            pkMap->GetPlot(kSpecifiedLocation);
        if (!pkImprovementPlot) return false;

        if (pkResults) {
            const GameCore::Definition::Improvement_YieldChangeReferenceCollection &
                kImprovementYieldChanges = pkSpecifiedImprovement->GetYieldChanges();
            for (const auto * const & improvementYield : kImprovementYieldChanges) {
                GameCore::YieldTypes eLoopYield =
                    static_cast<GameCore::YieldTypes>(improvementYield->GetYieldReference()->GetCollectionIndex());
                int iYieldAmount = GameCore::Context::Globals::GetMap()
                    ->GetImprovementYields().GetYieldFrom(eImprovement, eLoopYield, pkImprovementPlot,
                        nullptr);
                if (iYieldAmount > 0) {
                    Localization::String szString =
                        Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELDS");
                    szString << iYieldAmount;
                    szString << GameCore::Definitions::GetYieldDefinitions().At(
                        static_cast<unsigned>(eLoopYield))->GetIconString();
                    szString << GameCore::Definitions::GetYieldDefinitions().At(
                        static_cast<unsigned>(eLoopYield))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                }
            }

            if (pkSpecifiedImprovement->GetYieldFromAppealReference()) {
                const GameCore::Definition::Yield * const appealYield =
                    pkSpecifiedImprovement->GetYieldFromAppealReference();
                GameCore::YieldTypes eYieldFromAppeal =
                    static_cast<GameCore::YieldTypes>(appealYield->GetCollectionIndex());
                if (eYieldFromAppeal != static_cast<GameCore::YieldTypes>(-1)) {
                    const int iAppeal = pkImprovementPlot->GetAppeal();
                    int iYieldFromAppeal = (GameCore::FixedPoint(iAppeal) *
                        GameCore::FixedPoint(pkSpecifiedImprovement->GetYieldFromAppealPercent()) /
                        GameCore::FixedPoint(100)).AsInt();
                    if (iYieldFromAppeal > 0) {
                        const GameCore::Definition::Yield * const pkYieldDefinition =
                            GameCore::Definitions::GetYieldDefinitions().At(
                                static_cast<unsigned>(eYieldFromAppeal));
                        if (pkYieldDefinition) {
                            Localization::String szString = Localization::Lookup(
                                "LOC_OPERATION_BUILD_IMPROVEMENT_YIELD_FROM_APPEAL");
                            szString << iYieldFromAppeal;
                            szString << pkYieldDefinition->GetIconString();
                            szString << pkYieldDefinition->GetName();
                            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                        }
                    }
                }
            }

            int iHousing = pkSpecifiedImprovement->GetHousing();
            if (iHousing > 0) {
                Localization::String szString =
                    Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_HOUSING");
                if (pkSpecifiedImprovement->GetTilesRequired() > 0) {
                    szString << (static_cast<float>(iHousing) /
                        static_cast<float>(pkSpecifiedImprovement->GetTilesRequired()));
                } else {
                    szString << iHousing;
                }
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            int iDefenseModifier = pkSpecifiedImprovement->GetDefenseModifier();
            if (iDefenseModifier > 0) {
                Localization::String szString =
                    Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_DEFENSE");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
            if (pkSpecifiedImprovement->GetGrantFortification() != 0) {
                Localization::String szString = Localization::Lookup(
                    "LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_FORTIFICATION");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
            if (pkSpecifiedImprovement->GetAirSlots() > 0) {
                Localization::String szString =
                    Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_AIR_BASE");
                szString << pkSpecifiedImprovement->GetAirSlots();
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
        }

        const auto * const preReqTech = pkSpecifiedImprovement->GetPrereqTechReference();
        if (preReqTech) {
            auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::TechTypes eTech =
                static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
            if (!kPlayer.GetTechs().HasTech(eTech)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_TECH");
                    szString << GameCore::Definitions::GetTechnologyDefinitions().At(
                        static_cast<unsigned>(eTech))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }
        const auto * const preReqCivic = pkSpecifiedImprovement->GetPrereqCivicReference();
        if (preReqCivic) {
            auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::CivicTypes eCivic =
                static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
            if (!kPlayer.GetCulture().HasCivic(eCivic)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_CIVIC");
                    szString << GameCore::Definitions::GetCivicDefinitions().At(
                        static_cast<unsigned>(eCivic))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        if (!GameCore::Map::IsAdjacentPlotCoord(kSpecifiedLocation, pkUnit->GetLocation(),
                pkMap->GetGridWidth(), pkMap->GetGridHeight(), pkMap->IsWrapX(), pkMap->IsWrapY()))
            return false;

        const GameCore::Map::Plot::Instance * const pkUnitPlot = pkUnit->GetPlot();
        if (pkUnitPlot && pkUnitPlot->IsWater() != pkImprovementPlot->IsWater()) return false;

        const auto & kBuilder = GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
        bool bUnitCanBuild = false;
        const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
            pkSpecifiedImprovement->GetValidBuildUnits();
        for (const auto * const & pValidUnit : kValidBuildUnits) {
            if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                pkUnit->GetDefinition()->GetTypeHash())
                bUnitCanBuild = true;
        }
        GameCore::ImprovementTypes eImprovementType =
            static_cast<GameCore::ImprovementTypes>(pkSpecifiedImprovement->GetCollectionIndex());
        if (bUnitCanBuild) return kBuilder.CanHaveImprovement(
            pkImprovementPlot, eImprovementType,
            pkUnit->GetOwner(), false);
        return false;
    }

    if (pkResults) {
        GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        const GameCore::Map::Plot::Instance * pkFromWhere = pkPlot;
        if (!pkFromWhere) pkFromWhere = pkUnit->GetPlot();
        eastl::fixed_vector<int, 64, true, eastl::allocator> aCanBuildList;
        eastl::fixed_vector<int, 7, true, eastl::allocator> aLocationList;
        if (pkFromWhere) {
            const GameCore::Player::Instance & kPlayer =
                GameCore::Context::Globals::GetPlayer(ePlayer);
            pkMap->IterateRing(pkFromWhere, 1,
                std::function<void(const GameCore::Map::Plot::Instance *)>(
                    [pkSpecifiedImprovement, kSpecifiedLocation, &aCanBuildList,
                            &aLocationList, pkUnit, ePlayer, pkFromWhere, &kPlayer](
                               const GameCore::Map::Plot::Instance * pkImprovementPlot) {
                if (kSpecifiedLocation.IsValid() &&
                    !(kSpecifiedLocation == pkImprovementPlot->GetLocation())) return;

                const auto & kImprovementDefinitions =
                    GameCore::Definitions::GetImprovementDefinitions();
                for (auto itr = kImprovementDefinitions.begin();
                     itr != kImprovementDefinitions.end(); ++itr) {
                    const GameCore::ImprovementTypes eImprovement =
                        static_cast<GameCore::ImprovementTypes>((*itr)->GetCollectionIndex());
                    if (pkSpecifiedImprovement &&
                        static_cast<GameCore::ImprovementTypes>(
                            pkSpecifiedImprovement->GetCollectionIndex()) != eImprovement)
                        continue;
                    if (pkFromWhere->IsWater() != pkImprovementPlot->IsWater()) continue;

                    if (const auto * const preReqTech = (*itr)->GetPrereqTechReference()) {
                        const GameCore::TechTypes eTech =
                            static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
                        if (!kPlayer.GetTechs().HasTech(eTech)) continue;
                    }
                    if (const auto * const preReqCivic = (*itr)->GetPrereqCivicReference()) {
                        const GameCore::CivicTypes eCivic =
                            static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
                        if (!kPlayer.GetCulture().HasCivic(eCivic)) continue;
                    }

                    bool bUnitCanBuild = false;
                    const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection &
                        kValidBuildUnits = (*itr)->GetValidBuildUnits();
                    for (const auto * const & pValidUnit : kValidBuildUnits) {
                        if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                            pkUnit->GetDefinition()->GetTypeHash())
                            bUnitCanBuild = true;
                    }

                    const auto * const pkImprovementXP2Info =
                        GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                            (*itr)->GetImprovementTypeHash());
                    if (!pkImprovementXP2Info ||
                        !pkImprovementXP2Info->IsBuildOnAdjacentPlot())
                        continue;
                    if (!bUnitCanBuild) continue;

                    if (!GameCore::Map::Improvement::Builder::CanBuildImprovement(
                            eImprovement, ePlayer, pkUnit->GetType(), false))
                        continue;
                    const auto & kBuilder =
                        GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
                    if (!kBuilder.CanHaveImprovement(pkImprovementPlot, eImprovement, ePlayer, false))
                        continue;

                    if (eastl::find(aCanBuildList.begin(), aCanBuildList.end(), eImprovement) ==
                        aCanBuildList.end())
                        static_cast<eastl::fixed_vector<int, 64, true, eastl::allocator>::base_type &>(
                            aCanBuildList).push_back(static_cast<int>(eImprovement));
                    if (eastl::find(aLocationList.begin(), aLocationList.end(),
                                    pkImprovementPlot->GetIndex()) == aLocationList.end())
                        static_cast<eastl::fixed_vector<int, 7, true, eastl::allocator>::base_type &>(
                            aLocationList).push_back(pkImprovementPlot->GetIndex());
                }
                    }));
        }

        pkResults->SetVariant(0x85339de1u, &aCanBuildList.front(), aCanBuildList.size());
        pkResults->SetVariant(0x7341ab55u, &aLocationList.front(), aLocationList.size());
        return aCanBuildList.size() != 0 && aLocationList.size() != 0;
    }
    return false;
}

// Linux XP2 RVA 0x2dc4730
void BuildImprovementAdjacent::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node & kNode,
    GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
            pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const GameCore::Definition::ImprovementReference pkImprovement =
        GetImprovementReference(static_cast<const ClassParameters *>(kNode.pkParameters.get())->eImprovementType);
    if (pkImprovement) {
        GameCore::ImprovementTypes eImprovement =
            static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex());
        const GameCore::PlotCoord & kLocation =
            static_cast<const ClassParameters *>(kNode.pkParameters.get())->AsLocation();
        GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
        GameCore::Map::Improvement::Builder & kImprovementBuilder =
            kMap.GetImprovementBuilder();
        GameCore::DirectionTypes eDirection =
            kMap.GetDirectionToPlot(kLocation, pkUnit->GetLocation());
        kImprovementBuilder.SetImprovementType(kMap.EditPlot(kLocation), eImprovement,
            pkUnit->GetOwner(), eDirection, false);

        const auto * const pkImprovementXP2 =
            GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                pkImprovement->GetImprovementTypeHash());
        if (pkImprovementXP2 && pkImprovementXP2->IsAllowImpassableMovement()) {
            GameCore::Map::Route::Builder & kRouteBuilder = kMap.GetRouteBuilder();
            GameCore::PlayerTypes ePlayer = kPlayer.GetID();
            GameCore::UnitTypes eUnit = pkUnit->GetType();
            GameCore::RouteTypes eRouteToPlace =
                kRouteBuilder.GetBestRouteToBuild(kLocation, ePlayer, eUnit);
            kRouteBuilder.SetRouteType(kLocation, eRouteToPlace, static_cast<GameCore::PlayerTypes>(-1));
        }

        bool bOwnedTiles;
        if (kPlayer.GetCulture().IsCultureBombTrigger(eImprovement, &bOwnedTiles)) {
            GameCore::Rules::Economic::Get().DoCultureBombAt(pkUnit->GetLocation(), bOwnedTiles);
        }

        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(),
            static_cast<int>(eImprovement));
        const bool bVisible =
            GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        if (bVisible) {
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x981a9186u, 0xe74dc69du),
                pkUnit->GetComponentID());
        }

        const GameCore::Player::Resources & kPlayerResources = kPlayer.GetResources();
        GameCore::ResourceTypes eResource = pkUnit->GetPlot()->GetResourceType();
        kPlayerResources.GetVisibleResource(eResource);

        if (pkImprovement->GetGrantFortification() > 0) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::Map::ComponentIDFixedVector & kPlotUnits =
                pkMap->GetUnits().GetUnits(kLocation, static_cast<uint>(0));
            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kPlotUnits.begin();
                 itr != kPlotUnits.end(); ++itr) {
                GameCore::Unit::Instance * pkFortifiedUnit =
                    GameCore::Unit::CManager::EditUnit(*itr);
                pkFortifiedUnit->SetFortifyTurns(pkImprovement->GetGrantFortification());
                GameCore::Reporting::Event::Send(0xf90fc0ebu,
                    pkFortifiedUnit->GetComponentID());
            }
        }

        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kLocation);
        if (pkPlot) {
            if (GameCore::City::Instance * pCity =
                    GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity())) {
                pCity->EditCitizens().ReallocateCitizens();
                GameCore::Reporting::Event::Send(0xe808a01eu,
                    pCity->GetComponentID());
            }
        }

        pkUnit->ChangeBuildCharges(-1);
        if (pkUnit->GetBuildCharges() > 0) {
            pkUnit->FinishMoves();
        } else if (pkUnit->IsEmbarked() || !pkUnit->IsCombat()) {
            GameCore::Reporting::Event::Send(0xc1300ee7u,
                pkUnit->GetComponentID(), 0);
            kPlayer.EditUnits().DelayedDestroy(pkUnit);
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dc4b70
bool BuildImprovementAdjacent::MakeRequest(ImprovementTypes eImprovement,
    const PlotCoord & kTargetLocation, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovementAdjacent *>(
        Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation0(kTargetLocation);
        handler->EditParameters(pkRequest->pkParameters.get())->eImprovementType = eImprovement;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dc4c60
SharedParameters::InstanceRef BuildImprovementAdjacent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.cpp",
        556, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dc5280
BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::EditParameters(
    SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dc5290
const BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::GetParameters(
    const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc3c50
AutoVariableString BuildImprovementAdjacent::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("improvement type: %d (%s), location: %d, %d, uiModifiers: %u", static_cast<int>(eImprovementType),
                   GameCore::Types::GetName(eImprovementType), kLocation0.x, kLocation0.y, uiModifiers);
    return result;
}

} // namespace GameCore::Unit::Operations::XP2
