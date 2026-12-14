#include "xp2/GameCore/Rules/Movement/Instance.hpp"
#include "xp2/GameCore/LayeredPlotCoord.hpp"

namespace xp2::GameCore::Rules::Movement {

// XP2 pending 0x2bece70
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bece70: mov    al,0x1
    0x2bece72: cmp    esi,0xcd11f644
    0x2bece78: je     2bece7e
    0x2bece7a: test   esi,esi
    0x2bece7c: jne    2bece7f
    0x2bece7e: ret
    0x2bece7f: xor    eax,eax
    0x2bece81: ret
    */
    xp2::unimplemented(0x2bece70);
}

// XP2 pending 0x2bece90
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bece90: cmp    esi,0xcd11f644
    0x2bece96: sete   al
    0x2bece99: ret
    */
    xp2::unimplemented(0x2bece90);
}

// XP2 pending 0x2becea0
Instance::Instance() {
    /* XP2 assembly
    0x2becea0: push   rbx
    0x2becea1: mov    rbx,rdi
    0x2becea4: call   1e04170 <GameCore::Rules::Movement::Shared::Instance::Instance()@plt>
    0x2becea9: mov    rdi,rbx
    0x2beceac: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2beceb1: mov    rax,QWORD PTR [rip+0xf30488]        # 3b1d340 <vtable for GameCore::Rules::Movement::Instance+0x39ab0>
    0x2beceb8: add    rax,0x10
    0x2becebc: mov    QWORD PTR [rbx],rax
    0x2becebf: mov    DWORD PTR [rbx+0x8],0x0
    0x2becec6: pop    rbx
    0x2becec7: ret
    */
    xp2::unimplemented(0x2becea0);
}

// XP2 pending 0x2beced0
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2beced0: lea    rax,[rdi+0x8]
    0x2beced4: mov    rdi,rsi
    0x2beced7: mov    rsi,rax
    0x2beceda: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2beced0);
}

// XP2 pending 0x2becee0
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2becee0: ret
    */
    xp2::unimplemented(0x2becee0);
}

// XP2 pending 0x2becf10
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2becf10: mov    rdi,QWORD PTR [rip+0x1019891]        # 3c067a8 <GameCore::Rules::Movement::ms_pkInstance>
    0x2becf17: test   rdi,rdi
    0x2becf1a: je     2becf27
    0x2becf1c: push   rax
    0x2becf1d: mov    rax,QWORD PTR [rdi]
    0x2becf20: call   QWORD PTR [rax+0x8]
    0x2becf23: add    rsp,0x8
    0x2becf27: mov    QWORD PTR [rip+0x1019876],0x0        # 3c067a8 <GameCore::Rules::Movement::ms_pkInstance>
    0x2becf32: ret
    */
    xp2::unimplemented(0x2becf10);
}

// XP2 pending 0x2bed340
bool Instance::IsInEnemyZOC(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::ReligionTypes eReligion, GameCore::LayeredPlotCoord kLocation, GameCore::PlotCoord kFinalDestinationLocation, bool bWillBeStacked) {
    /* XP2 assembly
    0x2bed340: push   rbp
    0x2bed341: push   r15
    0x2bed343: push   r14
    0x2bed345: push   r13
    0x2bed347: push   r12
    0x2bed349: push   rbx
    0x2bed34a: sub    rsp,0x18
    0x2bed34e: mov    rbx,r9
    0x2bed351: mov    r14,r8
    0x2bed354: mov    r15d,ecx
    0x2bed357: mov    r12d,edx
    0x2bed35a: mov    r13d,esi
    0x2bed35d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2bed362: mov    rcx,QWORD PTR [rax]
    0x2bed365: mov    esi,DWORD PTR [rbx]
    0x2bed367: mov    edx,DWORD PTR [rbx+0x4]
    0x2bed36a: mov    rdi,rax
    0x2bed36d: call   QWORD PTR [rcx+0x68]
    0x2bed370: mov    rbx,rax
    0x2bed373: lea    rbp,[rsp+0x8]
    0x2bed378: mov    rdi,rbp
    0x2bed37b: mov    rsi,r14
    0x2bed37e: call   1faf710 <GameCore::LayeredPlotCoord::LayeredPlotCoord(GameCore::LayeredPlotCoord const&)@plt>
    0x2bed383: movzx  eax,BYTE PTR [rsp+0x50]
    0x2bed388: mov    DWORD PTR [rsp],eax
    0x2bed38b: mov    esi,r13d
    0x2bed38e: mov    edx,r12d
    0x2bed391: mov    ecx,r15d
    0x2bed394: mov    r8,rbp
    0x2bed397: mov    r9,rbx
    0x2bed39a: call   1ea7490 <GameCore::Rules::Movement::Instance::IsInEnemyZOC(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::ReligionTypes, GameCore::LayeredPlotCoord, GameCore::Map::Plot::Instance const*, bool)@plt>
    0x2bed39f: add    rsp,0x18
    0x2bed3a3: pop    rbx
    0x2bed3a4: pop    r12
    0x2bed3a6: pop    r13
    0x2bed3a8: pop    r14
    0x2bed3aa: pop    r15
    0x2bed3ac: pop    rbp
    0x2bed3ad: ret
    */
    xp2::unimplemented(0x2bed340);
}

// XP2 pending 0x2beefe0
Instance::~Instance() {
    /* XP2 assembly
    0x2beefe0: push   rbx
    0x2beefe1: mov    rbx,rdi
    0x2beefe4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2beefe9: mov    rdi,rbx
    0x2beefec: pop    rbx
    0x2beefed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2beefe0);
}

// XP2 pending 0x2bef000
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bef000: mov    eax,0xcd11f644
    0x2bef005: ret
    */
    xp2::unimplemented(0x2bef000);
}

} // namespace xp2::GameCore::Rules::Movement
