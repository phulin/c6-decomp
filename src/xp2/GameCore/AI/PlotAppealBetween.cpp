#include "xp2/GameCore/AI/PlotAppealBetween.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0f80
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAppealBetween::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0f80: push   r14
    0x20f0f82: push   rbx
    0x20f0f83: sub    rsp,0x68
    0x20f0f87: mov    rbx,rdx
    0x20f0f8a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0f8f: lea    rdx,[rip+0xd23800]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0f96: mov    edi,0x10
    0x20f0f9b: mov    ecx,0x5a8
    0x20f0fa0: mov    r8d,0x33
    0x20f0fa6: xor    r9d,r9d
    0x20f0fa9: mov    esi,eax
    0x20f0fab: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0fb0: mov    r14,rax
    0x20f0fb3: mov    rdi,r14
    0x20f0fb6: call   1f2b8c0 <GameCore::AI::PlotAppealBetween::AppealData::AppealData()@plt>
    0x20f0fbb: xorps  xmm0,xmm0
    0x20f0fbe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20f0fc3: lea    rdi,[rsp+0x48]
    0x20f0fc8: lea    rdx,[rsp+0x10]
    0x20f0fcd: mov    rsi,rbx
    0x20f0fd0: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20f0fd5: lea    rdi,[rsp+0x10]
    0x20f0fda: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20f0fdf: lea    rsi,[rip+0xd2384b]        # 2e14831 <std::__1::piecewise_construct+0x9c>
    0x20f0fe6: lea    rdi,[rsp+0x38]
    0x20f0feb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20f0ff0: lea    rdi,[rsp+0x8]
    0x20f0ff5: mov    esi,0xfffffff6
    0x20f0ffa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f0fff: mov    rdx,QWORD PTR [rsp+0x38]
    0x20f1004: mov    rcx,QWORD PTR [rsp+0x40]
    0x20f1009: lea    rdi,[rsp+0x10]
    0x20f100e: lea    rsi,[rsp+0x48]
    0x20f1013: lea    r8,[rsp+0x8]
    0x20f1018: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20f101d: lea    rdi,[rsp+0x10]
    0x20f1022: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20f1027: mov    DWORD PTR [r14+0x8],eax
    0x20f102b: lea    rsi,[rip+0xd2380d]        # 2e1483f <std::__1::piecewise_construct+0xaa>
    0x20f1032: lea    rdi,[rsp+0x28]
    0x20f1037: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20f103c: lea    rdi,[rsp+0x8]
    0x20f1041: mov    esi,0x64
    0x20f1046: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f104b: mov    rdx,QWORD PTR [rsp+0x28]
    0x20f1050: mov    rcx,QWORD PTR [rsp+0x30]
    0x20f1055: lea    rdi,[rsp+0x10]
    0x20f105a: lea    rsi,[rsp+0x48]
    0x20f105f: lea    r8,[rsp+0x8]
    0x20f1064: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20f1069: lea    rdi,[rsp+0x10]
    0x20f106e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20f1073: mov    DWORD PTR [r14+0xc],eax
    0x20f1077: lea    rdi,[rsp+0x48]
    0x20f107c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20f1081: mov    rax,r14
    0x20f1084: add    rsp,0x68
    0x20f1088: pop    rbx
    0x20f1089: pop    r14
    0x20f108b: ret
    0x20f108c: jmp    20f10a7
    0x20f108e: jmp    20f10a7
    0x20f1090: mov    rbx,rax
    0x20f1093: lea    rdi,[rsp+0x10]
    0x20f1098: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20f109d: mov    rdi,rbx
    0x20f10a0: call   1f76d40 <_Unwind_Resume@plt>
    0x20f10a5: jmp    20f10a7
    0x20f10a7: mov    rbx,rax
    0x20f10aa: lea    rdi,[rsp+0x48]
    0x20f10af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20f10b4: mov    rdi,rbx
    0x20f10b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f0f80);
}

// XP2 pending 0x20f10c0
bool PlotAppealBetween::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f10c0: push   r14
    0x20f10c2: push   rbx
    0x20f10c3: push   rax
    0x20f10c4: mov    rbx,rdx
    0x20f10c7: mov    r14,rsi
    0x20f10ca: test   rbx,rbx
    0x20f10cd: je     20f10e6
    0x20f10cf: mov    rdi,QWORD PTR [r14+0x88]
    0x20f10d6: test   rdi,rdi
    0x20f10d9: je     20f10e6
    0x20f10db: mov    rax,QWORD PTR [rdi]
    0x20f10de: call   QWORD PTR [rax+0x30]
    0x20f10e1: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f10e4: jge    20f10ea
    0x20f10e6: xor    eax,eax
    0x20f10e8: jmp    20f10fd
    0x20f10ea: mov    rdi,QWORD PTR [r14+0x88]
    0x20f10f1: mov    rax,QWORD PTR [rdi]
    0x20f10f4: call   QWORD PTR [rax+0x30]
    0x20f10f7: cmp    eax,DWORD PTR [rbx+0xc]
    0x20f10fa: setle  al
    0x20f10fd: add    rsp,0x8
    0x20f1101: pop    rbx
    0x20f1102: pop    r14
    0x20f1104: ret
    */
    xp2::unimplemented(0x20f10c0);
}

// XP2 pending 0x20f1110
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAppealBetween::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f1110: push   r14
    0x20f1112: push   rbx
    0x20f1113: push   rax
    0x20f1114: mov    r14,rsi
    0x20f1117: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f111c: lea    rdx,[rip+0xd23673]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1123: mov    edi,0x10
    0x20f1128: mov    ecx,0x5bb
    0x20f112d: mov    r8d,0x33
    0x20f1133: xor    r9d,r9d
    0x20f1136: mov    esi,eax
    0x20f1138: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f113d: mov    rbx,rax
    0x20f1140: mov    rdi,rbx
    0x20f1143: call   1f2b8c0 <GameCore::AI::PlotAppealBetween::AppealData::AppealData()@plt>
    0x20f1148: mov    eax,DWORD PTR [r14+0x8]
    0x20f114c: mov    DWORD PTR [rbx+0x8],eax
    0x20f114f: mov    eax,DWORD PTR [r14+0xc]
    0x20f1153: mov    DWORD PTR [rbx+0xc],eax
    0x20f1156: mov    rax,rbx
    0x20f1159: add    rsp,0x8
    0x20f115d: pop    rbx
    0x20f115e: pop    r14
    0x20f1160: ret
    */
    xp2::unimplemented(0x20f1110);
}

// XP2 pending 0x20f35a0
PlotAppealBetween::AppealData::AppealData() {
    /* XP2 assembly
    0x20f35a0: push   rbx
    0x20f35a1: mov    rbx,rdi
    0x20f35a4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f35a9: mov    rax,QWORD PTR [rip+0x1a24de8]        # 3b18398 <vtable for GameCore::AI::PlotAppealBetween::AppealData+0x102830>
    0x20f35b0: add    rax,0x10
    0x20f35b4: mov    QWORD PTR [rbx],rax
    0x20f35b7: pop    rbx
    0x20f35b8: ret
    */
    xp2::unimplemented(0x20f35a0);
}

// XP2 pending 0x20f3c50
PlotAppealBetween::AppealData::~AppealData() {
    /* XP2 assembly
    0x20f3c50: push   rbx
    0x20f3c51: mov    rbx,rdi
    0x20f3c54: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3c59: mov    rdi,rbx
    0x20f3c5c: pop    rbx
    0x20f3c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3c50);
}

} // namespace xp2::GameCore::AI
