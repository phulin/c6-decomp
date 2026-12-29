#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroGrantEnvoy::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantEnvoy::HeroGrantEnvoy() : m_iSuzerainFaith(1) {
    m_uiCommandTypeHash = Types::GRANT_ENVOY;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iSuzerainFaith = static_cast<int>(command->GetProperty(0xd96c32eu));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline HeroGrantEnvoy* HeroGrantEnvoy::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_GrantEnvoy.cpp"),
        35, 51, 0) HeroGrantEnvoy();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroGrantEnvoy::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                              bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    eastl::vector<Localization::String> errors;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    bool canStart = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot) continue;

        const auto result = AnalyzePlotTarget(pkUnit, *plot);
        if (result == VALID_CITY || result == VALID_IMPROVEMENT) {
            canStart = true;
            break;
        }
        if (result == INVALID_CITY_AT_WAR) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_CITY_AT_WAR");
            errors.push_back(error);
        }
    }

    if (!canStart && pkResults) {
        if (errors.size()) {
            auto error = errors.begin();
            const auto end = errors.end();
            for (; error != end; ++error) {
                Localization::String text(*error);
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        } else {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, error);
        }
    }
    return canStart || bIsExclusionTest;
}
}
