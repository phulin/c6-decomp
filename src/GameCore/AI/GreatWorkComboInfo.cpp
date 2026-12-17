#include "GameCore/AI/GreatWorkComboInfo.hpp"

namespace GameCore::AI {

// XP2 pending 0x20543e0
GreatWorkComboInfo::GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, unsigned int slot, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20543e0: push   rbp
    0x20543e1: push   r15
    0x20543e3: push   r14
    0x20543e5: push   r13
    0x20543e7: push   r12
    0x20543e9: push   rbx
    0x20543ea: sub    rsp,0x68
    0x20543ee: mov    QWORD PTR [rsp+0x28],r9
    0x20543f3: mov    ebx,r8d
    0x20543f6: mov    ebp,ecx
    0x20543f8: mov    r12d,edx
    0x20543fb: mov    r14,rdi
    0x20543fe: mov    DWORD PTR [rsp+0x4],esi
    0x2054402: lea    rdi,[r14+0x8]
    0x2054406: mov    r13,rdi
    0x2054409: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205440e: lea    r15,[r14+0x20]
    0x2054412: mov    rdi,r15
    0x2054415: call   1e641f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205441a: lea    rdi,[r14+0x38]
    0x205441e: mov    QWORD PTR [rsp+0x10],rdi
    0x2054423: call   1f5a0a0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054428: lea    rdi,[r14+0x50]
    0x205442c: mov    QWORD PTR [rsp+0x8],rdi
    0x2054431: call   1e3e430 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054436: lea    rdi,[r14+0x68]
    0x205443a: mov    QWORD PTR [rsp+0x20],rdi
    0x205443f: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054444: mov    DWORD PTR [rsp+0x1c],ebp
    0x2054448: lea    rdi,[r14+0x94]
    0x205444f: mov    QWORD PTR [rsp+0x30],rdi
    0x2054454: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2054459: lea    rdi,[r14+0x98]
    0x2054460: mov    QWORD PTR [rsp+0x48],rdi
    0x2054465: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x205446a: lea    rdi,[r14+0x9c]
    0x2054471: mov    QWORD PTR [rsp+0x58],rdi
    0x2054476: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x205447b: lea    rdi,[r14+0xa0]
    0x2054482: mov    QWORD PTR [rsp+0x50],rdi
    0x2054487: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x205448c: mov    DWORD PTR [r14],r12d
    0x205448f: mov    QWORD PTR [rsp+0x40],r13
    0x2054494: mov    QWORD PTR [rsp+0x38],r15
    0x2054499: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x205449e: mov    rdi,rax
    0x20544a1: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x20544a6: mov    esi,DWORD PTR [rsp+0x4]
    0x20544aa: mov    rdi,rax
    0x20544ad: call   1e35300 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::at(unsigned int) const@plt>
    0x20544b2: mov    r12,rax
    0x20544b5: mov    rbp,r13
    0x20544b8: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x20544bd: mov    esi,DWORD PTR [r12]
    0x20544c1: mov    rdi,rax
    0x20544c4: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x20544c9: mov    r13,rax
    0x20544cc: lea    rsi,[rsp+0x4]
    0x20544d1: mov    rdi,rbp
    0x20544d4: call   1f1b900 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkListIndex const&)@plt>
    0x20544d9: mov    rdi,r13
    0x20544dc: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x20544e1: mov    rdi,rax
    0x20544e4: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x20544e9: mov    DWORD PTR [rsp],eax
    0x20544ec: mov    rsi,rsp
    0x20544ef: mov    rdi,r15
    0x20544f2: call   1ed8d00 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkObjectTypes&&)@plt>
    0x20544f7: mov    rdi,r13
    0x20544fa: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x20544ff: test   rax,rax
    0x2054502: je     2054516
    0x2054504: mov    rdi,r13
    0x2054507: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x205450c: mov    rdi,rax
    0x205450f: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x2054514: jmp    205451b
    0x2054516: mov    eax,0xffffffff
    0x205451b: mov    DWORD PTR [rsp],eax
    0x205451e: mov    rsi,rsp
    0x2054521: mov    rdi,QWORD PTR [rsp+0x10]
    0x2054526: call   1eb1920 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatPersonIndividualTypes&&)@plt>
    0x205452b: mov    rdi,r13
    0x205452e: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2054533: test   rax,rax
    0x2054536: je     205454a
    0x2054538: mov    rdi,r13
    0x205453b: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2054540: mov    rdi,rax
    0x2054543: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x2054548: jmp    205454f
    0x205454a: mov    eax,0xffffffff
    0x205454f: mov    DWORD PTR [rsp],eax
    0x2054552: mov    rsi,rsp
    0x2054555: mov    rdi,QWORD PTR [rsp+0x8]
    0x205455a: call   1f9bc10 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::EraTypes&&)@plt>
    0x205455f: add    r12,0x4
    0x2054563: mov    rdi,QWORD PTR [rsp+0x20]
    0x2054568: mov    rsi,r12
    0x205456b: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x2054570: mov    eax,DWORD PTR [rsp+0x1c]
    0x2054574: mov    DWORD PTR [r14+0x80],eax
    0x205457b: mov    DWORD PTR [r14+0x84],ebx
    0x2054582: xor    esi,esi
    0x2054584: mov    rdi,QWORD PTR [rsp+0x10]
    0x2054589: call   1f5a420 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205458e: cmp    DWORD PTR [rax],0xffffffff
    0x2054591: setne  BYTE PTR [r14+0x88]
    0x2054599: xor    esi,esi
    0x205459b: mov    rdi,QWORD PTR [rsp+0x8]
    0x20545a0: call   1fa5f20 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20545a5: cmp    DWORD PTR [rax],0xffffffff
    0x20545a8: setne  BYTE PTR [r14+0x89]
    0x20545b0: mov    QWORD PTR [r14+0x8c],0x0
    0x20545bb: xor    esi,esi
    0x20545bd: mov    rdi,QWORD PTR [rsp+0x30]
    0x20545c2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20545c7: mov    rdi,r13
    0x20545ca: call   1fb3ae0 <GameCore::Definition::GreatWork::GetYieldChanges() const@plt>
    0x20545cf: mov    rbx,rax
    0x20545d2: mov    rdi,rbx
    0x20545d5: call   1e4bca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::begin() const@plt>
    0x20545da: mov    rbp,rax
    0x20545dd: mov    rdi,rbx
    0x20545e0: call   1ecf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::end() const@plt>
    0x20545e5: mov    rbx,rax
    0x20545e8: cmp    rbp,rbx
    0x20545eb: je     2054651
    0x20545ed: lea    r12,[rsp+0x60]
    0x20545f2: mov    r15,rsp
    0x20545f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054600: mov    rdi,QWORD PTR [rbp+0x0]
    0x2054604: test   rdi,rdi
    0x2054607: je     2054648
    0x2054609: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x205460e: mov    rdi,r12
    0x2054611: mov    esi,eax
    0x2054613: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054618: mov    rdi,QWORD PTR [rbp+0x0]
    0x205461c: call   1f78570 <GameCore::Definition::GreatWork_YieldChange::GetYieldReference() const@plt>
    0x2054621: mov    rdi,rax
    0x2054624: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2054629: mov    rdi,r15
    0x205462c: mov    rsi,r12
    0x205462f: mov    edx,eax
    0x2054631: mov    rcx,QWORD PTR [rsp+0x28]
    0x2054636: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x205463b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2054640: mov    rsi,r15
    0x2054643: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2054648: add    rbp,0x8
    0x205464c: cmp    rbx,rbp
    0x205464f: jne    2054600
    0x2054651: mov    rdi,r13
    0x2054654: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x2054659: lea    rdi,[rsp+0x18]
    0x205465e: mov    esi,eax
    0x2054660: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054665: mov    rax,QWORD PTR [rip+0x1ac90fc]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x205466c: mov    edx,DWORD PTR [rax]
    0x205466e: mov    rdi,rsp
    0x2054671: lea    rsi,[rsp+0x18]
    0x2054676: mov    r8d,0xffffffff
    0x205467c: mov    rcx,QWORD PTR [rsp+0x28]
    0x2054681: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2054686: mov    rsi,rsp
    0x2054689: mov    rdi,QWORD PTR [rsp+0x48]
    0x205468e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2054693: xor    esi,esi
    0x2054695: mov    rdi,QWORD PTR [rsp+0x58]
    0x205469a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x205469f: xor    esi,esi
    0x20546a1: mov    rdi,QWORD PTR [rsp+0x50]
    0x20546a6: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20546ab: mov    DWORD PTR [r14+0xa4],0xffffffff
    0x20546b6: add    rsp,0x68
    0x20546ba: pop    rbx
    0x20546bb: pop    r12
    0x20546bd: pop    r13
    0x20546bf: pop    r14
    0x20546c1: pop    r15
    0x20546c3: pop    rbp
    0x20546c4: ret
    0x20546c5: jmp    20546e7
    0x20546c7: jmp    20546e7
    0x20546c9: jmp    20546e7
    0x20546cb: mov    rbp,rax
    0x20546ce: jmp    20546fe
    0x20546d0: mov    rbp,rax
    0x20546d3: jmp    2054708
    0x20546d5: mov    rbp,rax
    0x20546d8: jmp    2054712
    0x20546da: mov    rbp,rax
    0x20546dd: jmp    205471a
    0x20546df: jmp    20546e7
    0x20546e1: jmp    20546e7
    0x20546e3: jmp    20546e7
    0x20546e5: jmp    20546e7
    0x20546e7: mov    rbp,rax
    0x20546ea: mov    rdi,QWORD PTR [rsp+0x20]
    0x20546ef: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20546f4: mov    r13,QWORD PTR [rsp+0x40]
    0x20546f9: mov    r15,QWORD PTR [rsp+0x38]
    0x20546fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x2054703: call   1e96ae0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2054708: mov    rdi,QWORD PTR [rsp+0x10]
    0x205470d: call   1f26930 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2054712: mov    rdi,r15
    0x2054715: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205471a: mov    rdi,r13
    0x205471d: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2054722: mov    rdi,rbp
    0x2054725: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20543e0);
}

