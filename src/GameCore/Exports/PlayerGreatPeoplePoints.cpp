#include "GameCore/Exports/PlayerGreatPeoplePoints.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fa10
void PlayerGreatPeoplePoints::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8fa20
void* PlayerGreatPeoplePoints::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8fa30
PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints)
    : m_pkPlayerGreatPeoplePoints(pkGreatPeoplePoints), m_pkCachePlayerGreatPeoplePoints(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fa70
PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints)
    : m_pkPlayerGreatPeoplePoints(nullptr), m_pkCachePlayerGreatPeoplePoints(pkGreatPeoplePoints), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fab0
PlayerGreatPeoplePoints::~PlayerGreatPeoplePoints() = default;

// Linux XP2 RVA 0x2c8fac0
void * PlayerGreatPeoplePoints::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerGreatPeoplePoints1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerGreatPeoplePoints1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8fb20
void PlayerGreatPeoplePoints::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c8fb30
GameCore::FixedPoint PlayerGreatPeoplePoints::GetPointsTotal(unsigned int uiGreatPersonClass) {
    /* XP2 assembly
    0x2c8fb30: push   rbx
    0x2c8fb31: mov    rbx,rdi
    0x2c8fb34: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fb38: test   rax,rax
    0x2c8fb3b: je     2c8fb4a
    0x2c8fb3d: mov    rdi,rbx
    0x2c8fb40: mov    rsi,rax
    0x2c8fb43: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x2c8fb48: jmp    2c8fb56
    0x2c8fb4a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fb4e: mov    rdi,rbx
    0x2c8fb51: call   1fb8f58 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x2c8fb56: mov    rax,rbx
    0x2c8fb59: pop    rbx
    0x2c8fb5a: ret
    */
    xp2::unimplemented(0x2c8fb30);
}

// XP2 pending 0x2c8fb60
void PlayerGreatPeoplePoints::SetPointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xValue) {
    /* XP2 assembly
    0x2c8fb60: ret
    */
    xp2::unimplemented(0x2c8fb60);
}

// XP2 pending 0x2c8fb70
void PlayerGreatPeoplePoints::ChangePointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xChange) {
    /* XP2 assembly
    0x2c8fb70: ret
    */
    xp2::unimplemented(0x2c8fb70);
}

// XP2 pending 0x2c8fb80
GameCore::FixedPoint PlayerGreatPeoplePoints::CalculatePointsPerTurn(unsigned int uiGreatPersonClass) {
    /* XP2 assembly
    0x2c8fb80: push   rbx
    0x2c8fb81: mov    rbx,rdi
    0x2c8fb84: mov    rax,QWORD PTR [rsi+0x8]
    0x2c8fb88: test   rax,rax
    0x2c8fb8b: je     2c8fb9a
    0x2c8fb8d: mov    rdi,rbx
    0x2c8fb90: mov    rsi,rax
    0x2c8fb93: call   1fb9460 <GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes)@plt>
    0x2c8fb98: jmp    2c8fba6
    0x2c8fb9a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c8fb9e: mov    rdi,rbx
    0x2c8fba1: call   1fb87d0 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x2c8fba6: mov    rax,rbx
    0x2c8fba9: pop    rbx
    0x2c8fbaa: ret
    */
    xp2::unimplemented(0x2c8fb80);
}

// XP2 pending 0x2c8fbb0
void PlayerGreatPeoplePoints::FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c8fbb0: ret
    */
    xp2::unimplemented(0x2c8fbb0);
}

// Linux XP2 RVA 0x2c8fc00
unsigned int PlayerGreatPeoplePoints::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8fc10
unsigned int PlayerGreatPeoplePoints::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
