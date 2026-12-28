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

// Linux XP2 RVA 0x2c94330
void UnitOperations::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
