#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.parts/UnitCommands.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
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

// Linux XP2 RVA 0x2c93e90
void UnitCommands::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c93e30
void * UnitCommands::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IUnitCommands1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f10
unsigned int UnitCommands::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

// Linux XP2 RVA 0x2c93e00
UnitCommands::UnitCommands() {
    m_uiRefCount = 1;
}

} // namespace GameCore::Exports
