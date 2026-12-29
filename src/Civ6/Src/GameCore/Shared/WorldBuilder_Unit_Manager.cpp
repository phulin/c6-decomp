#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "au/GameCore/WorldBuilder/Unit/Manager.cpp.h"

namespace GameCore::WorldBuilder::Unit {

// Linux XP2 RVA 0x2d74310
GameCore::WorldBuilder::Unit::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetUnitManager();
}

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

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

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

Manager::Manager() = default;

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

void Manager::Initialize() {
    return;
}

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

void Manager::Uninitialize() {
    return;
}

} // namespace GameCore::WorldBuilder::Unit
