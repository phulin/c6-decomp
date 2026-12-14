
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaEthiopianHighlands
// XP2 pending 0x2433c40
GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::~DiplomacyAgendaEthiopianHighlands() {
    /* XP2 assembly
    0x2433c40: push   rbx
    0x2433c41: mov    rbx,rdi
    0x2433c44: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433c49: mov    rdi,rbx
    0x2433c4c: pop    rbx
    0x2433c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433c40";
}
// XP2 pending 0x24d3f40
GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::DiplomacyAgendaEthiopianHighlands() {
    /* XP2 assembly
    0x24d3f40: push   rbx
    0x24d3f41: mov    rbx,rdi
    0x24d3f44: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d3f49: mov    rax,QWORD PTR [rip+0x1647dc0]        # 3b1bd10 <vtable for GameEffects::Effects::DiplomacyAgendaEthiopianHighlands+0xd5e78>
    0x24d3f50: add    rax,0x10
    0x24d3f54: mov    QWORD PTR [rbx],rax
    0x24d3f57: pop    rbx
    0x24d3f58: ret
    */
    throw "TODO: reconstruct 0x24d3f40";
}
// XP2 pending 0x235f910
const char * GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::GetTypeName() {
    /* XP2 assembly
    0x235f910: lea    rax,[rip+0xb3a096]        # 2e999ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x427d>
    0x235f917: ret
    */
    throw "TODO: reconstruct 0x235f910";
}
// XP2 pending 0x235f920
void GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235f920: ret
    */
    throw "TODO: reconstruct 0x235f920";
}
// XP2 pending 0x235fd50
bool GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x235fd50: push   rbp
    0x235fd51: push   r14
    0x235fd53: push   rbx
    0x235fd54: mov    r14d,edx
    0x235fd57: mov    rbx,rsi
    0x235fd5a: mov    rbp,rdi
    0x235fd5d: mov    rdi,QWORD PTR [rbx]
    0x235fd60: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x235fd65: mov    rdi,rbp
    0x235fd68: mov    esi,eax
    0x235fd6a: call   1f264b0 <GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::CalculateScore(GameCore::PlayerTypes) const@plt>
    0x235fd6f: mov    rdi,rbp
    0x235fd72: mov    esi,eax
    0x235fd74: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x235fd79: mov    rdi,rbp
    0x235fd7c: mov    rsi,rbx
    0x235fd7f: mov    edx,r14d
    0x235fd82: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x235fd87: mov    al,0x1
    0x235fd89: pop    rbx
    0x235fd8a: pop    r14
    0x235fd8c: pop    rbp
    0x235fd8d: ret
    */
    throw "TODO: reconstruct 0x235fd50";
}
// XP2 pending 0x235fd90
bool GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x235fd90: push   rax
    0x235fd91: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x235fd96: mov    al,0x1
    0x235fd98: pop    rcx
    0x235fd99: ret
    */
    throw "TODO: reconstruct 0x235fd90";
}
// XP2 pending 0x235fdb0
bool GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::SupportsRemove() const {
    /* XP2 assembly
    0x235fdb0: xor    eax,eax
    0x235fdb2: ret
    */
    throw "TODO: reconstruct 0x235fdb0";
}
// XP2 pending 0x235fdc0
void GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235fdc0: push   rbx
    0x235fdc1: sub    rsp,0x10
    0x235fdc5: mov    rax,QWORD PTR [rcx]
    0x235fdc8: mov    QWORD PTR [rsp],rax
    0x235fdcc: mov    rax,QWORD PTR [rcx+0x8]
    0x235fdd0: mov    QWORD PTR [rsp+0x8],rax
    0x235fdd5: test   rax,rax
    0x235fdd8: je     235fde3
    0x235fdda: lock add QWORD PTR [rax+0x8],0x1
    0x235fde3: mov    rcx,rsp
    0x235fde6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x235fdeb: mov    rdi,rsp
    0x235fdee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235fdf3: add    rsp,0x10
    0x235fdf7: pop    rbx
    0x235fdf8: ret
    0x235fdf9: mov    rbx,rax
    0x235fdfc: mov    rdi,rsp
    0x235fdff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235fe04: mov    rdi,rbx
    0x235fe07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235fdc0";
}
// XP2 pending 0x235faf0
const char * GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x235faf0: push   rbx
    0x235faf1: mov    rbx,rdi
    0x235faf4: cmp    esi,0xffffffff
    0x235faf7: je     235fb23
    0x235faf9: mov    rdi,rbx
    0x235fafc: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x235fb01: cmp    eax,DWORD PTR [rbx+0x84]
    0x235fb07: jge    235fb2d
    0x235fb09: cmp    eax,DWORD PTR [rbx+0x88]
    0x235fb0f: lea    rcx,[rip+0xb39f73]        # 2e99a89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4359>
    0x235fb16: lea    rax,[rip+0xb39f32]        # 2e99a4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x431f>
    0x235fb1d: cmovg  rax,rcx
    0x235fb21: pop    rbx
    0x235fb22: ret
    0x235fb23: xor    eax,eax
    0x235fb25: cmp    eax,DWORD PTR [rbx+0x84]
    0x235fb2b: jl     235fb09
    0x235fb2d: lea    rax,[rip+0xb39ee1]        # 2e99a15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42e5>
    0x235fb34: pop    rbx
    0x235fb35: ret
    */
    throw "TODO: reconstruct 0x235faf0";
}
// XP2 pending 0x235f930
bool GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235f930: push   rbx
    0x235f931: sub    rsp,0x80
    0x235f938: mov    rbx,rdi
    0x235f93b: lea    rdi,[rsp+0x10]
    0x235f940: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235f945: lea    rsi,[rip+0xb3a08d]        # 2e999d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42a9>
    0x235f94c: lea    rdi,[rsp+0x70]
    0x235f951: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235f956: mov    rdi,rsp
    0x235f959: mov    esi,0x3
    0x235f95e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235f963: mov    rdx,QWORD PTR [rsp+0x70]
    0x235f968: mov    rcx,QWORD PTR [rsp+0x78]
    0x235f96d: lea    rdi,[rsp+0x8]
    0x235f972: lea    rsi,[rsp+0x10]
    0x235f977: mov    r8,rsp
    0x235f97a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235f97f: lea    rdi,[rsp+0x8]
    0x235f984: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235f989: mov    DWORD PTR [rbx+0x78],eax
    0x235f98c: lea    rsi,[rip+0xb3a057]        # 2e999ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42ba>
    0x235f993: lea    rdi,[rsp+0x60]
    0x235f998: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235f99d: mov    rdi,rsp
    0x235f9a0: mov    esi,0x3
    0x235f9a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235f9aa: mov    rdx,QWORD PTR [rsp+0x60]
    0x235f9af: mov    rcx,QWORD PTR [rsp+0x68]
    0x235f9b4: lea    rdi,[rsp+0x8]
    0x235f9b9: lea    rsi,[rsp+0x10]
    0x235f9be: mov    r8,rsp
    0x235f9c1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235f9c6: lea    rdi,[rsp+0x8]
    0x235f9cb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235f9d0: mov    DWORD PTR [rbx+0x7c],eax
    0x235f9d3: lea    rsi,[rip+0xb3a021]        # 2e999fb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42cb>
    0x235f9da: lea    rdi,[rsp+0x50]
    0x235f9df: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235f9e4: mov    rdi,rsp
    0x235f9e7: mov    esi,0x19
    0x235f9ec: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235f9f1: mov    rdx,QWORD PTR [rsp+0x50]
    0x235f9f6: mov    rcx,QWORD PTR [rsp+0x58]
    0x235f9fb: lea    rdi,[rsp+0x8]
    0x235fa00: lea    rsi,[rsp+0x10]
    0x235fa05: mov    r8,rsp
    0x235fa08: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235fa0d: lea    rdi,[rsp+0x8]
    0x235fa12: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235fa17: mov    DWORD PTR [rbx+0x80],eax
    0x235fa1d: lea    rsi,[rip+0xb3c9fe]        # 2e9c422 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6cf2>
    0x235fa24: lea    rdi,[rsp+0x40]
    0x235fa29: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235fa2e: mov    rdi,rsp
    0x235fa31: mov    esi,0x5
    0x235fa36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235fa3b: mov    rdx,QWORD PTR [rsp+0x40]
    0x235fa40: mov    rcx,QWORD PTR [rsp+0x48]
    0x235fa45: lea    rdi,[rsp+0x8]
    0x235fa4a: lea    rsi,[rsp+0x10]
    0x235fa4f: mov    r8,rsp
    0x235fa52: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235fa57: lea    rdi,[rsp+0x8]
    0x235fa5c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235fa61: mov    DWORD PTR [rbx+0x84],eax
    0x235fa67: lea    rsi,[rip+0xb3c9dc]        # 2e9c44a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d1a>
    0x235fa6e: lea    rdi,[rsp+0x30]
    0x235fa73: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235fa78: mov    rdi,rsp
    0x235fa7b: mov    esi,0xfffffffb
    0x235fa80: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235fa85: mov    rdx,QWORD PTR [rsp+0x30]
    0x235fa8a: mov    rcx,QWORD PTR [rsp+0x38]
    0x235fa8f: lea    rdi,[rsp+0x8]
    0x235fa94: lea    rsi,[rsp+0x10]
    0x235fa99: mov    r8,rsp
    0x235fa9c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235faa1: lea    rdi,[rsp+0x8]
    0x235faa6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235faab: mov    DWORD PTR [rbx+0x88],eax
    0x235fab1: lea    rdi,[rsp+0x10]
    0x235fab6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235fabb: mov    al,0x1
    0x235fabd: add    rsp,0x80
    0x235fac4: pop    rbx
    0x235fac5: ret
    0x235fac6: jmp    235fad8
    0x235fac8: jmp    235fad8
    0x235faca: jmp    235fad8
    0x235facc: jmp    235fad8
    0x235face: jmp    235fad8
    0x235fad0: jmp    235fad8
    0x235fad2: jmp    235fad8
    0x235fad4: jmp    235fad8
    0x235fad6: jmp    235fad8
    0x235fad8: mov    rbx,rax
    0x235fadb: lea    rdi,[rsp+0x10]
    0x235fae0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235fae5: mov    rdi,rbx
    0x235fae8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235f930";
}
// XP2 pending 0x235fb40
int GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x235fb40: push   rbp
    0x235fb41: push   r15
    0x235fb43: push   r14
    0x235fb45: push   r13
    0x235fb47: push   r12
    0x235fb49: push   rbx
    0x235fb4a: sub    rsp,0x68
    0x235fb4e: mov    ebx,esi
    0x235fb50: mov    r14,rdi
    0x235fb53: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x235fb58: mov    rdi,rax
    0x235fb5b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x235fb60: mov    rdi,r14
    0x235fb63: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x235fb68: mov    rbp,rax
    0x235fb6b: mov    rdi,rbp
    0x235fb6e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x235fb73: mov    rdi,rax
    0x235fb76: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x235fb7b: mov    QWORD PTR [rsp+0x20],rax
    0x235fb80: mov    rdi,rbp
    0x235fb83: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x235fb88: mov    rdi,rax
    0x235fb8b: mov    esi,ebx
    0x235fb8d: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x235fb92: mov    ecx,eax
    0x235fb94: xor    eax,eax
    0x235fb96: test   cl,cl
    0x235fb98: je     235fd02
    0x235fb9e: mov    edi,ebx
    0x235fba0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x235fba5: mov    rbp,rax
    0x235fba8: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x235fbad: mov    rdi,rax
    0x235fbb0: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x235fbb5: mov    QWORD PTR [rsp+0x18],rax
    0x235fbba: mov    rdi,rbp
    0x235fbbd: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x235fbc2: mov    rbp,rax
    0x235fbc5: mov    rdi,rbp
    0x235fbc8: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x235fbcd: mov    QWORD PTR [rsp+0x10],rax
    0x235fbd2: mov    rdi,rbp
    0x235fbd5: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x235fbda: mov    QWORD PTR [rsp+0x8],rax
    0x235fbdf: lea    rdi,[rsp+0x10]
    0x235fbe4: lea    rsi,[rsp+0x8]
    0x235fbe9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x235fbee: xor    r12d,r12d
    0x235fbf1: test   al,al
    0x235fbf3: je     235fcd4
    0x235fbf9: xor    r12d,r12d
    0x235fbfc: lea    r13,[rsp+0x10]
    0x235fc01: lea    rbp,[rsp+0x30]
    0x235fc06: cs nop WORD PTR [rax+rax*1+0x0]
    0x235fc10: mov    rdi,r13
    0x235fc13: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x235fc18: mov    r15,rax
    0x235fc1b: lea    rbx,[rsp+0x28]
    0x235fc20: mov    rdi,rbx
    0x235fc23: mov    rsi,r15
    0x235fc26: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x235fc2b: mov    rdi,QWORD PTR [rsp+0x20]
    0x235fc30: mov    rsi,rbx
    0x235fc33: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x235fc38: test   rax,rax
    0x235fc3b: je     235fcb7
    0x235fc3d: mov    rbx,r14
    0x235fc40: mov    DWORD PTR [rsp+0x4],0x0
    0x235fc48: mov    rdi,r15
    0x235fc4b: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x235fc50: mov    r14,rax
    0x235fc53: mov    rdi,rbp
    0x235fc56: lea    rsi,[rsp+0x4]
    0x235fc5b: call   235fd30 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::CalculateScore(GameCore::PlayerTypes) const::$_70, void>(GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::CalculateScore(GameCore::PlayerTypes) const::$_70)>
    0x235fc60: mov    edx,0x1
    0x235fc65: mov    rdi,QWORD PTR [rsp+0x18]
    0x235fc6a: mov    rsi,r14
    0x235fc6d: mov    rcx,rbp
    0x235fc70: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x235fc75: mov    rdi,rbp
    0x235fc78: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x235fc7d: mov    rdi,r15
    0x235fc80: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x235fc85: mov    rdi,rax
    0x235fc88: call   1fb92f0 <GameCore::Map::Plot::Instance::IsHills() const@plt>
    0x235fc8d: test   al,al
    0x235fc8f: jne    235fcb0
    0x235fc91: cmp    DWORD PTR [rsp+0x4],0x3
    0x235fc96: jge    235fcb0
    0x235fc98: mov    r14,rbx
    0x235fc9b: add    r12d,DWORD PTR [r14+0x7c]
    0x235fc9f: jmp    235fcb7
    0x235fca1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x235fcb0: mov    r14,rbx
    0x235fcb3: sub    r12d,DWORD PTR [r14+0x78]
    0x235fcb7: mov    rdi,r13
    0x235fcba: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x235fcbf: mov    rdi,r13
    0x235fcc2: lea    rsi,[rsp+0x8]
    0x235fcc7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x235fccc: test   al,al
    0x235fcce: jne    235fc10
    0x235fcd4: mov    ecx,DWORD PTR [r14+0x80]
    0x235fcdb: mov    eax,ecx
    0x235fcdd: neg    eax
    0x235fcdf: cmp    r12d,eax
    0x235fce2: cmovge eax,r12d
    0x235fce6: cmp    eax,ecx
    0x235fce8: cmovg  eax,ecx
    0x235fceb: cmp    eax,DWORD PTR [r14+0x84]
    0x235fcf2: jge    235fd02
    0x235fcf4: xor    ecx,ecx
    0x235fcf6: cmp    eax,DWORD PTR [r14+0x88]
    0x235fcfd: cmovle ecx,eax
    0x235fd00: mov    eax,ecx
    0x235fd02: add    rsp,0x68
    0x235fd06: pop    rbx
    0x235fd07: pop    r12
    0x235fd09: pop    r13
    0x235fd0b: pop    r14
    0x235fd0d: pop    r15
    0x235fd0f: pop    rbp
    0x235fd10: ret
    0x235fd11: mov    rbx,rax
    0x235fd14: lea    rdi,[rsp+0x30]
    0x235fd19: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x235fd1e: mov    rdi,rbx
    0x235fd21: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235fb40";
}
#endif // XP2 scaffold
