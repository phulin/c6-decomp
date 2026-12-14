#include "GameCore/Exports/PlayerVisibilityManager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91950
void PlayerVisibilityManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91960
void* PlayerVisibilityManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c91970
PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(pkPlayerVisibilityManager), m_pkCachePlayerVisibilityManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c919b0
PlayerVisibilityManager::PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(nullptr), m_pkCachePlayerVisibilityManager(pkPlayerVisibilityManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c919f0
PlayerVisibilityManager::~PlayerVisibilityManager() = default;

// Linux XP2 RVA 0x2c91a00
void * PlayerVisibilityManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibilityManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibilityManager1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c91a60
void PlayerVisibilityManager::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c91a70
bool PlayerVisibilityManager::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c91a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91a74: test   rax,rax
    0x2c91a77: je     2c91a81
    0x2c91a79: mov    rdi,rax
    0x2c91a7c: jmp    1e1c5c0 <GameCore::Map::Player::Visibility::Manager::IsValid(int, int) const@plt>
    0x2c91a81: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91a85: jmp    1ea7cc0 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91a70);
}

// XP2 pending 0x2c91a90
bool PlayerVisibilityManager::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91a90: push   r14
    0x2c91a92: push   rbx
    0x2c91a93: sub    rsp,0x18
    0x2c91a97: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c91a9b: test   rbx,rbx
    0x2c91a9e: je     2c91aba
    0x2c91aa0: lea    r14,[rsp+0x10]
    0x2c91aa5: mov    rdi,r14
    0x2c91aa8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c91aad: mov    rdi,rbx
    0x2c91ab0: mov    rsi,r14
    0x2c91ab3: call   1ecee40 <GameCore::Map::Player::Visibility::Manager::IsValid(GameCore::PlotCoord) const@plt>
    0x2c91ab8: jmp    2c91ad6
    0x2c91aba: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c91abe: lea    r14,[rsp+0x8]
    0x2c91ac3: mov    rdi,r14
    0x2c91ac6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c91acb: mov    rdi,rbx
    0x2c91ace: mov    rsi,r14
    0x2c91ad1: call   1e0d6b0 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(GameCore::PlotCoord) const@plt>
    0x2c91ad6: add    rsp,0x18
    0x2c91ada: pop    rbx
    0x2c91adb: pop    r14
    0x2c91add: ret
    */
    xp2::unimplemented(0x2c91a90);
}

