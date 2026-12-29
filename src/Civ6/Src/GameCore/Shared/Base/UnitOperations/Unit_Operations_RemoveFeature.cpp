#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveFeature.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include <algorithm>
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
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
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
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
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

// Let Clang infer that reading the unit location cannot throw during event dispatch.
template const GameCore::PlotCoord& FAutoVariable<GameCore::PlotCoord, GameCore::Unit::IInstance>::get() const;

namespace GameCore {
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8ad0
void RemoveFeature::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da8b70
RemoveFeature::RemoveFeature() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da8ba0
bool RemoveFeature::CanStart(const GameCore::Unit::Instance * pkUnit, const Operation &,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    bool bCanStart = false;
    if (pkUnit->GetBuildCharges() > 0 && pkUnit->CanMove() && !pkUnit->IsGreatPerson()) {
        bCanStart = pkUnit->GetOwner() == pkPlot->GetOwner();
        if (bCanStart && !bIsExclusionTest) {
            const GameCore::Map::Terrain::Builder & kBuilder =
                GameCore::Context::Globals::GetMap()->GetTerrainBuilder();
            bCanStart = kBuilder.CanUnitRemoveFeature(pkPlot, pkUnit, bIsExclusionTest, pkResults);
        }
    }
    return bCanStart;
}

// Linux XP2 RVA 0x2da8c30
void RemoveFeature::Start(GameCore::Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const GameCore::FeatureTypes eFeature = pkUnit->GetPlot()->GetFeatureType();
    if (eFeature == static_cast<GameCore::FeatureTypes>(-1)) return;

    const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (bVisible) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xb208f5a8u), pkUnit->GetComponentID());
    }
    GameCore::Reporting::Event::Send(
        0x878cd252u, pkUnit->GetLocation(), 0);

    GameCore::Map::Terrain::Builder & kBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    kBuilder.SetFeatureType(GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()),
        static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
    GameCore::Context::Globals::GetGame()->GetSignals().OnFeatureRemoved.Dispatch(
        GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), eFeature);

    const GameCore::PlotCoord kUnitLocation(pkUnit->GetLocation());
    int iValue = 0;
    if (!GameCore::Context::Globals::GetMap()->GetPlot(kUnitLocation)->HasFeatureBeenAdded()) {
        iValue = ObtainYield(&kPlayer, eFeature, pkUnit);
    }

    if (kPlayer.GetReligion().GetFaithHarvestModifier() > 0 && iValue > 0) {
        GameCore::FixedPoint xFaithModifier(kPlayer.GetReligion().GetFaithHarvestModifier());
        GameCore::FixedPoint xHarvestFaith = GameCore::FixedPoint(iValue) *
            (xFaithModifier / GameCore::FixedPoint(100));
        kPlayer.EditReligion().ChangeFaithBalance(xHarvestFaith);

        if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String szString = Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER");
            szString << xHarvestFaith.AsInt();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_FAITH)),
                pkUnit->GetComponentID(), kUnitLocation, szString);
        }
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() <= 0 && !pkUnit->IsCombat()) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        kPlayer.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2da9030
Request RemoveFeature::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da9050
int RemoveFeature::ObtainYield(GameCore::Player::Instance * pkPlayer, GameCore::FeatureTypes eFeature,
    GameCore::Unit::Instance * pkUnit) const {
    const GameCore::Definition::Feature *const pkFeature =
        GameCore::Definitions::GetFeatureDefinitions().At(static_cast<unsigned>(eFeature));
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove> &
        kFeatureRemoveCollection = pkFeature->GetFeatureRemoveCollection();
    int iFinalValue = 0;

    for (const GameCore::Definition::Feature_Remove *const & featureRemove : kFeatureRemoveCollection) {
        if (featureRemove->GetYieldReference() != nullptr) {
            const GameCore::Definition::Yield *const pYield = featureRemove->GetYieldReference();
            int iValue = featureRemove->GetYield();
            GameCore::YieldTypes eYield = static_cast<GameCore::YieldTypes>(pYield->GetCollectionIndex());
            GameCore::City::Instance * pkCity = pkPlayer->GetCities().FindClosest(
                pkUnit->GetPlot(), true, pkUnit->GetOwner());
            if (iValue > 0) {
                int iPercentResearched = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
                iPercentResearched = std::max(iPercentResearched, pkPlayer->GetCulture().GetPercentCompleteAllCivics());
                iValue = GameCore::Rules::Economic::Get().ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
                    iValue, GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
                iValue = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iValue);
                if (pkCity != nullptr) {
                    int iBonusModifier = pkCity->GetResources().GetHarvestBonusModifier();
                    iValue = (iBonusModifier + 100) * iValue / 100;
                }
            }

            if (eYield == GameCore::YIELD_PRODUCTION) {
                if (pkCity != nullptr) {
                    pkCity->EditBuildQueue().AddProgress(GameCore::FixedPoint(iValue));
                    if (iValue > 0 && GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                        Localization::String szString = Localization::Lookup("LOC_WORLD_PRODUCTION_INCREASE_FLOATER");
                        szString << iValue;
                        GameCore::Reporting::Event::Send(
                            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_PRODUCTION)),
                            pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                    }
                }
            } else if (eYield == GameCore::YIELD_FOOD) {
                if (pkCity != nullptr) {
                    pkCity->EditGrowth().AddGrowth(GameCore::FixedPoint(iValue));
                    if (iValue > 0 && GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                        Localization::String szString = Localization::Lookup("LOC_WORLD_FOOD_INCREASE_FLOATER");
                        szString << iValue;
                        GameCore::Reporting::Event::Send(
                            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_PRODUCTION)),
                            pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                    }
                }
            } else if (eYield == GameCore::YIELD_CULTURE) {
                pkPlayer->EditCulture().ChangeCurrentCulturalProgress(GameCore::FixedPoint(iValue));
                if (iValue > 0 && GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                    Localization::String szString = Localization::Lookup("LOC_WORLD_CULTURE_INCREASE_FLOATER");
                    szString << iValue;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_PRODUCTION)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            } else if (eYield == GameCore::YIELD_FAITH) {
                pkPlayer->EditReligion().ChangeFaithBalance(GameCore::FixedPoint(iValue));
                if (iValue > 0 && GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                    Localization::String szString = Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER");
                    szString << iValue;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_PRODUCTION)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            } else if (eYield == GameCore::YIELD_GOLD) {
                pkPlayer->EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(iValue));
                if (iValue > 0 && GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                    Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
                    szString << iValue;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_PRODUCTION)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            } else if (eYield == GameCore::YIELD_SCIENCE) {
                pkPlayer->EditTechs().ChangeCurrentResearchProgress(GameCore::FixedPoint(iValue));
                if (iValue > 0 && GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
                    Localization::String szString = Localization::Lookup("LOC_WORLD_SCIENCE_INCREASE_FLOATER");
                    szString << iValue;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_PRODUCTION)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            }

            iFinalValue += iValue;
        }
    }
    return iFinalValue;
}

// Linux XP2 RVA 0x2da8b00
RemoveFeature * RemoveFeature::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_RemoveFeature.cpp"),
        44, 51, 0) RemoveFeature();
}

// Linux XP2 RVA 0x2da8b40
UnitOperationTypes RemoveFeature::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

} // namespace GameCore::Unit::Operations
