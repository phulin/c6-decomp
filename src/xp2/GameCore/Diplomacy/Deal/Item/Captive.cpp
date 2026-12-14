#include "xp2/GameCore/Diplomacy/Deal/Item/Captive.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c6dc50
// XP2 pending 0x2c6dc60
Captive::~Captive() {
    /* XP2 assembly
    0x2c6dc50: jmp    1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2c6dc60: push   rbx
    0x2c6dc61: mov    rbx,rdi
    0x2c6dc64: call   1ebc2b0 <GameCore::Diplomacy::Deal::Item::Captive::~Captive()@plt>
    0x2c6dc69: mov    rdi,rbx
    0x2c6dc6c: pop    rbx
    0x2c6dc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c6dc50);
}

// XP2 pending 0x2c6e390
const char * Captive::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6e390: push   rbp
    0x2c6e391: push   r15
    0x2c6e393: push   r14
    0x2c6e395: push   r12
    0x2c6e397: push   rbx
    0x2c6e398: mov    r14,rdx
    0x2c6e39b: mov    rbx,rsi
    0x2c6e39e: mov    r15,rdi
    0x2c6e3a1: test   rbx,rbx
    0x2c6e3a4: je     2c6e435
    0x2c6e3aa: mov    BYTE PTR [rbx],0x0
    0x2c6e3ad: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6e3b2: mov    esi,DWORD PTR [r15+0x28]
    0x2c6e3b6: mov    rdi,rax
    0x2c6e3b9: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6e3be: test   al,al
    0x2c6e3c0: je     2c6e435
    0x2c6e3c2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6e3c7: mov    esi,DWORD PTR [r15+0x28]
    0x2c6e3cb: mov    rdi,rax
    0x2c6e3ce: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c6e3d3: mov    rdi,rax
    0x2c6e3d6: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x2c6e3db: mov    rbp,rax
    0x2c6e3de: mov    r12d,DWORD PTR [r15+0x2c]
    0x2c6e3e2: mov    rdi,r15
    0x2c6e3e5: call   1f28e20 <GameCore::Diplomacy::Deal::Item::Captive::GetCapturedSpyIndex() const@plt>
    0x2c6e3ea: mov    rdi,rbp
    0x2c6e3ed: mov    esi,r12d
    0x2c6e3f0: mov    edx,eax
    0x2c6e3f2: call   1e0aef0 <GameCore::Player::Espionage::GetCapturedSpy(GameCore::PlayerTypes, int) const@plt>
    0x2c6e3f7: test   rax,rax
    0x2c6e3fa: je     2c6e435
    0x2c6e3fc: mov    ebp,DWORD PTR [rax+0x8]
    0x2c6e3ff: cmp    ebp,0xffffffff
    0x2c6e402: je     2c6e435
    0x2c6e404: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6e409: mov    esi,DWORD PTR [r15+0x2c]
    0x2c6e40d: mov    rdi,rax
    0x2c6e410: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c6e415: mov    rdi,rax
    0x2c6e418: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x2c6e41d: mov    rdi,rax
    0x2c6e420: mov    esi,ebp
    0x2c6e422: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x2c6e427: mov    rdi,rbx
    0x2c6e42a: mov    rsi,r14
    0x2c6e42d: mov    rdx,rax
    0x2c6e430: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6e435: mov    rax,rbx
    0x2c6e438: pop    rbx
    0x2c6e439: pop    r12
    0x2c6e43b: pop    r14
    0x2c6e43d: pop    r15
    0x2c6e43f: pop    rbp
    0x2c6e440: ret
    */
    xp2::unimplemented(0x2c6e390);
}

// XP2 pending 0x2c6e450
const char * Captive::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6e450: mov    rax,QWORD PTR [rdi]
    0x2c6e453: mov    rax,QWORD PTR [rax+0x68]
    0x2c6e457: jmp    rax
    */
    xp2::unimplemented(0x2c6e450);
}

// XP2 pending 0x2c6e460
const char * Captive::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6e460: push   rbx
    0x2c6e461: mov    rbx,rsi
    0x2c6e464: test   rbx,rbx
    0x2c6e467: je     2c6e481
    0x2c6e469: mov    BYTE PTR [rbx],0x0
    0x2c6e46c: lea    rax,[rip+0x30729c]        # 2f7570f <typeinfo name for GameCore::Diplomacy::Deal::Item::Agreements+0x9f>
    0x2c6e473: mov    rdi,rbx
    0x2c6e476: mov    rsi,rdx
    0x2c6e479: mov    rdx,rax
    0x2c6e47c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6e481: mov    rax,rbx
    0x2c6e484: pop    rbx
    0x2c6e485: ret
    */
    xp2::unimplemented(0x2c6e460);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