// XP2 pending 0x2c91ae0
bool PlayerVisibilityManager::IsValid(unsigned int uiPlotIndex) const {
    /* XP2 assembly
    0x2c91ae0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91ae4: test   rax,rax
    0x2c91ae7: je     2c91af1
    0x2c91ae9: mov    rdi,rax
    0x2c91aec: jmp    1ef79c0 <GameCore::Map::Player::Visibility::Manager::IsValid(unsigned int) const@plt>
    0x2c91af1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91af5: jmp    1ee81d0 <GameCore::Cache::Map::Player::Visibility::Manager::IsValid(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91ae0);
}

// XP2 pending 0x2c91b00
bool PlayerVisibilityManager::IsRevealed(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    /* XP2 assembly
    0x2c91b00: push   rbp
    0x2c91b01: push   rbx
    0x2c91b02: push   rax
    0x2c91b03: mov    ebx,ecx
    0x2c91b05: mov    ebp,edx
    0x2c91b07: mov    rax,rdi
    0x2c91b0a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91b0e: test   rdi,rdi
    0x2c91b11: je     2c91b2a
    0x2c91b13: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b18: mov    rdi,rax
    0x2c91b1b: mov    esi,ebp
    0x2c91b1d: mov    edx,ebx
    0x2c91b1f: add    rsp,0x8
    0x2c91b23: pop    rbx
    0x2c91b24: pop    rbp
    0x2c91b25: jmp    1f18480 <GameCore::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2c91b2a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91b2e: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b33: mov    rdi,rax
    0x2c91b36: mov    esi,ebp
    0x2c91b38: mov    edx,ebx
    0x2c91b3a: add    rsp,0x8
    0x2c91b3e: pop    rbx
    0x2c91b3f: pop    rbp
    0x2c91b40: jmp    1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91b00);
}

// XP2 pending 0x2c91b50
bool PlayerVisibilityManager::IsVisible(GameCore::PlayerTypes ePlayer, int iX, int iY) const {
    /* XP2 assembly
    0x2c91b50: push   rbp
    0x2c91b51: push   rbx
    0x2c91b52: push   rax
    0x2c91b53: mov    ebx,ecx
    0x2c91b55: mov    ebp,edx
    0x2c91b57: mov    rax,rdi
    0x2c91b5a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91b5e: test   rdi,rdi
    0x2c91b61: je     2c91b7a
    0x2c91b63: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b68: mov    rdi,rax
    0x2c91b6b: mov    esi,ebp
    0x2c91b6d: mov    edx,ebx
    0x2c91b6f: add    rsp,0x8
    0x2c91b73: pop    rbx
    0x2c91b74: pop    rbp
    0x2c91b75: jmp    1f60d20 <GameCore::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2c91b7a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91b7e: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91b83: mov    rdi,rax
    0x2c91b86: mov    esi,ebp
    0x2c91b88: mov    edx,ebx
    0x2c91b8a: add    rsp,0x8
    0x2c91b8e: pop    rbx
    0x2c91b8f: pop    rbp
    0x2c91b90: jmp    1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91b50);
}

// XP2 pending 0x2c91ba0
bool PlayerVisibilityManager::IsLayerVisible(GameCore::PlayerTypes ePlayer, int iX, int iY, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c91ba0: push   rbp
    0x2c91ba1: push   r14
    0x2c91ba3: push   rbx
    0x2c91ba4: mov    r14d,r8d
    0x2c91ba7: mov    ebp,ecx
    0x2c91ba9: mov    ebx,edx
    0x2c91bab: mov    rax,rdi
    0x2c91bae: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91bb2: test   rdi,rdi
    0x2c91bb5: je     2c91bcf
    0x2c91bb7: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91bbc: mov    rdi,rax
    0x2c91bbf: mov    esi,ebx
    0x2c91bc1: mov    edx,ebp
    0x2c91bc3: mov    ecx,r14d
    0x2c91bc6: pop    rbx
    0x2c91bc7: pop    r14
    0x2c91bc9: pop    rbp
    0x2c91bca: jmp    1f2b9a0 <GameCore::Map::Player::Visibility::Instance::IsLayerVisible(int, int, unsigned int) const@plt>
    0x2c91bcf: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91bd3: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91bd8: mov    rdi,rax
    0x2c91bdb: mov    esi,ebx
    0x2c91bdd: mov    edx,ebp
    0x2c91bdf: mov    ecx,r14d
    0x2c91be2: pop    rbx
    0x2c91be3: pop    r14
    0x2c91be5: pop    rbp
    0x2c91be6: jmp    1f6d890 <GameCore::Cache::Map::Player::Visibility::Instance::IsLayerVisible(int, int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91ba0);
}

// XP2 pending 0x2c91bf0
bool PlayerVisibilityManager::IsVisibleToAnyHuman(int iX, int iY) const {
    /* XP2 assembly
    0x2c91bf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91bf4: test   rax,rax
    0x2c91bf7: je     2c91c01
    0x2c91bf9: mov    rdi,rax
    0x2c91bfc: jmp    1e32a50 <GameCore::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int, int) const@plt>
    0x2c91c01: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91c05: jmp    1e934d0 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91bf0);
}

// XP2 pending 0x2c91c10
bool PlayerVisibilityManager::IsVisibleToAnyPlayer(int iX, int iY) const {
    /* XP2 assembly
    0x2c91c10: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91c14: test   rax,rax
    0x2c91c17: je     2c91c21
    0x2c91c19: mov    rdi,rax
    0x2c91c1c: jmp    1ed0560 <GameCore::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int, int) const@plt>
    0x2c91c21: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91c25: jmp    1eb7dc0 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int, int) const@plt>
    */
    xp2::unimplemented(0x2c91c10);
}

