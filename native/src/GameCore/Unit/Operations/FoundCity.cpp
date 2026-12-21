#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/ReligiousFollowerChangeReason.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x263d9b0
inline GameCore::City::Placement::Parameters::Parameters() = default;

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e0d0
void FoundCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e100
FoundCity * FoundCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.cpp",
        38, 51, 0) FoundCity();
}

// Linux XP2 RVA 0x2d9e140
UnitOperationTypes FoundCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e170
FoundCity::FoundCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9e1a0
bool FoundCity::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
                         bool bIsExclusionTest, ResultsType * pkResults) const {
    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits().IsSettlingDisabled()) return false;
    const auto * pDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint32_t>(pkUnit->GetType()));
    if (!pDefinition || !pDefinition->IsFoundCity()) return false;
    if (!pkUnit->CanMove() || !pkPlot) return false;
    if (!bIsExclusionTest &&
        !City::Placement::IsValidFoundLocation(pkUnit->GetOwner(), pkPlot->GetLocation())) return false;
    const auto eFeature = pkPlot->GetFeatureType();
    if (eFeature != FeatureTypes::NO_FEATURE) {
        const auto * pFeature = Definitions::GetFeatureDefinitions().Find(static_cast<uint32_t>(eFeature));
        if (pFeature && pFeature->IsRemovable() && pkResults)
            pkResults->SetVariant(0x947248c1u, static_cast<int>(eFeature));
    }
    return true;
}

// Linux XP2 RVA 0x2d9e2b0
void FoundCity::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (pkUnit->GetPlot()->GetFeatureType() != FeatureTypes::NO_FEATURE && pkUnit->GetPlot()) {
        const auto * pFeature = Definitions::GetFeatureDefinitions().Find(
            static_cast<uint32_t>(pkUnit->GetPlot()->GetFeatureType()));
        if (pFeature && pFeature->IsRemovable()) {
            Reporting::Event::Send(Reporting::Event::Type(0x878cd252u), pkUnit->GetLocation(), 0);
            Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
                Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), FeatureTypes::NO_FEATURE,
                DirectionTypes::NO_DIRECTION);
        }
    }
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner()))
        Reporting::Event::Send(Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto eReligion = player.GetReligion().GetReligionInMajorityOfCities();
    City::InitializationParameters kCityParameters;
    City::Placement::Parameters kPlacement;
    kPlacement.m_kWhere = pkUnit->GetLocation();
    kCityParameters.m_eOriginalOwner = pkUnit->GetOwner();
    kCityParameters.m_bCapital = player.GetCities().GetCount() == 0;
    kCityParameters.m_bOriginalCapital = kCityParameters.m_bCapital &&
        Rules::Players::Get().CanSetOriginalCapital(&player, nullptr);
    kCityParameters.m_eTransferType = CityTransferTypes::BY_SETTLER;
    auto * pCity = player.EditCities().Create(kCityParameters, kPlacement, false);

    if (eReligion != ReligionTypes::NO_RELIGION) {
        const auto * pReligion = Game::Religion::Get().GetReligion(eReligion);
        if (pReligion) {
            const bool bAutoSpreads = pReligion->IsAutoSpreadsToNewCities();
            if (pCity) {
                if (bAutoSpreads) {
                    const FixedPoint xPressure =
                        pCity->GetReligion().PressureNeededForMajority(eReligion) * FixedPoint(2);
                    pCity->EditReligion().AddReligiousPressure(
                        City::FOLLOWER_CHANGE_CITY_FOUNDED, eReligion, xPressure, PlayerTypes::NO_PLAYER);
                }
            }
        }
    }

    const Reporting::Event::Type kFoundCityEvent(0x981a9186u, 0x9308ffc2u);
    {
        const auto kComponentID = pkUnit->GetComponentID();
        const Reporting::Value kUnitID(0xf0548bb7u, kComponentID);
        const Reporting::Value kLocation(0x8c468e3cu, pkUnit->GetLocation());
        const Reporting::Value kVisible(0x6e3a8f43u,
            Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation()));
        Reporting::Event::Send(kFoundCityEvent, kUnitID, kLocation, kVisible);
    }
    Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
    player.EditUnits().DelayedDestroy(pkUnit);
    kCallerData.bAction = true;
}

// Linux XP2 RVA 0x2d9e6f0
bool FoundCity::MakeRequest(const Player::UnitID kWho, Request * pkRequest) {
    const auto *handler = static_cast<const FoundCity *>(Manager::Get().GetHandlerFromHash(Types::FOUND_CITY));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    return true;
}

} // namespace GameCore::Unit::Operations
