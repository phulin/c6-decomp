#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline SpreadDissent::ClassParameters* SpreadDissent::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline SpreadDissent* SpreadDissent::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_COMMANDS("Unit_Commands_SpreadDissent.cpp"),
        39, 51, 0) SpreadDissent();
}
}
namespace GameCore::Unit::Commands {
inline SpreadDissent::SpreadDissent() {
    m_uiCommandTypeHash = Types::SPREAD_DISSENT;
}
}
namespace GameCore::Unit::Commands {
inline SharedParameters::InstanceRef SpreadDissent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_COMMANDS("Unit_Commands_SpreadDissent.cpp"),
        203, 51, 0) ClassParameters());
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes SpreadDissent::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
}
}
namespace GameCore::Unit::Commands {
inline bool SpreadDissent::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                             bool bIsExclusionTest, ResultsType* pkResults) {
    bool canStart = false;
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::Context::Globals::GetMap();
    const auto* command = GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash());
    if (!pkUnit || !command) return canStart;

    const auto ability = static_cast<GameCore::UnitAbilityTypes>(
        GameCore::Definitions::GetUnitAbilityDefinitions().FindIndex("ABILITY_SPREAD_DISSENT"));
    if (!pkUnit->HasAbility(ability)) return canStart;
    if (pkUnit->GetActionCharges() <= 0) return canStart;
    canStart = pkUnit->CanMove();
    if (!canStart) return canStart;
    if (bIsExclusionTest) return canStart;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) {
        canStart = false;
        return canStart;
    }

    const auto* map = GameCore::Context::Globals::GetMap();
    bool found = false;
    // Linux XP2 RVA 0x2d91460
    const auto inspectPlot = [pkUnit, &found](const GameCore::Map::Plot::Instance* plot) {
        const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && district->IsCityCenter() && district->GetOwner() != pkUnit->GetOwner())
            found = true;
    };
    map->IterateNeighbors(location, 1, inspectPlot);

    canStart = true;
    if (!found) {
        if (pkResults) {
            Localization::String failure(
                "LOC_UNITCOMMAND_SPREAD_DISSENT_FAILURE_REQUIRES_ENEMY_CITY");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, failure);
        }
        canStart = false;
    }
    return canStart;
}
}
