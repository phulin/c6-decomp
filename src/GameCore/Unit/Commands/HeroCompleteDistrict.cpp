#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroCompleteDistrict.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84650
void HeroCompleteDistrict::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d846d0
HeroCompleteDistrict* HeroCompleteDistrict::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CompleteDistrict.cpp",
        34, 51, 0) HeroCompleteDistrict();
}

// Linux XP2 RVA 0x2d84740
HeroCompleteDistrict::HeroCompleteDistrict() {
    m_uiCommandTypeHash = Types::COMPLETE_DISTRICT;
    m_iChargesRequired = 2;
    Initialize();
}

// Linux XP2 RVA 0x2d84790
bool HeroCompleteDistrict::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                    bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    bool bValidTarget = false;
    eastl::vector<Localization::String> errors;
    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot) return false;

    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (kPlayer.GetDiplomacy().IsAtWarWith(plot->GetOwner())) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_DISTRICT_AT_WAR");
        errors.push_back(error);
    } else {
        const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
        if (district == nullptr || district->IsComplete()) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_INCOMPLETE_DISTRICT");
            errors.push_back(error);
        } else {
            bValidTarget = true;
        }
    }

    if (!bValidTarget && pkResults) {
        if (errors.size() > 0) {
            for (Localization::String text : errors) {
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
    }

    return bValidTarget || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d84980
void HeroCompleteDistrict::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;

    const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
    if (!district) return;

    if (district->GetType() == static_cast<GameCore::DistrictTypes>(-1)) return;

    city->EditBuildQueue().CreateDistrict(district->GetType(), location, 100);

    GameCore::Reporting::Event::Send(
        0x81748a58u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
