#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Operations/FoundReligion.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e7e0
void FoundReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e8b0
bool FoundReligion::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
                             bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->IsDelayedDeath() || !pkUnit->GetFormation()) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->GetDefinition()) return false;
    if (!pkUnit->GetDefinition()->IsFoundReligion()) return false;

    const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
    const auto plotUnitLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    const auto unitCount = Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit->GetFormation(), units, false);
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

// Linux XP2 RVA 0x2d9ead0
void FoundReligion::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner()))
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    GreatPersonIndividualTypes greatPersonIndividual = static_cast<GreatPersonIndividualTypes>(-1);
    if (pkUnit->IsGreatPerson()) {
        greatPersonIndividual = pkUnit->GetGreatPerson().GetIndividual();
        Reporting::Event::Send(0x0379681du, pkUnit->GetComponentID(),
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
    Reporting::Event::Send(0xc1300ee7u, pkUnit->GetComponentID(), 0);

    if (auto * game = Context::Globals::GetGame())
        game->GetSignals().OnGreatPersonActivated.Dispatch(pkUnit, greatPersonIndividual);
    player.EditUnits().DelayedDestroy(pkUnit);
    Reporting::Event::Send(0x45b4e4f8u, pkUnit->GetComponentID(), 0);
    player.EditReligion().SetGreatPersonFounder(greatPersonIndividual);
    player.GetSignals().OnReligionCreated.Dispatch();
    player.EditReligion().ChangeNumBeliefsEarned(Context::Globals::GetParameters()->RELIGION_INITIAL_BELIEFS());
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9ee10
City::Instance * FoundReligion::GetEligibleHolyCity(PlayerTypes ePlayer, const Map::Plot::Instance * pkPlot) {
    if (pkPlot && ePlayer == pkPlot->GetOwner()) {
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
