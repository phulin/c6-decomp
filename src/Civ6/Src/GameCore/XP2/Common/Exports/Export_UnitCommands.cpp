#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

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