// XP2 pending 0x2054730
bool GreatWorkComboInfo::CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const {
    /* XP2 assembly
    0x2054730: push   rbp
    0x2054731: push   r15
    0x2054733: push   r14
    0x2054735: push   r12
    0x2054737: push   rbx
    0x2054738: mov    r14,rsi
    0x205473b: mov    r12,rdi
    0x205473e: lea    rdi,[r12+0x8]
    0x2054743: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054748: mov    r15b,0x1
    0x205474b: test   eax,eax
    0x205474d: je     205488f
    0x2054753: lea    rdi,[r14+0x8]
    0x2054757: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205475c: test   eax,eax
    0x205475e: je     205488f
    0x2054764: lea    rbp,[r12+0x38]
    0x2054769: mov    rdi,rbp
    0x205476c: call   1fada70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054771: mov    rbx,rax
    0x2054774: mov    rdi,rbp
    0x2054777: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x205477c: cmp    rbx,rax
    0x205477f: je     205479e
    0x2054781: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054790: cmp    DWORD PTR [rbx],0xffffffff
    0x2054793: je     205479e
    0x2054795: add    rbx,0x4
    0x2054799: cmp    rax,rbx
    0x205479c: jne    2054790
    0x205479e: mov    rdi,rbp
    0x20547a1: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20547a6: cmp    rbx,rax
    0x20547a9: jne    20547ef
    0x20547ab: lea    rbp,[r14+0x38]
    0x20547af: mov    rdi,rbp
    0x20547b2: call   1fada70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20547b7: mov    rbx,rax
    0x20547ba: mov    rdi,rbp
    0x20547bd: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20547c2: cmp    rbx,rax
    0x20547c5: je     20547de
    0x20547c7: nop    WORD PTR [rax+rax*1+0x0]
    0x20547d0: cmp    DWORD PTR [rbx],0xffffffff
    0x20547d3: je     20547de
    0x20547d5: add    rbx,0x4
    0x20547d9: cmp    rax,rbx
    0x20547dc: jne    20547d0
    0x20547de: mov    rdi,rbp
    0x20547e1: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20547e6: cmp    rbx,rax
    0x20547e9: je     205488f
    0x20547ef: lea    rbp,[r12+0x50]
    0x20547f4: mov    rdi,rbp
    0x20547f7: call   1f8b470 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20547fc: mov    rbx,rax
    0x20547ff: mov    rdi,rbp
    0x2054802: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054807: cmp    rbx,rax
    0x205480a: je     205481e
    0x205480c: nop    DWORD PTR [rax+0x0]
    0x2054810: cmp    DWORD PTR [rbx],0xffffffff
    0x2054813: je     205481e
    0x2054815: add    rbx,0x4
    0x2054819: cmp    rax,rbx
    0x205481c: jne    2054810
    0x205481e: mov    rdi,rbp
    0x2054821: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054826: cmp    rbx,rax
    0x2054829: jne    205486b
    0x205482b: lea    rbp,[r14+0x50]
    0x205482f: mov    rdi,rbp
    0x2054832: call   1f8b470 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054837: mov    rbx,rax
    0x205483a: mov    rdi,rbp
    0x205483d: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054842: cmp    rbx,rax
    0x2054845: je     205485e
    0x2054847: nop    WORD PTR [rax+rax*1+0x0]
    0x2054850: cmp    DWORD PTR [rbx],0xffffffff
    0x2054853: je     205485e
    0x2054855: add    rbx,0x4
    0x2054859: cmp    rax,rbx
    0x205485c: jne    2054850
    0x205485e: mov    rdi,rbp
    0x2054861: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054866: cmp    rbx,rax
    0x2054869: je     205488f
    0x205486b: add    r12,0x20
    0x205486f: xor    esi,esi
    0x2054871: mov    rdi,r12
    0x2054874: call   1eaef60 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2054879: mov    ebx,DWORD PTR [rax]
    0x205487b: add    r14,0x20
    0x205487f: xor    esi,esi
    0x2054881: mov    rdi,r14
    0x2054884: call   1eaef60 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2054889: cmp    ebx,DWORD PTR [rax]
    0x205488b: sete   r15b
    0x205488f: mov    eax,r15d
    0x2054892: pop    rbx
    0x2054893: pop    r12
    0x2054895: pop    r14
    0x2054897: pop    r15
    0x2054899: pop    rbp
    0x205489a: ret
    */
    xp2::unimplemented(0x2054730);
}

