#include "xp2/GameCore/AI/Control/TechResearchContract.hpp"
#include "xp2/GameCore/AI/Control/Handle.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x200c310
TechResearchContract::TechResearchContract() {
    /* XP2 assembly
    0x200c310: push   r15
    0x200c312: push   r14
    0x200c314: push   r12
    0x200c316: push   rbx
    0x200c317: sub    rsp,0x28
    0x200c31b: mov    r15,rdi
    0x200c31e: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200c323: mov    rax,QWORD PTR [rip+0x1b1593e]        # 3b21c68 <vtable for GameCore::AI::Control::TechResearchContract+0x11cd50>
    0x200c32a: add    rax,0x10
    0x200c32e: mov    QWORD PTR [r15],rax
    0x200c331: lea    rsi,[rip+0xdf1cf6]        # 2dfe02e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4fe>
    0x200c338: lea    rdi,[rsp+0x8]
    0x200c33d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200c342: lea    r14,[r15+0x170]
    0x200c349: lea    rbx,[r15+0x8]
    0x200c34d: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200c355: lea    rsi,[rsp+0x8]
    0x200c35a: lea    rcx,[rsp+0x4]
    0x200c35f: xor    r8d,r8d
    0x200c362: mov    rdi,r14
    0x200c365: mov    rdx,rbx
    0x200c368: call   1f5cd00 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x200c36d: lea    rdi,[rsp+0x8]
    0x200c372: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c377: lea    rsi,[rip+0xdf1cbb]        # 2dfe039 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x509>
    0x200c37e: lea    rdi,[rsp+0x8]
    0x200c383: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200c388: lea    r12,[r15+0x188]
    0x200c38f: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200c397: lea    rsi,[rsp+0x8]
    0x200c39c: lea    rcx,[rsp+0x4]
    0x200c3a1: xor    r8d,r8d
    0x200c3a4: mov    rdi,r12
    0x200c3a7: mov    rdx,rbx
    0x200c3aa: call   1f5cd00 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x200c3af: lea    rdi,[rsp+0x8]
    0x200c3b4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c3b9: lea    rsi,[rip+0xdf1c84]        # 2dfe044 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x514>
    0x200c3c0: lea    rdi,[rsp+0x8]
    0x200c3c5: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200c3ca: lea    rdi,[r15+0x1a0]
    0x200c3d1: lea    rcx,[rip+0xdf1ce8]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200c3d8: lea    rsi,[rsp+0x8]
    0x200c3dd: xor    r8d,r8d
    0x200c3e0: mov    rdx,rbx
    0x200c3e3: call   1f4bf50 <FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x200c3e8: lea    rdi,[rsp+0x8]
    0x200c3ed: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c3f2: add    rsp,0x28
    0x200c3f6: pop    rbx
    0x200c3f7: pop    r12
    0x200c3f9: pop    r14
    0x200c3fb: pop    r15
    0x200c3fd: ret
    0x200c3fe: mov    rbx,rax
    0x200c401: lea    rdi,[rsp+0x8]
    0x200c406: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c40b: jmp    200c410
    0x200c40d: mov    rbx,rax
    0x200c410: mov    rdi,r12
    0x200c413: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200c418: jmp    200c42c
    0x200c41a: mov    rbx,rax
    0x200c41d: lea    rdi,[rsp+0x8]
    0x200c422: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c427: jmp    200c42c
    0x200c429: mov    rbx,rax
    0x200c42c: mov    rdi,r14
    0x200c42f: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200c434: jmp    200c448
    0x200c436: mov    rbx,rax
    0x200c439: lea    rdi,[rsp+0x8]
    0x200c43e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c443: jmp    200c448
    0x200c445: mov    rbx,rax
    0x200c448: mov    rdi,r15
    0x200c44b: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200c450: mov    rdi,rbx
    0x200c453: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x200c310);
}

// XP2 pending 0x200c460
GameCore::AI::Control::Handle TechResearchContract::Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner) {
    /* XP2 assembly
    0x200c460: push   rbp
    0x200c461: push   r15
    0x200c463: push   r14
    0x200c465: push   r13
    0x200c467: push   r12
    0x200c469: push   rbx
    0x200c46a: sub    rsp,0x18
    0x200c46e: mov    r14d,r9d
    0x200c471: mov    r12d,r8d
    0x200c474: mov    r15d,ecx
    0x200c477: mov    rbx,rsi
    0x200c47a: mov    rbp,rdi
    0x200c47d: mov    DWORD PTR [rsp+0xc],edx
    0x200c481: lea    rdi,[rbx+0x170]
    0x200c488: lea    rsi,[rsp+0xc]
    0x200c48d: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c492: lea    r13,[rsp+0x10]
    0x200c497: mov    rdi,r13
    0x200c49a: mov    esi,r12d
    0x200c49d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200c4a2: mov    rdi,rbx
    0x200c4a5: mov    rsi,r13
    0x200c4a8: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200c4ad: mov    ecx,0xffffffff
    0x200c4b2: mov    rdi,rbp
    0x200c4b5: mov    rsi,rbx
    0x200c4b8: mov    edx,r14d
    0x200c4bb: mov    r8d,r15d
    0x200c4be: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200c4c3: mov    rax,rbp
    0x200c4c6: add    rsp,0x18
    0x200c4ca: pop    rbx
    0x200c4cb: pop    r12
    0x200c4cd: pop    r13
    0x200c4cf: pop    r14
    0x200c4d1: pop    r15
    0x200c4d3: pop    rbp
    0x200c4d4: ret
    */
    xp2::unimplemented(0x200c460);
}

