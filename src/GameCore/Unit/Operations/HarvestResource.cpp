#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/HarvestResource.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9f030
void HarvestResource::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9f060
HarvestResource * HarvestResource::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.cpp",
        46, 51, 0) HarvestResource();
}

// Linux XP2 RVA 0x2d9f0a0
UnitOperationTypes HarvestResource::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9f0d0
HarvestResource::HarvestResource() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9f100
bool HarvestResource::CanStart(const Unit::Instance * pkUnit, const Operation &,
    const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (pkUnit->IsGreatPerson()) return false;
    if (pkUnit->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN) return false;
    if (!pkUnit->CanMove()) return false;
    if (pkUnit->GetPlot()->IsCity()) return false;
    return Map::Resource::Manager::CanUnitHarvestResource(pkPlot, pkUnit, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2d9f190
void HarvestResource::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    Player::Instance & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    const ResourceTypes eResource = pkPlot->GetResourceType();
    if (eResource == static_cast<ResourceTypes>(-1)) return;

    Map::Resource::Builder & resourceBuilder = Context::Globals::EditMap()->GetResourceBuilder();
    resourceBuilder.SetResourceType(Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()),
        static_cast<ResourceTypes>(-1), 0);

    const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    if (eImprovement != static_cast<ImprovementTypes>(-1)) {
        Map::Improvement::Builder & improvementBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
        if (!improvementBuilder.CanHaveImprovement(pkPlot, eImprovement, pkUnit->GetOwner(), false)) {
            improvementBuilder.SetImprovementType(Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()),
                static_cast<ImprovementTypes>(-1), static_cast<PlayerTypes>(-1), static_cast<DirectionTypes>(-1), false);
        }
    }

    const Definition::Resource * pkResource = Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    const Definition::DefinitionReferenceCollection<Definition::Resource_Harvest> & harvests = pkResource->GetHarvests();
    for (const Definition::Resource_Harvest * const & harvest : harvests) {
        const YieldTypes eYield = Definition::Utility::NameToYieldType(harvest->GetYieldTypeHash());
        const int iAmount = harvest->GetAmount();
        if (iAmount <= 0) continue;

        const int iHarvestYield = Rules::Economic::Get().CalculateHarvestYield(iAmount, &player, pkPlot);
        City::Instance * pkCity = player.GetCities().FindClosest(pkUnit->GetPlot(), true, pkUnit->GetOwner());
        if (pkCity == nullptr) continue;

        if (eYield == YIELD_PRODUCTION) {
            pkCity->EditBuildQueue().AddProgress(FixedPointT<8>(iHarvestYield));
            if (iHarvestYield > 0 && Context::Globals::ObserverCanSeePlayer(pkCity->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_WORLD_PRODUCTION_INCREASE_FLOATER");
                szString << iHarvestYield;
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(eYield)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        } else if (eYield == YIELD_FOOD) {
            pkCity->EditGrowth().AddGrowth(FixedPointT<8>(iHarvestYield));
            if (iHarvestYield > 0 && Context::Globals::ObserverCanSeePlayer(pkCity->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_WORLD_FOOD_INCREASE_FLOATER");
                szString << iHarvestYield;
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(eYield)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        } else if (eYield == YIELD_CULTURE) {
            player.EditCulture().ChangeCurrentCulturalProgress(FixedPointT<8>(iHarvestYield));
            if (iHarvestYield > 0 && Context::Globals::ObserverCanSeePlayer(pkCity->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_KILL_CULTURE");
                szString << iHarvestYield;
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(eYield)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        } else if (eYield == YIELD_FAITH) {
            player.EditReligion().ChangeFaithBalance(FixedPointT<8>(iHarvestYield));
            if (iHarvestYield > 0 && Context::Globals::ObserverCanSeePlayer(pkCity->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_KILL_FAITH");
                szString << iHarvestYield;
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(eYield)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        } else if (eYield == YIELD_GOLD) {
            player.EditTreasury().ChangeGoldBalance(FixedPointT<8>(iHarvestYield));
            if (iHarvestYield > 0 && Context::Globals::ObserverCanSeePlayer(pkCity->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
                szString << iHarvestYield;
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(eYield)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        } else if (eYield == YIELD_SCIENCE) {
            player.EditTechs().ChangeCurrentResearchProgress(FixedPointT<8>(iHarvestYield));
            if (iHarvestYield > 0 && Context::Globals::ObserverCanSeePlayer(pkCity->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_KILL_SCIENCE");
                szString << iHarvestYield;
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(eYield)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        }

        const int iFaithModifier = player.GetReligion().GetFaithHarvestModifier();
        if (iHarvestYield > 0 && iFaithModifier > 0) {
            const FixedPointT<8> xFaithModifier(player.GetReligion().GetFaithHarvestModifier());
            const FixedPointT<8> xHarvestFaith = FixedPointT<8>(iHarvestYield) *
                (xFaithModifier / FixedPointT<8>(100));
            player.EditReligion().ChangeFaithBalance(xHarvestFaith);

            if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                Localization::String szString = Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER");
                szString << xHarvestFaith.AsInt();
                Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(YIELD_FAITH)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
        }
    }

    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x192bfe75u), pkUnit->GetComponentID());
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9fb40
Request HarvestResource::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
