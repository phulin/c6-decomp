#include "GameCore/Exports/PlayerTreasury.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90db0
void PlayerTreasury::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c90dc0
void* PlayerTreasury::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c90dd0
PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(pkTreasury), m_pkCachePlayerTreasury(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90e10
PlayerTreasury::PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(nullptr), m_pkCachePlayerTreasury(pkTreasury), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90e50
PlayerTreasury::~PlayerTreasury() = default;

// Linux XP2 RVA 0x2c90e60
void * PlayerTreasury::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTreasury1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTreasury1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c90ec0
void PlayerTreasury::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c90ed0
GameCore::FixedPoint PlayerTreasury::GetGoldYield() const {
    /* XP2 assembly
    0x2c90ed0: push   rbx
    0x2c90ed1: mov    rbx,rdi
    0x2c90ed4: mov    rax,QWORD PTR [rsi+0x8]
    0x2c90ed8: test   rax,rax
    0x2c90edb: je     2c90eea
    0x2c90edd: mov    rdi,rbx
    0x2c90ee0: mov    rsi,rax
    0x2c90ee3: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x2c90ee8: jmp    2c90ef6
    0x2c90eea: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c90eee: mov    rdi,rbx
    0x2c90ef1: call   1fb8db8 <GameCore::Cache::Player::Treasury::GetGoldYield() const@plt>
    0x2c90ef6: mov    rax,rbx
    0x2c90ef9: pop    rbx
    0x2c90efa: ret
    */
    xp2::unimplemented(0x2c90ed0);
}

// XP2 pending 0x2c90f00
GameCore::FixedPoint PlayerTreasury::GetGoldBalance() const {
    /* XP2 assembly
    0x2c90f00: push   rbx
    0x2c90f01: mov    rbx,rdi
    0x2c90f04: mov    rax,QWORD PTR [rsi+0x8]
    0x2c90f08: test   rax,rax
    0x2c90f0b: je     2c90f1a
    0x2c90f0d: mov    rdi,rbx
    0x2c90f10: mov    rsi,rax
    0x2c90f13: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2c90f18: jmp    2c90f26
    0x2c90f1a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c90f1e: mov    rdi,rbx
    0x2c90f21: call   1fb8b80 <GameCore::Cache::Player::Treasury::GetGoldBalance() const@plt>
    0x2c90f26: mov    rax,rbx
    0x2c90f29: pop    rbx
    0x2c90f2a: ret
    */
    xp2::unimplemented(0x2c90f00);
}

// XP2 pending 0x2c90f30
int PlayerTreasury::GetTotalMaintenance() const {
    /* XP2 assembly
    0x2c90f30: push   rbx
    0x2c90f31: sub    rsp,0x10
    0x2c90f35: mov    rsi,QWORD PTR [rdi+0x8]
    0x2c90f39: test   rsi,rsi
    0x2c90f3c: je     2c90f59
    0x2c90f3e: lea    rbx,[rsp+0x8]
    0x2c90f43: mov    rdi,rbx
    0x2c90f46: call   1fb8cf8 <GameCore::Player::Treasury::GetTotalMaintenance() const@plt>
    0x2c90f4b: mov    rdi,rbx
    0x2c90f4e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c90f53: add    rsp,0x10
    0x2c90f57: pop    rbx
    0x2c90f58: ret
    0x2c90f59: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90f5d: add    rsp,0x10
    0x2c90f61: pop    rbx
    0x2c90f62: jmp    1fb9428 <GameCore::Cache::Player::Treasury::GetTotalMaintenance() const@plt>
    */
    xp2::unimplemented(0x2c90f30);
}

// XP2 pending 0x2c90f70
int PlayerTreasury::GetBuildingMaintenance() const {
    /* XP2 assembly
    0x2c90f70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90f74: test   rax,rax
    0x2c90f77: je     2c90f81
    0x2c90f79: mov    rdi,rax
    0x2c90f7c: jmp    1fb9330 <GameCore::Player::Treasury::GetBuildingMaintenance() const@plt>
    0x2c90f81: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90f85: jmp    1fb8e60 <GameCore::Cache::Player::Treasury::GetBuildingMaintenance() const@plt>
    */
    xp2::unimplemented(0x2c90f70);
}

// XP2 pending 0x2c90f90
int PlayerTreasury::GetDistrictMaintenance() const {
    /* XP2 assembly
    0x2c90f90: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90f94: test   rax,rax
    0x2c90f97: je     2c90fa1
    0x2c90f99: mov    rdi,rax
    0x2c90f9c: jmp    1fb8bf8 <GameCore::Player::Treasury::GetDistrictMaintenance() const@plt>
    0x2c90fa1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90fa5: jmp    1fb90f0 <GameCore::Cache::Player::Treasury::GetDistrictMaintenance() const@plt>
    */
    xp2::unimplemented(0x2c90f90);
}

// XP2 pending 0x2c90fb0
int PlayerTreasury::GetUnitMaintenance() const {
    /* XP2 assembly
    0x2c90fb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90fb4: test   rax,rax
    0x2c90fb7: je     2c90fc1
    0x2c90fb9: mov    rdi,rax
    0x2c90fbc: jmp    1fb8b10 <GameCore::Player::Treasury::GetUnitMaintenance() const@plt>
    0x2c90fc1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90fc5: jmp    1fb9780 <GameCore::Cache::Player::Treasury::GetUnitMaintenance() const@plt>
    */
    xp2::unimplemented(0x2c90fb0);
}

// XP2 pending 0x2c90fd0
int PlayerTreasury::GetWMDMaintenance() const {
    /* XP2 assembly
    0x2c90fd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90fd4: test   rax,rax
    0x2c90fd7: je     2c90fe1
    0x2c90fd9: mov    rdi,rax
    0x2c90fdc: jmp    1fb8b20 <GameCore::Player::Treasury::GetWMDMaintenance() const@plt>
    0x2c90fe1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90fe5: jmp    1fb9680 <GameCore::Cache::Player::Treasury::GetWMDMaintenance() const@plt>
    */
    xp2::unimplemented(0x2c90fd0);
}

// XP2 pending 0x2c90ff0
bool PlayerTreasury::CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x2c90ff0: push   rbp
    0x2c90ff1: push   r15
    0x2c90ff3: push   r14
    0x2c90ff5: push   rbx
    0x2c90ff6: push   rax
    0x2c90ff7: mov    r14d,ecx
    0x2c90ffa: mov    ebp,edx
    0x2c90ffc: mov    r15d,esi
    0x2c90fff: mov    rbx,rdi
    0x2c91002: mov    rdi,rsp
    0x2c91005: mov    esi,ebp
    0x2c91007: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2c9100c: cmp    QWORD PTR [rbx+0x8],0x0
    0x2c91011: je     2c91030
    0x2c91013: mov    edi,DWORD PTR [rsp]
    0x2c91016: call   1f45e20 <GameCore::BuildingTypes GameCore::Types::GetIndexT<GameCore::BuildingTypes>(GameCore::HashID)@plt>
    0x2c9101b: cmp    eax,0xffffffff
    0x2c9101e: je     2c91043
    0x2c91020: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91024: mov    esi,r15d
    0x2c91027: mov    edx,eax
    0x2c91029: call   1ed1730 <GameCore::Player::Treasury::CanAffordBuilding(unsigned int, GameCore::BuildingTypes) const@plt>
    0x2c9102e: jmp    2c91061
    0x2c91030: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c91034: mov    esi,r15d
    0x2c91037: mov    edx,ebp
    0x2c91039: mov    ecx,r14d
    0x2c9103c: call   1e94c90 <GameCore::Cache::Player::Treasury::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x2c91041: jmp    2c91061
    0x2c91043: mov    edi,DWORD PTR [rsp]
    0x2c91046: call   1ec9f00 <GameCore::UnitTypes GameCore::Types::GetIndexT<GameCore::UnitTypes>(GameCore::HashID)@plt>
    0x2c9104b: cmp    eax,0xffffffff
    0x2c9104e: je     2c9106c
    0x2c91050: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91054: mov    esi,r15d
    0x2c91057: mov    edx,eax
    0x2c91059: mov    ecx,r14d
    0x2c9105c: call   1e3d290 <GameCore::Player::Treasury::CanAffordUnit(unsigned int, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x2c91061: add    rsp,0x8
    0x2c91065: pop    rbx
    0x2c91066: pop    r14
    0x2c91068: pop    r15
    0x2c9106a: pop    rbp
    0x2c9106b: ret
    0x2c9106c: xor    eax,eax
    0x2c9106e: jmp    2c91061
    */
    xp2::unimplemented(0x2c90ff0);
}

// XP2 pending 0x2c91070
void PlayerTreasury::FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const {
    /* XP2 assembly
    0x2c91070: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c91074: jmp    1f45f80 <GameCore::Cache::Player::Treasury::Fill(GameCore::Player::Treasury const*, GameCore::PlayerTreasury::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c91070);
}

// Linux XP2 RVA 0x2c910c0
unsigned int PlayerTreasury::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c910d0
unsigned int PlayerTreasury::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