// XP2 pending 0x200c4e0
bool TechResearchContract::Execute(GameCore::AI::Research & controller) {
    /* XP2 assembly
    0x200c4e0: push   rbp
    0x200c4e1: push   r14
    0x200c4e3: push   rbx
    0x200c4e4: sub    rsp,0x10
    0x200c4e8: mov    rbx,rsi
    0x200c4eb: mov    rax,rdi
    0x200c4ee: mov    ebp,DWORD PTR [rax+0x180]
    0x200c4f4: lea    r14,[rsp+0x8]
    0x200c4f9: mov    rdi,r14
    0x200c4fc: mov    rsi,rax
    0x200c4ff: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c504: mov    rdi,rbx
    0x200c507: mov    esi,ebp
    0x200c509: mov    rdx,r14
    0x200c50c: call   1f2a950 <GameCore::AI::Research::IncreasePriority(GameCore::TechTypes, FixedPointT<8u>)@plt>
    0x200c511: mov    al,0x1
    0x200c513: add    rsp,0x10
    0x200c517: pop    rbx
    0x200c518: pop    r14
    0x200c51a: pop    rbp
    0x200c51b: ret
    */
    xp2::unimplemented(0x200c4e0);
}

// XP2 pending 0x200c520
bool TechResearchContract::Update(const GameCore::AI::Research & controller) {
    /* XP2 assembly
    0x200c520: push   rbp
    0x200c521: push   r15
    0x200c523: push   r14
    0x200c525: push   r13
    0x200c527: push   r12
    0x200c529: push   rbx
    0x200c52a: sub    rsp,0x28
    0x200c52e: mov    rbp,rsi
    0x200c531: mov    rbx,rdi
    0x200c534: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x200c539: mov    edi,eax
    0x200c53b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200c540: mov    rdi,rax
    0x200c543: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x200c548: mov    r12,rax
    0x200c54b: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x200c550: mov    r14,rax
    0x200c553: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c558: lea    rdi,[rbx+0x170]
    0x200c55f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c567: lea    rsi,[rsp+0x8]
    0x200c56c: call   1e0f930 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator==(GameCore::TechTypes const&) const@plt>
    0x200c571: test   al,al
    0x200c573: je     200c581
    0x200c575: mov    rdi,rbx
    0x200c578: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x200c57d: xor    eax,eax
    0x200c57f: jmp    200c5ec
    0x200c581: mov    rdi,rbx
    0x200c584: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200c589: cmp    eax,0x5
    0x200c58c: jne    200c59e
    0x200c58e: mov    rdi,rbp
    0x200c591: call   1ea8a20 <GameCore::AI::Research::GetCurrentResearch() const@plt>
    0x200c596: cmp    eax,DWORD PTR [rbx+0x198]
    0x200c59c: jne    200c575
    0x200c59e: mov    esi,DWORD PTR [rbx+0x180]
    0x200c5a4: mov    rdi,r12
    0x200c5a7: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x200c5ac: test   al,al
    0x200c5ae: je     200c5b7
    0x200c5b0: mov    esi,0x7
    0x200c5b5: jmp    200c5e2
    0x200c5b7: lea    r13,[rbx+0x180]
    0x200c5be: mov    rdi,r12
    0x200c5c1: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x200c5c6: mov    esi,DWORD PTR [r13+0x0]
    0x200c5ca: cmp    eax,esi
    0x200c5cc: jne    200c5fb
    0x200c5ce: lea    rdi,[rbx+0x188]
    0x200c5d5: mov    rsi,r13
    0x200c5d8: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c5dd: mov    esi,0x5
    0x200c5e2: mov    rdi,rbx
    0x200c5e5: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200c5ea: mov    al,0x1
    0x200c5ec: add    rsp,0x28
    0x200c5f0: pop    rbx
    0x200c5f1: pop    r12
    0x200c5f3: pop    r13
    0x200c5f5: pop    r14
    0x200c5f7: pop    r15
    0x200c5f9: pop    rbp
    0x200c5fa: ret
    0x200c5fb: mov    rdi,r12
    0x200c5fe: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x200c603: lea    rbp,[rbx+0x188]
    0x200c60a: test   al,al
    0x200c60c: je     200c61b
    0x200c60e: mov    rdi,rbp
    0x200c611: mov    rsi,r13
    0x200c614: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c619: jmp    200c5ea
    0x200c61b: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c623: lea    rsi,[rsp+0x8]
    0x200c628: mov    rdi,rbp
    0x200c62b: call   1e0f930 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator==(GameCore::TechTypes const&) const@plt>
    0x200c630: test   al,al
    0x200c632: jne    200c64a
    0x200c634: mov    esi,DWORD PTR [rbx+0x198]
    0x200c63a: mov    rdi,r12
    0x200c63d: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x200c642: mov    ecx,eax
    0x200c644: mov    al,0x1
    0x200c646: test   cl,cl
    0x200c648: jne    200c5ec
    0x200c64a: mov    QWORD PTR [rsp+0x20],rbp
    0x200c64f: lea    rbx,[rsp+0x8]
    0x200c654: mov    rdi,rbx
    0x200c657: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x200c65c: mov    rdi,rbx
    0x200c65f: mov    rsi,r13
    0x200c662: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x200c667: lea    rdi,[rsp+0x8]
    0x200c66c: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x200c671: test   eax,eax
    0x200c673: je     200c70f
    0x200c679: lea    r15,[rsp+0x8]
    0x200c67e: mov    rdi,r15
    0x200c681: call   1e01850 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x200c686: mov    eax,DWORD PTR [rax]
    0x200c688: mov    DWORD PTR [rsp],eax
    0x200c68b: mov    rdi,r15
    0x200c68e: call   1eb7740 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::pop_back()@plt>
    0x200c693: mov    esi,DWORD PTR [rsp]
    0x200c696: mov    rdi,r14
    0x200c699: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x200c69e: mov    rbx,rax
    0x200c6a1: mov    rdi,rbx
    0x200c6a4: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x200c6a9: mov    rbp,rax
    0x200c6ac: mov    rdi,rbx
    0x200c6af: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x200c6b4: mov    r13,rax
    0x200c6b7: cmp    rbp,r13
    0x200c6ba: je     200c702
    0x200c6bc: mov    bl,0x1
    0x200c6be: xchg   ax,ax
    0x200c6c0: mov    esi,DWORD PTR [rbp+0x0]
    0x200c6c3: mov    DWORD PTR [rsp+0x4],esi
    0x200c6c7: mov    rdi,r12
    0x200c6ca: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x200c6cf: test   al,al
    0x200c6d1: jne    200c6e2
    0x200c6d3: mov    rdi,r15
    0x200c6d6: lea    rsi,[rsp+0x4]
    0x200c6db: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x200c6e0: xor    ebx,ebx
    0x200c6e2: add    rbp,0x4
    0x200c6e6: cmp    r13,rbp
    0x200c6e9: jne    200c6c0
    0x200c6eb: test   bl,0x1
    0x200c6ee: jne    200c702
    0x200c6f0: mov    rdi,r15
    0x200c6f3: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x200c6f8: test   eax,eax
    0x200c6fa: jne    200c67e
    0x200c700: jmp    200c70f
    0x200c702: mov    rsi,rsp
    0x200c705: mov    rdi,QWORD PTR [rsp+0x20]
    0x200c70a: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c70f: lea    rdi,[rsp+0x8]
    0x200c714: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200c719: jmp    200c5ea
    0x200c71e: jmp    200c724
    0x200c720: jmp    200c724
    0x200c722: jmp    200c724
    0x200c724: mov    rbx,rax
    0x200c727: lea    rdi,[rsp+0x8]
    0x200c72c: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200c731: mov    rdi,rbx
    0x200c734: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x200c520);
}

// XP2 pending 0x200c740
bool TechResearchContract::Validate(const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200c740: push   r14
    0x200c742: push   rbx
    0x200c743: push   rax
    0x200c744: mov    r14,rsi
    0x200c747: mov    rbx,rdi
    0x200c74a: lea    rdi,[rbx+0x170]
    0x200c751: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200c759: lea    rsi,[rsp+0x4]
    0x200c75e: call   1f9c7f0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator!=(GameCore::TechTypes const&) const@plt>
    0x200c763: test   al,al
    0x200c765: je     200c779
    0x200c767: mov    esi,DWORD PTR [rbx+0x180]
    0x200c76d: mov    rdi,r14
    0x200c770: call   1e9aa10 <GameCore::AI::Research::HasTech(GameCore::TechTypes) const@plt>
    0x200c775: test   al,al
    0x200c777: je     200c77d
    0x200c779: xor    eax,eax
    0x200c77b: jmp    200c78b
    0x200c77d: mov    rdi,rbx
    0x200c780: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200c785: cmp    eax,0x7
    0x200c788: setne  al
    0x200c78b: add    rsp,0x8
    0x200c78f: pop    rbx
    0x200c790: pop    r14
    0x200c792: ret
    */
    xp2::unimplemented(0x200c740);
}

