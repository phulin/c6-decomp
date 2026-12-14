#include "xp2/GameCore/Player/Operations/Manager.hpp"

namespace xp2::GameCore::Player::Operations {

// XP2 pending 0x2b562f0
xp2::Type<"AutoVariableString"> Manager::toString(const GameCore::Player::Operations::Request & kRequest) {
    /* XP2 assembly
    0x2b562f0: push   rbp
    0x2b562f1: push   r15
    0x2b562f3: push   r14
    0x2b562f5: push   rbx
    0x2b562f6: sub    rsp,0x118
    0x2b562fd: mov    r15,rsi
    0x2b56300: mov    r14,rdi
    0x2b56303: lea    rbx,[rsp+0x8]
    0x2b56308: mov    rdi,rbx
    0x2b5630b: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2b56310: mov    ebp,DWORD PTR [r15]
    0x2b56313: mov    rdi,rsp
    0x2b56316: mov    rsi,rbx
    0x2b56319: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2b5631e: mov    rdi,rsp
    0x2b56321: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2b56326: mov    rbx,rax
    0x2b56329: lea    rdi,[rsp+0x8]
    0x2b5632e: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2b56333: mov    edi,ebp
    0x2b56335: mov    rsi,rbx
    0x2b56338: mov    edx,eax
    0x2b5633a: call   1f92f40 <GameCore::Player::Operations::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x2b5633f: mov    rdi,rsp
    0x2b56342: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2b56347: mov    rdi,r14
    0x2b5634a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b5634f: lea    rdi,[rsp+0x8]
    0x2b56354: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2b56359: lea    esi,[rax+0x40]
    0x2b5635c: mov    rdi,r14
    0x2b5635f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2b56364: mov    ebx,DWORD PTR [r15+0x4]
    0x2b56368: lea    rdi,[rsp+0x8]
    0x2b5636d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b56372: mov    rcx,rax
    0x2b56375: lea    rsi,[rip+0x40fc92]        # 2f6600e <typeinfo name for GameCore::Player::Operations::ExecuteScript+0x2e>
    0x2b5637c: xor    eax,eax
    0x2b5637e: mov    rdi,r14
    0x2b56381: mov    edx,ebx
    0x2b56383: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56388: mov    eax,DWORD PTR [r15]
    0x2b5638b: cmp    eax,0xe8e854b9
    0x2b56390: jg     2b563ff
    0x2b56392: cmp    eax,0x9fa5c527
    0x2b56397: jle    2b564c5
    0x2b5639d: cmp    eax,0x9fa5c528
    0x2b563a2: je     2b565e7
    0x2b563a8: cmp    eax,0x9fc14f7a
    0x2b563ad: je     2b56681
    0x2b563b3: cmp    eax,0xa4daffb5
    0x2b563b8: jne    2b56786
    0x2b563be: mov    rdi,r15
    0x2b563c1: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b563c6: mov    rcx,QWORD PTR [rax]
    0x2b563c9: mov    esi,0x22a25b8b
    0x2b563ce: mov    rdi,rax
    0x2b563d1: call   QWORD PTR [rcx+0x70]
    0x2b563d4: mov    rdi,rax
    0x2b563d7: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b563dc: mov    edi,eax
    0x2b563de: call   1e314c0 <GameCore::Types::GetName(GameCore::ReligionTypes)@plt>
    0x2b563e3: mov    rcx,rax
    0x2b563e6: lea    rsi,[rip+0x2d639d]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b563ed: xor    eax,eax
    0x2b563ef: mov    rdi,r14
    0x2b563f2: mov    rdx,rcx
    0x2b563f5: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b563fa: jmp    2b56786
    0x2b563ff: cmp    eax,0xf8828e23
    0x2b56404: jle    2b56513
    0x2b5640a: cmp    eax,0xf8828e24
    0x2b5640f: je     2b566b9
    0x2b56415: cmp    eax,0x5ace248
    0x2b5641a: je     2b565a6
    0x2b56420: cmp    eax,0x6e273371
    0x2b56425: jne    2b56786
    0x2b5642b: mov    rdi,r15
    0x2b5642e: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56433: mov    rcx,QWORD PTR [rax]
    0x2b56436: mov    esi,0x14b7f8a8
    0x2b5643b: mov    rdi,rax
    0x2b5643e: call   QWORD PTR [rcx+0x60]
    0x2b56441: mov    r15,rax
    0x2b56444: test   r15,r15
    0x2b56447: je     2b56786
    0x2b5644d: mov    rdi,r15
    0x2b56450: call   1e0e860 <Data::TypedVariant::IsArray() const@plt>
    0x2b56455: test   al,al
    0x2b56457: je     2b56738
    0x2b5645d: mov    rdi,r15
    0x2b56460: call   1f6fd90 <Data::TypedVariant::GetElementSize() const@plt>
    0x2b56465: cmp    eax,0x4
    0x2b56468: jne    2b56786
    0x2b5646e: mov    rdi,r15
    0x2b56471: call   1f883f0 <GameCore::TechTypes const* Data::TypedVariant::GetAs<GameCore::TechTypes>() const@plt>
    0x2b56476: mov    rbx,rax
    0x2b56479: test   rbx,rbx
    0x2b5647c: je     2b56786
    0x2b56482: mov    rdi,r15
    0x2b56485: call   1e4b770 <Data::TypedVariant::GetElementCount() const@plt>
    0x2b5648a: mov    ebp,eax
    0x2b5648c: test   ebp,ebp
    0x2b5648e: je     2b56786
    0x2b56494: lea    r15,[rip+0x2d62ef]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b5649b: mov    edi,DWORD PTR [rbx]
    0x2b5649d: call   1e08c50 <GameCore::Types::GetName(GameCore::TechTypes)@plt>
    0x2b564a2: mov    rcx,rax
    0x2b564a5: xor    eax,eax
    0x2b564a7: mov    rdi,r14
    0x2b564aa: mov    rsi,r15
    0x2b564ad: mov    rdx,rcx
    0x2b564b0: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b564b5: add    ebp,0xffffffff
    0x2b564b8: add    rbx,0x4
    0x2b564bc: test   ebp,ebp
    0x2b564be: jne    2b5649b
    0x2b564c0: jmp    2b56786
    0x2b564c5: cmp    eax,0x9671c7d1
    0x2b564ca: je     2b566fa
    0x2b564d0: cmp    eax,0x9e4ddfd9
    0x2b564d5: jne    2b56786
    0x2b564db: mov    rdi,r15
    0x2b564de: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b564e3: mov    rcx,QWORD PTR [rax]
    0x2b564e6: mov    esi,0x6a475e64
    0x2b564eb: mov    rdi,rax
    0x2b564ee: call   QWORD PTR [rcx+0x70]
    0x2b564f1: mov    rdi,rax
    0x2b564f4: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b564f9: mov    ecx,eax
    0x2b564fb: lea    rsi,[rip+0x3de098]        # 2f3459a <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2da>
    0x2b56502: xor    eax,eax
    0x2b56504: mov    rdi,r14
    0x2b56507: mov    edx,ecx
    0x2b56509: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b5650e: jmp    2b56786
    0x2b56513: cmp    eax,0xe8e854ba
    0x2b56518: je     2b565a6
    0x2b5651e: cmp    eax,0xebdeb9f6
    0x2b56523: jne    2b56786
    0x2b56529: mov    rdi,r15
    0x2b5652c: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56531: mov    rcx,QWORD PTR [rax]
    0x2b56534: mov    esi,0x385fc342
    0x2b56539: mov    rdi,rax
    0x2b5653c: call   QWORD PTR [rcx+0x70]
    0x2b5653f: mov    rdi,rax
    0x2b56542: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56547: mov    edi,eax
    0x2b56549: call   1ece630 <GameCore::Types::GetName(GameCore::GreatPersonIndividualTypes)@plt>
    0x2b5654e: mov    rcx,rax
    0x2b56551: lea    rsi,[rip+0x2d6232]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56558: xor    eax,eax
    0x2b5655a: mov    rdi,r14
    0x2b5655d: mov    rdx,rcx
    0x2b56560: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56565: mov    rdi,r15
    0x2b56568: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b5656d: mov    rcx,QWORD PTR [rax]
    0x2b56570: mov    esi,0x2b8aba02
    0x2b56575: mov    rdi,rax
    0x2b56578: call   QWORD PTR [rcx+0x70]
    0x2b5657b: mov    rdi,rax
    0x2b5657e: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56583: mov    edi,eax
    0x2b56585: call   1f12360 <GameCore::Types::GetName(GameCore::YieldTypes)@plt>
    0x2b5658a: mov    rcx,rax
    0x2b5658d: lea    rsi,[rip+0x2d61f6]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56594: xor    eax,eax
    0x2b56596: mov    rdi,r14
    0x2b56599: mov    rdx,rcx
    0x2b5659c: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b565a1: jmp    2b56786
    0x2b565a6: mov    rdi,r15
    0x2b565a9: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b565ae: mov    rcx,QWORD PTR [rax]
    0x2b565b1: mov    esi,0x385fc342
    0x2b565b6: mov    rdi,rax
    0x2b565b9: call   QWORD PTR [rcx+0x70]
    0x2b565bc: mov    rdi,rax
    0x2b565bf: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b565c4: mov    edi,eax
    0x2b565c6: call   1ece630 <GameCore::Types::GetName(GameCore::GreatPersonIndividualTypes)@plt>
    0x2b565cb: mov    rcx,rax
    0x2b565ce: lea    rsi,[rip+0x2d61b5]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b565d5: xor    eax,eax
    0x2b565d7: mov    rdi,r14
    0x2b565da: mov    rdx,rcx
    0x2b565dd: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b565e2: jmp    2b56786
    0x2b565e7: mov    rdi,r15
    0x2b565ea: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b565ef: mov    rcx,QWORD PTR [rax]
    0x2b565f2: mov    esi,0xa60f82f4
    0x2b565f7: mov    rdi,rax
    0x2b565fa: call   QWORD PTR [rcx+0x60]
    0x2b565fd: mov    r15,rax
    0x2b56600: test   r15,r15
    0x2b56603: je     2b56786
    0x2b56609: mov    rdi,r15
    0x2b5660c: call   1e0e860 <Data::TypedVariant::IsArray() const@plt>
    0x2b56611: test   al,al
    0x2b56613: je     2b56760
    0x2b56619: mov    rdi,r15
    0x2b5661c: call   1f6fd90 <Data::TypedVariant::GetElementSize() const@plt>
    0x2b56621: cmp    eax,0x4
    0x2b56624: jne    2b56786
    0x2b5662a: mov    rdi,r15
    0x2b5662d: call   1e64a40 <GameCore::CivicTypes const* Data::TypedVariant::GetAs<GameCore::CivicTypes>() const@plt>
    0x2b56632: mov    rbx,rax
    0x2b56635: test   rbx,rbx
    0x2b56638: je     2b56786
    0x2b5663e: mov    rdi,r15
    0x2b56641: call   1e4b770 <Data::TypedVariant::GetElementCount() const@plt>
    0x2b56646: mov    ebp,eax
    0x2b56648: test   ebp,ebp
    0x2b5664a: je     2b56786
    0x2b56650: lea    r15,[rip+0x2d6133]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56657: mov    edi,DWORD PTR [rbx]
    0x2b56659: call   1f3f390 <GameCore::Types::GetName(GameCore::CivicTypes)@plt>
    0x2b5665e: mov    rcx,rax
    0x2b56661: xor    eax,eax
    0x2b56663: mov    rdi,r14
    0x2b56666: mov    rsi,r15
    0x2b56669: mov    rdx,rcx
    0x2b5666c: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56671: add    ebp,0xffffffff
    0x2b56674: add    rbx,0x4
    0x2b56678: test   ebp,ebp
    0x2b5667a: jne    2b56657
    0x2b5667c: jmp    2b56786
    0x2b56681: mov    rdi,r15
    0x2b56684: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56689: mov    rcx,QWORD PTR [rax]
    0x2b5668c: mov    esi,0xdcbf23c7
    0x2b56691: mov    rdi,rax
    0x2b56694: call   QWORD PTR [rcx+0x70]
    0x2b56697: mov    rdi,rax
    0x2b5669a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b5669f: mov    ecx,eax
    0x2b566a1: lea    rsi,[rip+0x3ddef2]        # 2f3459a <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2da>
    0x2b566a8: xor    eax,eax
    0x2b566aa: mov    rdi,r14
    0x2b566ad: mov    edx,ecx
    0x2b566af: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b566b4: jmp    2b56786
    0x2b566b9: mov    rdi,r15
    0x2b566bc: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b566c1: mov    rcx,QWORD PTR [rax]
    0x2b566c4: mov    esi,0xa44b2907
    0x2b566c9: mov    rdi,rax
    0x2b566cc: call   QWORD PTR [rcx+0x70]
    0x2b566cf: mov    rdi,rax
    0x2b566d2: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b566d7: mov    edi,eax
    0x2b566d9: call   1f016f0 <GameCore::Types::GetName(GameCore::BeliefTypes)@plt>
    0x2b566de: mov    rcx,rax
    0x2b566e1: lea    rsi,[rip+0x2d60a2]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b566e8: xor    eax,eax
    0x2b566ea: mov    rdi,r14
    0x2b566ed: mov    rdx,rcx
    0x2b566f0: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b566f5: jmp    2b56786
    0x2b566fa: mov    rdi,r15
    0x2b566fd: call   1f739a0 <GameCore::Player::Operations::Request::GetParameters() const@plt>
    0x2b56702: mov    rcx,QWORD PTR [rax]
    0x2b56705: mov    esi,0xa44b2907
    0x2b5670a: mov    rdi,rax
    0x2b5670d: call   QWORD PTR [rcx+0x70]
    0x2b56710: mov    rdi,rax
    0x2b56713: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56718: mov    edi,eax
    0x2b5671a: call   1f016f0 <GameCore::Types::GetName(GameCore::BeliefTypes)@plt>
    0x2b5671f: mov    rcx,rax
    0x2b56722: lea    rsi,[rip+0x2d6061]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56729: xor    eax,eax
    0x2b5672b: mov    rdi,r14
    0x2b5672e: mov    rdx,rcx
    0x2b56731: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56736: jmp    2b56786
    0x2b56738: mov    rdi,r15
    0x2b5673b: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56740: mov    edi,eax
    0x2b56742: call   1e08c50 <GameCore::Types::GetName(GameCore::TechTypes)@plt>
    0x2b56747: mov    rcx,rax
    0x2b5674a: lea    rsi,[rip+0x2d6039]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56751: xor    eax,eax
    0x2b56753: mov    rdi,r14
    0x2b56756: mov    rdx,rcx
    0x2b56759: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b5675e: jmp    2b56786
    0x2b56760: mov    rdi,r15
    0x2b56763: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2b56768: mov    edi,eax
    0x2b5676a: call   1f3f390 <GameCore::Types::GetName(GameCore::CivicTypes)@plt>
    0x2b5676f: mov    rcx,rax
    0x2b56772: lea    rsi,[rip+0x2d6011]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x2b56779: xor    eax,eax
    0x2b5677b: mov    rdi,r14
    0x2b5677e: mov    rdx,rcx
    0x2b56781: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2b56786: lea    rdi,[rsp+0x8]
    0x2b5678b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2b56790: mov    rax,r14
    0x2b56793: add    rsp,0x118
    0x2b5679a: pop    rbx
    0x2b5679b: pop    r14
    0x2b5679d: pop    r15
    0x2b5679f: pop    rbp
    0x2b567a0: ret
    0x2b567a1: jmp    2b567c3
    0x2b567a3: jmp    2b567c3
    0x2b567a5: jmp    2b567c3
    0x2b567a7: jmp    2b567c3
    0x2b567a9: jmp    2b567c3
    0x2b567ab: jmp    2b567c3
    0x2b567ad: mov    rbx,rax
    0x2b567b0: mov    rdi,rsp
    0x2b567b3: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2b567b8: jmp    2b567ce
    0x2b567ba: mov    rbx,rax
    0x2b567bd: jmp    2b567ce
    0x2b567bf: jmp    2b567c3
    0x2b567c1: jmp    2b567c3
    0x2b567c3: mov    rbx,rax
    0x2b567c6: mov    rdi,r14
    0x2b567c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b567ce: lea    rdi,[rsp+0x8]
    0x2b567d3: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2b567d8: mov    rdi,rbx
    0x2b567db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b562f0);
}

// XP2 pending 0x2b567e0
const char * Manager::GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2b567e0: push   rbp
    0x2b567e1: push   r15
    0x2b567e3: push   r14
    0x2b567e5: push   rbx
    0x2b567e6: push   rax
    0x2b567e7: mov    r15d,edx
    0x2b567ea: mov    r14,rsi
    0x2b567ed: mov    ebp,edi
    0x2b567ef: call   1e0b210 <GameCore::Player::Operations::Manager::GetKeyName(unsigned int)@plt>
    0x2b567f4: mov    rbx,rax
    0x2b567f7: test   rbx,rbx
    0x2b567fa: je     2b5682e
    0x2b567fc: test   r14,r14
    0x2b567ff: je     2b5680f
    0x2b56801: mov    edx,r15d
    0x2b56804: mov    rdi,r14
    0x2b56807: mov    rsi,rbx
    0x2b5680a: call   1fa44e0 <Platform::strncpy(char*, char const*, unsigned long)@plt>
    0x2b5680f: mov    rdi,rbx
    0x2b56812: call   1eb9150 <strlen@plt>
    0x2b56817: add    r15d,0xffffffff
    0x2b5681b: cmp    rax,r15
    0x2b5681e: mov    rax,rbx
    0x2b56821: cmovb  rax,r14
    0x2b56825: test   r14,r14
    0x2b56828: cmove  rax,rbx
    0x2b5682c: jmp    2b5684c
    0x2b5682e: test   r14,r14
    0x2b56831: je     2b56849
    0x2b56833: mov    esi,r15d
    0x2b56836: lea    rdx,[rip+0x42ed48]        # 2f85585 <typeinfo name for GameCore::Messages::PlayerSwap+0x125>
    0x2b5683d: xor    eax,eax
    0x2b5683f: mov    rdi,r14
    0x2b56842: mov    ecx,ebp
    0x2b56844: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2b56849: mov    rax,r14
    0x2b5684c: add    rsp,0x8
    0x2b56850: pop    rbx
    0x2b56851: pop    r14
    0x2b56853: pop    r15
    0x2b56855: pop    rbp
    0x2b56856: ret
    */
    xp2::unimplemented(0x2b567e0);
}

// XP2 pending 0x2b56970
const char * Manager::GetSafeKeyName(unsigned int uiKey) {
    /* XP2 assembly
    0x2b56970: push   rax
    0x2b56971: call   1e0b210 <GameCore::Player::Operations::Manager::GetKeyName(unsigned int)@plt>
    0x2b56976: test   rax,rax
    0x2b56979: lea    rcx,[rip+0x2a75f1]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2b56980: cmove  rax,rcx
    0x2b56984: pop    rcx
    0x2b56985: ret
    */
    xp2::unimplemented(0x2b56970);
}

// XP2 pending 0x2b56d50
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2b56d50: ret
    */
    xp2::unimplemented(0x2b56d50);
}

} // namespace xp2::GameCore::Player::Operations
