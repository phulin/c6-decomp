#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/DistrictProduction.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80130
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d801f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

// Linux XP2 RVA 0x2d80210
bool DistrictProduction::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                                  bool, ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() ||
        !pkUnit->CanMove() || GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnitModifiedDistrictPercent() <= 0) return false;

    const auto* plot = pkUnit->GetPlot();
    if (plot == nullptr) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner()) return false;

    if (plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1) ||
        plot->GetCityAttributes().IsDistrictComplete()) return false;
    if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(
            plot->GetCityAttributes().GetDistrictType()))->IsInternalOnly()) return false;

    const auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    const auto* buildQueue = &city->GetBuildQueue();
    if (buildQueue->GetCurrentProductionDistrict() != static_cast<GameCore::DistrictTypes>(-1)) { if (buildQueue->GetCurrentProductionDistrict() == plot->GetCityAttributes().GetDistrictType()) return true; return false; }
    return false;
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
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            0xe23b112du, pkUnit->GetComponentID(),
            static_cast<int>(0xb164c04cu));
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() <= 0) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player->EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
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
