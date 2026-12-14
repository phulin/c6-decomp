
#if 0 // XP2 scaffold
// GameCore::Cache::Game::DiplomaticRelations
// XP2 pending 0x2747170
GameCore::Cache::Game::DiplomaticRelations::DiplomaticRelations() {
    /* XP2 assembly
    0x2747170: jmp    1f85ab0 <GameCore::Cache::Game::DiplomaticRelations::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2747170";
}
// XP2 pending 0x2747180
GameCore::Cache::Game::DiplomaticRelations::~DiplomaticRelations() {
    /* XP2 assembly
    0x2747180: jmp    1e36850 <GameCore::Cache::Game::DiplomaticRelations::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2747180";
}
// XP2 pending 0x2747190
void GameCore::Cache::Game::DiplomaticRelations::Initialize(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2747190: mov    rax,rdi
    0x2747193: xor    edx,edx
    0x2747195: mov    rdi,rsi
    0x2747198: mov    rsi,rax
    0x274719b: jmp    1e4a470 <GameCore::Cache::Game::DiplomaticRelations::Fill(GameCore::Game::DiplomaticRelations const*, GameCore::Cache::Game::DiplomaticRelations::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2747190";
}
// XP2 pending 0x27472b0
void GameCore::Cache::Game::DiplomaticRelations::Uninitialize() {
    /* XP2 assembly
    0x27472b0: ret
    */
    throw "TODO: reconstruct 0x27472b0";
}
// XP2 pending 0x27472c0
void GameCore::Cache::Game::DiplomaticRelations::Update(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27472c0: push   r14
    0x27472c2: push   rbx
    0x27472c3: push   rax
    0x27472c4: mov    rbx,rsi
    0x27472c7: mov    r14,rdi
    0x27472ca: test   ecx,ecx
    0x27472cc: je     27472d6
    0x27472ce: mov    rdi,rbx
    0x27472d1: call   1f99b10 <GameCore::Cache::Game::DiplomaticRelations::Check(GameCore::Game::DiplomaticRelations const*, GameCore::Cache::Game::DiplomaticRelations::Values const&)@plt>
    0x27472d6: xor    edx,edx
    0x27472d8: mov    rdi,rbx
    0x27472db: mov    rsi,r14
    0x27472de: add    rsp,0x8
    0x27472e2: pop    rbx
    0x27472e3: pop    r14
    0x27472e5: jmp    1e4a470 <GameCore::Cache::Game::DiplomaticRelations::Fill(GameCore::Game::DiplomaticRelations const*, GameCore::Cache::Game::DiplomaticRelations::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x27472c0";
}
// XP2 pending 0x2747340
String::Basic GameCore::Cache::Game::DiplomaticRelations::GetAllianceBenefitsString(GameCore::AllianceTypes eAlliance, int iLevel, bool bIncludePrevious) const {
    /* XP2 assembly
    0x2747340: push   rbp
    0x2747341: push   r15
    0x2747343: push   r14
    0x2747345: push   r13
    0x2747347: push   r12
    0x2747349: push   rbx
    0x274734a: push   rax
    0x274734b: mov    r14d,r8d
    0x274734e: mov    r13d,ecx
    0x2747351: mov    ebp,edx
    0x2747353: mov    r15,rsi
    0x2747356: mov    r12,rdi
    0x2747359: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x274735e: mov    rdi,rax
    0x2747361: call   1f1b120 <GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_COUNT() const@plt>
    0x2747366: mov    ebx,eax
    0x2747368: cmp    ebp,0xffffffff
    0x274736b: je     27473a5
    0x274736d: cmp    ebx,r13d
    0x2747370: jl     27473a5
    0x2747372: mov    rdi,r15
    0x2747375: call   1f27410 <eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>::size() const@plt>
    0x274737a: test   ebp,ebp
    0x274737c: js     27473a5
    0x274737e: test   r13d,r13d
    0x2747381: jle    27473a5
    0x2747383: imul   ebx,ebp
    0x2747386: add    ebx,r13d
    0x2747389: cmp    ebx,eax
    0x274738b: jg     27473a5
    0x274738d: add    ebx,0xffffffff
    0x2747390: mov    rdi,r15
    0x2747393: mov    esi,ebx
    0x2747395: call   1ece2c0 <eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>::at(unsigned int) const@plt>
    0x274739a: test   r14b,r14b
    0x274739d: je     27473af
    0x274739f: add    rax,0x8
    0x27473a3: jmp    27473b3
    0x27473a5: mov    rdi,r12
    0x27473a8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x27473ad: jmp    27473be
    0x27473af: add    rax,0x10
    0x27473b3: mov    rdi,r12
    0x27473b6: mov    rsi,rax
    0x27473b9: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27473be: mov    rax,r12
    0x27473c1: add    rsp,0x8
    0x27473c5: pop    rbx
    0x27473c6: pop    r12
    0x27473c8: pop    r13
    0x27473ca: pop    r14
    0x27473cc: pop    r15
    0x27473ce: pop    rbp
    0x27473cf: ret
    */
    throw "TODO: reconstruct 0x2747340";
}
// XP2 pending 0x27473d0
int GameCore::Cache::Game::DiplomaticRelations::GetMinPeaceDuration() {
    /* XP2 assembly
    0x27473d0: mov    eax,DWORD PTR [rdi+0x20]
    0x27473d3: ret
    */
    throw "TODO: reconstruct 0x27473d0";
}
// XP2 pending 0x27473e0
int GameCore::Cache::Game::DiplomaticRelations::GetDenounceTimeLimit() {
    /* XP2 assembly
    0x27473e0: mov    eax,DWORD PTR [rdi+0x24]
    0x27473e3: ret
    */
    throw "TODO: reconstruct 0x27473e0";
}
// XP2 pending 0x27473f0
const GameCore::Cache::Game::GrievanceLogItem * GameCore::Cache::Game::DiplomaticRelations::GetGrievanceLogEntryByIndex(int iIndex) const {
    /* XP2 assembly
    0x27473f0: push   rbx
    0x27473f1: mov    ebx,esi
    0x27473f3: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x27473f8: mov    rdi,rax
    0x27473fb: mov    esi,ebx
    0x27473fd: pop    rbx
    0x27473fe: jmp    1e7f740 <GameCore::Game::DiplomaticRelations::GetGrievanceLogEntryByIndex(int) const@plt>
    */
    throw "TODO: reconstruct 0x27473f0";
}
// XP2 pending 0x2747410
int GameCore::Cache::Game::DiplomaticRelations::GetNumGrievanceLogEntries() const {
    /* XP2 assembly
    0x2747410: push   rax
    0x2747411: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2747416: mov    rdi,rax
    0x2747419: pop    rax
    0x274741a: jmp    1f25b70 <GameCore::Game::DiplomaticRelations::GetNumGrievanceLogEntries() const@plt>
    */
    throw "TODO: reconstruct 0x2747410";
}
// XP2 pending 0x2747420
int GameCore::Cache::Game::DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    /* XP2 assembly
    0x2747420: push   rbp
    0x2747421: push   rbx
    0x2747422: push   rax
    0x2747423: mov    ebx,edx
    0x2747425: mov    ebp,esi
    0x2747427: call   1ed7040 <GameCore::Game::DiplomaticRelations::Edit()@plt>
    0x274742c: mov    rdi,rax
    0x274742f: mov    esi,ebp
    0x2747431: mov    edx,ebx
    0x2747433: add    rsp,0x8
    0x2747437: pop    rbx
    0x2747438: pop    rbp
    0x2747439: jmp    1ee8bb0 <GameCore::Game::DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2747420";
}
// XP2 pending 0x2747440
String::Basic GameCore::Cache::Game::DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    /* XP2 assembly
    0x2747440: push   rbp
    0x2747441: push   r14
    0x2747443: push   rbx
    0x2747444: mov    r14d,ecx
    0x2747447: mov    ebp,edx
    0x2747449: mov    rbx,rdi
    0x274744c: call   1ed7040 <GameCore::Game::DiplomaticRelations::Edit()@plt>
    0x2747451: mov    rdi,rbx
    0x2747454: mov    rsi,rax
    0x2747457: mov    edx,ebp
    0x2747459: mov    ecx,r14d
    0x274745c: call   1e9da90 <GameCore::Game::DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2747461: mov    rax,rbx
    0x2747464: pop    rbx
    0x2747465: pop    r14
    0x2747467: pop    rbp
    0x2747468: ret
    */
    throw "TODO: reconstruct 0x2747440";
}
// XP2 pending 0x27471a0
void GameCore::Cache::Game::DiplomaticRelations::Fill(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27471a0: push   rbp
    0x27471a1: push   r15
    0x27471a3: push   r14
    0x27471a5: push   r13
    0x27471a7: push   r12
    0x27471a9: push   rbx
    0x27471aa: push   rax
    0x27471ab: mov    r14,rsi
    0x27471ae: mov    r12,rdi
    0x27471b1: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27471b6: mov    rbx,rax
    0x27471b9: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x27471be: mov    rdi,rax
    0x27471c1: call   1f68ff0 <GameCore::Game::GlobalParameters::DIPLOMACY_PEACE_MIN_TURNS() const@plt>
    0x27471c6: mov    edx,0xafc894aa
    0x27471cb: mov    rdi,rbx
    0x27471ce: mov    esi,eax
    0x27471d0: call   1ee6750 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int, GameCore::GameSpeed_ScalingTypes)@plt>
    0x27471d5: mov    DWORD PTR [r14+0x20],eax
    0x27471d9: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27471de: mov    rbx,rax
    0x27471e1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x27471e6: mov    rdi,rax
    0x27471e9: call   1eea600 <GameCore::Game::GlobalParameters::DIPLOMACY_DENOUNCE_TIME_LIMIT() const@plt>
    0x27471ee: mov    edx,0xafc894aa
    0x27471f3: mov    rdi,rbx
    0x27471f6: mov    esi,eax
    0x27471f8: call   1ee6750 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int, GameCore::GameSpeed_ScalingTypes)@plt>
    0x27471fd: mov    DWORD PTR [r14+0x24],eax
    0x2747201: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2747206: mov    rdi,rax
    0x2747209: call   1f1b120 <GameCore::Game::GlobalParameters::ALLIANCE_LEVEL_COUNT() const@plt>
    0x274720e: mov    r13d,eax
    0x2747211: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2747216: mov    rdi,rax
    0x2747219: call   1fae350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::GetCount() const@plt>
    0x274721e: mov    r15d,eax
    0x2747221: imul   r15d,r13d
    0x2747225: mov    rdi,r14
    0x2747228: mov    esi,r15d
    0x274722b: call   1f465e0 <eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>::resize(unsigned int)@plt>
    0x2747230: mov    rdi,r14
    0x2747233: call   1e07460 <eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>::data()@plt>
    0x2747238: mov    rbx,rax
    0x274723b: test   r15d,r15d
    0x274723e: je     274729e
    0x2747240: xor    ebp,ebp
    0x2747242: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2747250: xor    edx,edx
    0x2747252: mov    eax,ebp
    0x2747254: div    r13d
    0x2747257: mov    DWORD PTR [rbx],eax
    0x2747259: mov    ecx,eax
    0x274725b: imul   ecx,r13d
    0x274725f: neg    ecx
    0x2747261: lea    ecx,[rcx+rbp*1]
    0x2747264: add    ecx,0x1
    0x2747267: mov    DWORD PTR [rbx+0x4],ecx
    0x274726a: lea    rsi,[rbx+0x8]
    0x274726e: mov    r8d,0x1
    0x2747274: mov    rdi,r12
    0x2747277: mov    edx,eax
    0x2747279: call   1e80da0 <GameCore::Game::DiplomaticRelations::GetAllianceTypeLevelEffectText(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, GameCore::AllianceTypes, int, bool) const@plt>
    0x274727e: mov    edx,DWORD PTR [rbx]
    0x2747280: mov    ecx,DWORD PTR [rbx+0x4]
    0x2747283: lea    rsi,[rbx+0x10]
    0x2747287: xor    r8d,r8d
    0x274728a: mov    rdi,r12
    0x274728d: call   1e80da0 <GameCore::Game::DiplomaticRelations::GetAllianceTypeLevelEffectText(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, GameCore::AllianceTypes, int, bool) const@plt>
    0x2747292: add    ebp,0x1
    0x2747295: add    rbx,0x18
    0x2747299: cmp    r15d,ebp
    0x274729c: jne    2747250
    0x274729e: add    rsp,0x8
    0x27472a2: pop    rbx
    0x27472a3: pop    r12
    0x27472a5: pop    r13
    0x27472a7: pop    r14
    0x27472a9: pop    r15
    0x27472ab: pop    rbp
    0x27472ac: ret
    */
    throw "TODO: reconstruct 0x27471a0";
}
// XP2 pending 0x27472f0
void GameCore::Cache::Game::DiplomaticRelations::Check(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, const GameCore::Cache::Game::DiplomaticRelations::Values & kValues) {
    /* XP2 assembly
    0x27472f0: push   r14
    0x27472f2: push   rbx
    0x27472f3: sub    rsp,0x28
    0x27472f7: mov    rbx,rdi
    0x27472fa: mov    r14,rsp
    0x27472fd: mov    rdi,r14
    0x2747300: call   1f85ab0 <GameCore::Cache::Game::DiplomaticRelations::Values::Values()@plt>
    0x2747305: xor    edx,edx
    0x2747307: mov    rdi,rbx
    0x274730a: mov    rsi,r14
    0x274730d: call   1e4a470 <GameCore::Cache::Game::DiplomaticRelations::Fill(GameCore::Game::DiplomaticRelations const*, GameCore::Cache::Game::DiplomaticRelations::Values&, bool)@plt>
    0x2747312: mov    rdi,rsp
    0x2747315: call   1e36850 <GameCore::Cache::Game::DiplomaticRelations::Values::~Values()@plt>
    0x274731a: add    rsp,0x28
    0x274731e: pop    rbx
    0x274731f: pop    r14
    0x2747321: ret
    0x2747322: mov    rbx,rax
    0x2747325: mov    rdi,rsp
    0x2747328: call   1e36850 <GameCore::Cache::Game::DiplomaticRelations::Values::~Values()@plt>
    0x274732d: mov    rdi,rbx
    0x2747330: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27472f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::DiplomaticRelations::Values
// XP2 pending 0x2747470
GameCore::Cache::Game::DiplomaticRelations::Values::Values() {
    /* XP2 assembly
    0x2747470: jmp    1ede350 <eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x2747470";
}
// XP2 pending 0x2747480
GameCore::Cache::Game::DiplomaticRelations::Values::~Values() {
    /* XP2 assembly
    0x2747480: jmp    1fb2d70 <eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2747480";
}
#endif // XP2 scaffold
