
#if 0 // XP2 scaffold
// GameEffects::Validation
// XP2 pending 0x233d5c0
c6::initialization::UnitValidation::~UnitValidation() {
    /* XP2 assembly
    0x233d5c0: ret
    */
    throw "TODO: reconstruct 0x233d5c0";
}
// XP2 pending 0x2328ad0
void c6::initialization::UnitValidation::PreInit_Database_CheckDynamicModifiers() {
    /* XP2 assembly
    0x2328ad0: push   r15
    0x2328ad2: push   r14
    0x2328ad4: push   r12
    0x2328ad6: push   rbx
    0x2328ad7: sub    rsp,0x18
    0x2328adb: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2328ae0: mov    rdi,rax
    0x2328ae3: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x2328ae8: mov    rbx,rax
    0x2328aeb: mov    rax,QWORD PTR [rbx]
    0x2328aee: lea    rsi,[rip+0xb6dc6e]        # 2e96763 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1033>
    0x2328af5: mov    edx,0xffffffff
    0x2328afa: mov    rdi,rbx
    0x2328afd: call   QWORD PTR [rax+0x18]
    0x2328b00: mov    QWORD PTR [rsp+0x10],rax
    0x2328b05: mov    rax,QWORD PTR [rbx]
    0x2328b08: lea    rsi,[rip+0xb6dcb1]        # 2e967c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1090>
    0x2328b0f: mov    edx,0xffffffff
    0x2328b14: mov    rdi,rbx
    0x2328b17: call   QWORD PTR [rax+0x18]
    0x2328b1a: mov    QWORD PTR [rsp+0x8],rax
    0x2328b1f: mov    rax,QWORD PTR [rbx]
    0x2328b22: lea    rsi,[rip+0xb6dcf9]        # 2e96822 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10f2>
    0x2328b29: mov    edx,0xffffffff
    0x2328b2e: mov    rdi,rbx
    0x2328b31: call   QWORD PTR [rax+0x18]
    0x2328b34: mov    QWORD PTR [rsp],rax
    0x2328b38: lea    rdi,[rsp+0x10]
    0x2328b3d: call   233d5d0 <GameEffects::Validation::PreInit_Database_CheckDynamicModifiers()::$_26::operator()(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&) const>
    0x2328b42: lea    rdi,[rsp+0x8]
    0x2328b47: call   233d5d0 <GameEffects::Validation::PreInit_Database_CheckDynamicModifiers()::$_26::operator()(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&) const>
    0x2328b4c: mov    rdi,rsp
    0x2328b4f: call   233d5d0 <GameEffects::Validation::PreInit_Database_CheckDynamicModifiers()::$_26::operator()(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&) const>
    0x2328b54: mov    rax,QWORD PTR [rbx]
    0x2328b57: lea    rsi,[rip+0xb6dd1d]        # 2e9687b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x114b>
    0x2328b5e: mov    edx,0xffffffff
    0x2328b63: mov    rdi,rbx
    0x2328b66: call   QWORD PTR [rax+0x18]
    0x2328b69: mov    r14,rax
    0x2328b6c: mov    rax,QWORD PTR [rbx]
    0x2328b6f: lea    rsi,[rip+0xb6dd92]        # 2e96908 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x11d8>
    0x2328b76: mov    edx,0xffffffff
    0x2328b7b: mov    rdi,rbx
    0x2328b7e: call   QWORD PTR [rax+0x18]
    0x2328b81: mov    r15,rax
    0x2328b84: mov    rax,QWORD PTR [rbx]
    0x2328b87: lea    rsi,[rip+0xb6de0d]        # 2e9699b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x126b>
    0x2328b8e: mov    edx,0xffffffff
    0x2328b93: mov    rdi,rbx
    0x2328b96: call   QWORD PTR [rax+0x18]
    0x2328b99: mov    rbx,rax
    0x2328b9c: lea    rsi,[rip+0xb6de7f]        # 2e96a22 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x12f2>
    0x2328ba3: lea    rdi,[rsp+0x10]
    0x2328ba8: call   233d680 <GameEffects::Validation::PreInit_Database_CheckDynamicModifiers()::$_27::operator()(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, char const*) const>
    0x2328bad: lea    rsi,[rip+0xb6cd8d]        # 2e95941 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x211>
    0x2328bb4: lea    rdi,[rsp+0x8]
    0x2328bb9: call   233d680 <GameEffects::Validation::PreInit_Database_CheckDynamicModifiers()::$_27::operator()(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, char const*) const>
    0x2328bbe: lea    rsi,[rip+0xb6cd8c]        # 2e95951 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x221>
    0x2328bc5: mov    rdi,rsp
    0x2328bc8: call   233d680 <GameEffects::Validation::PreInit_Database_CheckDynamicModifiers()::$_27::operator()(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >&, char const*) const>
    0x2328bcd: test   rbx,rbx
    0x2328bd0: je     2328bda
    0x2328bd2: mov    rdi,rbx
    0x2328bd5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328bda: test   r15,r15
    0x2328bdd: je     2328be7
    0x2328bdf: mov    rdi,r15
    0x2328be2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328be7: test   r14,r14
    0x2328bea: je     2328bf4
    0x2328bec: mov    rdi,r14
    0x2328bef: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328bf4: mov    rdi,QWORD PTR [rsp]
    0x2328bf8: mov    QWORD PTR [rsp],0x0
    0x2328c00: test   rdi,rdi
    0x2328c03: je     2328c0a
    0x2328c05: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328c0a: mov    rdi,QWORD PTR [rsp+0x8]
    0x2328c0f: mov    QWORD PTR [rsp+0x8],0x0
    0x2328c18: test   rdi,rdi
    0x2328c1b: je     2328c22
    0x2328c1d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328c22: mov    rdi,QWORD PTR [rsp+0x10]
    0x2328c27: mov    QWORD PTR [rsp+0x10],0x0
    0x2328c30: test   rdi,rdi
    0x2328c33: je     2328c3a
    0x2328c35: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328c3a: add    rsp,0x18
    0x2328c3e: pop    rbx
    0x2328c3f: pop    r12
    0x2328c41: pop    r14
    0x2328c43: pop    r15
    0x2328c45: ret
    0x2328c46: mov    r12,rax
    0x2328c49: test   r15,r15
    0x2328c4c: je     2328c73
    0x2328c4e: jmp    2328c87
    0x2328c50: mov    r12,rax
    0x2328c53: test   r14,r14
    0x2328c56: jne    2328c94
    0x2328c58: jmp    2328ca1
    0x2328c5a: jmp    2328c9e
    0x2328c5c: mov    r12,rax
    0x2328c5f: jmp    2328cb7
    0x2328c61: mov    r12,rax
    0x2328c64: jmp    2328ccf
    0x2328c66: mov    r12,rax
    0x2328c69: test   rbx,rbx
    0x2328c6c: jne    2328c7a
    0x2328c6e: test   r15,r15
    0x2328c71: jne    2328c87
    0x2328c73: test   r14,r14
    0x2328c76: jne    2328c94
    0x2328c78: jmp    2328ca1
    0x2328c7a: mov    rdi,rbx
    0x2328c7d: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328c82: test   r15,r15
    0x2328c85: je     2328c73
    0x2328c87: mov    rdi,r15
    0x2328c8a: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328c8f: test   r14,r14
    0x2328c92: je     2328ca1
    0x2328c94: mov    rdi,r14
    0x2328c97: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328c9c: jmp    2328ca1
    0x2328c9e: mov    r12,rax
    0x2328ca1: mov    rdi,QWORD PTR [rsp]
    0x2328ca5: mov    QWORD PTR [rsp],0x0
    0x2328cad: test   rdi,rdi
    0x2328cb0: je     2328cb7
    0x2328cb2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328cb7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2328cbc: mov    QWORD PTR [rsp+0x8],0x0
    0x2328cc5: test   rdi,rdi
    0x2328cc8: je     2328ccf
    0x2328cca: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328ccf: mov    rdi,QWORD PTR [rsp+0x10]
    0x2328cd4: mov    QWORD PTR [rsp+0x10],0x0
    0x2328cdd: test   rdi,rdi
    0x2328ce0: je     2328ce7
    0x2328ce2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2328ce7: mov    rdi,r12
    0x2328cea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2328ad0";
}
// XP2 pending 0x2328db0
void c6::initialization::UnitValidation::PostInit_CheckCachedModifierDefinitions() {
    /* XP2 assembly
    0x2328db0: push   rbp
    0x2328db1: push   r15
    0x2328db3: push   r14
    0x2328db5: push   r13
    0x2328db7: push   r12
    0x2328db9: push   rbx
    0x2328dba: sub    rsp,0x178
    0x2328dc1: mov    rbx,rdi
    0x2328dc4: call   1f9dd70 <GameEffects::Logging::GetLogPriority()@plt>
    0x2328dc9: cmp    eax,0x2
    0x2328dcc: jl     2328e13
    0x2328dce: xorps  xmm0,xmm0
    0x2328dd1: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2328dd6: mov    QWORD PTR [rsp+0x50],0x0
    0x2328ddf: lea    rbp,[rip+0xb6dc4a]        # 2e96a30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1300>
    0x2328de6: mov    rdi,rbp
    0x2328de9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2328dee: lea    r14,[rsp+0x40]
    0x2328df3: mov    rdi,r14
    0x2328df6: mov    rsi,rbp
    0x2328df9: mov    rdx,rax
    0x2328dfc: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2328e01: mov    rdi,r14
    0x2328e04: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2328e09: lea    rdi,[rsp+0x40]
    0x2328e0e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2328e13: mov    rdi,QWORD PTR [rbx]
    0x2328e16: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2328e1b: mov    rbx,rax
    0x2328e1e: mov    rdi,rbx
    0x2328e21: call   1e27080 <GameEffects::ModifierSystem::GetLibrary()@plt>
    0x2328e26: mov    rbp,rax
    0x2328e29: lea    rdi,[rsp+0x18]
    0x2328e2e: mov    rsi,rbx
    0x2328e31: call   1e39e10 <GameEffects::ModifierSystem::GetModifierDefinitions() const@plt>
    0x2328e36: mov    rbx,QWORD PTR [rsp+0x18]
    0x2328e3b: mov    r14,QWORD PTR [rsp+0x20]
    0x2328e40: cmp    rbx,r14
    0x2328e43: je     232909c
    0x2328e49: lea    r15,[rsp+0x30]
    0x2328e4e: mov    rax,QWORD PTR [rip+0x17f4463]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x2328e55: lea    r13,[rax+0x40]
    0x2328e59: mov    rax,QWORD PTR [rip+0x17e3e78]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x2328e60: add    rax,0x10
    0x2328e64: mov    QWORD PTR [rsp+0x10],rax
    0x2328e69: mov    QWORD PTR [rsp],r13
    0x2328e6d: mov    QWORD PTR [rsp+0x8],r14
    0x2328e72: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2328e80: mov    rdi,QWORD PTR [rbx]
    0x2328e83: mov    rax,QWORD PTR [rdi]
    0x2328e86: call   QWORD PTR [rax+0x18]
    0x2328e89: mov    rdi,r15
    0x2328e8c: mov    rsi,rbp
    0x2328e8f: mov    edx,eax
    0x2328e91: call   1e6f3d0 <GameEffects::ModifierLibrary::GetModifierFactoryByType(unsigned int) const@plt>
    0x2328e96: mov    rdi,QWORD PTR [rsp+0x30]
    0x2328e9b: test   rdi,rdi
    0x2328e9e: je     2328ef0
    0x2328ea0: mov    rax,QWORD PTR [rdi]
    0x2328ea3: mov    rsi,rbx
    0x2328ea6: call   QWORD PTR [rax+0x20]
    0x2328ea9: test   eax,eax
    0x2328eab: je     2328f20
    0x2328ead: xorps  xmm0,xmm0
    0x2328eb0: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2328eb5: mov    QWORD PTR [rsp+0x50],0x0
    0x2328ebe: cmp    eax,0x1
    0x2328ec1: je     2328f01
    0x2328ec3: cmp    eax,0x2
    0x2328ec6: lea    rax,[rsp+0x40]
    0x2328ecb: jne    232904f
    0x2328ed1: mov    r12,rax
    0x2328ed4: mov    rdi,r12
    0x2328ed7: lea    rsi,[rip+0xb6d1bc]        # 2e9609a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96a>
    0x2328ede: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2328ee3: jmp    2329070
    0x2328ee8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2328ef0: xorps  xmm0,xmm0
    0x2328ef3: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2328ef8: mov    QWORD PTR [rsp+0x50],0x0
    0x2328f01: lea    r12,[rsp+0x40]
    0x2328f06: mov    rdi,r12
    0x2328f09: lea    rsi,[rip+0xb6d1c0]        # 2e960d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a0>
    0x2328f10: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2328f15: jmp    2329070
    0x2328f1a: nop    WORD PTR [rax+rax*1+0x0]
    0x2328f20: mov    r12,rbp
    0x2328f23: mov    QWORD PTR [rsp+0x50],r13
    0x2328f28: mov    rax,QWORD PTR [rip+0x17ef319]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x2328f2f: mov    rcx,rax
    0x2328f32: lea    rax,[rcx+0x18]
    0x2328f36: mov    QWORD PTR [rsp+0x40],rax
    0x2328f3b: lea    rax,[rcx+0x40]
    0x2328f3f: mov    QWORD PTR [rsp+0xc0],rax
    0x2328f47: mov    QWORD PTR [rsp+0x48],0x0
    0x2328f50: lea    rdi,[rsp+0xc0]
    0x2328f58: lea    rbp,[rsp+0x58]
    0x2328f5d: mov    rsi,rbp
    0x2328f60: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x2328f65: mov    QWORD PTR [rsp+0x148],0x0
    0x2328f71: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x2328f76: mov    DWORD PTR [rsp+0x150],eax
    0x2328f7d: mov    rax,QWORD PTR [rip+0x17f4334]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x2328f84: mov    rcx,rax
    0x2328f87: lea    rax,[rcx+0x18]
    0x2328f8b: mov    QWORD PTR [rsp+0x40],rax
    0x2328f90: lea    rax,[rcx+0x68]
    0x2328f94: mov    QWORD PTR [rsp+0xc0],rax
    0x2328f9c: mov    QWORD PTR [rsp+0x50],r13
    0x2328fa1: mov    rdi,rbp
    0x2328fa4: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x2328fa9: mov    rbp,r12
    0x2328fac: mov    rax,QWORD PTR [rsp+0x10]
    0x2328fb1: mov    QWORD PTR [rsp+0x58],rax
    0x2328fb6: xorps  xmm0,xmm0
    0x2328fb9: lea    rax,[rsp+0xc0]
    0x2328fc1: movups XMMWORD PTR [rax-0x18],xmm0
    0x2328fc5: movups XMMWORD PTR [rax-0x28],xmm0
    0x2328fc9: mov    DWORD PTR [rsp+0xb8],0x18
    0x2328fd4: lea    rdi,[rsp+0x50]
    0x2328fd9: lea    rsi,[rip+0xb6ccfc]        # 2e95cdc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ac>
    0x2328fe0: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x2328fe5: mov    r12,rax
    0x2328fe8: mov    rdi,QWORD PTR [rbx]
    0x2328feb: mov    rax,QWORD PTR [rdi]
    0x2328fee: call   QWORD PTR [rax+0x10]
    0x2328ff1: mov    rdi,r12
    0x2328ff4: mov    rsi,rax
    0x2328ff7: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2328ffc: mov    rdi,rax
    0x2328fff: lea    rsi,[rip+0xb6da52]        # 2e96a58 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1328>
    0x2329006: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x232900b: call   1f9dd70 <GameEffects::Logging::GetLogPriority()@plt>
    0x2329010: cmp    eax,0x3
    0x2329013: mov    r14,QWORD PTR [rsp+0x8]
    0x2329018: mov    r13,QWORD PTR [rsp]
    0x232901c: lea    r12,[rsp+0x160]
    0x2329024: jl     2329043
    0x2329026: mov    rdi,r12
    0x2329029: lea    rsi,[rsp+0x58]
    0x232902e: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x2329033: mov    rdi,r12
    0x2329036: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x232903b: mov    rdi,r12
    0x232903e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2329043: lea    rdi,[rsp+0x40]
    0x2329048: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x232904d: jmp    2329087
    0x232904f: mov    r12,rax
    0x2329052: mov    rdi,r12
    0x2329055: lea    rsi,[rip+0xad4f15]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x232905c: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x2329061: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2329070: mov    rdi,rbx
    0x2329073: mov    rsi,r12
    0x2329076: call   1f7c370 <GameEffects::Logging::ModifierIsInvalid(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x232907b: mov    rdi,r12
    0x232907e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2329083: mov    r13,QWORD PTR [rsp]
    0x2329087: mov    rdi,r15
    0x232908a: call   1eeb120 <std::__1::shared_ptr<GameEffects::IModifierFactory>::~shared_ptr()@plt>
    0x232908f: add    rbx,0x10
    0x2329093: cmp    r14,rbx
    0x2329096: jne    2328e80
    0x232909c: call   1f9dd70 <GameEffects::Logging::GetLogPriority()@plt>
    0x23290a1: cmp    eax,0x1
    0x23290a4: jle    23290ea
    0x23290a6: xorps  xmm0,xmm0
    0x23290a9: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23290ae: mov    QWORD PTR [rsp+0x50],0x0
    0x23290b7: lea    rbx,[rip+0xb6d9a6]        # 2e96a64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1334>
    0x23290be: mov    rdi,rbx
    0x23290c1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23290c6: lea    rdi,[rsp+0x40]
    0x23290cb: mov    rsi,rbx
    0x23290ce: mov    rdx,rax
    0x23290d1: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23290d6: lea    rdi,[rsp+0x40]
    0x23290db: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23290e0: lea    rdi,[rsp+0x40]
    0x23290e5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23290ea: lea    rdi,[rsp+0x18]
    0x23290ef: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23290f4: add    rsp,0x178
    0x23290fb: pop    rbx
    0x23290fc: pop    r12
    0x23290fe: pop    r13
    0x2329100: pop    r14
    0x2329102: pop    r15
    0x2329104: pop    rbp
    0x2329105: ret
    0x2329106: mov    rbx,rax
    0x2329109: lea    rdi,[rsp+0x40]
    0x232910e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2329113: jmp    23291a8
    0x2329118: jmp    23291a5
    0x232911d: mov    rbx,rax
    0x2329120: lea    rdi,[rsp+0x40]
    0x2329125: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x232912a: mov    rdi,rbx
    0x232912d: call   1f76d40 <_Unwind_Resume@plt>
    0x2329132: mov    rbx,rax
    0x2329135: lea    rdi,[rsp+0x160]
    0x232913d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2329142: jmp    232918f
    0x2329144: jmp    232918c
    0x2329146: jmp    232917d
    0x2329148: jmp    232917d
    0x232914a: mov    rbx,rax
    0x232914d: mov    rsi,QWORD PTR [rip+0x17e5ee4]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x2329154: add    rsi,0x8
    0x2329158: lea    rdi,[rsp+0x40]
    0x232915d: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x2329162: jmp    2329167
    0x2329164: mov    rbx,rax
    0x2329167: lea    rdi,[rsp+0xc0]
    0x232916f: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x2329174: jmp    2329199
    0x2329176: jmp    232917d
    0x2329178: mov    rbx,rax
    0x232917b: jmp    2329199
    0x232917d: mov    rbx,rax
    0x2329180: lea    rdi,[rsp+0x40]
    0x2329185: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x232918a: jmp    2329199
    0x232918c: mov    rbx,rax
    0x232918f: lea    rdi,[rsp+0x40]
    0x2329194: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2329199: lea    rdi,[rsp+0x30]
    0x232919e: call   1eeb120 <std::__1::shared_ptr<GameEffects::IModifierFactory>::~shared_ptr()@plt>
    0x23291a3: jmp    23291a8
    0x23291a5: mov    rbx,rax
    0x23291a8: lea    rdi,[rsp+0x18]
    0x23291ad: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23291b2: mov    rdi,rbx
    0x23291b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2328db0";
}
// XP2 pending 0x233d790
int c6::initialization::UnitValidation::Check_NoCityReferences(GameCore::City::Instance * pCity) {
    /* XP2 assembly
    0x233d790: push   rbp
    0x233d791: push   r15
    0x233d793: push   r14
    0x233d795: push   r13
    0x233d797: push   r12
    0x233d799: push   rbx
    0x233d79a: sub    rsp,0x38
    0x233d79e: mov    r15,rsi
    0x233d7a1: mov    r14,rdi
    0x233d7a4: call   1f9dd70 <GameEffects::Logging::GetLogPriority()@plt>
    0x233d7a9: xor    r12d,r12d
    0x233d7ac: cmp    eax,0x3
    0x233d7af: jl     233d896
    0x233d7b5: lea    rdi,[rip+0x18c3d1c]        # 3c014d8 <s_ObjectPool>
    0x233d7bc: call   1e874b0 <GameEffects::ObjectPool::GetObjects()@plt>
    0x233d7c1: mov    rbx,QWORD PTR [rax]
    0x233d7c4: mov    r13,QWORD PTR [rax+0x8]
    0x233d7c8: cmp    rbx,r13
    0x233d7cb: je     233d896
    0x233d7d1: sub    r13,rbx
    0x233d7d4: add    rbx,0x8
    0x233d7d8: xor    r12d,r12d
    0x233d7db: lea    rbp,[rsp+0x10]
    0x233d7e0: mov    rdi,rbp
    0x233d7e3: mov    rsi,rbx
    0x233d7e6: call   1f75bb0 <std::__1::weak_ptr<GameEffects::IModifierObject>::lock() const@plt>
    0x233d7eb: mov    rdi,QWORD PTR [rsp+0x10]
    0x233d7f0: test   rdi,rdi
    0x233d7f3: je     233d880
    0x233d7f9: call   1f69f20 <GameEffects::ICityInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::ICityInterface>()@plt>
    0x233d7fe: test   rax,rax
    0x233d801: je     233d880
    0x233d807: mov    rcx,QWORD PTR [rax]
    0x233d80a: mov    rdi,rax
    0x233d80d: call   QWORD PTR [rcx+0x8]
    0x233d810: cmp    rax,r15
    0x233d813: jne    233d880
    0x233d815: test   r12d,r12d
    0x233d818: jne    233d871
    0x233d81a: mov    QWORD PTR [rsp+0x8],r15
    0x233d81f: mov    r15,r14
    0x233d822: xorps  xmm0,xmm0
    0x233d825: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233d82a: mov    QWORD PTR [rsp+0x30],0x0
    0x233d833: lea    r14,[rip+0xb5923d]        # 2e96a77 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1347>
    0x233d83a: mov    rdi,r14
    0x233d83d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233d842: lea    r14,[rsp+0x20]
    0x233d847: mov    rdi,r14
    0x233d84a: lea    rsi,[rip+0xb59226]        # 2e96a77 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1347>
    0x233d851: mov    rdx,rax
    0x233d854: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233d859: mov    rdi,r14
    0x233d85c: call   1f47e40 <GameEffects::Logging::LogWarning(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d861: mov    rdi,r14
    0x233d864: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d869: mov    r14,r15
    0x233d86c: mov    r15,QWORD PTR [rsp+0x8]
    0x233d871: mov    rdi,r14
    0x233d874: mov    rsi,rbp
    0x233d877: call   1ed5020 <GameEffects::Validation::LogAllReferences(std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233d87c: add    r12d,0x1
    0x233d880: mov    rdi,rbp
    0x233d883: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233d888: add    rbx,0x18
    0x233d88c: add    r13,0xffffffffffffffe8
    0x233d890: jne    233d7e0
    0x233d896: mov    eax,r12d
    0x233d899: add    rsp,0x38
    0x233d89d: pop    rbx
    0x233d89e: pop    r12
    0x233d8a0: pop    r13
    0x233d8a2: pop    r14
    0x233d8a4: pop    r15
    0x233d8a6: pop    rbp
    0x233d8a7: ret
    0x233d8a8: mov    rbx,rax
    0x233d8ab: lea    rdi,[rsp+0x20]
    0x233d8b0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d8b5: jmp    233d8bc
    0x233d8b7: jmp    233d8b9
    0x233d8b9: mov    rbx,rax
    0x233d8bc: lea    rdi,[rsp+0x10]
    0x233d8c1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233d8c6: mov    rdi,rbx
    0x233d8c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233d790";
}
// XP2 pending 0x233db60
int c6::initialization::UnitValidation::Check_NoDistrictReferences(GameCore::District::Instance * pDistrict) {
    /* XP2 assembly
    0x233db60: push   rbp
    0x233db61: push   r15
    0x233db63: push   r14
    0x233db65: push   r13
    0x233db67: push   r12
    0x233db69: push   rbx
    0x233db6a: sub    rsp,0x38
    0x233db6e: mov    r15,rsi
    0x233db71: mov    r14,rdi
    0x233db74: call   1f9dd70 <GameEffects::Logging::GetLogPriority()@plt>
    0x233db79: xor    r12d,r12d
    0x233db7c: cmp    eax,0x3
    0x233db7f: jl     233dc66
    0x233db85: lea    rdi,[rip+0x18c394c]        # 3c014d8 <s_ObjectPool>
    0x233db8c: call   1e874b0 <GameEffects::ObjectPool::GetObjects()@plt>
    0x233db91: mov    rbx,QWORD PTR [rax]
    0x233db94: mov    r13,QWORD PTR [rax+0x8]
    0x233db98: cmp    rbx,r13
    0x233db9b: je     233dc66
    0x233dba1: sub    r13,rbx
    0x233dba4: add    rbx,0x8
    0x233dba8: xor    r12d,r12d
    0x233dbab: lea    rbp,[rsp+0x10]
    0x233dbb0: mov    rdi,rbp
    0x233dbb3: mov    rsi,rbx
    0x233dbb6: call   1f75bb0 <std::__1::weak_ptr<GameEffects::IModifierObject>::lock() const@plt>
    0x233dbbb: mov    rdi,QWORD PTR [rsp+0x10]
    0x233dbc0: test   rdi,rdi
    0x233dbc3: je     233dc50
    0x233dbc9: call   1ef2ca0 <GameEffects::IDistrictInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IDistrictInterface>()@plt>
    0x233dbce: test   rax,rax
    0x233dbd1: je     233dc50
    0x233dbd7: mov    rcx,QWORD PTR [rax]
    0x233dbda: mov    rdi,rax
    0x233dbdd: call   QWORD PTR [rcx+0x8]
    0x233dbe0: cmp    rax,r15
    0x233dbe3: jne    233dc50
    0x233dbe5: test   r12d,r12d
    0x233dbe8: jne    233dc41
    0x233dbea: mov    QWORD PTR [rsp+0x8],r15
    0x233dbef: mov    r15,r14
    0x233dbf2: xorps  xmm0,xmm0
    0x233dbf5: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233dbfa: mov    QWORD PTR [rsp+0x30],0x0
    0x233dc03: lea    r14,[rip+0xb58e9c]        # 2e96aa6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1376>
    0x233dc0a: mov    rdi,r14
    0x233dc0d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233dc12: lea    r14,[rsp+0x20]
    0x233dc17: mov    rdi,r14
    0x233dc1a: lea    rsi,[rip+0xb58e85]        # 2e96aa6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1376>
    0x233dc21: mov    rdx,rax
    0x233dc24: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233dc29: mov    rdi,r14
    0x233dc2c: call   1f47e40 <GameEffects::Logging::LogWarning(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233dc31: mov    rdi,r14
    0x233dc34: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233dc39: mov    r14,r15
    0x233dc3c: mov    r15,QWORD PTR [rsp+0x8]
    0x233dc41: mov    rdi,r14
    0x233dc44: mov    rsi,rbp
    0x233dc47: call   1ed5020 <GameEffects::Validation::LogAllReferences(std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233dc4c: add    r12d,0x1
    0x233dc50: mov    rdi,rbp
    0x233dc53: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233dc58: add    rbx,0x18
    0x233dc5c: add    r13,0xffffffffffffffe8
    0x233dc60: jne    233dbb0
    0x233dc66: mov    eax,r12d
    0x233dc69: add    rsp,0x38
    0x233dc6d: pop    rbx
    0x233dc6e: pop    r12
    0x233dc70: pop    r13
    0x233dc72: pop    r14
    0x233dc74: pop    r15
    0x233dc76: pop    rbp
    0x233dc77: ret
    0x233dc78: mov    rbx,rax
    0x233dc7b: lea    rdi,[rsp+0x20]
    0x233dc80: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233dc85: jmp    233dc8c
    0x233dc87: jmp    233dc89
    0x233dc89: mov    rbx,rax
    0x233dc8c: lea    rdi,[rsp+0x10]
    0x233dc91: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233dc96: mov    rdi,rbx
    0x233dc99: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233db60";
}
// XP2 pending 0x233dca0
int c6::initialization::UnitValidation::Check_NoPlayerReferences(GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x233dca0: push   rbp
    0x233dca1: push   r15
    0x233dca3: push   r14
    0x233dca5: push   r13
    0x233dca7: push   r12
    0x233dca9: push   rbx
    0x233dcaa: sub    rsp,0x38
    0x233dcae: mov    r15,rsi
    0x233dcb1: mov    r14,rdi
    0x233dcb4: call   1f9dd70 <GameEffects::Logging::GetLogPriority()@plt>
    0x233dcb9: xor    r12d,r12d
    0x233dcbc: cmp    eax,0x3
    0x233dcbf: jl     233dda6
    0x233dcc5: lea    rdi,[rip+0x18c380c]        # 3c014d8 <s_ObjectPool>
    0x233dccc: call   1e874b0 <GameEffects::ObjectPool::GetObjects()@plt>
    0x233dcd1: mov    rbx,QWORD PTR [rax]
    0x233dcd4: mov    r13,QWORD PTR [rax+0x8]
    0x233dcd8: cmp    rbx,r13
    0x233dcdb: je     233dda6
    0x233dce1: sub    r13,rbx
    0x233dce4: add    rbx,0x8
    0x233dce8: xor    r12d,r12d
    0x233dceb: lea    rbp,[rsp+0x10]
    0x233dcf0: mov    rdi,rbp
    0x233dcf3: mov    rsi,rbx
    0x233dcf6: call   1f75bb0 <std::__1::weak_ptr<GameEffects::IModifierObject>::lock() const@plt>
    0x233dcfb: mov    rdi,QWORD PTR [rsp+0x10]
    0x233dd00: test   rdi,rdi
    0x233dd03: je     233dd90
    0x233dd09: call   1ecbae0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x233dd0e: test   rax,rax
    0x233dd11: je     233dd90
    0x233dd17: mov    rcx,QWORD PTR [rax]
    0x233dd1a: mov    rdi,rax
    0x233dd1d: call   QWORD PTR [rcx+0x8]
    0x233dd20: cmp    rax,r15
    0x233dd23: jne    233dd90
    0x233dd25: test   r12d,r12d
    0x233dd28: jne    233dd81
    0x233dd2a: mov    QWORD PTR [rsp+0x8],r15
    0x233dd2f: mov    r15,r14
    0x233dd32: xorps  xmm0,xmm0
    0x233dd35: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233dd3a: mov    QWORD PTR [rsp+0x30],0x0
    0x233dd43: lea    r14,[rip+0xb58d8f]        # 2e96ad9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x13a9>
    0x233dd4a: mov    rdi,r14
    0x233dd4d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233dd52: lea    r14,[rsp+0x20]
    0x233dd57: mov    rdi,r14
    0x233dd5a: lea    rsi,[rip+0xb58d78]        # 2e96ad9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x13a9>
    0x233dd61: mov    rdx,rax
    0x233dd64: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233dd69: mov    rdi,r14
    0x233dd6c: call   1f47e40 <GameEffects::Logging::LogWarning(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233dd71: mov    rdi,r14
    0x233dd74: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233dd79: mov    r14,r15
    0x233dd7c: mov    r15,QWORD PTR [rsp+0x8]
    0x233dd81: mov    rdi,r14
    0x233dd84: mov    rsi,rbp
    0x233dd87: call   1ed5020 <GameEffects::Validation::LogAllReferences(std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233dd8c: add    r12d,0x1
    0x233dd90: mov    rdi,rbp
    0x233dd93: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233dd98: add    rbx,0x18
    0x233dd9c: add    r13,0xffffffffffffffe8
    0x233dda0: jne    233dcf0
    0x233dda6: mov    eax,r12d
    0x233dda9: add    rsp,0x38
    0x233ddad: pop    rbx
    0x233ddae: pop    r12
    0x233ddb0: pop    r13
    0x233ddb2: pop    r14
    0x233ddb4: pop    r15
    0x233ddb6: pop    rbp
    0x233ddb7: ret
    0x233ddb8: mov    rbx,rax
    0x233ddbb: lea    rdi,[rsp+0x20]
    0x233ddc0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ddc5: jmp    233ddcc
    0x233ddc7: jmp    233ddc9
    0x233ddc9: mov    rbx,rax
    0x233ddcc: lea    rdi,[rsp+0x10]
    0x233ddd1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233ddd6: mov    rdi,rbx
    0x233ddd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233dca0";
}
// XP2 pending 0x233d8d0
void c6::initialization::UnitValidation::LogAllReferences(const GameEffects::ModifierObjectReference & o) {
    /* XP2 assembly
    0x233d8d0: push   r15
    0x233d8d2: push   r14
    0x233d8d4: push   r12
    0x233d8d6: push   rbx
    0x233d8d7: sub    rsp,0x68
    0x233d8db: mov    r14,rsi
    0x233d8de: mov    r15,rdi
    0x233d8e1: mov    rsi,QWORD PTR [r14]
    0x233d8e4: mov    rax,QWORD PTR [rsi]
    0x233d8e7: lea    rbx,[rsp+0x38]
    0x233d8ec: mov    rdi,rbx
    0x233d8ef: call   QWORD PTR [rax+0x48]
    0x233d8f2: mov    rdi,rbx
    0x233d8f5: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d8fa: lea    rdi,[rsp+0x38]
    0x233d8ff: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d904: mov    rdi,QWORD PTR [r15]
    0x233d907: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x233d90c: lea    rdi,[rsp+0x38]
    0x233d911: mov    rsi,rax
    0x233d914: mov    rdx,r14
    0x233d917: call   1f402d0 <GameEffects::ModifierSystem::GetModifiersReferencing(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233d91c: mov    rax,QWORD PTR [rsp+0x40]
    0x233d921: cmp    rax,QWORD PTR [rsp+0x38]
    0x233d926: je     233d99d
    0x233d928: xorps  xmm0,xmm0
    0x233d92b: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233d930: mov    QWORD PTR [rsp+0x30],0x0
    0x233d939: lea    rbx,[rip+0xb591f9]        # 2e96b39 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1409>
    0x233d940: mov    rdi,rbx
    0x233d943: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233d948: lea    rdi,[rsp+0x20]
    0x233d94d: mov    rsi,rbx
    0x233d950: mov    rdx,rax
    0x233d953: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233d958: lea    rdi,[rsp+0x20]
    0x233d95d: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d962: lea    rdi,[rsp+0x20]
    0x233d967: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233d96c: mov    rbx,QWORD PTR [rsp+0x38]
    0x233d971: mov    r12,QWORD PTR [rsp+0x40]
    0x233d976: cmp    rbx,r12
    0x233d979: je     233d99d
    0x233d97b: nop    DWORD PTR [rax+rax*1+0x0]
    0x233d980: mov    rdi,QWORD PTR [rbx]
    0x233d983: mov    rax,QWORD PTR [rdi]
    0x233d986: call   QWORD PTR [rax+0x80]
    0x233d98c: mov    rdi,rax
    0x233d98f: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d994: add    rbx,0x10
    0x233d998: cmp    r12,rbx
    0x233d99b: jne    233d980
    0x233d99d: mov    rdi,QWORD PTR [r15]
    0x233d9a0: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x233d9a5: mov    r12,rax
    0x233d9a8: lea    rdi,[rsp+0x20]
    0x233d9ad: mov    rsi,r12
    0x233d9b0: mov    rdx,r14
    0x233d9b3: call   1f22a70 <GameEffects::RequirementSystem::GetRequirementSetsReferencing(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233d9b8: mov    rax,QWORD PTR [rsp+0x28]
    0x233d9bd: cmp    rax,QWORD PTR [rsp+0x20]
    0x233d9c2: je     233da2d
    0x233d9c4: xorps  xmm0,xmm0
    0x233d9c7: movaps XMMWORD PTR [rsp],xmm0
    0x233d9cb: mov    QWORD PTR [rsp+0x10],0x0
    0x233d9d4: lea    r15,[rip+0xb59195]        # 2e96b70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1440>
    0x233d9db: mov    rdi,r15
    0x233d9de: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233d9e3: mov    rdi,rsp
    0x233d9e6: mov    rsi,r15
    0x233d9e9: mov    rdx,rax
    0x233d9ec: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233d9f1: mov    rdi,rsp
    0x233d9f4: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233d9f9: mov    rdi,rsp
    0x233d9fc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233da01: mov    rbx,QWORD PTR [rsp+0x20]
    0x233da06: mov    r15,QWORD PTR [rsp+0x28]
    0x233da0b: cmp    rbx,r15
    0x233da0e: je     233da2d
    0x233da10: mov    rdi,QWORD PTR [rbx]
    0x233da13: mov    rax,QWORD PTR [rdi]
    0x233da16: call   QWORD PTR [rax+0x98]
    0x233da1c: mov    rdi,rax
    0x233da1f: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233da24: add    rbx,0x10
    0x233da28: cmp    r15,rbx
    0x233da2b: jne    233da10
    0x233da2d: mov    rdi,rsp
    0x233da30: mov    rsi,r12
    0x233da33: mov    rdx,r14
    0x233da36: call   1e45a20 <GameEffects::RequirementSystem::GetRequirementsReferencing(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233da3b: mov    rax,QWORD PTR [rsp+0x8]
    0x233da40: cmp    rax,QWORD PTR [rsp]
    0x233da44: je     233dabd
    0x233da46: xorps  xmm0,xmm0
    0x233da49: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x233da4e: mov    QWORD PTR [rsp+0x60],0x0
    0x233da57: lea    rbx,[rip+0xb59112]        # 2e96b70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1440>
    0x233da5e: mov    rdi,rbx
    0x233da61: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233da66: lea    rdi,[rsp+0x50]
    0x233da6b: mov    rsi,rbx
    0x233da6e: mov    rdx,rax
    0x233da71: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233da76: lea    rdi,[rsp+0x50]
    0x233da7b: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233da80: lea    rdi,[rsp+0x50]
    0x233da85: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233da8a: mov    rbx,QWORD PTR [rsp]
    0x233da8e: mov    r14,QWORD PTR [rsp+0x8]
    0x233da93: cmp    rbx,r14
    0x233da96: je     233dabd
    0x233da98: nop    DWORD PTR [rax+rax*1+0x0]
    0x233daa0: mov    rdi,QWORD PTR [rbx]
    0x233daa3: mov    rax,QWORD PTR [rdi]
    0x233daa6: call   QWORD PTR [rax+0xa0]
    0x233daac: mov    rdi,rax
    0x233daaf: call   1e34f40 <GameEffects::Logging::LogMessage(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233dab4: add    rbx,0x10
    0x233dab8: cmp    r14,rbx
    0x233dabb: jne    233daa0
    0x233dabd: mov    rdi,rsp
    0x233dac0: call   1f8ebb0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x233dac5: lea    rdi,[rsp+0x20]
    0x233daca: call   1f3d420 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementSet>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > >::~__vector_base()@plt>
    0x233dacf: lea    rdi,[rsp+0x38]
    0x233dad4: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x233dad9: add    rsp,0x68
    0x233dadd: pop    rbx
    0x233dade: pop    r12
    0x233dae0: pop    r14
    0x233dae2: pop    r15
    0x233dae4: ret
    0x233dae5: mov    rbx,rax
    0x233dae8: lea    rdi,[rsp+0x50]
    0x233daed: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233daf2: jmp    233db32
    0x233daf4: jmp    233db2f
    0x233daf6: mov    rbx,rax
    0x233daf9: mov    rdi,rsp
    0x233dafc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233db01: jmp    233db3f
    0x233db03: jmp    233db3c
    0x233db05: mov    rbx,rax
    0x233db08: lea    rdi,[rsp+0x20]
    0x233db0d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233db12: jmp    233db4e
    0x233db14: jmp    233db4b
    0x233db16: jmp    233db3c
    0x233db18: jmp    233db4b
    0x233db1a: mov    rbx,rax
    0x233db1d: lea    rdi,[rsp+0x38]
    0x233db22: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233db27: mov    rdi,rbx
    0x233db2a: call   1f76d40 <_Unwind_Resume@plt>
    0x233db2f: mov    rbx,rax
    0x233db32: mov    rdi,rsp
    0x233db35: call   1f8ebb0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirement>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > >::~__vector_base()@plt>
    0x233db3a: jmp    233db3f
    0x233db3c: mov    rbx,rax
    0x233db3f: lea    rdi,[rsp+0x20]
    0x233db44: call   1f3d420 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementSet>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > >::~__vector_base()@plt>
    0x233db49: jmp    233db4e
    0x233db4b: mov    rbx,rax
    0x233db4e: lea    rdi,[rsp+0x38]
    0x233db53: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x233db58: mov    rdi,rbx
    0x233db5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233d8d0";
}
#endif // XP2 scaffold
