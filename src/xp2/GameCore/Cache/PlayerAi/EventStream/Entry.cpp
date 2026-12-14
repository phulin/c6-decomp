#include "xp2/GameCore/Cache/PlayerAi/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerAi::EventStream {

// XP2 pending 0x27c6be0
Entry::Entry() {
    /* XP2 assembly
    0x27c6be0: push   r15
    0x27c6be2: push   r14
    0x27c6be4: push   rbx
    0x27c6be5: mov    rbx,rdi
    0x27c6be8: lea    r14,[rbx+0x8]
    0x27c6bec: mov    rdi,r14
    0x27c6bef: call   1ee21f0 <GameCore::Cache::AI::GrandStrategic::Values::Values()@plt>
    0x27c6bf4: lea    r15,[rbx+0x98]
    0x27c6bfb: mov    rdi,r15
    0x27c6bfe: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27c6c03: add    rbx,0xb0
    0x27c6c0a: mov    rdi,rbx
    0x27c6c0d: call   1f0c990 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27c6c12: pop    rbx
    0x27c6c13: pop    r14
    0x27c6c15: pop    r15
    0x27c6c17: ret
    0x27c6c18: mov    rbx,rax
    0x27c6c1b: mov    rdi,r15
    0x27c6c1e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c6c23: jmp    27c6c28
    0x27c6c25: mov    rbx,rax
    0x27c6c28: mov    rdi,r14
    0x27c6c2b: call   1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    0x27c6c30: mov    rdi,rbx
    0x27c6c33: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c6be0);
}

// XP2 pending 0x27c6d30
Entry::~Entry() {
    /* XP2 assembly
    0x27c6d30: push   rbx
    0x27c6d31: mov    rbx,rdi
    0x27c6d34: lea    rdi,[rbx+0xb0]
    0x27c6d3b: call   1fa6f70 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c6d40: lea    rdi,[rbx+0x98]
    0x27c6d47: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c6d4c: add    rbx,0x8
    0x27c6d50: mov    rdi,rbx
    0x27c6d53: pop    rbx
    0x27c6d54: jmp    1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27c6d30);
}

// XP2 pending 0x27c7690
Entry::Entry(GameCore::Cache::PlayerAi::EventStream::Entry &&) {
    /* XP2 assembly
    0x27c7690: push   r15
    0x27c7692: push   r14
    0x27c7694: push   r12
    0x27c7696: push   rbx
    0x27c7697: push   rax
    0x27c7698: mov    r12,rsi
    0x27c769b: mov    rbx,rdi
    0x27c769e: mov    eax,DWORD PTR [r12]
    0x27c76a2: mov    DWORD PTR [rbx],eax
    0x27c76a4: lea    r14,[rbx+0x8]
    0x27c76a8: lea    rsi,[r12+0x8]
    0x27c76ad: mov    rdi,r14
    0x27c76b0: call   1f461b0 <GameCore::Cache::AI::GrandStrategic::Values::Values(GameCore::Cache::AI::GrandStrategic::Values&&)@plt>
    0x27c76b5: lea    r15,[rbx+0x98]
    0x27c76bc: lea    rsi,[r12+0x98]
    0x27c76c4: mov    rdi,r15
    0x27c76c7: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c76cc: add    rbx,0xb0
    0x27c76d3: add    r12,0xb0
    0x27c76da: mov    rdi,rbx
    0x27c76dd: mov    rsi,r12
    0x27c76e0: call   1e05e90 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c76e5: add    rsp,0x8
    0x27c76e9: pop    rbx
    0x27c76ea: pop    r12
    0x27c76ec: pop    r14
    0x27c76ee: pop    r15
    0x27c76f0: ret
    0x27c76f1: mov    rbx,rax
    0x27c76f4: mov    rdi,r15
    0x27c76f7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c76fc: jmp    27c7701
    0x27c76fe: mov    rbx,rax
    0x27c7701: mov    rdi,r14
    0x27c7704: call   1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    0x27c7709: mov    rdi,rbx
    0x27c770c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c7690);
}

// XP2 pending 0x27c8140
Entry::Entry(const GameCore::Cache::PlayerAi::EventStream::Entry &) {
    /* XP2 assembly
    0x27c8140: push   r15
    0x27c8142: push   r14
    0x27c8144: push   r12
    0x27c8146: push   rbx
    0x27c8147: push   rax
    0x27c8148: mov    r12,rsi
    0x27c814b: mov    rbx,rdi
    0x27c814e: mov    eax,DWORD PTR [r12]
    0x27c8152: mov    DWORD PTR [rbx],eax
    0x27c8154: lea    r14,[rbx+0x8]
    0x27c8158: lea    rsi,[r12+0x8]
    0x27c815d: mov    rdi,r14
    0x27c8160: call   1f2ed60 <GameCore::Cache::AI::GrandStrategic::Values::Values(GameCore::Cache::AI::GrandStrategic::Values const&)@plt>
    0x27c8165: lea    r15,[rbx+0x98]
    0x27c816c: lea    rsi,[r12+0x98]
    0x27c8174: mov    rdi,r15
    0x27c8177: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c817c: add    rbx,0xb0
    0x27c8183: add    r12,0xb0
    0x27c818a: mov    rdi,rbx
    0x27c818d: mov    rsi,r12
    0x27c8190: call   1f97a20 <Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8195: add    rsp,0x8
    0x27c8199: pop    rbx
    0x27c819a: pop    r12
    0x27c819c: pop    r14
    0x27c819e: pop    r15
    0x27c81a0: ret
    0x27c81a1: mov    rbx,rax
    0x27c81a4: mov    rdi,r15
    0x27c81a7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c81ac: jmp    27c81b1
    0x27c81ae: mov    rbx,rax
    0x27c81b1: mov    rdi,r14
    0x27c81b4: call   1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    0x27c81b9: mov    rdi,rbx
    0x27c81bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27c8140);
}

} // namespace xp2::GameCore::Cache::PlayerAi::EventStream