// XP2 pending 0x200c7a0
void TechResearchContract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200c7a0: push   rbp
    0x200c7a1: push   r15
    0x200c7a3: push   r14
    0x200c7a5: push   r13
    0x200c7a7: push   r12
    0x200c7a9: push   rbx
    0x200c7aa: sub    rsp,0x18
    0x200c7ae: mov    rbx,rdx
    0x200c7b1: mov    r13,rsi
    0x200c7b4: mov    rbp,rdi
    0x200c7b7: test   r13,r13
    0x200c7ba: je     200c84b
    0x200c7c0: mov    rax,QWORD PTR [r13+0x0]
    0x200c7c4: mov    rax,QWORD PTR [rax+0x10]
    0x200c7c8: mov    QWORD PTR [rsp+0x8],rax
    0x200c7cd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x200c7d2: mov    rdi,rax
    0x200c7d5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200c7da: mov    DWORD PTR [rsp+0x4],eax
    0x200c7de: mov    rdi,rbx
    0x200c7e1: call   1e35a70 <GameCore::AI::Research::GetOwner() const@plt>
    0x200c7e6: mov    r15d,eax
    0x200c7e9: mov    rdi,rbp
    0x200c7ec: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200c7f1: mov    r12d,eax
    0x200c7f4: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c7f9: mov    esi,DWORD PTR [rbp+0x180]
    0x200c7ff: mov    rdi,rax
    0x200c802: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x200c807: mov    rdi,rax
    0x200c80a: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x200c80f: mov    rbx,rax
    0x200c812: lea    r14,[rsp+0x10]
    0x200c817: mov    rdi,r14
    0x200c81a: mov    rsi,rbp
    0x200c81d: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c822: mov    rdi,r14
    0x200c825: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x200c82a: cvtss2sd xmm0,xmm0
    0x200c82e: lea    rsi,[rip+0xdf1820]        # 2dfe055 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x525>
    0x200c835: mov    al,0x1
    0x200c837: mov    rdi,r13
    0x200c83a: mov    edx,DWORD PTR [rsp+0x4]
    0x200c83e: mov    ecx,r15d
    0x200c841: mov    r8d,r12d
    0x200c844: mov    r9,rbx
    0x200c847: call   QWORD PTR [rsp+0x8]
    0x200c84b: add    rsp,0x18
    0x200c84f: pop    rbx
    0x200c850: pop    r12
    0x200c852: pop    r13
    0x200c854: pop    r14
    0x200c856: pop    r15
    0x200c858: pop    rbp
    0x200c859: ret
    */
    xp2::unimplemented(0x200c7a0);
}

