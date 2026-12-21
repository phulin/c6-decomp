#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d89d70
GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d893e0
void HeroRestoreUnitMoves::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d89460
HeroRestoreUnitMoves* HeroRestoreUnitMoves::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        35, 51, 0) HeroRestoreUnitMoves();
}

// Linux XP2 RVA 0x2d89b20
SharedParameters::InstanceRef HeroRestoreUnitMoves::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        166, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d89d60
const HeroRestoreUnitMoves::ClassParameters* HeroRestoreUnitMoves::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d894d0
HeroRestoreUnitMoves::HeroRestoreUnitMoves() : m_iRange(1) {
    m_uiCommandTypeHash = Types::RESTORE_UNIT_MOVES;
    m_iChargesRequired = 0;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}

} // namespace GameCore::Unit::Commands
