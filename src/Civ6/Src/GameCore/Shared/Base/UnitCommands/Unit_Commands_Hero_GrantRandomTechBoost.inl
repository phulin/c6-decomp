#pragma once

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroGrantRandomTechBoost::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantRandomTechBoost* HeroGrantRandomTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_GrantRandomTechBoost.cpp"),
        36, 51, 0) HeroGrantRandomTechBoost();
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    m_uiCommandTypeHash = Types::RANDOM_TECH_BOOST;
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline HeroBaseHandler::TargetResult HeroGrantRandomTechBoost::AnalyzePlotTarget(
    const GameCore::Unit::Instance* pkUnit, const GameCore::Map::Plot::Instance& kPlot) {
    if (kPlot.IsCity()) {
        const auto plotOwner = kPlot.GetOwner();
        if (plotOwner != pkUnit->GetOwner()) {
            const auto owningCity = kPlot.GetCityAttributes().GetOwningCity();
            const auto* city = City::CManager::GetCity(owningCity);
            const auto& used = city->GetDynamicProperties().GetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
            return used ? HeroBaseHandler::INVALID_CITY_COMMAND_USED : HeroBaseHandler::VALID_CITY;
        }
    }

    const auto improvementType = kPlot.GetImprovementType();
    if (improvementType == static_cast<GameCore::ImprovementTypes>(-1)) return HeroBaseHandler::NO_TARGET;
    const auto campHash = Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP");
    const auto campType = GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(
        GameCore::HashID(static_cast<int>(campHash)));
    if (improvementType != campType) return HeroBaseHandler::NO_TARGET;

    const auto& used = kPlot.GetDynamicProperties().GetVariant(UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH);
    return used ? HeroBaseHandler::INVALID_IMPROVEMENT_COMMAND_USED : HeroBaseHandler::VALID_IMPROVEMENT;
}
}
namespace GameCore::Unit::Commands {
inline Request HeroGrantRandomTechBoost::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RANDOM_TECH_BOOST);
    return request;
}
}
