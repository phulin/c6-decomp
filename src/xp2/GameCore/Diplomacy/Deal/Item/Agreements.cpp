#include "xp2/GameCore/Diplomacy/Deal/Item/Agreements.hpp"

namespace xp2::GameCore::Diplomacy::Deal::Item {

// XP2 pending 0x2c6b260
Agreements::~Agreements() {
    /* XP2 assembly
    0x2c6b260: push   rbx
    0x2c6b261: mov    rbx,rdi
    0x2c6b264: call   1e593f0 <GameCore::Diplomacy::Deal::Item::Agreements::~Agreements()@plt>
    0x2c6b269: mov    rdi,rbx
    0x2c6b26c: pop    rbx
    0x2c6b26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c6b260);
}

// XP2 pending 0x2c6b6e0
const char * Agreements::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6b6e0: push   r15
    0x2c6b6e2: push   r14
    0x2c6b6e4: push   rbx
    0x2c6b6e5: mov    r14,rdx
    0x2c6b6e8: mov    r15,rsi
    0x2c6b6eb: mov    rbx,rdi
    0x2c6b6ee: test   r15,r15
    0x2c6b6f1: je     2c6b7ad
    0x2c6b6f7: mov    BYTE PTR [r15],0x0
    0x2c6b6fb: mov    rdi,rbx
    0x2c6b6fe: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6b703: cmp    eax,0x236dda89
    0x2c6b708: jle    2c6b728
    0x2c6b70a: cmp    eax,0x607fb414
    0x2c6b70f: jg     2c6b746
    0x2c6b711: cmp    eax,0x236dda8a
    0x2c6b716: je     2c6b777
    0x2c6b718: cmp    eax,0x580f9d64
    0x2c6b71d: jne    2c6b79b
    0x2c6b71f: lea    rdx,[rip+0x2cc7cc]        # 2f37ef2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x352>
    0x2c6b726: jmp    2c6b7a2
    0x2c6b728: cmp    eax,0xb4f62da2
    0x2c6b72d: je     2c6b780
    0x2c6b72f: cmp    eax,0xf18dfd9a
    0x2c6b734: je     2c6b789
    0x2c6b736: cmp    eax,0x209afa81
    0x2c6b73b: jne    2c6b79b
    0x2c6b73d: lea    rdx,[rip+0x2eeb49]        # 2f5a28d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x7fd>
    0x2c6b744: jmp    2c6b7a2
    0x2c6b746: cmp    eax,0x607fb415
    0x2c6b74b: je     2c6b792
    0x2c6b74d: cmp    eax,0x6932036b
    0x2c6b752: jne    2c6b79b
    0x2c6b754: mov    rax,QWORD PTR [rbx]
    0x2c6b757: mov    rdi,rbx
    0x2c6b75a: call   QWORD PTR [rax+0x58]
    0x2c6b75d: mov    rdi,rax
    0x2c6b760: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6b765: mov    edi,eax
    0x2c6b767: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x2c6b76c: mov    rdi,r15
    0x2c6b76f: mov    rsi,r14
    0x2c6b772: mov    rdx,rax
    0x2c6b775: jmp    2c6b7a8
    0x2c6b777: lea    rdx,[rip+0x2cccda]        # 2f38458 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8b8>
    0x2c6b77e: jmp    2c6b7a2
    0x2c6b780: lea    rdx,[rip+0x309e19]        # 2f755a0 <Serialization::CurrentVersion+0xd8>
    0x2c6b787: jmp    2c6b7a2
    0x2c6b789: lea    rdx,[rip+0x309e03]        # 2f75593 <Serialization::CurrentVersion+0xcb>
    0x2c6b790: jmp    2c6b7a2
    0x2c6b792: lea    rdx,[rip+0x2cc77c]        # 2f37f15 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x375>
    0x2c6b799: jmp    2c6b7a2
    0x2c6b79b: lea    rdx,[rip+0x309e0e]        # 2f755b0 <Serialization::CurrentVersion+0xe8>
    0x2c6b7a2: mov    rdi,r15
    0x2c6b7a5: mov    rsi,r14
    0x2c6b7a8: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6b7ad: mov    rax,r15
    0x2c6b7b0: pop    rbx
    0x2c6b7b1: pop    r14
    0x2c6b7b3: pop    r15
    0x2c6b7b5: ret
    */
    xp2::unimplemented(0x2c6b6e0);
}

// XP2 pending 0x2c6d1b0
const char * Agreements::GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6d1b0: push   r14
    0x2c6d1b2: push   rbx
    0x2c6d1b3: push   rax
    0x2c6d1b4: mov    r14,rdx
    0x2c6d1b7: mov    rbx,rsi
    0x2c6d1ba: test   rbx,rbx
    0x2c6d1bd: je     2c6d1e1
    0x2c6d1bf: mov    BYTE PTR [rbx],0x0
    0x2c6d1c2: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d1c7: mov    edi,eax
    0x2c6d1c9: call   1f4c7e0 <GameCore::Types::GetName(GameCore::AI::DiplomaticActions)@plt>
    0x2c6d1ce: test   rax,rax
    0x2c6d1d1: je     2c6d1e1
    0x2c6d1d3: mov    rdi,rbx
    0x2c6d1d6: mov    rsi,r14
    0x2c6d1d9: mov    rdx,rax
    0x2c6d1dc: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d1e1: mov    rax,rbx
    0x2c6d1e4: add    rsp,0x8
    0x2c6d1e8: pop    rbx
    0x2c6d1e9: pop    r14
    0x2c6d1eb: ret
    */
    xp2::unimplemented(0x2c6d1b0);
}

