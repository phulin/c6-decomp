#include "GameCore/FixedPoint.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerGreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/PlayerGreatPeoplePoints/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerGreatPeoplePoints.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fa30
PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints)
    : m_pkPlayerGreatPeoplePoints(pkGreatPeoplePoints), m_pkCachePlayerGreatPeoplePoints(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fa70
PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints)
    : m_pkPlayerGreatPeoplePoints(nullptr), m_pkCachePlayerGreatPeoplePoints(pkGreatPeoplePoints), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fb20
void PlayerGreatPeoplePoints::Destroy() {
    DecrementReference();
}





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fa10
void PlayerGreatPeoplePoints::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8fa20
void * PlayerGreatPeoplePoints::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8fac0
void * PlayerGreatPeoplePoints::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerGreatPeoplePoints1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerGreatPeoplePoints1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fb80
GameCore::FixedPoint PlayerGreatPeoplePoints::CalculatePointsPerTurn(uint uiGreatPersonClass) {
    if (m_pkPlayerGreatPeoplePoints) return m_pkPlayerGreatPeoplePoints->CalculatePointsPerTurn(static_cast<GameCore::GreatPersonClassTypes>(uiGreatPersonClass));
    return m_pkCachePlayerGreatPeoplePoints->GetPointsPerTurn(static_cast<GameCore::GreatPersonClassTypes>(uiGreatPersonClass));
}

// Linux XP2 RVA 0x2c8fb30
GameCore::FixedPoint PlayerGreatPeoplePoints::GetPointsTotal(uint uiGreatPersonClass) {
    if (m_pkPlayerGreatPeoplePoints) return m_pkPlayerGreatPeoplePoints->GetPointsTotal(static_cast<GameCore::GreatPersonClassTypes>(uiGreatPersonClass));
    return m_pkCachePlayerGreatPeoplePoints->GetPointsTotal(static_cast<GameCore::GreatPersonClassTypes>(uiGreatPersonClass));
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fb70
void PlayerGreatPeoplePoints::ChangePointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xChange) {

}

// Linux XP2 RVA 0x2c8fbb0
void PlayerGreatPeoplePoints::FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer) {

}

// Linux XP2 RVA 0x2c8fb60
void PlayerGreatPeoplePoints::SetPointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xValue) {

}

} // namespace GameCore::Exports
