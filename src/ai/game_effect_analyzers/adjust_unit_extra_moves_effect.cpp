
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitExtraMovesEffect
// XP2 pending 0x20cd610
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitExtraMovesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cd610: push   rbp
    0x20cd611: push   rbx
    0x20cd612: sub    rsp,0x58
    0x20cd616: xorps  xmm0,xmm0
    0x20cd619: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cd61e: lea    rdi,[rsp+0x38]
    0x20cd623: lea    rdx,[rsp+0x10]
    0x20cd628: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cd62d: lea    rdi,[rsp+0x10]
    0x20cd632: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd637: lea    rsi,[rip+0xdcb578]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cd63e: lea    rdi,[rsp+0x28]
    0x20cd643: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cd648: lea    rdi,[rsp+0x8]
    0x20cd64d: xor    esi,esi
    0x20cd64f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd654: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cd659: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cd65e: lea    rdi,[rsp+0x10]
    0x20cd663: lea    rsi,[rsp+0x38]
    0x20cd668: lea    r8,[rsp+0x8]
    0x20cd66d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cd672: lea    rdi,[rsp+0x10]
    0x20cd677: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cd67c: mov    ebp,eax
    0x20cd67e: test   ebp,ebp
    0x20cd680: je     20cd6b8
    0x20cd682: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cd687: lea    rdx,[rip+0xd3d75a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cd68e: mov    edi,0x10
    0x20cd693: mov    ecx,0x12c3
    0x20cd698: mov    r8d,0x33
    0x20cd69e: xor    r9d,r9d
    0x20cd6a1: mov    esi,eax
    0x20cd6a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cd6a8: mov    rbx,rax
    0x20cd6ab: mov    rdi,rbx
    0x20cd6ae: call   1ebe9c0 <GameCore::AI::AdjustUnitExtraMovesEffect::MoveData::MoveData()@plt>
    0x20cd6b3: mov    DWORD PTR [rbx+0x8],ebp
    0x20cd6b6: jmp    20cd6ba
    0x20cd6b8: xor    ebx,ebx
    0x20cd6ba: lea    rdi,[rsp+0x38]
    0x20cd6bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd6c4: mov    rax,rbx
    0x20cd6c7: add    rsp,0x58
    0x20cd6cb: pop    rbx
    0x20cd6cc: pop    rbp
    0x20cd6cd: ret
    0x20cd6ce: jmp    20cd6e7
    0x20cd6d0: mov    rbx,rax
    0x20cd6d3: lea    rdi,[rsp+0x10]
    0x20cd6d8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd6dd: mov    rdi,rbx
    0x20cd6e0: call   1f76d40 <_Unwind_Resume@plt>
    0x20cd6e5: jmp    20cd6e7
    0x20cd6e7: mov    rbx,rax
    0x20cd6ea: lea    rdi,[rsp+0x38]
    0x20cd6ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd6f4: mov    rdi,rbx
    0x20cd6f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cd610";
}
// XP2 pending 0x20cd700
bool GameCore::AI::AdjustUnitExtraMovesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cd700: push   rbp
    0x20cd701: push   r15
    0x20cd703: push   r14
    0x20cd705: push   r12
    0x20cd707: push   rbx
    0x20cd708: sub    rsp,0x50
    0x20cd70c: mov    rbp,rdx
    0x20cd70f: mov    rbx,rsi
    0x20cd712: test   rbp,rbp
    0x20cd715: je     20cd864
    0x20cd71b: mov    r14b,0x1
    0x20cd71e: cmp    QWORD PTR [rbx+0x90],0x0
    0x20cd726: je     20cd867
    0x20cd72c: cmp    QWORD PTR [rbx+0x80],0x0
    0x20cd734: je     20cd867
    0x20cd73a: lea    rdi,[rsp+0x8]
    0x20cd73f: xor    esi,esi
    0x20cd741: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd746: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cd74d: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x20cd752: test   eax,eax
    0x20cd754: jle    20cd7ed
    0x20cd75a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cd761: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x20cd766: mov    rdi,rax
    0x20cd769: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x20cd76e: mov    r15,rax
    0x20cd771: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cd778: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20cd77d: lea    r12,[rsp+0x10]
    0x20cd782: mov    rdi,r12
    0x20cd785: mov    rsi,r15
    0x20cd788: mov    edx,eax
    0x20cd78a: call   1e20290 <GameCore::AI::UnitProduction::GetUnitEfficiency(GameCore::UnitTypes) const@plt>
    0x20cd78f: mov    esi,DWORD PTR [rbp+0x8]
    0x20cd792: lea    rbp,[rsp+0x40]
    0x20cd797: mov    rdi,rbp
    0x20cd79a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd79f: lea    r15,[rsp+0x38]
    0x20cd7a4: mov    rdi,r15
    0x20cd7a7: mov    rsi,r12
    0x20cd7aa: mov    rdx,rbp
    0x20cd7ad: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cd7b2: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cd7b9: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x20cd7be: lea    rbp,[rsp+0x30]
    0x20cd7c3: mov    rdi,rbp
    0x20cd7c6: mov    esi,eax
    0x20cd7c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd7cd: lea    r12,[rsp+0x48]
    0x20cd7d2: mov    rdi,r12
    0x20cd7d5: mov    rsi,r15
    0x20cd7d8: mov    rdx,rbp
    0x20cd7db: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20cd7e0: lea    rdi,[rsp+0x8]
    0x20cd7e5: mov    rsi,r12
    0x20cd7e8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cd7ed: lea    rbp,[rsp+0x20]
    0x20cd7f2: lea    rsi,[rsp+0x8]
    0x20cd7f7: mov    rdi,rbp
    0x20cd7fa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cd7ff: mov    rax,QWORD PTR [rip+0x1a3f052]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cd806: mov    edx,DWORD PTR [rax]
    0x20cd808: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cd80f: lea    r15,[rsp+0x28]
    0x20cd814: mov    rdi,r15
    0x20cd817: mov    rsi,rbp
    0x20cd81a: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cd81f: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cd827: lea    r12,[rsp+0x18]
    0x20cd82c: mov    rdi,r12
    0x20cd82f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cd834: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cd83a: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cd841: lea    rbp,[rsp+0x10]
    0x20cd846: mov    rdi,rbp
    0x20cd849: mov    rsi,r15
    0x20cd84c: mov    rdx,r12
    0x20cd84f: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cd854: mov    rdi,rbp
    0x20cd857: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cd85c: add    DWORD PTR [rbx+0xc0],eax
    0x20cd862: jmp    20cd867
    0x20cd864: xor    r14d,r14d
    0x20cd867: mov    eax,r14d
    0x20cd86a: add    rsp,0x50
    0x20cd86e: pop    rbx
    0x20cd86f: pop    r12
    0x20cd871: pop    r14
    0x20cd873: pop    r15
    0x20cd875: pop    rbp
    0x20cd876: ret
    */
    throw "TODO: reconstruct 0x20cd700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitExtraMovesEffect::MoveData
// XP2 pending 0x20def60
GameCore::AI::AdjustUnitExtraMovesEffect::MoveData::MoveData() {
    /* XP2 assembly
    0x20def60: push   rbx
    0x20def61: mov    rbx,rdi
    0x20def64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20def69: mov    rax,QWORD PTR [rip+0x1a2d598]        # 3b0c508 <vtable for GameCore::AI::AdjustUnitExtraMovesEffect::MoveData+0xf9c80>
    0x20def70: add    rax,0x10
    0x20def74: mov    QWORD PTR [rbx],rax
    0x20def77: pop    rbx
    0x20def78: ret
    */
    throw "TODO: reconstruct 0x20def60";
}
// XP2 pending 0x20e19c0
GameCore::AI::AdjustUnitExtraMovesEffect::MoveData::~MoveData() {
    /* XP2 assembly
    0x20e19c0: push   rbx
    0x20e19c1: mov    rbx,rdi
    0x20e19c4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e19c9: mov    rdi,rbx
    0x20e19cc: pop    rbx
    0x20e19cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e19c0";
}
#endif // XP2 scaffold