// XP2 pending 0x200c860
void TechResearchContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200c860: push   r15
    0x200c862: push   r14
    0x200c864: push   r12
    0x200c866: push   rbx
    0x200c867: sub    rsp,0x18
    0x200c86b: mov    rbx,rsi
    0x200c86e: mov    r14,rdi
    0x200c871: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200c876: lea    rsi,[rsp+0x14]
    0x200c87b: mov    rdi,rbx
    0x200c87e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200c883: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c888: mov    edx,DWORD PTR [rsp+0x14]
    0x200c88c: mov    DWORD PTR [rsp+0xc],0x2
    0x200c894: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c89c: lea    rcx,[rsp+0xc]
    0x200c8a1: lea    r8,[rsp+0x8]
    0x200c8a6: mov    rdi,rbx
    0x200c8a9: mov    rsi,rax
    0x200c8ac: call   1ebbba0 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, int, int&&, int&&)@plt>
    0x200c8b1: mov    DWORD PTR [rsp+0x10],eax
    0x200c8b5: lea    r15,[r14+0x170]
    0x200c8bc: lea    rsi,[rsp+0x10]
    0x200c8c1: mov    rdi,r15
    0x200c8c4: call   1f23dd0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator=(GameCore::TechTypes&&)@plt>
    0x200c8c9: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c8ce: mov    edx,DWORD PTR [rsp+0x14]
    0x200c8d2: mov    DWORD PTR [rsp+0xc],0x2
    0x200c8da: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c8e2: lea    rcx,[rsp+0xc]
    0x200c8e7: lea    r8,[rsp+0x8]
    0x200c8ec: mov    rdi,rbx
    0x200c8ef: mov    rsi,rax
    0x200c8f2: call   1ebbba0 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, int, int&&, int&&)@plt>
    0x200c8f7: mov    DWORD PTR [rsp+0x10],eax
    0x200c8fb: lea    r12,[r14+0x188]
    0x200c902: lea    rsi,[rsp+0x10]
    0x200c907: mov    rdi,r12
    0x200c90a: call   1f23dd0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator=(GameCore::TechTypes&&)@plt>
    0x200c90f: cmp    DWORD PTR [rsp+0x14],0x1
    0x200c914: jne    200c92c
    0x200c916: mov    rdi,rbx
    0x200c919: mov    rsi,r15
    0x200c91c: call   1e92d50 <Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c921: mov    rdi,rbx
    0x200c924: mov    rsi,r12
    0x200c927: call   1e92d50 <Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c92c: add    r14,0x1a0
    0x200c933: mov    rdi,rbx
    0x200c936: mov    rsi,r14
    0x200c939: call   1ef1cf0 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c93e: add    rsp,0x18
    0x200c942: pop    rbx
    0x200c943: pop    r12
    0x200c945: pop    r14
    0x200c947: pop    r15
    0x200c949: ret
    */
    xp2::unimplemented(0x200c860);
}

