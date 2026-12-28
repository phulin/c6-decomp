#include "GameCore/Unit/Commands/ExitFormation.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/ExitFormation.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83160
void ExitFormation::Register() {
    Manager{}.Edit().Register(Create());
}





// Linux XP2 RVA 0x2d83260
bool ExitFormation::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    if (pkUnit->GetFormation()) {
        if (pkUnit->GetFormation()->GetUnitCount() > 1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d83290
void ExitFormation::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    pkUnit->EditFormation()->RemoveUnit(pkUnit->GetID());
    GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner()).EditFormations().Create(pkUnit->GetID());
    GameCore::Unit::Placement::Set(pkUnit, pkUnit->GetLocation(), 1, 0);
    BaseHandler::Start(pkUnit, kCommand);
}



// Linux XP2 RVA 0x2d83320
bool ExitFormation::MakeRequests(Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::EXIT_FORMATION);
    request->pkParameters = {};
    return true;
}

} // namespace GameCore::Unit::Commands
