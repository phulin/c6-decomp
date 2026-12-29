#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Serializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Assert.h"
#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d73b80
bool BaseCommand::IsValidID() const {
    const auto valid = m_eID.IsValid();
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (!valid || !instance.IsValid(m_eID.GetPlayer()) || !GameCore::Unit::CManager::GetUnit(m_eID)) return false;
    return true;
}

// Linux XP2 RVA 0x2d73be0
bool BaseCommand::IsValidPlayer() const {
    auto& instance = GameCore::Player::Manager::GetInstance();
    return instance.IsValid(m_eID.GetPlayer());
}

// Linux XP2 RVA 0x2d73d20
const char * CommandCreate::GetName() const {
    return "Create Unit";
}

// Linux XP2 RVA 0x2d73d30
bool CommandCreate::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d73dc0
bool CommandCreate::CanUndo() const {
    return IsValidID();
}

// Linux XP2 RVA 0x2d73cc0
CommandCreate::CommandCreate(GameCore::Unit::Instance * pkUnit) : GameCore::WorldBuilder::Unit::BaseCommand(pkUnit) {
    if (pkUnit) m_kLocation = pkUnit->GetLocation();
}

// Linux XP2 RVA 0x2d73ef0
const char * CommandRemove::GetName() const {
    return "Remove Unit";
}

// Linux XP2 RVA 0x2d73f00
bool CommandRemove::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d73f40
bool CommandRemove::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d74310
GameCore::WorldBuilder::Unit::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetUnitManager();
}

// Linux XP2 RVA 0x2d74020
GameCore::Player::UnitID Manager::Create(GameCore::UnitTypes eUnit, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (instance.IsValid(eOwner)) {
        auto& units = instance.GetPlayer(eOwner).EditUnits();
        GameCore::Unit::InitializationParameters initializationParameters;
        initializationParameters.m_eUnitTypeHash = static_cast<uint>(eUnit);
        auto* create = units.Create(initializationParameters, kLocation.x, kLocation.y, nullptr);
        if (create) {
            auto* commandCreate = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.cpp", 247, 51, 0) GameCore::WorldBuilder::Unit::CommandCreate(create);
            auto& instance2 = GameCore::WorldBuilder::Command::Manager::GetInstance();
            instance2.Add(commandCreate);
            return create->GetComponentID();
        }
        return GameCore::Player::UnitID();
    }
    return GameCore::Player::UnitID();
}

Manager::Manager() = default;

void Manager::Initialize() {
    return;
}

void Manager::Uninitialize() {
    return;
}

Manager::~Manager() = default;

} // namespace GameCore::WorldBuilder::Unit
