
#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>
// XP2 pending 0x25dff50
GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator() {
    /* XP2 assembly
    0x25dff50: ret
    */
    throw "TODO: reconstruct 0x25dff50";
}
// XP2 pending 0x24420e0
GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator(const GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> & other) {
    /* XP2 assembly
    0x24420e0: ret
    */
    throw "TODO: reconstruct 0x24420e0";
}
// XP2 pending 0x2442030
GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::~Allocator() {
    /* XP2 assembly
    0x2442030: ret
    */
    throw "TODO: reconstruct 0x2442030";
}
// XP2 pending 0x2440480
GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::pointer GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2440480: imul   rdi,rsi,0x78
    0x2440484: lea    rsi,[rip+0x9d6a33]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x244048b: mov    edx,0x39
    0x2440490: mov    ecx,0x33
    0x2440495: mov    r8d,0x7ad33f55
    0x244049b: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2440480";
}
// XP2 pending 0x2439c20
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::deallocate(GameEffects::ArgumentDefinition * ptr, size_type n) {
    /* XP2 assembly
    0x2439c20: mov    rdi,rsi
    0x2439c23: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2439c20";
}
// XP2 pending 0x2440250
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, const char *, const char *>(GameEffects::ArgumentDefinition * p, const char *&& args, const char *&& args) {
    /* XP2 assembly
    0x2440250: push   r15
    0x2440252: push   r14
    0x2440254: push   rbx
    0x2440255: sub    rsp,0x40
    0x2440259: mov    r15,rcx
    0x244025c: mov    r14,rsi
    0x244025f: mov    rbx,QWORD PTR [rdx]
    0x2440262: xorps  xmm0,xmm0
    0x2440265: movaps XMMWORD PTR [rsp],xmm0
    0x2440269: mov    QWORD PTR [rsp+0x10],0x0
    0x2440272: mov    rdi,rbx
    0x2440275: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x244027a: mov    rdi,rsp
    0x244027d: mov    rsi,rbx
    0x2440280: mov    rdx,rax
    0x2440283: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2440288: mov    rbx,QWORD PTR [r15]
    0x244028b: xorps  xmm0,xmm0
    0x244028e: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2440293: mov    QWORD PTR [rsp+0x30],0x0
    0x244029c: mov    rdi,rbx
    0x244029f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24402a4: lea    rdi,[rsp+0x20]
    0x24402a9: mov    rsi,rbx
    0x24402ac: mov    rdx,rax
    0x24402af: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x24402b4: mov    r15,rsp
    0x24402b7: lea    rbx,[rsp+0x20]
    0x24402bc: mov    rdi,r14
    0x24402bf: mov    rsi,r15
    0x24402c2: mov    rdx,rbx
    0x24402c5: call   1f26230 <GameEffects::ArgumentDefinition::ArgumentDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x24402ca: mov    rdi,rbx
    0x24402cd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24402d2: mov    rdi,r15
    0x24402d5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24402da: add    rsp,0x40
    0x24402de: pop    rbx
    0x24402df: pop    r14
    0x24402e1: pop    r15
    0x24402e3: ret
    0x24402e4: mov    rbx,rax
    0x24402e7: mov    rdi,rsp
    0x24402ea: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24402ef: mov    rdi,rbx
    0x24402f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2440250";
}
// XP2 pending 0x24404a0
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, GameEffects::ArgumentDefinition>(GameEffects::ArgumentDefinition * p, GameEffects::ArgumentDefinition && args) {
    /* XP2 assembly
    0x24404a0: mov    rdi,rsi
    0x24404a3: mov    rsi,rdx
    0x24404a6: jmp    1e867f0 <GameEffects::ArgumentDefinition::ArgumentDefinition(GameEffects::ArgumentDefinition&&)@plt>
    */
    throw "TODO: reconstruct 0x24404a0";
}
// XP2 pending 0x24420f0
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, GameEffects::ArgumentDefinition &>(GameEffects::ArgumentDefinition * p, GameEffects::ArgumentDefinition & args) {
    /* XP2 assembly
    0x24420f0: mov    rdi,rsi
    0x24420f3: mov    rsi,rdx
    0x24420f6: jmp    1f5cb00 <GameEffects::ArgumentDefinition::ArgumentDefinition(GameEffects::ArgumentDefinition const&)@plt>
    */
    throw "TODO: reconstruct 0x24420f0";
}
// XP2 pending 0x25e0070
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, std::__1::basic_string<char>, std::__1::basic_string<char>, std::__1::basic_string<char>, std::__1::basic_string<char>, std::__1::basic_string<char> >(GameEffects::ArgumentDefinition * p, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args) {
    /* XP2 assembly
    0x25e0070: push   r15
    0x25e0072: push   r14
    0x25e0074: push   r13
    0x25e0076: push   r12
    0x25e0078: push   rbx
    0x25e0079: sub    rsp,0xa0
    0x25e0080: mov    rax,QWORD PTR [rdx+0x10]
    0x25e0084: mov    QWORD PTR [rsp+0x90],rax
    0x25e008c: movups xmm0,XMMWORD PTR [rdx]
    0x25e008f: movaps XMMWORD PTR [rsp+0x80],xmm0
    0x25e0097: xorps  xmm0,xmm0
    0x25e009a: movups XMMWORD PTR [rdx],xmm0
    0x25e009d: mov    QWORD PTR [rdx+0x10],0x0
    0x25e00a5: mov    rax,QWORD PTR [rcx+0x10]
    0x25e00a9: mov    QWORD PTR [rsp+0x70],rax
    0x25e00ae: movups xmm1,XMMWORD PTR [rcx]
    0x25e00b1: movaps XMMWORD PTR [rsp+0x60],xmm1
    0x25e00b6: movups XMMWORD PTR [rcx],xmm0
    0x25e00b9: mov    QWORD PTR [rcx+0x10],0x0
    0x25e00c1: mov    rax,QWORD PTR [r8+0x10]
    0x25e00c5: mov    QWORD PTR [rsp+0x50],rax
    0x25e00ca: movups xmm1,XMMWORD PTR [r8]
    0x25e00ce: movaps XMMWORD PTR [rsp+0x40],xmm1
    0x25e00d3: mov    rax,QWORD PTR [rsp+0xd0]
    0x25e00db: movups XMMWORD PTR [r8],xmm0
    0x25e00df: mov    QWORD PTR [r8+0x10],0x0
    0x25e00e7: mov    rcx,QWORD PTR [r9+0x10]
    0x25e00eb: mov    QWORD PTR [rsp+0x30],rcx
    0x25e00f0: movups xmm1,XMMWORD PTR [r9]
    0x25e00f4: movaps XMMWORD PTR [rsp+0x20],xmm1
    0x25e00f9: movups XMMWORD PTR [r9],xmm0
    0x25e00fd: mov    QWORD PTR [r9+0x10],0x0
    0x25e0105: mov    rcx,QWORD PTR [rax+0x10]
    0x25e0109: mov    QWORD PTR [rsp+0x10],rcx
    0x25e010e: movups xmm1,XMMWORD PTR [rax]
    0x25e0111: movaps XMMWORD PTR [rsp],xmm1
    0x25e0115: movups XMMWORD PTR [rax],xmm0
    0x25e0118: mov    QWORD PTR [rax+0x10],0x0
    0x25e0120: lea    r14,[rsp+0x80]
    0x25e0128: lea    r15,[rsp+0x60]
    0x25e012d: lea    r12,[rsp+0x40]
    0x25e0132: lea    r13,[rsp+0x20]
    0x25e0137: mov    rbx,rsp
    0x25e013a: mov    rdi,rsi
    0x25e013d: mov    rsi,r14
    0x25e0140: mov    rdx,r15
    0x25e0143: mov    rcx,r12
    0x25e0146: mov    r8,r13
    0x25e0149: mov    r9,rbx
    0x25e014c: call   1f84050 <GameEffects::ArgumentDefinition::ArgumentDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x25e0151: mov    rdi,rbx
    0x25e0154: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x25e0159: mov    rdi,r13
    0x25e015c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x25e0161: mov    rdi,r12
    0x25e0164: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x25e0169: mov    rdi,r15
    0x25e016c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x25e0171: mov    rdi,r14
    0x25e0174: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x25e0179: add    rsp,0xa0
    0x25e0180: pop    rbx
    0x25e0181: pop    r12
    0x25e0183: pop    r13
    0x25e0185: pop    r14
    0x25e0187: pop    r15
    0x25e0189: ret
    */
    throw "TODO: reconstruct 0x25e0070";
}
// XP2 pending 0x262ae50
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, char const (&)[17], std::__1::basic_string<char> &>(GameEffects::ArgumentDefinition * p, const char (& args)[17], std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > & args) {
    /* XP2 assembly
    0x262ae50: push   r15
    0x262ae52: push   r14
    0x262ae54: push   rbx
    0x262ae55: sub    rsp,0x30
    0x262ae59: mov    r15,rcx
    0x262ae5c: mov    rbx,rdx
    0x262ae5f: mov    r14,rsi
    0x262ae62: xorps  xmm0,xmm0
    0x262ae65: movaps XMMWORD PTR [rsp],xmm0
    0x262ae69: mov    QWORD PTR [rsp+0x10],0x0
    0x262ae72: mov    rdi,rbx
    0x262ae75: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x262ae7a: mov    rdi,rsp
    0x262ae7d: mov    rsi,rbx
    0x262ae80: mov    rdx,rax
    0x262ae83: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x262ae88: lea    rdi,[rsp+0x18]
    0x262ae8d: mov    rsi,r15
    0x262ae90: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x262ae95: mov    r15,rsp
    0x262ae98: lea    rbx,[rsp+0x18]
    0x262ae9d: mov    rdi,r14
    0x262aea0: mov    rsi,r15
    0x262aea3: mov    rdx,rbx
    0x262aea6: call   1f26230 <GameEffects::ArgumentDefinition::ArgumentDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >)@plt>
    0x262aeab: mov    rdi,rbx
    0x262aeae: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x262aeb3: mov    rdi,r15
    0x262aeb6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x262aebb: add    rsp,0x30
    0x262aebf: pop    rbx
    0x262aec0: pop    r14
    0x262aec2: pop    r15
    0x262aec4: ret
    0x262aec5: mov    rbx,rax
    0x262aec8: mov    rdi,rsp
    0x262aecb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x262aed0: mov    rdi,rbx
    0x262aed3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x262ae50";
}
// XP2 pending 0x26369a0
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition>(GameEffects::ArgumentDefinition * p) {
    /* XP2 assembly
    0x26369a0: mov    rdi,rsi
    0x26369a3: jmp    1e77ab0 <GameEffects::ArgumentDefinition::ArgumentDefinition()@plt>
    */
    throw "TODO: reconstruct 0x26369a0";
}
// XP2 pending 0x2439bd0
void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::destroy<GameEffects::ArgumentDefinition>(GameEffects::ArgumentDefinition * p) {
    /* XP2 assembly
    0x2439bd0: mov    rdi,rsi
    0x2439bd3: jmp    1e5cf30 <GameEffects::ArgumentDefinition::~ArgumentDefinition()@plt>
    */
    throw "TODO: reconstruct 0x2439bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>
// XP2 pending 0x243d7a0
GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::Allocator() {
    /* XP2 assembly
    0x243d7a0: ret
    */
    throw "TODO: reconstruct 0x243d7a0";
}
// XP2 pending 0x2438e90
GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::~Allocator() {
    /* XP2 assembly
    0x2438e90: ret
    */
    throw "TODO: reconstruct 0x2438e90";
}
// XP2 pending 0x243da00
GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::pointer GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x243da00: lea    rdi,[rsi*8+0x0]
    0x243da08: lea    rsi,[rip+0x9d94af]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x243da0f: mov    edx,0x39
    0x243da14: mov    ecx,0x33
    0x243da19: mov    r8d,0x7ad33f55
    0x243da1f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x243da00";
}
// XP2 pending 0x2438eb0
void GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::deallocate(GameEffects::ArgumentFunction ** ptr, size_type n) {
    /* XP2 assembly
    0x2438eb0: mov    rdi,rsi
    0x2438eb3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438eb0";
}
// XP2 pending 0x243d890
void GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::construct<GameEffects::ArgumentFunction *, GameEffects::ArgumentFunction *const &>(GameEffects::ArgumentFunction ** p, GameEffects::ArgumentFunction *const & args) {
    /* XP2 assembly
    0x243d890: mov    rax,QWORD PTR [rdx]
    0x243d893: mov    QWORD PTR [rsi],rax
    0x243d896: ret
    */
    throw "TODO: reconstruct 0x243d890";
}
// XP2 pending 0x243da30
void GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::construct<GameEffects::ArgumentFunction *, GameEffects::ArgumentFunction *>(GameEffects::ArgumentFunction ** p, GameEffects::ArgumentFunction *&& args) {
    /* XP2 assembly
    0x243da30: mov    rax,QWORD PTR [rdx]
    0x243da33: mov    QWORD PTR [rsi],rax
    0x243da36: ret
    */
    throw "TODO: reconstruct 0x243da30";
}
// XP2 pending 0x2438ea0
void GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::destroy<GameEffects::ArgumentFunction *>(GameEffects::ArgumentFunction ** p) {
    /* XP2 assembly
    0x2438ea0: ret
    */
    throw "TODO: reconstruct 0x2438ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>
// XP2 pending 0x2456e80
GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::Allocator() {
    /* XP2 assembly
    0x2456e80: ret
    */
    throw "TODO: reconstruct 0x2456e80";
}
// XP2 pending 0x2457180
GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> & other) {
    /* XP2 assembly
    0x2457180: ret
    */
    throw "TODO: reconstruct 0x2457180";
}
// XP2 pending 0x2456fa0
GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::~Allocator() {
    /* XP2 assembly
    0x2456fa0: ret
    */
    throw "TODO: reconstruct 0x2456fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>
// XP2 pending 0x2457940
GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::Allocator() {
    /* XP2 assembly
    0x2457940: ret
    */
    throw "TODO: reconstruct 0x2457940";
}
// XP2 pending 0x2457c30
GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> & other) {
    /* XP2 assembly
    0x2457c30: ret
    */
    throw "TODO: reconstruct 0x2457c30";
}
// XP2 pending 0x2457d20
GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::~Allocator() {
    /* XP2 assembly
    0x2457d20: ret
    */
    throw "TODO: reconstruct 0x2457d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>
// XP2 pending 0x24584f0
GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::Allocator() {
    /* XP2 assembly
    0x24584f0: ret
    */
    throw "TODO: reconstruct 0x24584f0";
}
// XP2 pending 0x24587e0
GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> & other) {
    /* XP2 assembly
    0x24587e0: ret
    */
    throw "TODO: reconstruct 0x24587e0";
}
// XP2 pending 0x24588d0
GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::~Allocator() {
    /* XP2 assembly
    0x24588d0: ret
    */
    throw "TODO: reconstruct 0x24588d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>
// XP2 pending 0x2560620
GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::Allocator() {
    /* XP2 assembly
    0x2560620: ret
    */
    throw "TODO: reconstruct 0x2560620";
}
// XP2 pending 0x2560910
GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> & other) {
    /* XP2 assembly
    0x2560910: ret
    */
    throw "TODO: reconstruct 0x2560910";
}
// XP2 pending 0x2560a00
GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::~Allocator() {
    /* XP2 assembly
    0x2560a00: ret
    */
    throw "TODO: reconstruct 0x2560a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>
// XP2 pending 0x2565ca0
GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::Allocator() {
    /* XP2 assembly
    0x2565ca0: ret
    */
    throw "TODO: reconstruct 0x2565ca0";
}
// XP2 pending 0x2565f90
GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> & other) {
    /* XP2 assembly
    0x2565f90: ret
    */
    throw "TODO: reconstruct 0x2565f90";
}
// XP2 pending 0x2566080
GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::~Allocator() {
    /* XP2 assembly
    0x2566080: ret
    */
    throw "TODO: reconstruct 0x2566080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>
// XP2 pending 0x24cd970
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::Allocator() {
    /* XP2 assembly
    0x24cd970: ret
    */
    throw "TODO: reconstruct 0x24cd970";
}
// XP2 pending 0x24cdad0
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> & other) {
    /* XP2 assembly
    0x24cdad0: ret
    */
    throw "TODO: reconstruct 0x24cdad0";
}
// XP2 pending 0x24cd9b0
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::~Allocator() {
    /* XP2 assembly
    0x24cd9b0: ret
    */
    throw "TODO: reconstruct 0x24cd9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>
// XP2 pending 0x24cded0
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::Allocator() {
    /* XP2 assembly
    0x24cded0: ret
    */
    throw "TODO: reconstruct 0x24cded0";
}
// XP2 pending 0x24ce030
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> & other) {
    /* XP2 assembly
    0x24ce030: ret
    */
    throw "TODO: reconstruct 0x24ce030";
}
// XP2 pending 0x24cdf10
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::~Allocator() {
    /* XP2 assembly
    0x24cdf10: ret
    */
    throw "TODO: reconstruct 0x24cdf10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>
// XP2 pending 0x24ce430
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::Allocator() {
    /* XP2 assembly
    0x24ce430: ret
    */
    throw "TODO: reconstruct 0x24ce430";
}
// XP2 pending 0x24ce590
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> & other) {
    /* XP2 assembly
    0x24ce590: ret
    */
    throw "TODO: reconstruct 0x24ce590";
}
// XP2 pending 0x24ce470
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::~Allocator() {
    /* XP2 assembly
    0x24ce470: ret
    */
    throw "TODO: reconstruct 0x24ce470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>
// XP2 pending 0x2616170
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::Allocator() {
    /* XP2 assembly
    0x2616170: ret
    */
    throw "TODO: reconstruct 0x2616170";
}
// XP2 pending 0x26162d0
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> & other) {
    /* XP2 assembly
    0x26162d0: ret
    */
    throw "TODO: reconstruct 0x26162d0";
}
// XP2 pending 0x26161b0
GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::~Allocator() {
    /* XP2 assembly
    0x26161b0: ret
    */
    throw "TODO: reconstruct 0x26161b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>
// XP2 pending 0x24ce990
GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::Allocator() {
    /* XP2 assembly
    0x24ce990: ret
    */
    throw "TODO: reconstruct 0x24ce990";
}
// XP2 pending 0x24ceae0
GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> & other) {
    /* XP2 assembly
    0x24ceae0: ret
    */
    throw "TODO: reconstruct 0x24ceae0";
}
// XP2 pending 0x24cebd0
GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::~Allocator() {
    /* XP2 assembly
    0x24cebd0: ret
    */
    throw "TODO: reconstruct 0x24cebd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>
// XP2 pending 0x24ceef0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::Allocator() {
    /* XP2 assembly
    0x24ceef0: ret
    */
    throw "TODO: reconstruct 0x24ceef0";
}
// XP2 pending 0x24cf040
GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> & other) {
    /* XP2 assembly
    0x24cf040: ret
    */
    throw "TODO: reconstruct 0x24cf040";
}
// XP2 pending 0x24cf140
GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::~Allocator() {
    /* XP2 assembly
    0x24cf140: ret
    */
    throw "TODO: reconstruct 0x24cf140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>
// XP2 pending 0x24cf470
GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::Allocator() {
    /* XP2 assembly
    0x24cf470: ret
    */
    throw "TODO: reconstruct 0x24cf470";
}
// XP2 pending 0x24cf5c0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> & other) {
    /* XP2 assembly
    0x24cf5c0: ret
    */
    throw "TODO: reconstruct 0x24cf5c0";
}
// XP2 pending 0x24cf6c0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::~Allocator() {
    /* XP2 assembly
    0x24cf6c0: ret
    */
    throw "TODO: reconstruct 0x24cf6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>
