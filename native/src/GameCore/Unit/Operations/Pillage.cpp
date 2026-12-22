#include "GameCore/Unit/Operations/Pillage.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"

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
    if (version != 0) {
        loadFrom >> uiModifiers;
        loadFrom >> eImprovementType;
    } else {
        uiModifiers = 0;
        eImprovementType = ImprovementTypes{-1};
    }
    return true;
}

// Linux XP2 RVA 0x2da5320
bool Pillage::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    const auto * improvement = kParameters.FindVariant(0xcbcb6fb5u);
    eImprovementType = improvement
        ? GameCore::Types::GetIndex(static_cast<ImprovementTypes>(improvement->GetValue().m_iValue))
        : ImprovementTypes{-1};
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

// Linux XP2 RVA 0x2da5210
Pillage * Pillage::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.cpp",
        45, 51, 0) Pillage();
}

// Linux XP2 RVA 0x2da5250
UnitOperationTypes Pillage::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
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

    if (pkPlot->GetOwner() != PlayerTypes{-1}) {
        const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (!player.IsAtWarWith(pkPlot->GetOwner())) return false;

        if (pkUnit->IsBarbarian()) {
            const auto * tribe = Barbarian::Manager::Edit().GetTribe(pkUnit->GetBarbarianTribeIndex());
            if (tribe && tribe->GetPlayerBribeTurnsRemaining(pkPlot->GetOwner()) > 0 &&
                !Barbarian::Manager::Get().GetClansManager().IsClanExcludeUnitType(pkUnit->GetType()))
                return false;
        }
    }

    if (!pkUnit->CanMove()) return false;

    const auto improvement = pkPlot->GetImprovementType();
    if (improvement != ImprovementTypes{-1}) {
        if (pkPlot->IsImprovementPillaged()) return false;

        bool canStart = true;
        if (Barbarian::Manager::Get().GetClansManager().IsActive()) {
            const auto barbarianCamp = Context::Globals::GetMap()
                ->GetImprovementBuilder().GetBarbarianCampImprovement();
            canStart = barbarianCamp != improvement;
        }
        if (!canStart) return false;
        if (bIsExclusionTest) return true;
    } else {
        const auto * district = City::CManager::GetDistrictAt(pkPlot->GetLocation());
        if (!district) return false;

        const auto * definition = Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned>(district->GetType()));
        if (definition->IsInternalOnly() || !district->IsComplete()) return false;
        if (district->IsPillaged()) return false;
        if (bIsExclusionTest) return true;
    }

    if (pkResults) {
        const auto plunderType = Combat::Manager::GetPlunderType(pkUnit, pkPlot->GetLocation());
        if (plunderType != PlunderTypes{-1}) {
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
                const auto * definition = Definitions::GetYieldDefinitions().Find(static_cast<unsigned>(yield));
                text << definition->GetIconString();
                const auto * nameDefinition = Definitions::GetYieldDefinitions().Find(static_cast<unsigned>(yield));
                text << nameDefinition->GetName();
            }
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }
    }

    const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
    const auto * parameters = Context::Globals::GetParameters();
    const int movementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST()
                                               : parameters->PILLAGE_MOVEMENT_COST();
    if (!(pkUnit->GetMovesRemaining() < pkUnit->GetMaxMoves())) return true;

    const FixedPoint currentMoves = pkUnit->GetMovesRemaining();
    const FixedPoint pillageCost(movementCost);
    const bool canAfford = !(currentMoves < pillageCost);
    if (!pkResults || canAfford) return canAfford;

    auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_PILLAGE_REQUIRES_MOVEMENT");
    Reporting::AddString(*pkResults, 0x87150719u, text);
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
            Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
        }

        const auto improvement = plot->GetImprovementType();
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(),
            static_cast<int>(improvement));
        player.EditStats().ChangeNumPillagedTiles(1);

        BuildingTypes building = BuildingTypes{-1};
        DistrictTypes districtType = DistrictTypes{-1};
        if (improvement != ImprovementTypes{-1}) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                plot, true, pkUnit->GetOwner());
        } else {
            auto * district = City::CManager::EditDistrictAt(plot->GetLocation());
            if (!district) goto deleteOperation;

            auto * city = district->EditCity();
            building = district->GetFirstPillagableBuilding();
            if (building != BuildingTypes{-1}) {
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
        const auto * parameters = Context::Globals::GetParameters();
        const int movementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST()
                                                   : parameters->PILLAGE_MOVEMENT_COST();
        pkUnit->ChangeMovesRemaining(FixedPoint(-movementCost));
        Combat::Manager::AwardPlunder(pkUnit, plot->GetLocation());
        kCallerData.bAction = true;
    }

deleteOperation:
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2da5bb0
ImprovementTypes Pillage::GetRequestImprovementType(const SharedParameters::InstanceRef pkOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(pkOperationRequest.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}

// Linux XP2 RVA 0x2da5bd0
void Pillage::SetAsRequestImprovementType(SharedParameters::InstanceRef pkOperationRequest, ImprovementTypes improvement) {
    if (pkOperationRequest) static_cast<ClassParameters *>(pkOperationRequest.get())->eImprovementType = improvement;
}

// Linux XP2 RVA 0x2da5be0
SharedParameters::InstanceRef Pillage::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.cpp",
        415, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da5c70
Request Pillage::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da5db0
Pillage::ClassParameters * Pillage::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da5dc0
const Pillage::ClassParameters * Pillage::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
