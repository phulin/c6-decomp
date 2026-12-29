#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.parts/CommandCreate.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.parts/CommandRemove.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.parts/Manager.auto.inl"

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

} // namespace GameCore::WorldBuilder::Unit
