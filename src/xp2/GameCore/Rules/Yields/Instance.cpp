#include "xp2/GameCore/Rules/Yields/Instance.hpp"

namespace xp2::GameCore::Rules::Yields {

// XP2 pending 0x2bf5a00
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf5a00: mov    al,0x1
    0x2bf5a02: cmp    esi,0x83626bbf
    0x2bf5a08: je     2bf5a0e
    0x2bf5a0a: test   esi,esi
    0x2bf5a0c: jne    2bf5a0f
    0x2bf5a0e: ret
    0x2bf5a0f: xor    eax,eax
    0x2bf5a11: ret
    */
    xp2::unimplemented(0x2bf5a00);
}

// XP2 pending 0x2bf5a20
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf5a20: cmp    esi,0x83626bbf
    0x2bf5a26: sete   al
    0x2bf5a29: ret
    */
    xp2::unimplemented(0x2bf5a20);
}

// XP2 pending 0x2bf5a30
Instance::Instance() {
    /* XP2 assembly
    0x2bf5a30: push   rbx
    0x2bf5a31: mov    rbx,rdi
    0x2bf5a34: call   1ea6660 <GameCore::Rules::Yields::Shared::Instance::Instance()@plt>
    0x2bf5a39: mov    rdi,rbx
    0x2bf5a3c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bf5a41: mov    rax,QWORD PTR [rip+0xf162f0]        # 3b0bd38 <vtable for GameCore::Rules::Yields::Instance+0x27c68>
    0x2bf5a48: add    rax,0x10
    0x2bf5a4c: mov    QWORD PTR [rbx],rax
    0x2bf5a4f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bf5a56: pop    rbx
    0x2bf5a57: ret
    */
    xp2::unimplemented(0x2bf5a30);
}

// XP2 pending 0x2bf5a60
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf5a60: lea    rax,[rdi+0x8]
    0x2bf5a64: mov    rdi,rsi
    0x2bf5a67: mov    rsi,rax
    0x2bf5a6a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bf5a60);
}

// XP2 pending 0x2bf5a70
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf5a70: ret
    */
    xp2::unimplemented(0x2bf5a70);
}

// XP2 pending 0x2bf5aa0
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bf5aa0: mov    rdi,QWORD PTR [rip+0x1010d31]        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf5aa7: test   rdi,rdi
    0x2bf5aaa: je     2bf5ab7
    0x2bf5aac: push   rax
    0x2bf5aad: mov    rax,QWORD PTR [rdi]
    0x2bf5ab0: call   QWORD PTR [rax+0x8]
    0x2bf5ab3: add    rsp,0x8
    0x2bf5ab7: mov    QWORD PTR [rip+0x1010d16],0x0        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf5ac2: ret
    */
    xp2::unimplemented(0x2bf5aa0);
}

// XP2 pending 0x2bf6880
int Instance::GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) {
    /* XP2 assembly
    0x2bf6880: push   rbp
    0x2bf6881: push   r15
    0x2bf6883: push   r14
    0x2bf6885: push   r13
    0x2bf6887: push   r12
    0x2bf6889: push   rbx
    0x2bf688a: sub    rsp,0x18
    0x2bf688e: mov    r15d,r9d
    0x2bf6891: mov    DWORD PTR [rsp+0xc],r8d
    0x2bf6896: mov    r12d,ecx
    0x2bf6899: mov    r13d,edx
    0x2bf689c: mov    rbx,rsi
    0x2bf689f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2bf68a4: mov    rbp,rax
    0x2bf68a7: mov    rax,QWORD PTR [rbx]
    0x2bf68aa: xor    esi,esi
    0x2bf68ac: mov    rdi,rbx
    0x2bf68af: call   QWORD PTR [rax+0x18]
    0x2bf68b2: test   al,al
    0x2bf68b4: jne    2bf68d9
    0x2bf68b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2bf68ba: mov    r14,QWORD PTR [rax+0x78]
    0x2bf68be: lea    rdi,[rsp+0x10]
    0x2bf68c3: mov    rsi,rbx
    0x2bf68c6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2bf68cb: mov    rdi,rbp
    0x2bf68ce: lea    rsi,[rsp+0x10]
    0x2bf68d3: call   r14
    0x2bf68d6: mov    rbx,rax
    0x2bf68d9: mov    rdi,rbp
    0x2bf68dc: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2bf68e1: mov    QWORD PTR [rsp],0x0
    0x2bf68e9: mov    rdi,rax
    0x2bf68ec: mov    esi,r13d
    0x2bf68ef: mov    edx,r12d
    0x2bf68f2: mov    ecx,DWORD PTR [rsp+0xc]
    0x2bf68f6: mov    r8d,r15d
    0x2bf68f9: mov    r9,rbx
    0x2bf68fc: call   1f1b8f0 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x2bf6901: add    rsp,0x18
    0x2bf6905: pop    rbx
    0x2bf6906: pop    r12
    0x2bf6908: pop    r13
    0x2bf690a: pop    r14
    0x2bf690c: pop    r15
    0x2bf690e: pop    rbp
    0x2bf690f: ret
    */
    xp2::unimplemented(0x2bf6880);
}

// XP2 pending 0x2bf6ba0
Instance::~Instance() {
    /* XP2 assembly
    0x2bf6ba0: push   rbx
    0x2bf6ba1: mov    rbx,rdi
    0x2bf6ba4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf6ba9: mov    rdi,rbx
    0x2bf6bac: pop    rbx
    0x2bf6bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bf6ba0);
}

// XP2 pending 0x2bf6bc0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bf6bc0: mov    eax,0x83626bbf
    0x2bf6bc5: ret
    */
    xp2::unimplemented(0x2bf6bc0);
}

} // namespace xp2::GameCore::Rules::Yields
