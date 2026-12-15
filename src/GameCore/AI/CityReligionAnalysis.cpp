#include "GameCore/AI/CityReligionAnalysis.hpp"

namespace GameCore::AI {

// XP2 pending 0x2172040
AutoVariableString CityReligionAnalysis::toString() const {
    /* XP2 assembly
    0x2172040: push   rbp
    0x2172041: push   r15
    0x2172043: push   r14
    0x2172045: push   r13
    0x2172047: push   r12
    0x2172049: push   rbx
    0x217204a: sub    rsp,0x28
    0x217204e: mov    rbx,rsi
    0x2172051: mov    r14,rdi
    0x2172054: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2172059: mov    esi,0x40
    0x217205e: mov    rdi,r14
    0x2172061: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2172066: mov    rdi,rbx
    0x2172069: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x217206e: mov    DWORD PTR [rsp+0xc],eax
    0x2172072: mov    rdi,rbx
    0x2172075: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x217207a: mov    DWORD PTR [rsp+0x8],eax
    0x217207e: mov    rdi,rbx
    0x2172081: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2172086: mov    r13d,eax
    0x2172089: mov    r12d,DWORD PTR [rbx+0x8]
    0x217208d: mov    eax,DWORD PTR [rbx+0xc]
    0x2172090: mov    QWORD PTR [rsp+0x20],rax
    0x2172095: mov    eax,DWORD PTR [rbx+0x10]
    0x2172098: mov    QWORD PTR [rsp+0x18],rax
    0x217209d: mov    eax,DWORD PTR [rbx+0x14]
    0x21720a0: mov    QWORD PTR [rsp+0x10],rax
    0x21720a5: lea    rdi,[rbx+0x18]
    0x21720a9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21720ae: mov    r15d,eax
    0x21720b1: lea    rdi,[rbx+0x1c]
    0x21720b5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21720ba: mov    ebp,eax
    0x21720bc: cmp    BYTE PTR [rbx+0x20],0x0
    0x21720c0: lea    rax,[rip+0xc8bbf1]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x21720c7: lea    rbx,[rip+0xc8bb12]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x21720ce: cmove  rbx,rax
    0x21720d2: lea    rsi,[rip+0xcbb318]        # 2e2d3f1 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0xa1>
    0x21720d9: mov    eax,0x0
    0x21720de: mov    rdi,r14
    0x21720e1: mov    edx,DWORD PTR [rsp+0xc]
    0x21720e5: mov    ecx,DWORD PTR [rsp+0x8]
    0x21720e9: mov    r8d,r13d
    0x21720ec: mov    r9d,r12d
    0x21720ef: push   rbx
    0x21720f0: push   rbp
    0x21720f1: push   r15
    0x21720f3: push   QWORD PTR [rsp+0x28]
    0x21720f7: push   QWORD PTR [rsp+0x38]
    0x21720fb: push   QWORD PTR [rsp+0x48]
    0x21720ff: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2172104: add    rsp,0x30
    0x2172108: mov    rax,r14
    0x217210b: add    rsp,0x28
    0x217210f: pop    rbx
    0x2172110: pop    r12
    0x2172112: pop    r13
    0x2172114: pop    r14
    0x2172116: pop    r15
    0x2172118: pop    rbp
    0x2172119: ret
    0x217211a: mov    rbx,rax
    0x217211d: mov    rdi,r14
    0x2172120: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172125: mov    rdi,rbx
    0x2172128: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2172040);
}

// Linux XP2 RVA 0x217a2b0
CityReligionAnalysis::CityReligionAnalysis() = default;

// Linux XP2 RVA 0x217a410
CityReligionAnalysis::~CityReligionAnalysis() = default;

// Linux XP2 RVA 0x217ae50
CityReligionAnalysis::CityReligionAnalysis(const GameCore::AI::CityReligionAnalysis &) = default;

// Linux XP2 RVA 0x217af50
CityReligionAnalysis::CityReligionAnalysis(GameCore::AI::CityReligionAnalysis &&) = default;

} // namespace GameCore::AI