// XP2 pending 0x2c91c30
GameCore::Interfaces::IPlayerVisibility1 * PlayerVisibilityManager::GetVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2c91c30: push   rbp
    0x2c91c31: push   r15
    0x2c91c33: push   r14
    0x2c91c35: push   rbx
    0x2c91c36: push   rax
    0x2c91c37: mov    r15d,esi
    0x2c91c3a: mov    rbx,rdi
    0x2c91c3d: mov    rbp,QWORD PTR [rbx+0x8]
    0x2c91c41: mov    edi,0x20
    0x2c91c46: call   1ea86d0 <GameCore::Exports::PlayerVisibility::operator new(unsigned long)@plt>
    0x2c91c4b: mov    r14,rax
    0x2c91c4e: cmp    rbp,0x0
    0x2c91c52: je     2c91c6d
    0x2c91c54: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91c58: mov    esi,r15d
    0x2c91c5b: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91c60: mov    rdi,r14
    0x2c91c63: mov    rsi,rax
    0x2c91c66: call   1f4b000 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance*)@plt>
    0x2c91c6b: jmp    2c91c84
    0x2c91c6d: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c91c71: mov    esi,r15d
    0x2c91c74: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91c79: mov    rdi,r14
    0x2c91c7c: mov    rsi,rax
    0x2c91c7f: call   1f94a90 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Cache::Map::Player::Visibility::Instance const*)@plt>
    0x2c91c84: mov    rax,r14
    0x2c91c87: add    rsp,0x8
    0x2c91c8b: pop    rbx
    0x2c91c8c: pop    r14
    0x2c91c8e: pop    r15
    0x2c91c90: pop    rbp
    0x2c91c91: ret
    0x2c91c92: jmp    2c91c94
    0x2c91c94: mov    rbp,rax
    0x2c91c97: mov    rdi,r14
    0x2c91c9a: call   1ec61c0 <GameCore::Exports::PlayerVisibility::operator delete(void*)@plt>
    0x2c91c9f: mov    rdi,rbp
    0x2c91ca2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c91c30);
}

// XP2 pending 0x2c91cb0
const GameCore::Interfaces::IPlayerVisibility1 * PlayerVisibilityManager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c91cb0: push   rbp
    0x2c91cb1: push   r15
    0x2c91cb3: push   r14
    0x2c91cb5: push   rbx
    0x2c91cb6: push   rax
    0x2c91cb7: mov    r15d,esi
    0x2c91cba: mov    rbx,rdi
    0x2c91cbd: mov    rbp,QWORD PTR [rbx+0x8]
    0x2c91cc1: mov    edi,0x20
    0x2c91cc6: call   1ea86d0 <GameCore::Exports::PlayerVisibility::operator new(unsigned long)@plt>
    0x2c91ccb: mov    r14,rax
    0x2c91cce: cmp    rbp,0x0
    0x2c91cd2: je     2c91ced
    0x2c91cd4: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c91cd8: mov    esi,r15d
    0x2c91cdb: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91ce0: mov    rdi,r14
    0x2c91ce3: mov    rsi,rax
    0x2c91ce6: call   1f4b000 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance*)@plt>
    0x2c91ceb: jmp    2c91d04
    0x2c91ced: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c91cf1: mov    esi,r15d
    0x2c91cf4: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91cf9: mov    rdi,r14
    0x2c91cfc: mov    rsi,rax
    0x2c91cff: call   1f94a90 <GameCore::Exports::PlayerVisibility::PlayerVisibility(GameCore::Cache::Map::Player::Visibility::Instance const*)@plt>
    0x2c91d04: mov    rax,r14
    0x2c91d07: add    rsp,0x8
    0x2c91d0b: pop    rbx
    0x2c91d0c: pop    r14
    0x2c91d0e: pop    r15
    0x2c91d10: pop    rbp
    0x2c91d11: ret
    0x2c91d12: jmp    2c91d14
    0x2c91d14: mov    rbp,rax
    0x2c91d17: mov    rdi,r14
    0x2c91d1a: call   1ec61c0 <GameCore::Exports::PlayerVisibility::operator delete(void*)@plt>
    0x2c91d1f: mov    rdi,rbp
    0x2c91d22: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c91cb0);
}

// XP2 pending 0x2c91d30
unsigned int PlayerVisibilityManager::GetLayerCount() const {
    /* XP2 assembly
    0x2c91d30: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91d34: test   rax,rax
    0x2c91d37: je     2c91d41
    0x2c91d39: mov    rdi,rax
    0x2c91d3c: jmp    1f00930 <GameCore::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    0x2c91d41: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91d45: jmp    1f51e90 <GameCore::Cache::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    */
    xp2::unimplemented(0x2c91d30);
}

