#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "au/GameCore/Unit/Commands/Delete.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f990
void Delete::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7fa10
Delete* Delete::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.cpp",
        28, 51, 0) Delete();
}

// Linux XP2 RVA 0x2d7fa70
Delete::Delete() {
    m_uiCommandTypeHash = Types::DELETE;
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