// XP2 pending 0x24cf9f0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::Allocator() {
    /* XP2 assembly
    0x24cf9f0: ret
    */
    throw "TODO: reconstruct 0x24cf9f0";
}
// XP2 pending 0x24cfb40
GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> & other) {
    /* XP2 assembly
    0x24cfb40: ret
    */
    throw "TODO: reconstruct 0x24cfb40";
}
// XP2 pending 0x24cfc40
GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::~Allocator() {
    /* XP2 assembly
    0x24cfc40: ret
    */
    throw "TODO: reconstruct 0x24cfc40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>
// XP2 pending 0x24cff70
GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::Allocator() {
    /* XP2 assembly
    0x24cff70: ret
    */
    throw "TODO: reconstruct 0x24cff70";
}
// XP2 pending 0x24d00d0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> & other) {
    /* XP2 assembly
    0x24d00d0: ret
    */
    throw "TODO: reconstruct 0x24d00d0";
}
// XP2 pending 0x24cffb0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::~Allocator() {
    /* XP2 assembly
    0x24cffb0: ret
    */
    throw "TODO: reconstruct 0x24cffb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>
// XP2 pending 0x24d04f0
GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::Allocator() {
    /* XP2 assembly
    0x24d04f0: ret
    */
    throw "TODO: reconstruct 0x24d04f0";
}
// XP2 pending 0x24d0640
GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> & other) {
    /* XP2 assembly
    0x24d0640: ret
    */
    throw "TODO: reconstruct 0x24d0640";
}
// XP2 pending 0x24d0740
GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::~Allocator() {
    /* XP2 assembly
    0x24d0740: ret
    */
    throw "TODO: reconstruct 0x24d0740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>
// XP2 pending 0x24d0a70
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::Allocator() {
    /* XP2 assembly
    0x24d0a70: ret
    */
    throw "TODO: reconstruct 0x24d0a70";
}
// XP2 pending 0x24d0c00
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> & other) {
    /* XP2 assembly
    0x24d0c00: ret
    */
    throw "TODO: reconstruct 0x24d0c00";
}
// XP2 pending 0x24d0ab0
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::~Allocator() {
    /* XP2 assembly
    0x24d0ab0: ret
    */
    throw "TODO: reconstruct 0x24d0ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>
// XP2 pending 0x2616c20
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::Allocator() {
    /* XP2 assembly
    0x2616c20: ret
    */
    throw "TODO: reconstruct 0x2616c20";
}
// XP2 pending 0x2616d80
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & other) {
    /* XP2 assembly
    0x2616d80: ret
    */
    throw "TODO: reconstruct 0x2616d80";
}
// XP2 pending 0x2616c60
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::~Allocator() {
    /* XP2 assembly
    0x2616c60: ret
    */
    throw "TODO: reconstruct 0x2616c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>
// XP2 pending 0x259acf0
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::Allocator() {
    /* XP2 assembly
    0x259acf0: ret
    */
    throw "TODO: reconstruct 0x259acf0";
}
// XP2 pending 0x259ae70
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> & other) {
    /* XP2 assembly
    0x259ae70: ret
    */
    throw "TODO: reconstruct 0x259ae70";
}
// XP2 pending 0x259af70
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::~Allocator() {
    /* XP2 assembly
    0x259af70: ret
    */
    throw "TODO: reconstruct 0x259af70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>
// XP2 pending 0x259a740
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::Allocator() {
    /* XP2 assembly
    0x259a740: ret
    */
    throw "TODO: reconstruct 0x259a740";
}
// XP2 pending 0x259a8d0
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & other) {
    /* XP2 assembly
    0x259a8d0: ret
    */
    throw "TODO: reconstruct 0x259a8d0";
}
// XP2 pending 0x259a780
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::~Allocator() {
    /* XP2 assembly
    0x259a780: ret
    */
    throw "TODO: reconstruct 0x259a780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>
// XP2 pending 0x26171a0
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::Allocator() {
    /* XP2 assembly
    0x26171a0: ret
    */
    throw "TODO: reconstruct 0x26171a0";
}
// XP2 pending 0x2617300
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> & other) {
    /* XP2 assembly
    0x2617300: ret
    */
    throw "TODO: reconstruct 0x2617300";
}
// XP2 pending 0x26171e0
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::~Allocator() {
    /* XP2 assembly
    0x26171e0: ret
    */
    throw "TODO: reconstruct 0x26171e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>
// XP2 pending 0x2617720
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::Allocator() {
    /* XP2 assembly
    0x2617720: ret
    */
    throw "TODO: reconstruct 0x2617720";
}
// XP2 pending 0x2617870
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> & other) {
    /* XP2 assembly
    0x2617870: ret
    */
    throw "TODO: reconstruct 0x2617870";
}
// XP2 pending 0x2617970
GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::~Allocator() {
    /* XP2 assembly
    0x2617970: ret
    */
    throw "TODO: reconstruct 0x2617970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>
// XP2 pending 0x259b2a0
GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::Allocator() {
    /* XP2 assembly
    0x259b2a0: ret
    */
    throw "TODO: reconstruct 0x259b2a0";
}
// XP2 pending 0x259b400
GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> & other) {
    /* XP2 assembly
    0x259b400: ret
    */
    throw "TODO: reconstruct 0x259b400";
}
// XP2 pending 0x259b500
GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::~Allocator() {
    /* XP2 assembly
    0x259b500: ret
    */
    throw "TODO: reconstruct 0x259b500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>
// XP2 pending 0x24d1280
GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::Allocator() {
    /* XP2 assembly
    0x24d1280: ret
    */
    throw "TODO: reconstruct 0x24d1280";
}
// XP2 pending 0x24d13d0
GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> & other) {
    /* XP2 assembly
    0x24d13d0: ret
    */
    throw "TODO: reconstruct 0x24d13d0";
}
// XP2 pending 0x24d14c0
GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::~Allocator() {
    /* XP2 assembly
    0x24d14c0: ret
    */
    throw "TODO: reconstruct 0x24d14c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>
// XP2 pending 0x2617ca0
GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::Allocator() {
    /* XP2 assembly
    0x2617ca0: ret
    */
    throw "TODO: reconstruct 0x2617ca0";
}
// XP2 pending 0x2617e00
GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> & other) {
    /* XP2 assembly
    0x2617e00: ret
    */
    throw "TODO: reconstruct 0x2617e00";
}
// XP2 pending 0x2617ce0
GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::~Allocator() {
    /* XP2 assembly
    0x2617ce0: ret
    */
    throw "TODO: reconstruct 0x2617ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>
// XP2 pending 0x24d1800
GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::Allocator() {
    /* XP2 assembly
    0x24d1800: ret
    */
    throw "TODO: reconstruct 0x24d1800";
}
// XP2 pending 0x24d1950
GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & other) {
    /* XP2 assembly
    0x24d1950: ret
    */
    throw "TODO: reconstruct 0x24d1950";
}
// XP2 pending 0x24d1a40
GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::~Allocator() {
    /* XP2 assembly
    0x24d1a40: ret
    */
    throw "TODO: reconstruct 0x24d1a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>
// XP2 pending 0x2621ab0
GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>::Allocator() {
    /* XP2 assembly
    0x2621ab0: ret
    */
    throw "TODO: reconstruct 0x2621ab0";
}
// XP2 pending 0x2621c90
GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> & other) {
    /* XP2 assembly
    0x2621c90: ret
    */
    throw "TODO: reconstruct 0x2621c90";
}
// XP2 pending 0x2621d80
GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>::~Allocator() {
    /* XP2 assembly
    0x2621d80: ret
    */
    throw "TODO: reconstruct 0x2621d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Belief>
// XP2 pending 0x2623740
GameEffects::Memory::Allocator<GameEffects::Objects::Belief>::Allocator() {
    /* XP2 assembly
    0x2623740: ret
    */
    throw "TODO: reconstruct 0x2623740";
}
// XP2 pending 0x2623910
GameEffects::Memory::Allocator<GameEffects::Objects::Belief>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Belief> & other) {
    /* XP2 assembly
    0x2623910: ret
    */
    throw "TODO: reconstruct 0x2623910";
}
// XP2 pending 0x2623750
GameEffects::Memory::Allocator<GameEffects::Objects::Belief>::~Allocator() {
    /* XP2 assembly
    0x2623750: ret
    */
    throw "TODO: reconstruct 0x2623750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::City>
// XP2 pending 0x26220d0
GameEffects::Memory::Allocator<GameEffects::Objects::City>::Allocator() {
    /* XP2 assembly
    0x26220d0: ret
    */
    throw "TODO: reconstruct 0x26220d0";
}
// XP2 pending 0x26222a0
GameEffects::Memory::Allocator<GameEffects::Objects::City>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::City> & other) {
    /* XP2 assembly
    0x26222a0: ret
    */
    throw "TODO: reconstruct 0x26222a0";
}
// XP2 pending 0x2622390
GameEffects::Memory::Allocator<GameEffects::Objects::City>::~Allocator() {
    /* XP2 assembly
    0x2622390: ret
    */
    throw "TODO: reconstruct 0x2622390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>
// XP2 pending 0x2450510
GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>::Allocator() {
    /* XP2 assembly
    0x2450510: ret
    */
    throw "TODO: reconstruct 0x2450510";
}
// XP2 pending 0x2450740
GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> & other) {
    /* XP2 assembly
    0x2450740: ret
    */
    throw "TODO: reconstruct 0x2450740";
}
// XP2 pending 0x2450550
GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>::~Allocator() {
    /* XP2 assembly
    0x2450550: ret
    */
    throw "TODO: reconstruct 0x2450550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>
// XP2 pending 0x24fcc40
GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>::Allocator() {
    /* XP2 assembly
    0x24fcc40: ret
    */
    throw "TODO: reconstruct 0x24fcc40";
}
// XP2 pending 0x24fce80
GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> & other) {
    /* XP2 assembly
    0x24fce80: ret
    */
    throw "TODO: reconstruct 0x24fce80";
}
// XP2 pending 0x24fcf70
GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>::~Allocator() {
    /* XP2 assembly
    0x24fcf70: ret
    */
    throw "TODO: reconstruct 0x24fcf70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>
// XP2 pending 0x24fd510
GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>::Allocator() {
    /* XP2 assembly
    0x24fd510: ret
    */
    throw "TODO: reconstruct 0x24fd510";
}
// XP2 pending 0x24fd740
GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> & other) {
    /* XP2 assembly
    0x24fd740: ret
    */
    throw "TODO: reconstruct 0x24fd740";
}
// XP2 pending 0x24fd830
GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>::~Allocator() {
    /* XP2 assembly
    0x24fd830: ret
    */
    throw "TODO: reconstruct 0x24fd830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>
// XP2 pending 0x25a5f20
GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>::Allocator() {
    /* XP2 assembly
    0x25a5f20: ret
    */
    throw "TODO: reconstruct 0x25a5f20";
}
// XP2 pending 0x25a6140
GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> & other) {
    /* XP2 assembly
    0x25a6140: ret
    */
    throw "TODO: reconstruct 0x25a6140";
}
// XP2 pending 0x25a6230
GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>::~Allocator() {
    /* XP2 assembly
    0x25a6230: ret
    */
    throw "TODO: reconstruct 0x25a6230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>
// XP2 pending 0x24fdff0
GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>::Allocator() {
    /* XP2 assembly
    0x24fdff0: ret
    */
    throw "TODO: reconstruct 0x24fdff0";
}
// XP2 pending 0x24fe210
GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>::Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> & other) {
    /* XP2 assembly
    0x24fe210: ret
    */
    throw "TODO: reconstruct 0x24fe210";
}
// XP2 pending 0x24fe300
GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>::~Allocator() {
    /* XP2 assembly
    0x24fe300: ret
    */
    throw "TODO: reconstruct 0x24fe300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >
// XP2 pending 0x2457140
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >::Allocator<GameEffects::Collections::AllArtifactExtractions>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> & other) {
    /* XP2 assembly
    0x2457140: ret
    */
    throw "TODO: reconstruct 0x2457140";
}
// XP2 pending 0x2457190
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >::~Allocator() {
    /* XP2 assembly
    0x2457190: ret
    */
    throw "TODO: reconstruct 0x2457190";
}
// XP2 pending 0x2457150
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2457150: shl    rsi,0x7
    0x2457154: lea    rax,[rip+0x9bfd63]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x245715b: mov    edx,0x39
    0x2457160: mov    ecx,0x33
    0x2457165: mov    r8d,0x7ad33f55
    0x245716b: mov    rdi,rsi
    0x245716e: mov    rsi,rax
    0x2457171: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2457150";
}
// XP2 pending 0x24572e0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > * ptr, size_type n) {
    /* XP2 assembly
    0x24572e0: mov    rdi,rsi
    0x24572e3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24572e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >
// XP2 pending 0x2457bf0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >::Allocator<GameEffects::Collections::AllCapitalCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> & other) {
    /* XP2 assembly
    0x2457bf0: ret
    */
    throw "TODO: reconstruct 0x2457bf0";
}
// XP2 pending 0x2457c40
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >::~Allocator() {
    /* XP2 assembly
    0x2457c40: ret
    */
    throw "TODO: reconstruct 0x2457c40";
}
// XP2 pending 0x2457c00
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2457c00: shl    rsi,0x4
    0x2457c04: lea    rdi,[rsi+rsi*8]
    0x2457c08: lea    rsi,[rip+0x9bf2af]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x2457c0f: mov    edx,0x39
    0x2457c14: mov    ecx,0x33
    0x2457c19: mov    r8d,0x7ad33f55
    0x2457c1f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2457c00";
}
// XP2 pending 0x2457dc0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > * ptr, size_type n) {
    /* XP2 assembly
    0x2457dc0: mov    rdi,rsi
    0x2457dc3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2457dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >
// XP2 pending 0x24587a0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >::Allocator<GameEffects::Collections::AllCapturedCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> & other) {
    /* XP2 assembly
    0x24587a0: ret
    */
    throw "TODO: reconstruct 0x24587a0";
}
// XP2 pending 0x24587f0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >::~Allocator() {
    /* XP2 assembly
    0x24587f0: ret
    */
    throw "TODO: reconstruct 0x24587f0";
}
// XP2 pending 0x24587b0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24587b0: shl    rsi,0x7
    0x24587b4: lea    rax,[rip+0x9be703]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24587bb: mov    edx,0x39
    0x24587c0: mov    ecx,0x33
    0x24587c5: mov    r8d,0x7ad33f55
    0x24587cb: mov    rdi,rsi
    0x24587ce: mov    rsi,rax
    0x24587d1: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24587b0";
}
// XP2 pending 0x2458950
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > * ptr, size_type n) {
    /* XP2 assembly
    0x2458950: mov    rdi,rsi
    0x2458953: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2458950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >
// XP2 pending 0x25608d0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >::Allocator<GameEffects::Collections::AllCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> & other) {
    /* XP2 assembly
    0x25608d0: ret
    */
    throw "TODO: reconstruct 0x25608d0";
}
// XP2 pending 0x2560920
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >::~Allocator() {
    /* XP2 assembly
    0x2560920: ret
    */
    throw "TODO: reconstruct 0x2560920";
}
// XP2 pending 0x25608e0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x25608e0: shl    rsi,0x4
    0x25608e4: lea    rdi,[rsi+rsi*8]
    0x25608e8: lea    rsi,[rip+0x8b65cf]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x25608ef: mov    edx,0x39
    0x25608f4: mov    ecx,0x33
    0x25608f9: mov    r8d,0x7ad33f55
    0x25608ff: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x25608e0";
}
// XP2 pending 0x2560aa0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > * ptr, size_type n) {
    /* XP2 assembly
    0x2560aa0: mov    rdi,rsi
    0x2560aa3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2560aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >
// XP2 pending 0x2565f50
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >::Allocator<GameEffects::Collections::CityDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> & other) {
    /* XP2 assembly
    0x2565f50: ret
    */
    throw "TODO: reconstruct 0x2565f50";
}
// XP2 pending 0x2565fa0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >::~Allocator() {
    /* XP2 assembly
    0x2565fa0: ret
    */
    throw "TODO: reconstruct 0x2565fa0";
}
// XP2 pending 0x2565f60
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2565f60: shl    rsi,0x4
    0x2565f64: lea    rdi,[rsi+rsi*8]
    0x2565f68: lea    rsi,[rip+0x8b0f4f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x2565f6f: mov    edx,0x39
    0x2565f74: mov    ecx,0x33
    0x2565f79: mov    r8d,0x7ad33f55
    0x2565f7f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2565f60";
}
// XP2 pending 0x2566120
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > * ptr, size_type n) {
    /* XP2 assembly
    0x2566120: mov    rdi,rsi
    0x2566123: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2566120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >
// XP2 pending 0x24cd530
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >::Allocator<GameEffects::Effects::AdjustWonderEraProduction>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> & other) {
    /* XP2 assembly
    0x24cd530: ret
    */
    throw "TODO: reconstruct 0x24cd530";
}
// XP2 pending 0x24cd590
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >::~Allocator() {
    /* XP2 assembly
    0x24cd590: ret
    */
    throw "TODO: reconstruct 0x24cd590";
}
// XP2 pending 0x24cd540
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24cd540: shl    rsi,0x4
    0x24cd544: lea    rdi,[rsi+rsi*2]
    0x24cd548: lea    rsi,[rip+0x94996f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24cd54f: mov    edx,0x39
    0x24cd554: mov    ecx,0x33
    0x24cd559: mov    r8d,0x7ad33f55
    0x24cd55f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24cd540";
}
// XP2 pending 0x24cd6b0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > * ptr, size_type n) {
    /* XP2 assembly
    0x24cd6b0: mov    rdi,rsi
    0x24cd6b3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cd6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >
// XP2 pending 0x24cda90
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >::Allocator<GameEffects::Effects::AdjustWonderProduction>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> & other) {
    /* XP2 assembly
    0x24cda90: ret
    */
    throw "TODO: reconstruct 0x24cda90";
}
// XP2 pending 0x24cdaf0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >::~Allocator() {
    /* XP2 assembly
    0x24cdaf0: ret
    */
    throw "TODO: reconstruct 0x24cdaf0";
}
// XP2 pending 0x24cdaa0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24cdaa0: shl    rsi,0x3
    0x24cdaa4: lea    rdi,[rsi+rsi*4]
    0x24cdaa8: lea    rsi,[rip+0x94940f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24cdaaf: mov    edx,0x39
    0x24cdab4: mov    ecx,0x33
    0x24cdab9: mov    r8d,0x7ad33f55
    0x24cdabf: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24cdaa0";
}
// XP2 pending 0x24cdc10
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > * ptr, size_type n) {
    /* XP2 assembly
    0x24cdc10: mov    rdi,rsi
    0x24cdc13: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cdc10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >
// XP2 pending 0x24cdff0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >::Allocator<GameEffects::Effects::AdjustWonderYieldChange>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> & other) {
    /* XP2 assembly
    0x24cdff0: ret
    */
    throw "TODO: reconstruct 0x24cdff0";
}
// XP2 pending 0x24ce050
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >::~Allocator() {
    /* XP2 assembly
    0x24ce050: ret
    */
    throw "TODO: reconstruct 0x24ce050";
}
// XP2 pending 0x24ce000
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24ce000: shl    rsi,0x3
    0x24ce004: lea    rdi,[rsi+rsi*4]
    0x24ce008: lea    rsi,[rip+0x948eaf]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24ce00f: mov    edx,0x39
    0x24ce014: mov    ecx,0x33
    0x24ce019: mov    r8d,0x7ad33f55
    0x24ce01f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24ce000";
}
// XP2 pending 0x24ce170
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > * ptr, size_type n) {
    /* XP2 assembly
    0x24ce170: mov    rdi,rsi
    0x24ce173: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ce170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >
// XP2 pending 0x24ce550
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> & other) {
    /* XP2 assembly
    0x24ce550: ret
    */
    throw "TODO: reconstruct 0x24ce550";
}
// XP2 pending 0x24ce5b0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >::~Allocator() {
    /* XP2 assembly
    0x24ce5b0: ret
    */
    throw "TODO: reconstruct 0x24ce5b0";
}
// XP2 pending 0x24ce560
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24ce560: shl    rsi,0x3
    0x24ce564: lea    rdi,[rsi+rsi*4]
    0x24ce568: lea    rsi,[rip+0x94894f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24ce56f: mov    edx,0x39
    0x24ce574: mov    ecx,0x33
    0x24ce579: mov    r8d,0x7ad33f55
    0x24ce57f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24ce560";
}
// XP2 pending 0x24ce6d0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > * ptr, size_type n) {
    /* XP2 assembly
    0x24ce6d0: mov    rdi,rsi
    0x24ce6d3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ce6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >
// XP2 pending 0x2616290
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> & other) {
    /* XP2 assembly
    0x2616290: ret
    */
    throw "TODO: reconstruct 0x2616290";
}
// XP2 pending 0x26162f0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >::~Allocator() {
    /* XP2 assembly
    0x26162f0: ret
    */
    throw "TODO: reconstruct 0x26162f0";
}
// XP2 pending 0x26162a0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x26162a0: shl    rsi,0x3
    0x26162a4: lea    rdi,[rsi+rsi*4]
    0x26162a8: lea    rsi,[rip+0x800c0f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x26162af: mov    edx,0x39
    0x26162b4: mov    ecx,0x33
    0x26162b9: mov    r8d,0x7ad33f55
    0x26162bf: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x26162a0";
}
// XP2 pending 0x2616410
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > * ptr, size_type n) {
    /* XP2 assembly
    0x2616410: mov    rdi,rsi
    0x2616413: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2616410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >
// XP2 pending 0x24ceaa0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> & other) {
    /* XP2 assembly
    0x24ceaa0: ret
    */
    throw "TODO: reconstruct 0x24ceaa0";
}
// XP2 pending 0x24ceb00
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >::~Allocator() {
    /* XP2 assembly
    0x24ceb00: ret
    */
    throw "TODO: reconstruct 0x24ceb00";
}
// XP2 pending 0x24ceab0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24ceab0: shl    rsi,0x3
    0x24ceab4: lea    rdi,[rsi+rsi*4]
    0x24ceab8: lea    rsi,[rip+0x9483ff]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24ceabf: mov    edx,0x39
    0x24ceac4: mov    ecx,0x33
    0x24ceac9: mov    r8d,0x7ad33f55
    0x24ceacf: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24ceab0";
}
// XP2 pending 0x24cec30
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > * ptr, size_type n) {
    /* XP2 assembly
    0x24cec30: mov    rdi,rsi
    0x24cec33: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cec30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >
// XP2 pending 0x24cf010
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >::Allocator<GameEffects::Effects::AssignCityProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> & other) {
    /* XP2 assembly
    0x24cf010: ret
    */
    throw "TODO: reconstruct 0x24cf010";
}
// XP2 pending 0x24cf060
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >::~Allocator() {
    /* XP2 assembly
    0x24cf060: ret
    */
    throw "TODO: reconstruct 0x24cf060";
}
// XP2 pending 0x24cf020
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24cf020: imul   rdi,rsi,0x58
    0x24cf024: lea    rsi,[rip+0x947e93]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24cf02b: mov    edx,0x39
    0x24cf030: mov    ecx,0x33
    0x24cf035: mov    r8d,0x7ad33f55
    0x24cf03b: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24cf020";
}
// XP2 pending 0x24cf1b0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > * ptr, size_type n) {
    /* XP2 assembly
    0x24cf1b0: mov    rdi,rsi
    0x24cf1b3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cf1b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >
// XP2 pending 0x24cf590
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >::Allocator<GameEffects::Effects::AssignDistrictProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> & other) {
    /* XP2 assembly
    0x24cf590: ret
    */
    throw "TODO: reconstruct 0x24cf590";
}
// XP2 pending 0x24cf5e0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >::~Allocator() {
    /* XP2 assembly
    0x24cf5e0: ret
    */
    throw "TODO: reconstruct 0x24cf5e0";
}
// XP2 pending 0x24cf5a0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24cf5a0: imul   rdi,rsi,0x58
    0x24cf5a4: lea    rsi,[rip+0x947913]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24cf5ab: mov    edx,0x39
    0x24cf5b0: mov    ecx,0x33
    0x24cf5b5: mov    r8d,0x7ad33f55
    0x24cf5bb: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24cf5a0";
}
// XP2 pending 0x24cf730
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > * ptr, size_type n) {
    /* XP2 assembly
    0x24cf730: mov    rdi,rsi
    0x24cf733: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cf730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >
// XP2 pending 0x24cfb10
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >::Allocator<GameEffects::Effects::AssignGameProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> & other) {
    /* XP2 assembly
    0x24cfb10: ret
    */
    throw "TODO: reconstruct 0x24cfb10";
}
// XP2 pending 0x24cfb60
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >::~Allocator() {
    /* XP2 assembly
    0x24cfb60: ret
    */
    throw "TODO: reconstruct 0x24cfb60";
}
// XP2 pending 0x24cfb20
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24cfb20: imul   rdi,rsi,0x58
    0x24cfb24: lea    rsi,[rip+0x947393]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24cfb2b: mov    edx,0x39
    0x24cfb30: mov    ecx,0x33
    0x24cfb35: mov    r8d,0x7ad33f55
    0x24cfb3b: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24cfb20";
}
// XP2 pending 0x24cfcb0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > * ptr, size_type n) {
    /* XP2 assembly
    0x24cfcb0: mov    rdi,rsi
    0x24cfcb3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cfcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >
// XP2 pending 0x24d00a0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >::Allocator<GameEffects::Effects::AssignPlayerProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> & other) {
    /* XP2 assembly
    0x24d00a0: ret
    */
    throw "TODO: reconstruct 0x24d00a0";
}
// XP2 pending 0x24d00f0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >::~Allocator() {
    /* XP2 assembly
    0x24d00f0: ret
    */
    throw "TODO: reconstruct 0x24d00f0";
}
// XP2 pending 0x24d00b0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24d00b0: imul   rdi,rsi,0x58
    0x24d00b4: lea    rsi,[rip+0x946e03]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24d00bb: mov    edx,0x39
    0x24d00c0: mov    ecx,0x33
    0x24d00c5: mov    r8d,0x7ad33f55
    0x24d00cb: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24d00b0";
}
// XP2 pending 0x24d0230
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > * ptr, size_type n) {
    /* XP2 assembly
    0x24d0230: mov    rdi,rsi
    0x24d0233: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d0230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >
// XP2 pending 0x24d0610
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >::Allocator<GameEffects::Effects::AssignUnitProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> & other) {
    /* XP2 assembly
    0x24d0610: ret
    */
    throw "TODO: reconstruct 0x24d0610";
}
// XP2 pending 0x24d0660
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >::~Allocator() {
    /* XP2 assembly
    0x24d0660: ret
    */
    throw "TODO: reconstruct 0x24d0660";
}
// XP2 pending 0x24d0620
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24d0620: imul   rdi,rsi,0x58
    0x24d0624: lea    rsi,[rip+0x946893]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24d062b: mov    edx,0x39
    0x24d0630: mov    ecx,0x33
    0x24d0635: mov    r8d,0x7ad33f55
    0x24d063b: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24d0620";
}
// XP2 pending 0x24d07b0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > * ptr, size_type n) {
    /* XP2 assembly
    0x24d07b0: mov    rdi,rsi
    0x24d07b3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d07b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >
// XP2 pending 0x24d0bd0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >::Allocator<GameEffects::Effects::AttachModifierEffect>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> & other) {
    /* XP2 assembly
    0x24d0bd0: ret
    */
    throw "TODO: reconstruct 0x24d0bd0";
}
// XP2 pending 0x24d0c20
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >::~Allocator() {
    /* XP2 assembly
    0x24d0c20: ret
    */
    throw "TODO: reconstruct 0x24d0c20";
}
// XP2 pending 0x24d0be0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24d0be0: imul   rdi,rsi,0x58
    0x24d0be4: lea    rsi,[rip+0x9462d3]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24d0beb: mov    edx,0x39
    0x24d0bf0: mov    ecx,0x33
    0x24d0bf5: mov    r8d,0x7ad33f55
    0x24d0bfb: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24d0be0";
}
// XP2 pending 0x24d0d60
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > * ptr, size_type n) {
    /* XP2 assembly
    0x24d0d60: mov    rdi,rsi
    0x24d0d63: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d0d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >
// XP2 pending 0x2616d40
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & other) {
    /* XP2 assembly
    0x2616d40: ret
    */
    throw "TODO: reconstruct 0x2616d40";
}
// XP2 pending 0x2616da0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >::~Allocator() {
    /* XP2 assembly
    0x2616da0: ret
    */
    throw "TODO: reconstruct 0x2616da0";
}
// XP2 pending 0x2616d50
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2616d50: shl    rsi,0x3
    0x2616d54: lea    rdi,[rsi+rsi*8]
    0x2616d58: lea    rsi,[rip+0x80015f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x2616d5f: mov    edx,0x39
    0x2616d64: mov    ecx,0x33
    0x2616d69: mov    r8d,0x7ad33f55
    0x2616d6f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2616d50";
}
// XP2 pending 0x2616ee0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > * ptr, size_type n) {
    /* XP2 assembly
    0x2616ee0: mov    rdi,rsi
    0x2616ee3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2616ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >
// XP2 pending 0x259ae40
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> & other) {
    /* XP2 assembly
    0x259ae40: ret
    */
    throw "TODO: reconstruct 0x259ae40";
}
// XP2 pending 0x259ae90
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >::~Allocator() {
    /* XP2 assembly
    0x259ae90: ret
    */
    throw "TODO: reconstruct 0x259ae90";
}
// XP2 pending 0x259ae50
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x259ae50: imul   rdi,rsi,0x58
    0x259ae54: lea    rsi,[rip+0x87c063]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x259ae5b: mov    edx,0x39
    0x259ae60: mov    ecx,0x33
    0x259ae65: mov    r8d,0x7ad33f55
    0x259ae6b: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x259ae50";
}
// XP2 pending 0x259afe0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > * ptr, size_type n) {
    /* XP2 assembly
    0x259afe0: mov    rdi,rsi
    0x259afe3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x259afe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >
// XP2 pending 0x259a8a0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & other) {
    /* XP2 assembly
    0x259a8a0: ret
    */
    throw "TODO: reconstruct 0x259a8a0";
}
// XP2 pending 0x259a8f0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >::~Allocator() {
    /* XP2 assembly
    0x259a8f0: ret
    */
    throw "TODO: reconstruct 0x259a8f0";
}
// XP2 pending 0x259a8b0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x259a8b0: imul   rdi,rsi,0x58
    0x259a8b4: lea    rsi,[rip+0x87c603]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x259a8bb: mov    edx,0x39
    0x259a8c0: mov    ecx,0x33
    0x259a8c5: mov    r8d,0x7ad33f55
    0x259a8cb: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x259a8b0";
}
// XP2 pending 0x259aa30
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > * ptr, size_type n) {
    /* XP2 assembly
    0x259aa30: mov    rdi,rsi
    0x259aa33: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x259aa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >
// XP2 pending 0x26172c0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> & other) {
    /* XP2 assembly
    0x26172c0: ret
    */
    throw "TODO: reconstruct 0x26172c0";
}
// XP2 pending 0x2617320
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >::~Allocator() {
    /* XP2 assembly
    0x2617320: ret
    */
    throw "TODO: reconstruct 0x2617320";
}
// XP2 pending 0x26172d0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x26172d0: shl    rsi,0x3
    0x26172d4: lea    rdi,[rsi+rsi*8]
    0x26172d8: lea    rsi,[rip+0x7ffbdf]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x26172df: mov    edx,0x39
    0x26172e4: mov    ecx,0x33
    0x26172e9: mov    r8d,0x7ad33f55
    0x26172ef: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x26172d0";
}
// XP2 pending 0x2617460
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > * ptr, size_type n) {
    /* XP2 assembly
    0x2617460: mov    rdi,rsi
    0x2617463: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2617460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >
// XP2 pending 0x2617830
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >::Allocator<GameEffects::Effects::AttachModifierToPlayerType>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> & other) {
    /* XP2 assembly
    0x2617830: ret
    */
    throw "TODO: reconstruct 0x2617830";
}
// XP2 pending 0x2617890
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >::~Allocator() {
    /* XP2 assembly
    0x2617890: ret
    */
    throw "TODO: reconstruct 0x2617890";
}
// XP2 pending 0x2617840
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2617840: shl    rsi,0x3
    0x2617844: lea    rdi,[rsi+rsi*8]
    0x2617848: lea    rsi,[rip+0x7ff66f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x261784f: mov    edx,0x39
    0x2617854: mov    ecx,0x33
    0x2617859: mov    r8d,0x7ad33f55
    0x261785f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2617840";
}
// XP2 pending 0x26179e0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > * ptr, size_type n) {
    /* XP2 assembly
    0x26179e0: mov    rdi,rsi
    0x26179e3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x26179e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >
// XP2 pending 0x259b3c0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >::Allocator<GameEffects::Effects::AttachUnitModifier>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> & other) {
    /* XP2 assembly
    0x259b3c0: ret
    */
    throw "TODO: reconstruct 0x259b3c0";
}
// XP2 pending 0x259b420
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >::~Allocator() {
    /* XP2 assembly
    0x259b420: ret
    */
    throw "TODO: reconstruct 0x259b420";
}
// XP2 pending 0x259b3d0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x259b3d0: shl    rsi,0x4
    0x259b3d4: lea    rdi,[rsi+rsi*4]
    0x259b3d8: lea    rsi,[rip+0x87badf]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x259b3df: mov    edx,0x39
    0x259b3e4: mov    ecx,0x33
    0x259b3e9: mov    r8d,0x7ad33f55
    0x259b3ef: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x259b3d0";
}
// XP2 pending 0x259b570
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > * ptr, size_type n) {
    /* XP2 assembly
    0x259b570: mov    rdi,rsi
    0x259b573: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x259b570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >
// XP2 pending 0x24d1390
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >::Allocator<GameEffects::Effects::BecomeCitySuzerain>(const GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> & other) {
    /* XP2 assembly
    0x24d1390: ret
    */
    throw "TODO: reconstruct 0x24d1390";
}
// XP2 pending 0x24d13f0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >::~Allocator() {
    /* XP2 assembly
    0x24d13f0: ret
    */
    throw "TODO: reconstruct 0x24d13f0";
}
// XP2 pending 0x24d13a0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24d13a0: shl    rsi,0x3
    0x24d13a4: lea    rdi,[rsi+rsi*4]
    0x24d13a8: lea    rsi,[rip+0x945b0f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24d13af: mov    edx,0x39
    0x24d13b4: mov    ecx,0x33
    0x24d13b9: mov    r8d,0x7ad33f55
    0x24d13bf: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24d13a0";
}
// XP2 pending 0x24d1520
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > * ptr, size_type n) {
    /* XP2 assembly
    0x24d1520: mov    rdi,rsi
    0x24d1523: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d1520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >
// XP2 pending 0x2617dc0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>(const GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> & other) {
    /* XP2 assembly
    0x2617dc0: ret
    */
    throw "TODO: reconstruct 0x2617dc0";
}
// XP2 pending 0x2617e20
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >::~Allocator() {
    /* XP2 assembly
    0x2617e20: ret
    */
    throw "TODO: reconstruct 0x2617e20";
}
// XP2 pending 0x2617dd0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2617dd0: shl    rsi,0x3
    0x2617dd4: lea    rdi,[rsi+rsi*4]
    0x2617dd8: lea    rsi,[rip+0x7ff0df]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x2617ddf: mov    edx,0x39
    0x2617de4: mov    ecx,0x33
    0x2617de9: mov    r8d,0x7ad33f55
    0x2617def: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2617dd0";
}
// XP2 pending 0x2617f40
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > * ptr, size_type n) {
    /* XP2 assembly
    0x2617f40: mov    rdi,rsi
    0x2617f43: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2617f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >
// XP2 pending 0x24d1910
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>(const GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & other) {
    /* XP2 assembly
    0x24d1910: ret
    */
    throw "TODO: reconstruct 0x24d1910";
}
// XP2 pending 0x24d1970
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >::~Allocator() {
    /* XP2 assembly
    0x24d1970: ret
    */
    throw "TODO: reconstruct 0x24d1970";
}
// XP2 pending 0x24d1920
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24d1920: shl    rsi,0x4
    0x24d1924: lea    rdi,[rsi+rsi*2]
    0x24d1928: lea    rsi,[rip+0x94558f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24d192f: mov    edx,0x39
    0x24d1934: mov    ecx,0x33
    0x24d1939: mov    r8d,0x7ad33f55
    0x24d193f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24d1920";
}
// XP2 pending 0x24d1aa0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > * ptr, size_type n) {
    /* XP2 assembly
    0x24d1aa0: mov    rdi,rsi
    0x24d1aa3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d1aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >
// XP2 pending 0x2621c50
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >::Allocator<GameEffects::Objects::ArtifactExtraction>(const GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> & other) {
    /* XP2 assembly
    0x2621c50: ret
    */
    throw "TODO: reconstruct 0x2621c50";
}
// XP2 pending 0x2621ca0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >::~Allocator() {
    /* XP2 assembly
    0x2621ca0: ret
    */
    throw "TODO: reconstruct 0x2621ca0";
}
// XP2 pending 0x2621c60
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2621c60: imul   rdi,rsi,0x138
    0x2621c67: lea    rsi,[rip+0x7f5250]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x2621c6e: mov    edx,0x39
    0x2621c73: mov    ecx,0x33
    0x2621c78: mov    r8d,0x7ad33f55
    0x2621c7e: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2621c60";
}
// XP2 pending 0x2621dc0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > * ptr, size_type n) {
    /* XP2 assembly
    0x2621dc0: mov    rdi,rsi
    0x2621dc3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2621dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >
// XP2 pending 0x26238d0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >::Allocator<GameEffects::Objects::Belief>(const GameEffects::Memory::Allocator<GameEffects::Objects::Belief> & other) {
    /* XP2 assembly
    0x26238d0: ret
    */
    throw "TODO: reconstruct 0x26238d0";
}
// XP2 pending 0x2623920
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >::~Allocator() {
    /* XP2 assembly
    0x2623920: ret
    */
    throw "TODO: reconstruct 0x2623920";
}
// XP2 pending 0x26238e0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x26238e0: imul   rdi,rsi,0x138
    0x26238e7: lea    rsi,[rip+0x7f35d0]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x26238ee: mov    edx,0x39
    0x26238f3: mov    ecx,0x33
    0x26238f8: mov    r8d,0x7ad33f55
    0x26238fe: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x26238e0";
}
// XP2 pending 0x2623a30
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > * ptr, size_type n) {
    /* XP2 assembly
    0x2623a30: mov    rdi,rsi
    0x2623a33: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2623a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >
// XP2 pending 0x2622260
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >::Allocator<GameEffects::Objects::City>(const GameEffects::Memory::Allocator<GameEffects::Objects::City> & other) {
    /* XP2 assembly
    0x2622260: ret
    */
    throw "TODO: reconstruct 0x2622260";
}
// XP2 pending 0x26222b0
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >::~Allocator() {
    /* XP2 assembly
    0x26222b0: ret
    */
    throw "TODO: reconstruct 0x26222b0";
}
// XP2 pending 0x2622270
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2622270: imul   rdi,rsi,0x148
    0x2622277: lea    rsi,[rip+0x7f4c40]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x262227e: mov    edx,0x39
    0x2622283: mov    ecx,0x33
    0x2622288: mov    r8d,0x7ad33f55
    0x262228e: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2622270";
}
// XP2 pending 0x26223d0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > * ptr, size_type n) {
    /* XP2 assembly
    0x26223d0: mov    rdi,rsi
    0x26223d3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x26223d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >
// XP2 pending 0x2450700
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >::Allocator<GameEffects::Requirements::AlwaysMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> & other) {
    /* XP2 assembly
    0x2450700: ret
    */
    throw "TODO: reconstruct 0x2450700";
}
// XP2 pending 0x2450750
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >::~Allocator() {
    /* XP2 assembly
    0x2450750: ret
    */
    throw "TODO: reconstruct 0x2450750";
}
// XP2 pending 0x2450710
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x2450710: shl    rsi,0x5
    0x2450714: lea    rdi,[rsi+rsi*4]
    0x2450718: lea    rsi,[rip+0x9c679f]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x245071f: mov    edx,0x39
    0x2450724: mov    ecx,0x33
    0x2450729: mov    r8d,0x7ad33f55
    0x245072f: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2450710";
}
// XP2 pending 0x2450880
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > * ptr, size_type n) {
    /* XP2 assembly
    0x2450880: mov    rdi,rsi
    0x2450883: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2450880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >
// XP2 pending 0x24fce40
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> & other) {
    /* XP2 assembly
    0x24fce40: ret
    */
    throw "TODO: reconstruct 0x24fce40";
}
// XP2 pending 0x24fce90
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >::~Allocator() {
    /* XP2 assembly
    0x24fce90: ret
    */
    throw "TODO: reconstruct 0x24fce90";
}
// XP2 pending 0x24fce50
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24fce50: imul   rdi,rsi,0xf8
    0x24fce57: lea    rsi,[rip+0x91a060]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24fce5e: mov    edx,0x39
    0x24fce63: mov    ecx,0x33
    0x24fce68: mov    r8d,0x7ad33f55
    0x24fce6e: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24fce50";
}
// XP2 pending 0x24fd0a0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > * ptr, size_type n) {
    /* XP2 assembly
    0x24fd0a0: mov    rdi,rsi
    0x24fd0a3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fd0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >
// XP2 pending 0x24fd700
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> & other) {
    /* XP2 assembly
    0x24fd700: ret
    */
    throw "TODO: reconstruct 0x24fd700";
}
// XP2 pending 0x24fd750
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >::~Allocator() {
    /* XP2 assembly
    0x24fd750: ret
    */
    throw "TODO: reconstruct 0x24fd750";
}
// XP2 pending 0x24fd710
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x24fd710: imul   rdi,rsi,0xd8
    0x24fd717: lea    rsi,[rip+0x9197a0]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x24fd71e: mov    edx,0x39
    0x24fd723: mov    ecx,0x33
    0x24fd728: mov    r8d,0x7ad33f55
    0x24fd72e: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x24fd710";
}
// XP2 pending 0x24fd8d0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > * ptr, size_type n) {
    /* XP2 assembly
    0x24fd8d0: mov    rdi,rsi
    0x24fd8d3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fd8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >
// XP2 pending 0x25a6100
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >::Allocator<GameEffects::Requirements::CityConverted>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> & other) {
    /* XP2 assembly
    0x25a6100: ret
    */
    throw "TODO: reconstruct 0x25a6100";
}
// XP2 pending 0x25a6150
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >::~Allocator() {
    /* XP2 assembly
    0x25a6150: ret
    */
    throw "TODO: reconstruct 0x25a6150";
}
// XP2 pending 0x25a6110
GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >::pointer GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >::allocate(size_type n, const void * hint) {
    /* XP2 assembly
    0x25a6110: imul   rdi,rsi,0xb0
    0x25a6117: lea    rsi,[rip+0x870da0]        # 2e16ebe <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x44e>
    0x25a611e: mov    edx,0x39
    0x25a6123: mov    ecx,0x33
    0x25a6128: mov    r8d,0x7ad33f55
    0x25a612e: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x25a6110";
}
// XP2 pending 0x25a62c0
void GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >::deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > * ptr, size_type n) {
    /* XP2 assembly
    0x25a62c0: mov    rdi,rsi
    0x25a62c3: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a62c0";
}
#endif // XP2 scaffold
