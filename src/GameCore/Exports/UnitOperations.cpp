#include "auto/GameCore/Exports/UnitOperations.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IUnitOperations1.hpp"
#include "GameCore/Exports/UnitOperations.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "au/GameCore/Exports/UnitOperations.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94340
bool UnitOperations::CanStart(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters,
    bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) const {
    return Cache::Unit::Manager::CanStartOperation(
        kUnit, eOperation, nullptr, kParameters, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2c94350
void UnitOperations::Request(
    const GameCore::Player::ComponentID& kUnit,
    GameCore::Unit::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters) const {
    Cache::Unit::Manager::RequestOperation(kUnit, eOperation, kParameters);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94330
void UnitOperations::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c942d0
void * UnitOperations::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IUnitOperations1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943a0
unsigned int UnitOperations::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

// Linux XP2 RVA 0x2c942a0
UnitOperations::UnitOperations() {
    m_uiRefCount = 1;
}

} // namespace GameCore::Exports
