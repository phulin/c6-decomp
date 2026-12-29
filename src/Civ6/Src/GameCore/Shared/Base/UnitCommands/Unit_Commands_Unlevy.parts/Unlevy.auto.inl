#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Unlevy.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline Unlevy* Unlevy::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Unlevy.cpp"),
        26, 51, 0) Unlevy();
}
}
namespace GameCore::Unit::Commands {
inline Unlevy::Unlevy() {
    m_uiCommandTypeHash = Types::RELEASE_LEVY;
}
}
namespace GameCore::Unit::Commands {
inline bool Unlevy::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                      bool bIsExclusionTest, ResultsType* pkResults) {
    if (!pkUnit || !pkUnit->IsLevied() || pkUnit->IsDelayedDeath()) return false;

    const GameCore::PlayerTypes originalOwner = pkUnit->GetOriginalOwner();
    if (originalOwner == pkUnit->GetOwner()) return false;
    if (!Context::Globals::IsPlayerAlive(pkUnit->GetOriginalOwner())) return false;

    const auto* start = pkUnit->GetDynamicProperties().FindVariant(0xa61b2d8cu);
    const auto* duration = pkUnit->GetDynamicProperties().FindVariant(0x22d3a66au);
    if (start && duration &&
        static_cast<int>(*start) + static_cast<int>(*duration) >
            Context::Globals::GetGame()->GetCurrentGameTurn()) return true;
    return false;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes Unlevy::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::RELEASE_LEVY);
}
}
namespace GameCore::Unit::Commands {
inline Request Unlevy::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RELEASE_LEVY);
    return request;
}
}
