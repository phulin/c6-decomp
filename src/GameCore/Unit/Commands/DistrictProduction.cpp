#include "GameCore/Unit/Commands/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80130
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d801b0
DistrictProduction* DistrictProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DistrictProduction.cpp",
        29, 51, 0) DistrictProduction();
}

// Linux XP2 RVA 0x2d801f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

// Linux XP2 RVA 0x2d80210
bool DistrictProduction::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                                  bool, ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() ||
        !pkUnit->CanMove()) return false;
    if (GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnitModifiedDistrictPercent() <= 0)
        return false;

    const auto* plot = pkUnit->GetPlot();
    if (plot == nullptr) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner()) return false;

    if (plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1) ||
        plot->GetCityAttributes().IsDistrictComplete()) return false;
    if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(
            plot->GetCityAttributes().GetDistrictType()))->IsInternalOnly()) return false;

    const auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    const auto* buildQueue = &city->GetBuildQueue();
    if (buildQueue->GetCurrentProductionDistrict() == static_cast<GameCore::DistrictTypes>(-1)) return false;
    return buildQueue->GetCurrentProductionDistrict() == plot->GetCityAttributes().GetDistrictType();
}

// Linux XP2 RVA 0x2d80380
void DistrictProduction::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    auto* player = &GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto district = plot->GetCityAttributes().GetDistrictType();
    auto& city = *GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    auto& buildQueue = city.EditBuildQueue();

    const GameCore::FixedPoint percent(player->GetUnitModifiedDistrictPercent());
    const GameCore::FixedPoint cost(buildQueue.GetDistrictProductionCost(
        district, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1)));
    buildQueue.AddProgress(cost * percent / GameCore::FixedPoint(100), GameCore::FixedPoint(0), true);

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xe23b112du), pkUnit->GetComponentID(),
            static_cast<int>(0xb164c04cu));
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() > 0) {
        pkUnit->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        player->EditUnits().DelayedDestroy(pkUnit);
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d805a0
Request DistrictProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::DISTRICT_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
