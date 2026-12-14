#include "GameCore/Exports/PlayerTrade.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90bd0
void PlayerTrade::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c90be0
void* PlayerTrade::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c90bf0
PlayerTrade::PlayerTrade(GameCore::Player::Trade * pkTrade)
    : m_pkPlayerTrade(pkTrade), m_pkCachePlayerTrade(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90c30
PlayerTrade::PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade)
    : m_pkPlayerTrade(nullptr), m_pkCachePlayerTrade(pkTrade), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90c70
PlayerTrade::~PlayerTrade() = default;

// Linux XP2 RVA 0x2c90c80
void * PlayerTrade::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTrade1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTrade1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c90ce0
void PlayerTrade::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c90cf0
int PlayerTrade::GetNumOutgoingRoutes() {
    /* XP2 assembly
    0x2c90cf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90cf4: test   rax,rax
    0x2c90cf7: je     2c90d01
    0x2c90cf9: mov    rdi,rax
    0x2c90cfc: jmp    1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x2c90d01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90d05: jmp    1fb8a48 <GameCore::Cache::Player::Trade::GetNumOutgoingRoutes() const@plt>
    */
    xp2::unimplemented(0x2c90cf0);
}

// XP2 pending 0x2c90d10
int PlayerTrade::GetOutgoingRouteCapacity() {
    /* XP2 assembly
    0x2c90d10: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90d14: test   rax,rax
    0x2c90d17: je     2c90d21
    0x2c90d19: mov    rdi,rax
    0x2c90d1c: jmp    1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x2c90d21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90d25: jmp    1fb8cf0 <GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    */
    xp2::unimplemented(0x2c90d10);
}

// XP2 pending 0x2c90d30
void PlayerTrade::FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c90d30: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c90d34: jmp    1e73160 <GameCore::Cache::Player::Trade::Fill(GameCore::Player::Trade const*, GameCore::PlayerTrade::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c90d30);
}

// Linux XP2 RVA 0x2c90d80
unsigned int PlayerTrade::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c90d90
unsigned int PlayerTrade::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
