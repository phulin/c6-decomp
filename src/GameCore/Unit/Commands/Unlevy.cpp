#include "GameCore/Unit/Commands/Unlevy.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Unlevy.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d91500
void Unlevy::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d91580
Unlevy* Unlevy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Unlevy.cpp",
        26, 51, 0) Unlevy();
}

// Linux XP2 RVA 0x2d915e0
Unlevy::Unlevy() {
    m_uiCommandTypeHash = Types::RELEASE_LEVY;
}

// Linux XP2 RVA 0x2d91600
bool Unlevy::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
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

// Linux XP2 RVA 0x2d916d0
void Unlevy::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    GameCore::Unit::Manager::Edit().ChangeOwner(
        pkUnit, pkUnit->GetOriginalOwner(), false, true, nullptr);
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d915c0
GameCore::UnitCommandTypes Unlevy::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::RELEASE_LEVY);
}

// Linux XP2 RVA 0x2d91740
Request Unlevy::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RELEASE_LEVY);
    return request;
}

} // namespace GameCore::Unit::Commands
