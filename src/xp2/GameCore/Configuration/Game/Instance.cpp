#include "xp2/GameCore/Configuration/Game/Instance.hpp"

namespace xp2::GameCore::Configuration::Game {

// XP2 pending 0x28e45f0
Instance::Instance(xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> * pkVariants, bool bOwnsValues) {
    /* XP2 assembly
    0x28e45f0: push   rbp
    0x28e45f1: push   r15
    0x28e45f3: push   r14
    0x28e45f5: push   r13
    0x28e45f7: push   r12
    0x28e45f9: push   rbx
    0x28e45fa: push   rax
    0x28e45fb: mov    r12d,edx
    0x28e45fe: mov    r13,rsi
    0x28e4601: mov    rbx,rdi
    0x28e4604: call   1f18200 <Data::TypedVariantManager::TypedVariantManager()@plt>
    0x28e4609: lea    rbp,[rbx+0x90]
    0x28e4610: mov    rdi,rbp
    0x28e4613: call   1ee4bc0 <eastl::fixed_vector<GameCore::Configuration::Player::Instance, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x28e4618: lea    rdi,[rbx+0x8b8]
    0x28e461f: mov    QWORD PTR [rsp],rbp
    0x28e4623: call   1e7bf00 <GameCore::Configuration::Player::Instance::Instance()@plt>
    0x28e4628: lea    r15,[rbx+0x8d8]
    0x28e462f: mov    rdi,r15
    0x28e4632: call   1e2d780 <eastl::fixed_vector<GameCore::PlayerTypes, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x28e4637: lea    rbp,[rbx+0xa00]
    0x28e463e: mov    rdi,rbp
    0x28e4641: call   1ed2b20 <eastl::fixed_vector<GameCore::Configuration::Player::Instance const*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x28e4646: lea    rdi,[rbx+0xc28]
    0x28e464d: call   1ef53b0 <GameCore::Configuration::Map::Instance::Instance()@plt>
    0x28e4652: lea    r14,[rbx+0xc38]
    0x28e4659: mov    rdi,r14
    0x28e465c: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e4661: mov    QWORD PTR [rbx+0x80],r13
    0x28e4668: mov    BYTE PTR [rbx+0xc90],r12b
    0x28e466f: mov    rdi,rbx
    0x28e4672: call   1e7fd40 <GameCore::Configuration::Game::Instance::Initialize()@plt>
    0x28e4677: add    rsp,0x8
    0x28e467b: pop    rbx
    0x28e467c: pop    r12
    0x28e467e: pop    r13
    0x28e4680: pop    r14
    0x28e4682: pop    r15
    0x28e4684: pop    rbp
    0x28e4685: ret
    0x28e4686: mov    r12,rax
    0x28e4689: mov    rdi,r14
    0x28e468c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x28e4691: jmp    28e46a0
    0x28e4693: mov    r12,rax
    0x28e4696: jmp    28e46a8
    0x28e4698: mov    r12,rax
    0x28e469b: jmp    28e46be
    0x28e469d: mov    r12,rax
    0x28e46a0: mov    rdi,rbp
    0x28e46a3: call   1e680d0 <eastl::vector<GameCore::Configuration::Player::Instance const*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x28e46a8: mov    rdi,r15
    0x28e46ab: call   1ee08f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x28e46b0: jmp    28e46b5
    0x28e46b2: mov    r12,rax
    0x28e46b5: mov    rdi,QWORD PTR [rsp]
    0x28e46b9: call   1e5e600 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x28e46be: mov    rdi,rbx
    0x28e46c1: call   1fb8ed8 <Data::VariantManager::~VariantManager()@plt>
    0x28e46c6: mov    rdi,r12
    0x28e46c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28e45f0);
}

// XP2 pending 0x28e4730
xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> * Instance::DisconnectValues() {
    /* XP2 assembly
    0x28e4730: push   rbx
    0x28e4731: mov    rbx,QWORD PTR [rdi+0x80]
    0x28e4738: xorps  xmm0,xmm0
    0x28e473b: movups XMMWORD PTR [rdi+0x80],xmm0
    0x28e4742: call   1e7fd40 <GameCore::Configuration::Game::Instance::Initialize()@plt>
    0x28e4747: mov    rax,rbx
    0x28e474a: pop    rbx
    0x28e474b: ret
    */
    xp2::unimplemented(0x28e4730);
}

// XP2 pending 0x28e4750
const char * Instance::GetRuleSet() const {
    /* XP2 assembly
    0x28e4750: push   rax
    0x28e4751: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4758: mov    rax,QWORD PTR [rdi]
    0x28e475b: mov    rcx,QWORD PTR [rip+0x122a46e]        # 3b0ebd0 <GameCore::Configuration::Game::Key_RuleSet-0xf4ff8>
    0x28e4762: mov    esi,DWORD PTR [rcx]
    0x28e4764: call   QWORD PTR [rax+0x70]
    0x28e4767: mov    rdi,rax
    0x28e476a: pop    rax
    0x28e476b: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    xp2::unimplemented(0x28e4750);
}

// XP2 pending 0x28e4770
void Instance::SetRuleSet(const char * pszRuleset) {
    /* XP2 assembly
    0x28e4770: mov    rax,rsi
    0x28e4773: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e477a: test   rax,rax
    0x28e477d: je     28e4797
    0x28e477f: mov    rcx,QWORD PTR [rdi]
    0x28e4782: mov    rcx,QWORD PTR [rcx+0xb8]
    0x28e4789: mov    rdx,QWORD PTR [rip+0x122a440]        # 3b0ebd0 <GameCore::Configuration::Game::Key_RuleSet-0xf4ff8>
    0x28e4790: mov    esi,DWORD PTR [rdx]
    0x28e4792: mov    rdx,rax
    0x28e4795: jmp    rcx
    0x28e4797: mov    rax,QWORD PTR [rdi]
    0x28e479a: mov    rax,QWORD PTR [rax+0x148]
    0x28e47a1: mov    rcx,QWORD PTR [rip+0x122a428]        # 3b0ebd0 <GameCore::Configuration::Game::Key_RuleSet-0xf4ff8>
    0x28e47a8: mov    esi,DWORD PTR [rcx]
    0x28e47aa: jmp    rax
    */
    xp2::unimplemented(0x28e4770);
}

// XP2 pending 0x28e4850
GameCore::TurnTimerTypes Instance::GetTurnTimerType() const {
    /* XP2 assembly
    0x28e4850: push   rax
    0x28e4851: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4858: mov    rax,QWORD PTR [rdi]
    0x28e485b: mov    rcx,QWORD PTR [rip+0x123191e]        # 3b16180 <GameCore::Configuration::Game::Key_TurnTimerType-0xeda5c>
    0x28e4862: mov    esi,DWORD PTR [rcx]
    0x28e4864: call   QWORD PTR [rax+0x70]
    0x28e4867: mov    rdi,rax
    0x28e486a: pop    rax
    0x28e486b: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    */
    xp2::unimplemented(0x28e4850);
}

// XP2 pending 0x28e4d20
bool Instance::IsLAN() const {
    /* XP2 assembly
    0x28e4d20: push   rax
    0x28e4d21: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4d28: mov    rax,QWORD PTR [rdi]
    0x28e4d2b: mov    rcx,QWORD PTR [rip+0x1239e06]        # 3b1eb38 <GameCore::Configuration::Game::Key_GameMode-0xe50c8>
    0x28e4d32: mov    esi,DWORD PTR [rcx]
    0x28e4d34: call   QWORD PTR [rax+0x70]
    0x28e4d37: mov    rdi,rax
    0x28e4d3a: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x28e4d3f: cmp    eax,0x138409a
    0x28e4d44: sete   al
    0x28e4d47: pop    rcx
    0x28e4d48: ret
    */
    xp2::unimplemented(0x28e4d20);
}

// XP2 pending 0x28e4e60
GameCore::Configuration::GameModeTypes Instance::GetGameMode() const {
    /* XP2 assembly
    0x28e4e60: push   rax
    0x28e4e61: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4e68: mov    rax,QWORD PTR [rdi]
    0x28e4e6b: mov    rcx,QWORD PTR [rip+0x1239cc6]        # 3b1eb38 <GameCore::Configuration::Game::Key_GameMode-0xe50c8>
    0x28e4e72: mov    esi,DWORD PTR [rcx]
    0x28e4e74: call   QWORD PTR [rax+0x70]
    0x28e4e77: mov    rdi,rax
    0x28e4e7a: pop    rax
    0x28e4e7b: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    */
    xp2::unimplemented(0x28e4e60);
}

// XP2 pending 0x28e4f50
unsigned int Instance::GetAvailablePlayerCount() const {
    /* XP2 assembly
    0x28e4f50: push   rbp
    0x28e4f51: push   r14
    0x28e4f53: push   rbx
    0x28e4f54: mov    rbp,rdi
    0x28e4f57: add    rbp,0x90
    0x28e4f5e: mov    rdi,rbp
    0x28e4f61: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e4f66: mov    rbx,rax
    0x28e4f69: mov    rdi,rbp
    0x28e4f6c: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e4f71: mov    r14,rax
    0x28e4f74: xor    ebp,ebp
    0x28e4f76: cmp    rbx,r14
    0x28e4f79: je     28e4f96
    0x28e4f7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e4f80: mov    rdi,rbx
    0x28e4f83: call   1e732a0 <GameCore::Configuration::Player::Instance::IsAvailable() const@plt>
    0x28e4f88: movzx  eax,al
    0x28e4f8b: add    ebp,eax
    0x28e4f8d: add    rbx,0x20
    0x28e4f91: cmp    r14,rbx
    0x28e4f94: jne    28e4f80
    0x28e4f96: mov    eax,ebp
    0x28e4f98: pop    rbx
    0x28e4f99: pop    r14
    0x28e4f9b: pop    rbp
    0x28e4f9c: ret
    */
    xp2::unimplemented(0x28e4f50);
}

// XP2 pending 0x28e5080
unsigned int Instance::GetInUsePlayerCount() const {
    /* XP2 assembly
    0x28e5080: push   rbp
    0x28e5081: push   r14
    0x28e5083: push   rbx
    0x28e5084: mov    rbp,rdi
    0x28e5087: add    rbp,0x90
    0x28e508e: mov    rdi,rbp
    0x28e5091: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e5096: mov    rbx,rax
    0x28e5099: mov    rdi,rbp
    0x28e509c: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e50a1: mov    r14,rax
    0x28e50a4: xor    ebp,ebp
    0x28e50a6: cmp    rbx,r14
    0x28e50a9: je     28e50c6
    0x28e50ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e50b0: mov    rdi,rbx
    0x28e50b3: call   1f52cc0 <GameCore::Configuration::Player::Instance::IsInUse() const@plt>
    0x28e50b8: movzx  eax,al
    0x28e50bb: add    ebp,eax
    0x28e50bd: add    rbx,0x20
    0x28e50c1: cmp    r14,rbx
    0x28e50c4: jne    28e50b0
    0x28e50c6: mov    eax,ebp
    0x28e50c8: pop    rbx
    0x28e50c9: pop    r14
    0x28e50cb: pop    rbp
    0x28e50cc: ret
    */
    xp2::unimplemented(0x28e5080);
}

// XP2 pending 0x28e50d0
unsigned int Instance::GetHumanPlayerCount() const {
    /* XP2 assembly
    0x28e50d0: push   rbp
    0x28e50d1: push   r14
    0x28e50d3: push   rbx
    0x28e50d4: mov    rbp,rdi
    0x28e50d7: add    rbp,0x90
    0x28e50de: mov    rdi,rbp
    0x28e50e1: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e50e6: mov    rbx,rax
    0x28e50e9: mov    rdi,rbp
    0x28e50ec: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e50f1: mov    r14,rax
    0x28e50f4: xor    ebp,ebp
    0x28e50f6: cmp    rbx,r14
    0x28e50f9: je     28e5116
    0x28e50fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e5100: mov    rdi,rbx
    0x28e5103: call   1f363a0 <GameCore::Configuration::Player::Instance::IsHuman() const@plt>
    0x28e5108: movzx  eax,al
    0x28e510b: add    ebp,eax
    0x28e510d: add    rbx,0x20
    0x28e5111: cmp    r14,rbx
    0x28e5114: jne    28e5100
    0x28e5116: mov    eax,ebp
    0x28e5118: pop    rbx
    0x28e5119: pop    r14
    0x28e511b: pop    rbp
    0x28e511c: ret
    */
    xp2::unimplemented(0x28e50d0);
}

// XP2 pending 0x28e5120
unsigned int Instance::GetAIPlayerCount() const {
    /* XP2 assembly
    0x28e5120: push   rbp
    0x28e5121: push   r14
    0x28e5123: push   rbx
    0x28e5124: mov    rbp,rdi
    0x28e5127: add    rbp,0x90
    0x28e512e: mov    rdi,rbp
    0x28e5131: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e5136: mov    rbx,rax
    0x28e5139: mov    rdi,rbp
    0x28e513c: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e5141: mov    r14,rax
    0x28e5144: xor    ebp,ebp
    0x28e5146: cmp    rbx,r14
    0x28e5149: je     28e5166
    0x28e514b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e5150: mov    rdi,rbx
    0x28e5153: call   1f29970 <GameCore::Configuration::Player::Instance::IsAI() const@plt>
    0x28e5158: movzx  eax,al
    0x28e515b: add    ebp,eax
    0x28e515d: add    rbx,0x20
    0x28e5161: cmp    r14,rbx
    0x28e5164: jne    28e5150
    0x28e5166: mov    eax,ebp
    0x28e5168: pop    rbx
    0x28e5169: pop    r14
    0x28e516b: pop    rbp
    0x28e516c: ret
    */
    xp2::unimplemented(0x28e5120);
}

// XP2 pending 0x28e51c0
unsigned int Instance::GetObserverCount() const {
    /* XP2 assembly
    0x28e51c0: push   rbp
    0x28e51c1: push   r14
    0x28e51c3: push   rbx
    0x28e51c4: mov    rbp,rdi
    0x28e51c7: add    rbp,0x90
    0x28e51ce: mov    rdi,rbp
    0x28e51d1: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e51d6: mov    rbx,rax
    0x28e51d9: mov    rdi,rbp
    0x28e51dc: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e51e1: mov    r14,rax
    0x28e51e4: xor    ebp,ebp
    0x28e51e6: cmp    rbx,r14
    0x28e51e9: je     28e5206
    0x28e51eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e51f0: mov    rdi,rbx
    0x28e51f3: call   1e0b900 <GameCore::Configuration::Player::Instance::IsObserver() const@plt>
    0x28e51f8: movzx  eax,al
    0x28e51fb: add    ebp,eax
    0x28e51fd: add    rbx,0x20
    0x28e5201: cmp    r14,rbx
    0x28e5204: jne    28e51f0
    0x28e5206: mov    eax,ebp
    0x28e5208: pop    rbx
    0x28e5209: pop    r14
    0x28e520b: pop    rbp
    0x28e520c: ret
    */
    xp2::unimplemented(0x28e51c0);
}

// XP2 pending 0x28e5210
bool Instance::IsValidTeam(GameCore::TeamTypes eTeam) const {
    /* XP2 assembly
    0x28e5210: push   rbp
    0x28e5211: push   r14
    0x28e5213: push   rbx
    0x28e5214: mov    r14d,esi
    0x28e5217: mov    rbp,rdi
    0x28e521a: add    rbp,0x90
    0x28e5221: mov    rdi,rbp
    0x28e5224: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e5229: mov    rbx,rax
    0x28e522c: mov    rdi,rbp
    0x28e522f: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e5234: mov    rbp,rax
    0x28e5237: cmp    rbx,rbp
    0x28e523a: je     28e5262
    0x28e523c: nop    DWORD PTR [rax+0x0]
    0x28e5240: mov    rdi,rbx
    0x28e5243: call   1f3fa80 <GameCore::Configuration::Player::Instance::IsParticipant() const@plt>
    0x28e5248: test   al,al
    0x28e524a: je     28e5259
    0x28e524c: mov    rdi,rbx
    0x28e524f: call   1f315f0 <GameCore::Configuration::Player::Instance::GetTeam() const@plt>
    0x28e5254: cmp    eax,r14d
    0x28e5257: je     28e5266
    0x28e5259: add    rbx,0x20
    0x28e525d: cmp    rbp,rbx
    0x28e5260: jne    28e5240
    0x28e5262: xor    eax,eax
    0x28e5264: jmp    28e5268
    0x28e5266: mov    al,0x1
    0x28e5268: pop    rbx
    0x28e5269: pop    r14
    0x28e526b: pop    rbp
    0x28e526c: ret
    */
    xp2::unimplemented(0x28e5210);
}

// XP2 pending 0x28e5270
unsigned int Instance::GetTeamPlayerCount(GameCore::TeamTypes eTeam) const {
    /* XP2 assembly
    0x28e5270: push   rbp
    0x28e5271: push   r15
    0x28e5273: push   r14
    0x28e5275: push   rbx
    0x28e5276: push   rax
    0x28e5277: mov    r14d,esi
    0x28e527a: mov    rbp,rdi
    0x28e527d: add    rbp,0x90
    0x28e5284: mov    rdi,rbp
    0x28e5287: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e528c: mov    rbx,rax
    0x28e528f: mov    rdi,rbp
    0x28e5292: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e5297: mov    rbp,rax
    0x28e529a: xor    r15d,r15d
    0x28e529d: cmp    rbx,rbp
    0x28e52a0: je     28e52d8
    0x28e52a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28e52b0: mov    rdi,rbx
    0x28e52b3: call   1f3fa80 <GameCore::Configuration::Player::Instance::IsParticipant() const@plt>
    0x28e52b8: test   al,al
    0x28e52ba: je     28e52cf
    0x28e52bc: mov    rdi,rbx
    0x28e52bf: call   1f315f0 <GameCore::Configuration::Player::Instance::GetTeam() const@plt>
    0x28e52c4: xor    ecx,ecx
    0x28e52c6: cmp    eax,r14d
    0x28e52c9: sete   cl
    0x28e52cc: add    r15d,ecx
    0x28e52cf: add    rbx,0x20
    0x28e52d3: cmp    rbp,rbx
    0x28e52d6: jne    28e52b0
    0x28e52d8: mov    eax,r15d
    0x28e52db: add    rsp,0x8
    0x28e52df: pop    rbx
    0x28e52e0: pop    r14
    0x28e52e2: pop    r15
    0x28e52e4: pop    rbp
    0x28e52e5: ret
    */
    xp2::unimplemented(0x28e5270);
}

// XP2 pending 0x28e52f0
xp2::Type<"Localization::String"> Instance::GetTeamName(GameCore::TeamTypes eTeam) const {
    /* XP2 assembly
    0x28e52f0: push   rbp
    0x28e52f1: push   rbx
    0x28e52f2: push   rax
    0x28e52f3: mov    ebp,edx
    0x28e52f5: mov    rbx,rdi
    0x28e52f8: cmp    ebp,0xffffffff
    0x28e52fb: je     28e5318
    0x28e52fd: lea    rsi,[rip+0x640371]        # 2f25675 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xb85>
    0x28e5304: mov    rdi,rbx
    0x28e5307: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28e530c: mov    rdi,rbx
    0x28e530f: mov    esi,ebp
    0x28e5311: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x28e5316: jmp    28e5327
    0x28e5318: lea    rsi,[rip+0x640340]        # 2f2565f <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xb6f>
    0x28e531f: mov    rdi,rbx
    0x28e5322: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28e5327: mov    rax,rbx
    0x28e532a: add    rsp,0x8
    0x28e532e: pop    rbx
    0x28e532f: pop    rbp
    0x28e5330: ret
    0x28e5331: mov    rbp,rax
    0x28e5334: mov    rdi,rbx
    0x28e5337: call   1e2f960 <Localization::String::~String()@plt>
    0x28e533c: mov    rdi,rbp
    0x28e533f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28e52f0);
}

// XP2 pending 0x28e5650
xp2::Type<"std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > >"> Instance::GetRequiredMods() const {
    /* XP2 assembly
    0x28e5650: push   rbp
    0x28e5651: push   r15
    0x28e5653: push   r14
    0x28e5655: push   r13
    0x28e5657: push   r12
    0x28e5659: push   rbx
    0x28e565a: sub    rsp,0x18
    0x28e565e: mov    r14,rdi
    0x28e5661: xorps  xmm0,xmm0
    0x28e5664: movups XMMWORD PTR [r14],xmm0
    0x28e5668: mov    QWORD PTR [r14+0x10],0x0
    0x28e5670: mov    rdi,QWORD PTR [rsi+0x88]
    0x28e5677: mov    rax,QWORD PTR [rdi]
    0x28e567a: mov    rcx,QWORD PTR [rip+0x122352f]        # 3b08bb0 <GameCore::Configuration::Game::Key_RequiredMods-0xfb060>
    0x28e5681: mov    esi,DWORD PTR [rcx]
    0x28e5683: call   QWORD PTR [rax+0x68]
    0x28e5686: test   rax,rax
    0x28e5689: je     28e57ac
    0x28e568f: mov    rdi,rax
    0x28e5692: call   1e2e080 <Data::TypedVariant::operator Data::TypedVariantVector const*() const@plt>
    0x28e5697: mov    r13,rax
    0x28e569a: test   r13,r13
    0x28e569d: je     28e57ac
    0x28e56a3: mov    rdi,r13
    0x28e56a6: call   1e2aee0 <Data::TypedVariantVector::GetSize() const@plt>
    0x28e56ab: mov    r15d,eax
    0x28e56ae: mov    esi,r15d
    0x28e56b1: mov    rdi,r14
    0x28e56b4: call   1efc610 <std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::reserve(unsigned long)@plt>
    0x28e56b9: test   r15d,r15d
    0x28e56bc: je     28e57ac
    0x28e56c2: xor    ebp,ebp
    0x28e56c4: mov    rbx,QWORD PTR [rip+0x12380ad]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e56cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e56d0: mov    rdi,r13
    0x28e56d3: mov    esi,ebp
    0x28e56d5: call   1e3b460 <Data::TypedVariantVector::GetVariant(unsigned int) const@plt>
    0x28e56da: test   rax,rax
    0x28e56dd: je     28e57a0
    0x28e56e3: mov    rdi,rax
    0x28e56e6: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e56eb: mov    r12,rax
    0x28e56ee: test   r12,r12
    0x28e56f1: je     28e57a0
    0x28e56f7: mov    rax,QWORD PTR [r12]
    0x28e56fb: mov    esi,DWORD PTR [rbx]
    0x28e56fd: mov    rdi,r12
    0x28e5700: call   QWORD PTR [rax+0x60]
    0x28e5703: test   rax,rax
    0x28e5706: je     28e57a0
    0x28e570c: mov    rdi,rax
    0x28e570f: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e5714: mov    QWORD PTR [rsp+0x10],rax
    0x28e5719: test   rax,rax
    0x28e571c: je     28e57a0
    0x28e5722: lea    rax,[rip+0x517629]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28e5729: mov    QWORD PTR [rsp+0x8],rax
    0x28e572e: mov    rax,QWORD PTR [r12]
    0x28e5732: mov    rcx,QWORD PTR [rip+0x1231ab7]        # 3b171f0 <GameCore::Configuration::Game::Key_ModTitle_Loc-0xeca28>
    0x28e5739: mov    esi,DWORD PTR [rcx]
    0x28e573b: mov    rdi,r12
    0x28e573e: call   QWORD PTR [rax+0x60]
    0x28e5741: mov    rbx,rax
    0x28e5744: test   rbx,rbx
    0x28e5747: je     28e5763
    0x28e5749: mov    rdi,rbx
    0x28e574c: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e5751: test   rax,rax
    0x28e5754: je     28e5763
    0x28e5756: mov    rdi,rbx
    0x28e5759: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e575e: mov    QWORD PTR [rsp+0x8],rax
    0x28e5763: mov    rax,QWORD PTR [r14+0x8]
    0x28e5767: cmp    rax,QWORD PTR [r14+0x10]
    0x28e576b: jae    28e5785
    0x28e576d: mov    rcx,QWORD PTR [rsp+0x10]
    0x28e5772: mov    QWORD PTR [rax],rcx
    0x28e5775: mov    rcx,QWORD PTR [rsp+0x8]
    0x28e577a: mov    QWORD PTR [rax+0x8],rcx
    0x28e577e: add    QWORD PTR [r14+0x8],0x10
    0x28e5783: jmp    28e5797
    0x28e5785: mov    rdi,r14
    0x28e5788: lea    rsi,[rsp+0x10]
    0x28e578d: lea    rdx,[rsp+0x8]
    0x28e5792: call   1ef80c0 <void std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::__emplace_back_slow_path<char const*&, char const*&>(char const*&, char const*&)@plt>
    0x28e5797: mov    rbx,QWORD PTR [rip+0x1237fda]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e579e: xchg   ax,ax
    0x28e57a0: add    ebp,0x1
    0x28e57a3: cmp    ebp,r15d
    0x28e57a6: jb     28e56d0
    0x28e57ac: mov    rax,r14
    0x28e57af: add    rsp,0x18
    0x28e57b3: pop    rbx
    0x28e57b4: pop    r12
    0x28e57b6: pop    r13
    0x28e57b8: pop    r14
    0x28e57ba: pop    r15
    0x28e57bc: pop    rbp
    0x28e57bd: ret
    0x28e57be: jmp    28e57c8
    0x28e57c0: jmp    28e57c8
    0x28e57c2: jmp    28e57c8
    0x28e57c4: jmp    28e57c8
    0x28e57c6: jmp    28e57c8
    0x28e57c8: mov    rbx,rax
    0x28e57cb: mov    rdi,r14
    0x28e57ce: call   1ec4d90 <std::__1::__vector_base<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::~__vector_base()@plt>
    0x28e57d3: mov    rdi,rbx
    0x28e57d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28e5650);
}

// XP2 pending 0x28e57e0
xp2::Type<"std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > >"> Instance::GetEnabledMods() const {
    /* XP2 assembly
    0x28e57e0: push   rbp
    0x28e57e1: push   r15
    0x28e57e3: push   r14
    0x28e57e5: push   r13
    0x28e57e7: push   r12
    0x28e57e9: push   rbx
    0x28e57ea: sub    rsp,0x18
    0x28e57ee: mov    r14,rdi
    0x28e57f1: xorps  xmm0,xmm0
    0x28e57f4: movups XMMWORD PTR [r14],xmm0
    0x28e57f8: mov    QWORD PTR [r14+0x10],0x0
    0x28e5800: mov    rdi,QWORD PTR [rsi+0x88]
    0x28e5807: mov    rax,QWORD PTR [rdi]
    0x28e580a: mov    rcx,QWORD PTR [rip+0x122e9a7]        # 3b141b8 <GameCore::Configuration::Game::Key_EnabledMods-0xefa64>
    0x28e5811: mov    esi,DWORD PTR [rcx]
    0x28e5813: call   QWORD PTR [rax+0x68]
    0x28e5816: test   rax,rax
    0x28e5819: je     28e593c
    0x28e581f: mov    rdi,rax
    0x28e5822: call   1e2e080 <Data::TypedVariant::operator Data::TypedVariantVector const*() const@plt>
    0x28e5827: mov    r13,rax
    0x28e582a: test   r13,r13
    0x28e582d: je     28e593c
    0x28e5833: mov    rdi,r13
    0x28e5836: call   1e2aee0 <Data::TypedVariantVector::GetSize() const@plt>
    0x28e583b: mov    r15d,eax
    0x28e583e: mov    esi,r15d
    0x28e5841: mov    rdi,r14
    0x28e5844: call   1efc610 <std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::reserve(unsigned long)@plt>
    0x28e5849: test   r15d,r15d
    0x28e584c: je     28e593c
    0x28e5852: xor    ebp,ebp
    0x28e5854: mov    rbx,QWORD PTR [rip+0x1237f1d]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e585b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e5860: mov    rdi,r13
    0x28e5863: mov    esi,ebp
    0x28e5865: call   1e3b460 <Data::TypedVariantVector::GetVariant(unsigned int) const@plt>
    0x28e586a: test   rax,rax
    0x28e586d: je     28e5930
    0x28e5873: mov    rdi,rax
    0x28e5876: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e587b: mov    r12,rax
    0x28e587e: test   r12,r12
    0x28e5881: je     28e5930
    0x28e5887: mov    rax,QWORD PTR [r12]
    0x28e588b: mov    esi,DWORD PTR [rbx]
    0x28e588d: mov    rdi,r12
    0x28e5890: call   QWORD PTR [rax+0x60]
    0x28e5893: test   rax,rax
    0x28e5896: je     28e5930
    0x28e589c: mov    rdi,rax
    0x28e589f: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e58a4: mov    QWORD PTR [rsp+0x10],rax
    0x28e58a9: test   rax,rax
    0x28e58ac: je     28e5930
    0x28e58b2: lea    rax,[rip+0x517499]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28e58b9: mov    QWORD PTR [rsp+0x8],rax
    0x28e58be: mov    rax,QWORD PTR [r12]
    0x28e58c2: mov    rcx,QWORD PTR [rip+0x1231927]        # 3b171f0 <GameCore::Configuration::Game::Key_ModTitle_Loc-0xeca28>
    0x28e58c9: mov    esi,DWORD PTR [rcx]
    0x28e58cb: mov    rdi,r12
    0x28e58ce: call   QWORD PTR [rax+0x60]
    0x28e58d1: mov    rbx,rax
    0x28e58d4: test   rbx,rbx
    0x28e58d7: je     28e58f3
    0x28e58d9: mov    rdi,rbx
    0x28e58dc: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e58e1: test   rax,rax
    0x28e58e4: je     28e58f3
    0x28e58e6: mov    rdi,rbx
    0x28e58e9: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e58ee: mov    QWORD PTR [rsp+0x8],rax
    0x28e58f3: mov    rax,QWORD PTR [r14+0x8]
    0x28e58f7: cmp    rax,QWORD PTR [r14+0x10]
    0x28e58fb: jae    28e5915
    0x28e58fd: mov    rcx,QWORD PTR [rsp+0x10]
    0x28e5902: mov    QWORD PTR [rax],rcx
    0x28e5905: mov    rcx,QWORD PTR [rsp+0x8]
    0x28e590a: mov    QWORD PTR [rax+0x8],rcx
    0x28e590e: add    QWORD PTR [r14+0x8],0x10
    0x28e5913: jmp    28e5927
    0x28e5915: mov    rdi,r14
    0x28e5918: lea    rsi,[rsp+0x10]
    0x28e591d: lea    rdx,[rsp+0x8]
    0x28e5922: call   1ef80c0 <void std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::__emplace_back_slow_path<char const*&, char const*&>(char const*&, char const*&)@plt>
    0x28e5927: mov    rbx,QWORD PTR [rip+0x1237e4a]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e592e: xchg   ax,ax
    0x28e5930: add    ebp,0x1
    0x28e5933: cmp    ebp,r15d
    0x28e5936: jb     28e5860
    0x28e593c: mov    rax,r14
    0x28e593f: add    rsp,0x18
    0x28e5943: pop    rbx
    0x28e5944: pop    r12
    0x28e5946: pop    r13
    0x28e5948: pop    r14
    0x28e594a: pop    r15
    0x28e594c: pop    rbp
    0x28e594d: ret
    0x28e594e: jmp    28e5958
    0x28e5950: jmp    28e5958
    0x28e5952: jmp    28e5958
    0x28e5954: jmp    28e5958
    0x28e5956: jmp    28e5958
    0x28e5958: mov    rbx,rax
    0x28e595b: mov    rdi,r14
    0x28e595e: call   1ec4d90 <std::__1::__vector_base<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::~__vector_base()@plt>
    0x28e5963: mov    rdi,rbx
    0x28e5966: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28e57e0);
}

// XP2 pending 0x2c7e600
const xp2::Type<"GameCore::Configuration::Game::Instance::MapType"> & Instance::GetRootValues() const {
    /* XP2 assembly
    0x2c7e600: mov    rax,QWORD PTR [rdi+0x80]
    0x2c7e607: ret
    */
    xp2::unimplemented(0x2c7e600);
}

} // namespace xp2::GameCore::Configuration::Game
