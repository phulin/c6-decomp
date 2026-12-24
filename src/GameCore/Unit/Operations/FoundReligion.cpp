#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DistrictHolyCity.inl"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e7e0
void FoundReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e810
FoundReligion * FoundReligion::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.cpp",
        44, 51, 0) FoundReligion();
}

// Linux XP2 RVA 0x2d9e850
UnitOperationTypes FoundReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e880
FoundReligion::FoundReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9e8b0
bool FoundReligion::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
                             bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->IsDelayedDeath()) return false;
    if (!pkUnit->GetFormation()) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->GetDefinition()) return false;
    if (!pkUnit->GetDefinition()->IsFoundReligion()) return false;

    const auto & unitContainer = Context::Globals::GetMap()->GetUnits();
    const auto & units = unitContainer.GetUnits(pkUnit->GetLayeredLocation());
    const auto unitCount = Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit->GetFormation(), units, false);
    const auto plotUnitLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    bool canStart = unitCount <= plotUnitLimit;
    if (unitCount > plotUnitLimit) return canStart;
    if (bIsExclusionTest) return canStart;

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    canStart = true;
    if (!player.GetReligion().HasCreatedPantheon()) {
        if (pkResults)
            Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_FOUND_RELIGION_REQUIRES_PANTHEON"));
        canStart = false;
    }
    if (player.GetReligion().HasCreatedReligion()) {
        if (pkResults)
            Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_FOUND_RELIGION_ALREADY_HAVE_RELIGION"));
        canStart = false;
    }
    if (!GetEligibleHolyCity(pkUnit, pkPlot)) {
        if (pkResults)
            Reporting::AddString(*pkResults, 0x87150719u,
                Localization::String("LOC_UNITOPERATION_FOUND_RELIGION_INVALID_LOCATION"));
        canStart = false;
    }
    return canStart;
}

// Linux XP2 RVA 0x2d9eab0
City::Instance * FoundReligion::GetEligibleHolyCity(const Unit::Instance * pkUnit,
                                                    const Map::Plot::Instance * pkPlot) {
    if (!pkUnit) return nullptr;
    return GetEligibleHolyCity(pkUnit->GetOwner(), pkPlot);
}

// Linux XP2 RVA 0x2d9ead0
void FoundReligion::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner()))
        Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    GreatPersonIndividualTypes greatPersonIndividual = static_cast<GreatPersonIndividualTypes>(-1);
    if (pkUnit->IsGreatPerson()) {
        greatPersonIndividual = pkUnit->GetGreatPerson().GetIndividual();
        Reporting::Event::Send(Reporting::Event::Type(0x0379681du), pkUnit->GetComponentID(),
            static_cast<int>(pkUnit->GetGreatPerson().GetClass()),
            static_cast<int>(pkUnit->GetGreatPerson().GetIndividual()));

        if (auto * logFile = Context::Globals::GetLogging()->GetLogFile(0xcfaa18f0u)) {
            logFile->Message("%d, Great Person Activated, %s, %s, %s, %d",
                Context::Globals::GetGame()->GetCurrentGameTurn(),
                pkUnit->GetGreatPerson().GetIndividualDefinition()->GetGreatPersonIndividualType(),
                pkUnit->GetGreatPerson().GetClassDefinition()->GetGreatPersonClassType(),
                "Era TBD", player.GetID());
        }
    }

    auto * holyCity = GetEligibleHolyCity(pkUnit, pkUnit->GetPlot());
    player.EditReligion().SetHolyCity(holyCity);
    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation()))
        Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0xa4daffb5u), pkUnit->GetComponentID());
    Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);

    if (auto * game = Context::Globals::GetGame())
        game->GetSignals().OnGreatPersonActivated.Dispatch(pkUnit, greatPersonIndividual);
    player.EditUnits().DelayedDestroy(pkUnit);
    Reporting::Event::Send(Reporting::Event::Type(0x45b4e4f8u), pkUnit->GetComponentID(), 0);
    player.EditReligion().SetGreatPersonFounder(greatPersonIndividual);
    player.GetSignals().OnReligionCreated.Dispatch();
    player.EditReligion().ChangeNumBeliefsEarned(Context::Globals::GetParameters()->RELIGION_INITIAL_BELIEFS());
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9ee10
City::Instance * FoundReligion::GetEligibleHolyCity(PlayerTypes ePlayer, const Map::Plot::Instance * pkPlot) {
    if (pkPlot && pkPlot->GetOwner() == ePlayer) {
        auto * city = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city && city->GetReligion().HasHolySite()) {
            const auto * district = city->GetDistricts().GetDistrictAt(pkPlot->GetLocation());
            if (district && district->IsComplete() && !district->IsPillaged()) {
                const auto & districtDefinitions = Definitions::GetDistrictDefinitions();
                const auto * definition = districtDefinitions.At(static_cast<uint32_t>(district->GetType()));
                if (definition && definition->IsAllowsHolyCity()) return city;
            }

            const auto & buildingDefinitions = Definitions::GetBuildingDefinitions();
            ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > buildings;
            city->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), buildings);
            for (BuildingTypes buildingType : buildings) {
                if (!city->GetBuildings().IsPillaged(buildingType)) {
                    const auto * definition = buildingDefinitions.At(static_cast<uint32_t>(buildingType));
                    if (definition && definition->IsAllowsHolyCity()) return city;
                }
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d9efd0
Request FoundReligion::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
