#include "GameCore/Unit/Commands/Upgrade.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d91830
GameCore::Unit::Commands::Upgrade * Upgrade::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.cpp",
        34, 51, 0) Upgrade();
}

// Linux XP2 RVA 0x2d917b0
void Upgrade::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d91890
Upgrade::Upgrade() {
    m_uiCommandTypeHash = Types::UPGRADE;
}

// Linux XP2 RVA 0x2d918b0
bool Upgrade::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return pkUnit && pkUnit->CanMove() &&
           GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(pkUnit, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2d91fa0
SharedParameters::InstanceRef Upgrade::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.cpp",
        202, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d91870
GameCore::UnitCommandTypes Upgrade::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::UPGRADE);
}

// Linux XP2 RVA 0x2d91f10
bool Upgrade::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::UPGRADE);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d92030
Upgrade::ClassParameters* Upgrade::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