// XP2 pending 0x2c91d50
unsigned int PlayerVisibilityManager::GetLayerIndexID(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2c91d50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c91d54: test   rax,rax
    0x2c91d57: je     2c91d61
    0x2c91d59: mov    rdi,rax
    0x2c91d5c: jmp    1ec95f0 <GameCore::Map::Player::Visibility::Manager::GetLayerIndexID(unsigned int) const@plt>
    0x2c91d61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c91d65: jmp    1faa180 <GameCore::Cache::Map::Player::Visibility::Manager::GetLayerIndexID(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2c91d50);
}

// XP2 pending 0x2c91d70
int PlayerVisibilityManager::GetLayerValue(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, GameCore::VisibilityLayerTypes eLayer) const {
    /* XP2 assembly
    0x2c91d70: push   rbp
    0x2c91d71: push   rbx
    0x2c91d72: push   rax
    0x2c91d73: mov    ebx,ecx
    0x2c91d75: mov    ebp,edx
    0x2c91d77: mov    rax,rdi
    0x2c91d7a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c91d7e: test   rdi,rdi
    0x2c91d81: je     2c91d96
    0x2c91d83: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91d88: mov    rdi,rax
    0x2c91d8b: mov    esi,ebp
    0x2c91d8d: mov    edx,ebx
    0x2c91d8f: call   1f511e0 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x2c91d94: jmp    2c91dab
    0x2c91d96: mov    rdi,QWORD PTR [rax+0x10]
    0x2c91d9a: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2c91d9f: mov    rdi,rax
    0x2c91da2: mov    esi,ebp
    0x2c91da4: mov    edx,ebx
    0x2c91da6: call   1e54a30 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x2c91dab: cwde
    0x2c91dac: add    rsp,0x8
    0x2c91db0: pop    rbx
    0x2c91db1: pop    rbp
    0x2c91db2: ret
    */
    xp2::unimplemented(0x2c91d70);
}

// XP2 pending 0x2c91dc0
int PlayerVisibilityManager::ChangeVisibilityCount(GameCore::PlayerTypes ePlayer, unsigned int uiPlotIndex, int iDelta) {
    /* XP2 assembly
    0x2c91dc0: push   rbp
    0x2c91dc1: push   r15
    0x2c91dc3: push   r14
    0x2c91dc5: push   r12
    0x2c91dc7: push   rbx
    0x2c91dc8: sub    rsp,0x10
    0x2c91dcc: mov    r14d,ecx
    0x2c91dcf: mov    r15d,edx
    0x2c91dd2: mov    ebx,esi
    0x2c91dd4: mov    rbp,QWORD PTR [rdi+0x8]
    0x2c91dd8: test   rbp,rbp
    0x2c91ddb: je     2c91e14
    0x2c91ddd: lea    r12,[rsp+0x8]
    0x2c91de2: mov    rdi,r12
    0x2c91de5: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2c91dea: mov    r8d,0xffffffff
    0x2c91df0: mov    r9d,0x0
    0x2c91df6: mov    rdi,rbp
    0x2c91df9: mov    esi,ebx
    0x2c91dfb: mov    edx,r15d
    0x2c91dfe: mov    ecx,r14d
    0x2c91e01: push   r12
    0x2c91e03: push   0x1
    0x2c91e05: push   0xffffffffffffffff
    0x2c91e07: push   0x0
    0x2c91e09: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x2c91e0e: add    rsp,0x20
    0x2c91e12: jmp    2c91e16
    0x2c91e14: xor    eax,eax
    0x2c91e16: add    rsp,0x10
    0x2c91e1a: pop    rbx
    0x2c91e1b: pop    r12
    0x2c91e1d: pop    r14
    0x2c91e1f: pop    r15
    0x2c91e21: pop    rbp
    0x2c91e22: ret
    */
    xp2::unimplemented(0x2c91dc0);
}

// Linux XP2 RVA 0x2c91e70
unsigned int PlayerVisibilityManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91e80
unsigned int PlayerVisibilityManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
