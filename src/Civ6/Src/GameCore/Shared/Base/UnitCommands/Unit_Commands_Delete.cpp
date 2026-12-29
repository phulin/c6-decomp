#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "au/GameCore/Unit/Commands/Delete.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f990
void Delete::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7fa90
bool Delete::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    if (pkUnit->GetDefinition() && pkUnit->GetDefinition()->IsFoundReligion()) return false;
    if (pkUnit->IsLevied()) return false;
    return pkUnit->GetDamage() <= 0;
}

// Linux XP2 RVA 0x2d7fae0
void Delete::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (pkUnit) {
        if (pkUnit->IsGreatPerson()) {
            GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            if (GameCore::Interfaces::ILogFile1* logFile =
                    GameCore::Context::Globals::GetLogging()->GetLogFile(0xcfaa18f0)) {
                logFile->Message("%d, Great Person Deleted, %s, %s, %s, %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    pkUnit->GetGreatPerson().GetIndividualDefinition()->GetGreatPersonIndividualType(),
                    pkUnit->GetGreatPerson().GetClassDefinition()->GetGreatPersonClassType(),
                    "Era TBD", player.GetID());
            }
        }
        const GameCore::PlotCoord location(pkUnit->GetLocation());
        const GameCore::PlayerTypes owner = pkUnit->GetOwner();
        GameCore::Unit::Manager::Edit().Kill(pkUnit, false, static_cast<GameCore::PlayerTypes>(-1));
        GameCore::Rules::Combat::Get().CheckForSiegeNear(location, owner);
    }
}

// Linux XP2 RVA 0x2d7fa50
GameCore::UnitCommandTypes Delete::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::DELETE);
}

// Linux XP2 RVA 0x2d7fc30
Request Delete::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::DELETE);
    return request;
}

} // namespace GameCore::Unit::Commands
