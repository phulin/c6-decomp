#include "auto/GameCore/Player/UnitID.inl"
#include "auto/GameCore/Unit/InitializationParameters.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "Platform/Functions.hpp"
#include "GameCore/WorldBuilder/Unit/CommandCreate.hpp"
#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/WorldBuilder/Unit/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Unit/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "au/GameCore/WorldBuilder/Unit/Manager.cpp.h"

namespace GameCore::WorldBuilder::Unit {





} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {



} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::WorldBuilder::Unit {

}

namespace GameCore::WorldBuilder::Unit {

}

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