// XP2 pending 0x200c950
void TechResearchContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200c950: push   rbp
    0x200c951: push   r14
    0x200c953: push   rbx
    0x200c954: sub    rsp,0x10
    0x200c958: mov    rbx,rsi
    0x200c95b: mov    r14,rdi
    0x200c95e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200c963: mov    DWORD PTR [rsp+0xc],0x2
    0x200c96b: lea    rsi,[rsp+0xc]
    0x200c970: mov    rdi,rbx
    0x200c973: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200c978: mov    ebp,DWORD PTR [r14+0x180]
    0x200c97f: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c984: mov    rdi,rbx
    0x200c987: mov    esi,ebp
    0x200c989: mov    rdx,rax
    0x200c98c: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x200c991: mov    ebp,DWORD PTR [r14+0x198]
    0x200c998: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c99d: mov    rdi,rbx
    0x200c9a0: mov    esi,ebp
    0x200c9a2: mov    rdx,rax
    0x200c9a5: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x200c9aa: lea    rsi,[r14+0x1a0]
    0x200c9b1: mov    rdi,rbx
    0x200c9b4: call   1f23c10 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> const&)@plt>
    0x200c9b9: add    rsp,0x10
    0x200c9bd: pop    rbx
    0x200c9be: pop    r14
    0x200c9c0: pop    rbp
    0x200c9c1: ret
    */
    xp2::unimplemented(0x200c950);
}

