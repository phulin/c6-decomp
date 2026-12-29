#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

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

// Linux XP2 RVA 0x2d9f060
HarvestResource * HarvestResource::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_HarvestResource.cpp"),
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

} // namespace GameCore::Unit::Operations
