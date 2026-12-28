#include "GameCore/Exports/UnitCommands.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "au/GameCore/Exports/UnitCommands.cpp.h"

namespace GameCore::Exports {


// Linux XP2 RVA 0x2c93ea0
bool UnitCommands::CanStart(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Commands::Types::TypeHash eCommand,
    const ::Data::TypedVariantMap& kParameters,
    bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) const {
    return Cache::Unit::Manager::CanStartCommand(
        kUnit, eCommand, kParameters, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2c93ec0
void UnitCommands::Request(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Commands::Types::TypeHash eCommand,
    const ::Data::TypedVariantMap& kParameters) const {
    Cache::Unit::Manager::RequestCommand(kUnit, eCommand, kParameters);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
UnitCommands::~UnitCommands() = default;
}

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93e90
void UnitCommands::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