// XP2 pending 0x200e660
// XP2 pending 0x200e6a0
TechResearchContract::~TechResearchContract() {
    /* XP2 assembly
    0x200e660: push   rbx
    0x200e661: mov    rbx,rdi
    0x200e664: mov    rax,QWORD PTR [rip+0x1b135fd]        # 3b21c68 <vtable for GameCore::AI::Control::TechResearchContract+0x11cd50>
    0x200e66b: add    rax,0x10
    0x200e66f: mov    QWORD PTR [rbx],rax
    0x200e672: lea    rdi,[rbx+0x1a0]
    0x200e679: call   1e99f10 <FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200e67e: lea    rdi,[rbx+0x188]
    0x200e685: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200e68a: lea    rdi,[rbx+0x170]
    0x200e691: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200e696: mov    rdi,rbx
    0x200e699: pop    rbx
    0x200e69a: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    /* XP2 assembly
    0x200e6a0: push   rbx
    0x200e6a1: mov    rbx,rdi
    0x200e6a4: call   1ee9f40 <GameCore::AI::Control::TechResearchContract::~TechResearchContract()@plt>
    0x200e6a9: mov    rdi,rbx
    0x200e6ac: pop    rbx
    0x200e6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x200e660);
}

// XP2 pending 0x26d1680
GameCore::TechTypes TechResearchContract::GetTech() const {
    /* XP2 assembly
    0x26d1680: mov    eax,DWORD PTR [rdi+0x180]
    0x26d1686: ret
    */
    xp2::unimplemented(0x26d1680);
}

} // namespace xp2::GameCore::AI::Control