// XP2 pending 0x20548a0
GameCore::AI::GreatWorkComboInfo GreatWorkComboInfo::operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const {
    /* XP2 assembly
    0x20548a0: push   rbp
    0x20548a1: push   r15
    0x20548a3: push   r14
    0x20548a5: push   r13
    0x20548a7: push   r12
    0x20548a9: push   rbx
    0x20548aa: sub    rsp,0x28
    0x20548ae: mov    r13,rdx
    0x20548b1: mov    rbx,rsi
    0x20548b4: mov    r14,rdi
    0x20548b7: call   1ead090 <GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo const&)@plt>
    0x20548bc: mov    rdi,rbx
    0x20548bf: mov    rsi,r13
    0x20548c2: call   1e71ec0 <GameCore::AI::GreatWorkComboInfo::CanCombine(GameCore::AI::GreatWorkComboInfo const&) const@plt>
    0x20548c7: test   al,al
    0x20548c9: je     2054b4c
    0x20548cf: mov    QWORD PTR [rsp+0x20],rbx
    0x20548d4: mov    DWORD PTR [r14],0xffffffff
    0x20548db: lea    r15,[r14+0x8]
    0x20548df: lea    rbp,[r13+0x8]
    0x20548e3: mov    rdi,rbp
    0x20548e6: call   1f6f610 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20548eb: mov    rbx,rax
    0x20548ee: mov    rdi,rbp
    0x20548f1: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20548f6: mov    rdi,r15
    0x20548f9: mov    rsi,rbx
    0x20548fc: mov    edx,eax
    0x20548fe: call   1e84710 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkListIndex const*, unsigned int)@plt>
    0x2054903: lea    rbp,[r14+0x20]
    0x2054907: lea    rbx,[r13+0x20]
    0x205490b: mov    rdi,rbx
    0x205490e: call   1ea2820 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054913: mov    r15,rax
    0x2054916: mov    rdi,rbx
    0x2054919: call   1f6c680 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205491e: mov    QWORD PTR [rsp+0x10],rbp
    0x2054923: mov    rdi,rbp
    0x2054926: mov    rsi,r15
    0x2054929: mov    edx,eax
    0x205492b: call   1fac9f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkObjectTypes const*, unsigned int)@plt>
    0x2054930: lea    r12,[r14+0x38]
    0x2054934: lea    rbx,[r13+0x38]
    0x2054938: mov    rdi,rbx
    0x205493b: call   1fada70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054940: mov    rbp,rax
    0x2054943: mov    rdi,rbx
    0x2054946: call   1e3d160 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205494b: mov    rdi,r12
    0x205494e: mov    rsi,rbp
    0x2054951: mov    edx,eax
    0x2054953: call   1f55310 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatPersonIndividualTypes const*, unsigned int)@plt>
    0x2054958: lea    rbp,[r14+0x50]
    0x205495c: lea    rbx,[r13+0x50]
    0x2054960: mov    rdi,rbx
    0x2054963: call   1f8b470 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054968: mov    r15,rax
    0x205496b: mov    rdi,rbx
    0x205496e: call   1e66280 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054973: mov    QWORD PTR [rsp],rbp
    0x2054977: mov    rdi,rbp
    0x205497a: mov    rsi,r15
    0x205497d: mov    edx,eax
    0x205497f: call   1f64bc0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::EraTypes const*, unsigned int)@plt>
    0x2054984: lea    r15,[r14+0x68]
    0x2054988: lea    rbx,[r13+0x68]
    0x205498c: mov    rdi,rbx
    0x205498f: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054994: mov    rbp,rax
    0x2054997: mov    rdi,rbx
    0x205499a: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205499f: mov    rdi,r15
    0x20549a2: mov    rsi,rbp
    0x20549a5: mov    edx,eax
    0x20549a7: call   1eb1180 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const*, unsigned int)@plt>
    0x20549ac: mov    rcx,QWORD PTR [rsp+0x20]
    0x20549b1: mov    eax,DWORD PTR [rcx+0x80]
    0x20549b7: cmp    eax,DWORD PTR [r13+0x80]
    0x20549be: je     20549cb
    0x20549c0: mov    DWORD PTR [r14+0x80],0xffffffff
    0x20549cb: mov    DWORD PTR [r14+0x84],0xffffffff
    0x20549d6: cmp    BYTE PTR [rcx+0x88],0x0
    0x20549dd: setne  al
    0x20549e0: cmp    BYTE PTR [r13+0x88],0x0
    0x20549e8: setne  cl
    0x20549eb: and    cl,al
    0x20549ed: mov    BYTE PTR [r14+0x88],cl
    0x20549f4: mov    QWORD PTR [rsp+0x18],r13
    0x20549f9: mov    QWORD PTR [rsp+0x8],r15
    0x20549fe: je     2054a71
    0x2054a00: mov    r15,QWORD PTR [rsp+0x10]
    0x2054a05: mov    rdi,r15
    0x2054a08: call   1e899d0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054a0d: mov    rbx,rax
    0x2054a10: mov    rdi,r15
    0x2054a13: call   1ee5790 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054a18: mov    rbp,rax
    0x2054a1b: xor    r13d,r13d
    0x2054a1e: xor    esi,esi
    0x2054a20: mov    rdi,r15
    0x2054a23: call   1ee4b60 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2054a28: cmp    rbx,rbp
    0x2054a2b: je     2054a53
    0x2054a2d: mov    eax,DWORD PTR [rax]
    0x2054a2f: xor    r13d,r13d
    0x2054a32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054a40: xor    ecx,ecx
    0x2054a42: cmp    DWORD PTR [rbx],eax
    0x2054a44: sete   cl
    0x2054a47: add    r13,rcx
    0x2054a4a: add    rbx,0x4
    0x2054a4e: cmp    rbp,rbx
    0x2054a51: jne    2054a40
    0x2054a53: mov    rdi,QWORD PTR [rsp+0x10]
    0x2054a58: call   1f6c680 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054a5d: mov    eax,eax
    0x2054a5f: cmp    r13,rax
    0x2054a62: mov    r15,QWORD PTR [rsp+0x8]
    0x2054a67: je     2054a71
    0x2054a69: mov    BYTE PTR [r14+0x88],0x0
    0x2054a71: mov    DWORD PTR [r14+0x8c],0x0
    0x2054a7c: mov    rbp,QWORD PTR [rsp]
    0x2054a80: mov    rdi,rbp
    0x2054a83: call   1f0f490 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054a88: mov    rbx,rax
    0x2054a8b: mov    rdi,rbp
    0x2054a8e: call   1f63460 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054a93: xor    ebp,ebp
    0x2054a95: cmp    rbx,rax
    0x2054a98: je     2054ab4
    0x2054a9a: nop    WORD PTR [rax+rax*1+0x0]
    0x2054aa0: xor    ecx,ecx
    0x2054aa2: cmp    DWORD PTR [rbx],0xffffffff
    0x2054aa5: sete   cl
    0x2054aa8: add    rbp,rcx
    0x2054aab: add    rbx,0x4
    0x2054aaf: cmp    rax,rbx
    0x2054ab2: jne    2054aa0
    0x2054ab4: mov    rdi,QWORD PTR [rsp]
    0x2054ab8: call   1e66280 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054abd: mov    eax,eax
    0x2054abf: cmp    rbp,rax
    0x2054ac2: jne    2054b6d
    0x2054ac8: mov    rdi,r12
    0x2054acb: call   1f799f0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054ad0: mov    rbp,rax
    0x2054ad3: mov    rdi,r12
    0x2054ad6: call   1e8ec00 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054adb: mov    r13,rax
    0x2054ade: cmp    rbp,r13
    0x2054ae1: jne    2054af9
    0x2054ae3: jmp    2054b6d
    0x2054ae8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2054af0: add    rbp,0x4
    0x2054af4: cmp    rbp,r13
    0x2054af7: je     2054b6d
    0x2054af9: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x2054afd: je     2054af0
    0x2054aff: mov    rdi,r12
    0x2054b02: call   1f799f0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054b07: mov    rbx,rax
    0x2054b0a: mov    rdi,r12
    0x2054b0d: call   1e8ec00 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054b12: cmp    rbx,rax
    0x2054b15: je     2054b3a
    0x2054b17: mov    ecx,DWORD PTR [rbp+0x0]
    0x2054b1a: xor    edx,edx
    0x2054b1c: nop    DWORD PTR [rax+0x0]
    0x2054b20: xor    esi,esi
    0x2054b22: cmp    DWORD PTR [rbx],ecx
    0x2054b24: sete   sil
    0x2054b28: add    rdx,rsi
    0x2054b2b: add    rbx,0x4
    0x2054b2f: cmp    rax,rbx
    0x2054b32: jne    2054b20
    0x2054b34: cmp    rdx,0x1
    0x2054b38: je     2054af0
    0x2054b3a: mov    BYTE PTR [r14+0x88],0x0
    0x2054b42: add    DWORD PTR [r14+0x8c],0x1
    0x2054b4a: jmp    2054af0
    0x2054b4c: lea    rdi,[r14+0x98]
    0x2054b53: xor    esi,esi
    0x2054b55: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2054b5a: lea    rdi,[r14+0x94]
    0x2054b61: xor    esi,esi
    0x2054b63: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2054b68: jmp    2054ce2
    0x2054b6d: mov    rax,QWORD PTR [rsp+0x20]
    0x2054b72: cmp    BYTE PTR [rax+0x89],0x0
    0x2054b79: setne  al
    0x2054b7c: mov    r13,QWORD PTR [rsp+0x18]
    0x2054b81: cmp    BYTE PTR [r13+0x89],0x0
    0x2054b89: setne  cl
    0x2054b8c: and    cl,al
    0x2054b8e: mov    BYTE PTR [r14+0x89],cl
    0x2054b95: je     2054c05
    0x2054b97: mov    r15,QWORD PTR [rsp]
    0x2054b9b: mov    rdi,r15
    0x2054b9e: call   1f0f490 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054ba3: mov    rbx,rax
    0x2054ba6: mov    rdi,r15
    0x2054ba9: call   1f63460 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054bae: mov    r13,rax
    0x2054bb1: xor    ebp,ebp
    0x2054bb3: xor    esi,esi
    0x2054bb5: mov    rdi,r15
    0x2054bb8: call   1fa5f20 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2054bbd: cmp    rbx,r13
    0x2054bc0: je     2054be3
    0x2054bc2: mov    eax,DWORD PTR [rax]
    0x2054bc4: xor    ebp,ebp
    0x2054bc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2054bd0: xor    ecx,ecx
    0x2054bd2: cmp    DWORD PTR [rbx],eax
    0x2054bd4: sete   cl
    0x2054bd7: add    rbp,rcx
    0x2054bda: add    rbx,0x4
    0x2054bde: cmp    r13,rbx
    0x2054be1: jne    2054bd0
    0x2054be3: mov    rdi,QWORD PTR [rsp]
    0x2054be7: call   1e66280 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054bec: mov    eax,eax
    0x2054bee: cmp    rbp,rax
    0x2054bf1: mov    r13,QWORD PTR [rsp+0x18]
    0x2054bf6: mov    r15,QWORD PTR [rsp+0x8]
    0x2054bfb: je     2054c05
    0x2054bfd: mov    BYTE PTR [r14+0x89],0x0
    0x2054c05: mov    DWORD PTR [r14+0x90],0x0
    0x2054c10: mov    rdi,r12
    0x2054c13: call   1f799f0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054c18: mov    rbx,rax
    0x2054c1b: mov    rdi,r12
    0x2054c1e: call   1e8ec00 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054c23: xor    ebp,ebp
    0x2054c25: cmp    rbx,rax
    0x2054c28: je     2054c44
    0x2054c2a: nop    WORD PTR [rax+rax*1+0x0]
    0x2054c30: xor    ecx,ecx
    0x2054c32: cmp    DWORD PTR [rbx],0xffffffff
    0x2054c35: sete   cl
    0x2054c38: add    rbp,rcx
    0x2054c3b: add    rbx,0x4
    0x2054c3f: cmp    rax,rbx
    0x2054c42: jne    2054c30
    0x2054c44: mov    rdi,r12
    0x2054c47: call   1e3d160 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054c4c: mov    eax,eax
    0x2054c4e: cmp    rbp,rax
    0x2054c51: jne    2054ccc
    0x2054c53: mov    rdi,r15
    0x2054c56: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054c5b: mov    rbp,rax
    0x2054c5e: mov    rdi,r15
    0x2054c61: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054c66: mov    r12,rax
    0x2054c69: cmp    rbp,r12
    0x2054c6c: jne    2054c79
    0x2054c6e: jmp    2054ccc
    0x2054c70: add    rbp,0x4
    0x2054c74: cmp    rbp,r12
    0x2054c77: je     2054ccc
    0x2054c79: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x2054c7d: je     2054c70
    0x2054c7f: mov    rdi,r15
    0x2054c82: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054c87: mov    rbx,rax
    0x2054c8a: mov    rdi,r15
    0x2054c8d: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054c92: cmp    rbx,rax
    0x2054c95: je     2054cba
    0x2054c97: mov    ecx,DWORD PTR [rbp+0x0]
    0x2054c9a: xor    edx,edx
    0x2054c9c: nop    DWORD PTR [rax+0x0]
    0x2054ca0: xor    esi,esi
    0x2054ca2: cmp    DWORD PTR [rbx],ecx
    0x2054ca4: sete   sil
    0x2054ca8: add    rdx,rsi
    0x2054cab: add    rbx,0x4
    0x2054caf: cmp    rax,rbx
    0x2054cb2: jne    2054ca0
    0x2054cb4: cmp    rdx,0x1
    0x2054cb8: je     2054c70
    0x2054cba: mov    BYTE PTR [r14+0x89],0x0
    0x2054cc2: add    DWORD PTR [r14+0x90],0x1
    0x2054cca: jmp    2054c70
    0x2054ccc: add    r13,0x9c
    0x2054cd3: lea    rdi,[r14+0x9c]
    0x2054cda: mov    rsi,r13
    0x2054cdd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2054ce2: mov    rax,r14
    0x2054ce5: add    rsp,0x28
    0x2054ce9: pop    rbx
    0x2054cea: pop    r12
    0x2054cec: pop    r13
    0x2054cee: pop    r14
    0x2054cf0: pop    r15
    0x2054cf2: pop    rbp
    0x2054cf3: ret
    0x2054cf4: mov    rbx,rax
    0x2054cf7: mov    rdi,r14
    0x2054cfa: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x2054cff: mov    rdi,rbx
    0x2054d02: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20548a0);
}

} // namespace GameCore::AI
