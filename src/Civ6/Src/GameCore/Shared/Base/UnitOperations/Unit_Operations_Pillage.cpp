#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE; }

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2da5280
bool Pillage::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eImprovementType;
    return true;
}

// Linux XP2 RVA 0x2da52c0
bool Pillage::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    if (version == 0) {
        uiModifiers = 0;
        eImprovementType = static_cast<ImprovementTypes>(-1);
    } else {
        loadFrom >> uiModifiers;
        loadFrom >> eImprovementType;
    }
    return true;
}

// Linux XP2 RVA 0x2da5320
bool Pillage::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    const auto * improvement = kParameters.FindVariant(0xcbcb6fb5u);
    eImprovementType = improvement
        ? GameCore::Types::GetIndex(static_cast<ImprovementTypes>(improvement->GetValue().m_iValue))
        : static_cast<ImprovementTypes>(-1);
    return true;
}

// Linux XP2 RVA 0x2da5360
AutoVariableString Pillage::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("improvement type: %d (%s), uiModifiers: %u", static_cast<int>(eImprovementType),
        GameCore::Types::GetName(eImprovementType), uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2da51e0
void Pillage::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da53c0
Pillage::Pillage() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da53f0
bool Pillage::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit || !pkPlot) return false;
    if (!Rules::Combat::Get().CanPillage(pkUnit)) return false;

    if (pkPlot->GetOwner() != static_cast<PlayerTypes>(-1)) {
        const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (!player.IsAtWarWith(pkPlot->GetOwner())) return false;

        if (pkUnit->IsBarbarian()) {
            const auto * tribe = Barbarian::Manager::Edit().GetTribe(pkUnit->GetBarbarianTribeIndex());
            if (tribe && tribe->GetPlayerBribeTurnsRemaining(pkPlot->GetOwner()) > 0 &&
                !Barbarian::Manager::Get().GetClansManager().IsClanExcludeUnitType(pkUnit->GetType()))
                return false;
        }
    }

    if (pkUnit->CanMove()) {
        const auto improvement = pkPlot->GetImprovementType();
        if (improvement == static_cast<ImprovementTypes>(-1)) {
            const auto * district = City::CManager::GetDistrictAt(pkPlot->GetLocation());
            if (!district) return false;

            const auto * definition = Definitions::GetDistrictDefinitions().At(
                static_cast<unsigned>(district->GetType()));
            if (definition->IsInternalOnly() || !district->IsComplete()) return false;
            if (district->IsPillaged()) return false;
        } else {
            if (pkPlot->IsImprovementPillaged()) return false;

            if (Barbarian::Manager::Get().GetClansManager().IsActive() &&
                Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement() == improvement)
                return false;
        }

        if (bIsExclusionTest == true) return true;

        if (pkResults) {
            const auto plunderType = Combat::Manager::GetPlunderType(pkUnit, pkPlot->GetLocation());
            if (plunderType != static_cast<PlunderTypes>(-1)) {
                int amount;
                if (plunderType == PlunderTypes::PLUNDER_HEAL)
                    amount = Combat::Manager::GetPlunderAmount(pkUnit, pkPlot->GetLocation(), false);
                else
                    amount = Combat::Manager::GetPlunderAmount(pkUnit, pkPlot->GetLocation(), true);

                auto text = Localization::Lookup("LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT");
                text << amount;
                auto yield = YieldTypes::NO_YIELD;
                switch (plunderType) {
                case PlunderTypes::PLUNDER_CULTURE: yield = YIELD_CULTURE; break;
                case PlunderTypes::PLUNDER_SCIENCE: yield = YIELD_SCIENCE; break;
                case PlunderTypes::PLUNDER_GOLD: yield = YIELD_GOLD; break;
                case PlunderTypes::PLUNDER_FAITH: yield = YIELD_FAITH; break;
                case PlunderTypes::PLUNDER_HEAL:
                    text << "[ICON_Damaged]";
                    text << "LOC_TECH_FILTER_HEALTH";
                    break;
                default: break;
                }
                if (yield != YieldTypes::NO_YIELD) {
                    text << Definitions::GetYieldDefinitions().Find(static_cast<unsigned>(yield))->GetIconString();
                    text << Definitions::GetYieldDefinitions().Find(static_cast<unsigned>(yield))->GetName();
                }
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }
        }

        const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
        const auto * parameters = Context::Globals::GetParameters();
        const int movementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST()
                                                   : parameters->PILLAGE_MOVEMENT_COST();
        if (pkUnit->GetMovesRemaining() < pkUnit->GetMaxMoves() &&
            pkUnit->GetMovesRemaining() < movementCost) {
            if (pkResults) {
                auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_PILLAGE_REQUIRES_MOVEMENT");
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da5820
void Pillage::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (!pkUnit) goto deleteOperation;

    {
        auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        auto * map = Context::Globals::EditMap();
        auto * plot = map->EditPlot(pkUnit->GetLocation());
        if (!plot) goto deleteOperation;

        if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
        }

        const auto improvement = plot->GetImprovementType();
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(),
            static_cast<int>(improvement));
        player.EditStats().ChangeNumPillagedTiles(1);

        BuildingTypes building = static_cast<BuildingTypes>(-1);
        DistrictTypes districtType = static_cast<DistrictTypes>(-1);
        if (improvement != static_cast<ImprovementTypes>(-1)) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                plot, true, pkUnit->GetOwner());
        } else {
            auto * district = City::CManager::EditDistrictAt(plot->GetLocation());
            if (!district) goto deleteOperation;

            auto * city = district->EditCity();
            building = district->GetFirstPillagableBuilding();
            if (building != static_cast<BuildingTypes>(-1)) {
                district->EditCity()->EditBuildings().SetPillaged(building, true, false, pkUnit->GetOwner());
            } else {
                if (!district->IsComplete() || district->IsPillaged() || district->GetDefinition()->IsInternalOnly())
                    goto deleteOperation;
                districtType = district->GetType();
                city->EditDistricts().SetPillaged(district->GetType(), district->GetLocation(), true,
                    pkUnit->GetOwner(), CityTransferTypes::NO_TRANSFER_TYPE);
            }
        }

        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xed064b75u), pkUnit->GetComponentID());
        }
        Context::Globals::GetGame()->GetSignals().OnPillage.Dispatch(
            pkUnit, improvement, building, districtType, plot->GetIndex());
        Combat::Manager::ExecutePostPillageEffects(pkUnit, plot->GetLocation());

        const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
        const int movementCost = advancedPillaging ? Context::Globals::GetParameters()->PILLAGE_ADVANCED_MOVEMENT_COST()
                                                   : Context::Globals::GetParameters()->PILLAGE_MOVEMENT_COST();
        pkUnit->ChangeMovesRemaining(FixedPoint(-movementCost));
        Combat::Manager::AwardPlunder(pkUnit, plot->GetLocation());
        kCallerData.bAction = true;
    }

deleteOperation:
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2da5be0
SharedParameters::InstanceRef Pillage::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_Pillage.cpp"),
        419, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da5c70
Request Pillage::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da5210
Pillage * Pillage::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_Pillage.cpp"),
        45, 51, 0) Pillage();
}

// Linux XP2 RVA 0x2da5250
UnitOperationTypes Pillage::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

} // namespace GameCore::Unit::Operations