// XP2 pending 0x2c6d1f0
const char * Agreements::GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6d1f0: push   r14
    0x2c6d1f2: push   rbx
    0x2c6d1f3: push   rax
    0x2c6d1f4: mov    r14,rdx
    0x2c6d1f7: mov    rbx,rsi
    0x2c6d1fa: test   rbx,rbx
    0x2c6d1fd: je     2c6d221
    0x2c6d1ff: mov    BYTE PTR [rbx],0x0
    0x2c6d202: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d207: mov    edi,eax
    0x2c6d209: call   1f91f90 <GameCore::Types::GetDisplayName(GameCore::AI::DiplomaticActions)@plt>
    0x2c6d20e: test   rax,rax
    0x2c6d211: je     2c6d221
    0x2c6d213: mov    rdi,rbx
    0x2c6d216: mov    rsi,r14
    0x2c6d219: mov    rdx,rax
    0x2c6d21c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d221: mov    rax,rbx
    0x2c6d224: add    rsp,0x8
    0x2c6d228: pop    rbx
    0x2c6d229: pop    r14
    0x2c6d22b: ret
    */
    xp2::unimplemented(0x2c6d1f0);
}

// XP2 pending 0x2c6d230
const char * Agreements::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6d230: push   r15
    0x2c6d232: push   r14
    0x2c6d234: push   rbx
    0x2c6d235: mov    r14,rdx
    0x2c6d238: mov    r15,rsi
    0x2c6d23b: mov    rbx,rdi
    0x2c6d23e: test   r15,r15
    0x2c6d241: je     2c6d2bb
    0x2c6d243: mov    BYTE PTR [r15],0x0
    0x2c6d247: mov    rdi,rbx
    0x2c6d24a: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d24f: cmp    eax,0x607fb415
    0x2c6d254: jne    2c6d281
    0x2c6d256: mov    rax,QWORD PTR [rbx]
    0x2c6d259: mov    rdi,rbx
    0x2c6d25c: call   QWORD PTR [rax+0x58]
    0x2c6d25f: mov    rdi,rax
    0x2c6d262: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d267: mov    edi,eax
    0x2c6d269: call   1e08c50 <GameCore::Types::GetName(GameCore::TechTypes)@plt>
    0x2c6d26e: test   rax,rax
    0x2c6d271: je     2c6d281
    0x2c6d273: mov    rdi,r15
    0x2c6d276: mov    rsi,r14
    0x2c6d279: mov    rdx,rax
    0x2c6d27c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d281: mov    rdi,rbx
    0x2c6d284: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d289: cmp    eax,0x6932036b
    0x2c6d28e: jne    2c6d2bb
    0x2c6d290: mov    rax,QWORD PTR [rbx]
    0x2c6d293: mov    rdi,rbx
    0x2c6d296: call   QWORD PTR [rax+0x58]
    0x2c6d299: mov    rdi,rax
    0x2c6d29c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d2a1: mov    edi,eax
    0x2c6d2a3: call   1f5e420 <GameCore::Types::GetName(GameCore::AllianceTypes)@plt>
    0x2c6d2a8: test   rax,rax
    0x2c6d2ab: je     2c6d2bb
    0x2c6d2ad: mov    rdi,r15
    0x2c6d2b0: mov    rsi,r14
    0x2c6d2b3: mov    rdx,rax
    0x2c6d2b6: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d2bb: mov    rax,r15
    0x2c6d2be: pop    rbx
    0x2c6d2bf: pop    r14
    0x2c6d2c1: pop    r15
    0x2c6d2c3: ret
    */
    xp2::unimplemented(0x2c6d230);
}

