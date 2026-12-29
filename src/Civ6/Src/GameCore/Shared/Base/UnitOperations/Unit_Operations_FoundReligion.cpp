#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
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
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.parts/FoundReligion.auto.inl"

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

// Linux XP2 RVA 0x2d9e810
FoundReligion * FoundReligion::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_FoundReligion.cpp"),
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

} // namespace GameCore::Unit::Operations
