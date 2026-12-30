#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerGreatPeoplePoints_Reflection.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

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

namespace GameCore::Exports {

PlayerGreatPeoplePoints::~PlayerGreatPeoplePoints() = default;

} // namespace GameCore::Exports