// XP2 pending 0x2c6d2d0
const char * Agreements::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6d2d0: push   r15
    0x2c6d2d2: push   r14
    0x2c6d2d4: push   rbx
    0x2c6d2d5: mov    r14,rdx
    0x2c6d2d8: mov    r15,rsi
    0x2c6d2db: mov    rbx,rdi
    0x2c6d2de: test   r15,r15
    0x2c6d2e1: je     2c6d3e3
    0x2c6d2e7: mov    BYTE PTR [r15],0x0
    0x2c6d2eb: mov    rdi,rbx
    0x2c6d2ee: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d2f3: cmp    eax,0x607fb415
    0x2c6d2f8: jne    2c6d320
    0x2c6d2fa: mov    rax,QWORD PTR [rbx]
    0x2c6d2fd: mov    rdi,rbx
    0x2c6d300: call   QWORD PTR [rax+0x58]
    0x2c6d303: mov    rdi,rax
    0x2c6d306: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d30b: mov    edi,eax
    0x2c6d30d: call   1ecfdd0 <GameCore::Types::GetDisplayName(GameCore::TechTypes)@plt>
    0x2c6d312: test   rax,rax
    0x2c6d315: jne    2c6d3d5
    0x2c6d31b: jmp    2c6d3e3
    0x2c6d320: mov    rdi,rbx
    0x2c6d323: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d328: cmp    eax,0x236dda8a
    0x2c6d32d: je     2c6d33e
    0x2c6d32f: mov    rdi,rbx
    0x2c6d332: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d337: cmp    eax,0xb4f62da2
    0x2c6d33c: jne    2c6d3a9
    0x2c6d33e: mov    rax,QWORD PTR [rbx]
    0x2c6d341: mov    rdi,rbx
    0x2c6d344: call   QWORD PTR [rax+0x58]
    0x2c6d347: mov    rdi,rax
    0x2c6d34a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d34f: mov    ebx,eax
    0x2c6d351: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6d356: mov    rdi,rax
    0x2c6d359: mov    esi,ebx
    0x2c6d35b: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6d360: test   al,al
    0x2c6d362: je     2c6d3e3
    0x2c6d364: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6d369: mov    rdi,rax
    0x2c6d36c: mov    esi,ebx
    0x2c6d36e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c6d373: mov    rbx,rax
    0x2c6d376: mov    rdi,rbx
    0x2c6d379: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2c6d37e: mov    rdi,rax
    0x2c6d381: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2c6d386: test   rax,rax
    0x2c6d389: jne    2c6d3d5
    0x2c6d38b: mov    rdi,rbx
    0x2c6d38e: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x2c6d393: mov    rdi,rax
    0x2c6d396: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2c6d39b: mov    edi,eax
    0x2c6d39d: call   1f6e1b0 <GameCore::Types::GetName(GameCore::LeaderTypes)@plt>
    0x2c6d3a2: test   rax,rax
    0x2c6d3a5: jne    2c6d3d5
    0x2c6d3a7: jmp    2c6d3e3
    0x2c6d3a9: mov    rdi,rbx
    0x2c6d3ac: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2c6d3b1: cmp    eax,0x6932036b
    0x2c6d3b6: jne    2c6d3e3
    0x2c6d3b8: mov    rax,QWORD PTR [rbx]
    0x2c6d3bb: mov    rdi,rbx
    0x2c6d3be: call   QWORD PTR [rax+0x58]
    0x2c6d3c1: mov    rdi,rax
    0x2c6d3c4: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c6d3c9: mov    edi,eax
    0x2c6d3cb: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x2c6d3d0: test   rax,rax
    0x2c6d3d3: je     2c6d3e3
    0x2c6d3d5: mov    rdi,r15
    0x2c6d3d8: mov    rsi,r14
    0x2c6d3db: mov    rdx,rax
    0x2c6d3de: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6d3e3: mov    rax,r15
    0x2c6d3e6: pop    rbx
    0x2c6d3e7: pop    r14
    0x2c6d3e9: pop    r15
    0x2c6d3eb: ret
    */
    xp2::unimplemented(0x2c6d2d0);
}

} // namespace xp2::GameCore::Diplomacy::Deal::Item
