
#if 0 // XP2 scaffold
// GameCore::City::Advisor
// XP2 pending 0x284a770
std::__1::string GameCore::City::Advisor::GetAmenityAdvice(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x284a770: push   r15
    0x284a772: push   r14
    0x284a774: push   rbx
    0x284a775: sub    rsp,0x130
    0x284a77c: mov    r15,rsi
    0x284a77f: mov    r14,rdi
    0x284a782: lea    rsi,[rip+0x6d55c1]        # 2f1fd4a <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x6a>
    0x284a789: lea    rbx,[rsp+0xb0]
    0x284a791: mov    rdi,rbx
    0x284a794: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284a799: mov    rdi,rbx
    0x284a79c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284a7a1: mov    rbx,rax
    0x284a7a4: xorps  xmm0,xmm0
    0x284a7a7: movups XMMWORD PTR [r14],xmm0
    0x284a7ab: mov    QWORD PTR [r14+0x10],0x0
    0x284a7b3: mov    rdi,rbx
    0x284a7b6: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284a7bb: mov    rdi,r14
    0x284a7be: mov    rsi,rbx
    0x284a7c1: mov    rdx,rax
    0x284a7c4: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284a7c9: lea    rdi,[rsp+0xb0]
    0x284a7d1: call   1e2f960 <Localization::String::~String()@plt>
    0x284a7d6: xorps  xmm0,xmm0
    0x284a7d9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284a7de: mov    QWORD PTR [rsp+0x20],0x0
    0x284a7e7: lea    rdi,[rsp+0xb0]
    0x284a7ef: call   1eeb740 <Localization::String::String()@plt>
    0x284a7f4: lea    rdi,[rsp+0x30]
    0x284a7f9: xor    edx,edx
    0x284a7fb: mov    ecx,0x1
    0x284a800: mov    rsi,r15
    0x284a803: call   1e53660 <GameCore::City::Advisor::GetHelpfulBuildings(GameCore::City::Instance const*, bool, bool)@plt>
    0x284a808: test   BYTE PTR [rsp+0x10],0x1
    0x284a80d: jne    284a82a
    0x284a80f: lea    rdi,[rsp+0x11]
    0x284a814: mov    BYTE PTR [rsp+0xf],0x0
    0x284a819: lea    rsi,[rsp+0xf]
    0x284a81e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284a823: mov    BYTE PTR [rsp+0x10],0x0
    0x284a828: jmp    284a847
    0x284a82a: mov    rdi,QWORD PTR [rsp+0x20]
    0x284a82f: mov    BYTE PTR [rsp+0xf],0x0
    0x284a834: lea    rsi,[rsp+0xf]
    0x284a839: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284a83e: mov    QWORD PTR [rsp+0x18],0x0
    0x284a847: lea    rdi,[rsp+0x10]
    0x284a84c: xor    esi,esi
    0x284a84e: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284a853: mov    rax,QWORD PTR [rsp+0x40]
    0x284a858: mov    QWORD PTR [rsp+0x20],rax
    0x284a85d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284a862: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284a867: xorps  xmm0,xmm0
    0x284a86a: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284a86f: mov    QWORD PTR [rsp+0x40],0x0
    0x284a878: lea    rdi,[rsp+0x30]
    0x284a87d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284a882: mov    al,BYTE PTR [rsp+0x10]
    0x284a886: test   al,0x1
    0x284a888: je     284a896
    0x284a88a: mov    rax,QWORD PTR [rsp+0x18]
    0x284a88f: test   rax,rax
    0x284a892: jne    284a8a0
    0x284a894: jmp    284a902
    0x284a896: shr    al,1
    0x284a898: movzx  eax,al
    0x284a89b: test   rax,rax
    0x284a89e: je     284a902
    0x284a8a0: lea    rsi,[rip+0x6d54c7]        # 2f1fd6e <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x8e>
    0x284a8a7: lea    rdi,[rsp+0x30]
    0x284a8ac: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284a8b1: lea    rdi,[rsp+0xb0]
    0x284a8b9: lea    rsi,[rsp+0x30]
    0x284a8be: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284a8c3: lea    rdi,[rsp+0x30]
    0x284a8c8: call   1e2f960 <Localization::String::~String()@plt>
    0x284a8cd: test   BYTE PTR [rsp+0x10],0x1
    0x284a8d2: lea    rsi,[rsp+0x11]
    0x284a8d7: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284a8dd: lea    rdi,[rsp+0xb0]
    0x284a8e5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284a8ea: lea    rdi,[rsp+0xb0]
    0x284a8f2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284a8f7: mov    rdi,r14
    0x284a8fa: mov    rsi,rax
    0x284a8fd: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284a902: lea    rdi,[rsp+0x30]
    0x284a907: xor    edx,edx
    0x284a909: mov    ecx,0x1
    0x284a90e: mov    rsi,r15
    0x284a911: call   1e56230 <GameCore::City::Advisor::GetHelpfulDistricts(GameCore::City::Instance const*, bool, bool)@plt>
    0x284a916: test   BYTE PTR [rsp+0x10],0x1
    0x284a91b: jne    284a938
    0x284a91d: lea    rdi,[rsp+0x11]
    0x284a922: mov    BYTE PTR [rsp+0xf],0x0
    0x284a927: lea    rsi,[rsp+0xf]
    0x284a92c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284a931: mov    BYTE PTR [rsp+0x10],0x0
    0x284a936: jmp    284a955
    0x284a938: mov    rdi,QWORD PTR [rsp+0x20]
    0x284a93d: mov    BYTE PTR [rsp+0xf],0x0
    0x284a942: lea    rsi,[rsp+0xf]
    0x284a947: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284a94c: mov    QWORD PTR [rsp+0x18],0x0
    0x284a955: lea    rdi,[rsp+0x10]
    0x284a95a: xor    esi,esi
    0x284a95c: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284a961: mov    rax,QWORD PTR [rsp+0x40]
    0x284a966: mov    QWORD PTR [rsp+0x20],rax
    0x284a96b: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284a970: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284a975: xorps  xmm0,xmm0
    0x284a978: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284a97d: mov    QWORD PTR [rsp+0x40],0x0
    0x284a986: lea    rdi,[rsp+0x30]
    0x284a98b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284a990: mov    al,BYTE PTR [rsp+0x10]
    0x284a994: test   al,0x1
    0x284a996: je     284a9a4
    0x284a998: mov    rax,QWORD PTR [rsp+0x18]
    0x284a99d: test   rax,rax
    0x284a9a0: jne    284a9ae
    0x284a9a2: jmp    284aa10
    0x284a9a4: shr    al,1
    0x284a9a6: movzx  eax,al
    0x284a9a9: test   rax,rax
    0x284a9ac: je     284aa10
    0x284a9ae: lea    rsi,[rip+0x6d53d9]        # 2f1fd8e <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0xae>
    0x284a9b5: lea    rdi,[rsp+0x30]
    0x284a9ba: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284a9bf: lea    rdi,[rsp+0xb0]
    0x284a9c7: lea    rsi,[rsp+0x30]
    0x284a9cc: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284a9d1: lea    rdi,[rsp+0x30]
    0x284a9d6: call   1e2f960 <Localization::String::~String()@plt>
    0x284a9db: test   BYTE PTR [rsp+0x10],0x1
    0x284a9e0: lea    rsi,[rsp+0x11]
    0x284a9e5: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284a9eb: lea    rdi,[rsp+0xb0]
    0x284a9f3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284a9f8: lea    rdi,[rsp+0xb0]
    0x284aa00: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284aa05: mov    rdi,r14
    0x284aa08: mov    rsi,rax
    0x284aa0b: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284aa10: lea    rsi,[rip+0x6d5392]        # 2f1fda9 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0xc9>
    0x284aa17: lea    rdi,[rsp+0x30]
    0x284aa1c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284aa21: lea    rdi,[rsp+0xb0]
    0x284aa29: lea    rsi,[rsp+0x30]
    0x284aa2e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284aa33: lea    rdi,[rsp+0x30]
    0x284aa38: call   1e2f960 <Localization::String::~String()@plt>
    0x284aa3d: lea    rdi,[rsp+0xb0]
    0x284aa45: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284aa4a: mov    rdi,r14
    0x284aa4d: mov    rsi,rax
    0x284aa50: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284aa55: lea    rdi,[rsp+0x30]
    0x284aa5a: xor    edx,edx
    0x284aa5c: xor    ecx,ecx
    0x284aa5e: call   1e50130 <GameCore::City::Advisor::GetHelpfulTechs(GameCore::City::Instance const*, bool, bool)@plt>
    0x284aa63: test   BYTE PTR [rsp+0x10],0x1
    0x284aa68: jne    284aa85
    0x284aa6a: lea    rdi,[rsp+0x11]
    0x284aa6f: mov    BYTE PTR [rsp+0xf],0x0
    0x284aa74: lea    rsi,[rsp+0xf]
    0x284aa79: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284aa7e: mov    BYTE PTR [rsp+0x10],0x0
    0x284aa83: jmp    284aaa2
    0x284aa85: mov    rdi,QWORD PTR [rsp+0x20]
    0x284aa8a: mov    BYTE PTR [rsp+0xf],0x0
    0x284aa8f: lea    rsi,[rsp+0xf]
    0x284aa94: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284aa99: mov    QWORD PTR [rsp+0x18],0x0
    0x284aaa2: lea    rdi,[rsp+0x10]
    0x284aaa7: xor    esi,esi
    0x284aaa9: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284aaae: mov    rax,QWORD PTR [rsp+0x40]
    0x284aab3: mov    QWORD PTR [rsp+0x20],rax
    0x284aab8: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284aabd: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284aac2: xorps  xmm0,xmm0
    0x284aac5: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284aaca: mov    QWORD PTR [rsp+0x40],0x0
    0x284aad3: lea    rdi,[rsp+0x30]
    0x284aad8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284aadd: mov    al,BYTE PTR [rsp+0x10]
    0x284aae1: test   al,0x1
    0x284aae3: je     284aaf1
    0x284aae5: mov    rax,QWORD PTR [rsp+0x18]
    0x284aaea: test   rax,rax
    0x284aaed: jne    284aafb
    0x284aaef: jmp    284ab5d
    0x284aaf1: shr    al,1
    0x284aaf3: movzx  eax,al
    0x284aaf6: test   rax,rax
    0x284aaf9: je     284ab5d
    0x284aafb: lea    rsi,[rip+0x6d52ce]        # 2f1fdd0 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0xf0>
    0x284ab02: lea    rdi,[rsp+0x30]
    0x284ab07: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284ab0c: lea    rdi,[rsp+0xb0]
    0x284ab14: lea    rsi,[rsp+0x30]
    0x284ab19: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284ab1e: lea    rdi,[rsp+0x30]
    0x284ab23: call   1e2f960 <Localization::String::~String()@plt>
    0x284ab28: test   BYTE PTR [rsp+0x10],0x1
    0x284ab2d: lea    rsi,[rsp+0x11]
    0x284ab32: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284ab38: lea    rdi,[rsp+0xb0]
    0x284ab40: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284ab45: lea    rdi,[rsp+0xb0]
    0x284ab4d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284ab52: mov    rdi,r14
    0x284ab55: mov    rsi,rax
    0x284ab58: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284ab5d: lea    rdi,[rsp+0x30]
    0x284ab62: xor    edx,edx
    0x284ab64: xor    ecx,ecx
    0x284ab66: call   1f7c8b0 <GameCore::City::Advisor::GetHelpfulCivics(GameCore::City::Instance const*, bool, bool)@plt>
    0x284ab6b: test   BYTE PTR [rsp+0x10],0x1
    0x284ab70: jne    284ab8d
    0x284ab72: lea    rdi,[rsp+0x11]
    0x284ab77: mov    BYTE PTR [rsp+0xf],0x0
    0x284ab7c: lea    rsi,[rsp+0xf]
    0x284ab81: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284ab86: mov    BYTE PTR [rsp+0x10],0x0
    0x284ab8b: jmp    284abaa
    0x284ab8d: mov    rdi,QWORD PTR [rsp+0x20]
    0x284ab92: mov    BYTE PTR [rsp+0xf],0x0
    0x284ab97: lea    rsi,[rsp+0xf]
    0x284ab9c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284aba1: mov    QWORD PTR [rsp+0x18],0x0
    0x284abaa: lea    rdi,[rsp+0x10]
    0x284abaf: xor    esi,esi
    0x284abb1: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284abb6: mov    rax,QWORD PTR [rsp+0x40]
    0x284abbb: mov    QWORD PTR [rsp+0x20],rax
    0x284abc0: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284abc5: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284abca: xorps  xmm0,xmm0
    0x284abcd: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284abd2: mov    QWORD PTR [rsp+0x40],0x0
    0x284abdb: lea    rdi,[rsp+0x30]
    0x284abe0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284abe5: mov    al,BYTE PTR [rsp+0x10]
    0x284abe9: test   al,0x1
    0x284abeb: je     284abf9
    0x284abed: mov    rax,QWORD PTR [rsp+0x18]
    0x284abf2: test   rax,rax
    0x284abf5: jne    284ac03
    0x284abf7: jmp    284ac65
    0x284abf9: shr    al,1
    0x284abfb: movzx  eax,al
    0x284abfe: test   rax,rax
    0x284ac01: je     284ac65
    0x284ac03: lea    rsi,[rip+0x6d51e5]        # 2f1fdef <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x10f>
    0x284ac0a: lea    rdi,[rsp+0x30]
    0x284ac0f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284ac14: lea    rdi,[rsp+0xb0]
    0x284ac1c: lea    rsi,[rsp+0x30]
    0x284ac21: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284ac26: lea    rdi,[rsp+0x30]
    0x284ac2b: call   1e2f960 <Localization::String::~String()@plt>
    0x284ac30: test   BYTE PTR [rsp+0x10],0x1
    0x284ac35: lea    rsi,[rsp+0x11]
    0x284ac3a: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284ac40: lea    rdi,[rsp+0xb0]
    0x284ac48: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284ac4d: lea    rdi,[rsp+0xb0]
    0x284ac55: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284ac5a: mov    rdi,r14
    0x284ac5d: mov    rsi,rax
    0x284ac60: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284ac65: lea    rdi,[rsp+0xb0]
    0x284ac6d: call   1e2f960 <Localization::String::~String()@plt>
    0x284ac72: lea    rdi,[rsp+0x10]
    0x284ac77: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284ac7c: mov    rax,r14
    0x284ac7f: add    rsp,0x130
    0x284ac86: pop    rbx
    0x284ac87: pop    r14
    0x284ac89: pop    r15
    0x284ac8b: ret
    0x284ac8c: jmp    284acb0
    0x284ac8e: jmp    284acf2
    0x284ac90: jmp    284acb0
    0x284ac92: jmp    284acf2
    0x284ac94: jmp    284acb0
    0x284ac96: jmp    284acf2
    0x284ac98: jmp    284acb0
    0x284ac9a: jmp    284acf2
    0x284ac9c: mov    rdi,rax
    0x284ac9f: call   1fcd1f0 <__clang_call_terminate>
    0x284aca4: jmp    284acf2
    0x284aca6: mov    rdi,rax
    0x284aca9: call   1fcd1f0 <__clang_call_terminate>
    0x284acae: jmp    284acf2
    0x284acb0: mov    rbx,rax
    0x284acb3: lea    rdi,[rsp+0x30]
    0x284acb8: call   1e2f960 <Localization::String::~String()@plt>
    0x284acbd: jmp    284acf5
    0x284acbf: jmp    284acf2
    0x284acc1: mov    rdi,rax
    0x284acc4: call   1fcd1f0 <__clang_call_terminate>
    0x284acc9: jmp    284acf2
    0x284accb: mov    rdi,rax
    0x284acce: call   1fcd1f0 <__clang_call_terminate>
    0x284acd3: jmp    284acf2
    0x284acd5: mov    rbx,rax
    0x284acd8: jmp    284ad02
    0x284acda: mov    rbx,rax
    0x284acdd: lea    rdi,[rsp+0xb0]
    0x284ace5: call   1e2f960 <Localization::String::~String()@plt>
    0x284acea: mov    rdi,rbx
    0x284aced: call   1f76d40 <_Unwind_Resume@plt>
    0x284acf2: mov    rbx,rax
    0x284acf5: lea    rdi,[rsp+0xb0]
    0x284acfd: call   1e2f960 <Localization::String::~String()@plt>
    0x284ad02: lea    rdi,[rsp+0x10]
    0x284ad07: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284ad0c: mov    rdi,r14
    0x284ad0f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284ad14: mov    rdi,rbx
    0x284ad17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284a770";
}
// XP2 pending 0x284b190
std::__1::string GameCore::City::Advisor::GetHousingAdvice(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x284b190: push   r15
    0x284b192: push   r14
    0x284b194: push   rbx
    0x284b195: sub    rsp,0x130
    0x284b19c: mov    r15,rsi
    0x284b19f: mov    r14,rdi
    0x284b1a2: lea    rsi,[rip+0x6d4c68]        # 2f1fe11 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x131>
    0x284b1a9: lea    rbx,[rsp+0xb0]
    0x284b1b1: mov    rdi,rbx
    0x284b1b4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b1b9: mov    rdi,rbx
    0x284b1bc: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b1c1: mov    rbx,rax
    0x284b1c4: xorps  xmm0,xmm0
    0x284b1c7: movups XMMWORD PTR [r14],xmm0
    0x284b1cb: mov    QWORD PTR [r14+0x10],0x0
    0x284b1d3: mov    rdi,rbx
    0x284b1d6: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284b1db: mov    rdi,r14
    0x284b1de: mov    rsi,rbx
    0x284b1e1: mov    rdx,rax
    0x284b1e4: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284b1e9: lea    rdi,[rsp+0xb0]
    0x284b1f1: call   1e2f960 <Localization::String::~String()@plt>
    0x284b1f6: xorps  xmm0,xmm0
    0x284b1f9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284b1fe: mov    QWORD PTR [rsp+0x20],0x0
    0x284b207: lea    rdi,[rsp+0xb0]
    0x284b20f: call   1eeb740 <Localization::String::String()@plt>
    0x284b214: lea    rdi,[rsp+0x30]
    0x284b219: mov    edx,0x1
    0x284b21e: xor    ecx,ecx
    0x284b220: mov    rsi,r15
    0x284b223: call   1e53660 <GameCore::City::Advisor::GetHelpfulBuildings(GameCore::City::Instance const*, bool, bool)@plt>
    0x284b228: test   BYTE PTR [rsp+0x10],0x1
    0x284b22d: jne    284b24a
    0x284b22f: lea    rdi,[rsp+0x11]
    0x284b234: mov    BYTE PTR [rsp+0xf],0x0
    0x284b239: lea    rsi,[rsp+0xf]
    0x284b23e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b243: mov    BYTE PTR [rsp+0x10],0x0
    0x284b248: jmp    284b267
    0x284b24a: mov    rdi,QWORD PTR [rsp+0x20]
    0x284b24f: mov    BYTE PTR [rsp+0xf],0x0
    0x284b254: lea    rsi,[rsp+0xf]
    0x284b259: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b25e: mov    QWORD PTR [rsp+0x18],0x0
    0x284b267: lea    rdi,[rsp+0x10]
    0x284b26c: xor    esi,esi
    0x284b26e: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284b273: mov    rax,QWORD PTR [rsp+0x40]
    0x284b278: mov    QWORD PTR [rsp+0x20],rax
    0x284b27d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284b282: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284b287: xorps  xmm0,xmm0
    0x284b28a: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284b28f: mov    QWORD PTR [rsp+0x40],0x0
    0x284b298: lea    rdi,[rsp+0x30]
    0x284b29d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b2a2: mov    al,BYTE PTR [rsp+0x10]
    0x284b2a6: test   al,0x1
    0x284b2a8: je     284b2b6
    0x284b2aa: mov    rax,QWORD PTR [rsp+0x18]
    0x284b2af: test   rax,rax
    0x284b2b2: jne    284b2c0
    0x284b2b4: jmp    284b322
    0x284b2b6: shr    al,1
    0x284b2b8: movzx  eax,al
    0x284b2bb: test   rax,rax
    0x284b2be: je     284b322
    0x284b2c0: lea    rsi,[rip+0x6d4aa7]        # 2f1fd6e <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x8e>
    0x284b2c7: lea    rdi,[rsp+0x30]
    0x284b2cc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b2d1: lea    rdi,[rsp+0xb0]
    0x284b2d9: lea    rsi,[rsp+0x30]
    0x284b2de: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284b2e3: lea    rdi,[rsp+0x30]
    0x284b2e8: call   1e2f960 <Localization::String::~String()@plt>
    0x284b2ed: test   BYTE PTR [rsp+0x10],0x1
    0x284b2f2: lea    rsi,[rsp+0x11]
    0x284b2f7: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284b2fd: lea    rdi,[rsp+0xb0]
    0x284b305: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284b30a: lea    rdi,[rsp+0xb0]
    0x284b312: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b317: mov    rdi,r14
    0x284b31a: mov    rsi,rax
    0x284b31d: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b322: lea    rdi,[rsp+0x30]
    0x284b327: mov    edx,0x1
    0x284b32c: xor    ecx,ecx
    0x284b32e: mov    rsi,r15
    0x284b331: call   1e56230 <GameCore::City::Advisor::GetHelpfulDistricts(GameCore::City::Instance const*, bool, bool)@plt>
    0x284b336: test   BYTE PTR [rsp+0x10],0x1
    0x284b33b: jne    284b358
    0x284b33d: lea    rdi,[rsp+0x11]
    0x284b342: mov    BYTE PTR [rsp+0xf],0x0
    0x284b347: lea    rsi,[rsp+0xf]
    0x284b34c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b351: mov    BYTE PTR [rsp+0x10],0x0
    0x284b356: jmp    284b375
    0x284b358: mov    rdi,QWORD PTR [rsp+0x20]
    0x284b35d: mov    BYTE PTR [rsp+0xf],0x0
    0x284b362: lea    rsi,[rsp+0xf]
    0x284b367: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b36c: mov    QWORD PTR [rsp+0x18],0x0
    0x284b375: lea    rdi,[rsp+0x10]
    0x284b37a: xor    esi,esi
    0x284b37c: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284b381: mov    rax,QWORD PTR [rsp+0x40]
    0x284b386: mov    QWORD PTR [rsp+0x20],rax
    0x284b38b: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284b390: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284b395: xorps  xmm0,xmm0
    0x284b398: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284b39d: mov    QWORD PTR [rsp+0x40],0x0
    0x284b3a6: lea    rdi,[rsp+0x30]
    0x284b3ab: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b3b0: mov    al,BYTE PTR [rsp+0x10]
    0x284b3b4: test   al,0x1
    0x284b3b6: je     284b3c4
    0x284b3b8: mov    rax,QWORD PTR [rsp+0x18]
    0x284b3bd: test   rax,rax
    0x284b3c0: jne    284b3ce
    0x284b3c2: jmp    284b430
    0x284b3c4: shr    al,1
    0x284b3c6: movzx  eax,al
    0x284b3c9: test   rax,rax
    0x284b3cc: je     284b430
    0x284b3ce: lea    rsi,[rip+0x6d49b9]        # 2f1fd8e <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0xae>
    0x284b3d5: lea    rdi,[rsp+0x30]
    0x284b3da: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b3df: lea    rdi,[rsp+0xb0]
    0x284b3e7: lea    rsi,[rsp+0x30]
    0x284b3ec: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284b3f1: lea    rdi,[rsp+0x30]
    0x284b3f6: call   1e2f960 <Localization::String::~String()@plt>
    0x284b3fb: test   BYTE PTR [rsp+0x10],0x1
    0x284b400: lea    rsi,[rsp+0x11]
    0x284b405: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284b40b: lea    rdi,[rsp+0xb0]
    0x284b413: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284b418: lea    rdi,[rsp+0xb0]
    0x284b420: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b425: mov    rdi,r14
    0x284b428: mov    rsi,rax
    0x284b42b: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b430: lea    rdi,[rsp+0x30]
    0x284b435: mov    rsi,r15
    0x284b438: call   1f949f0 <GameCore::City::Advisor::GetHelpfulImprovements(GameCore::City::Instance const*)@plt>
    0x284b43d: test   BYTE PTR [rsp+0x10],0x1
    0x284b442: jne    284b45f
    0x284b444: lea    rdi,[rsp+0x11]
    0x284b449: mov    BYTE PTR [rsp+0xf],0x0
    0x284b44e: lea    rsi,[rsp+0xf]
    0x284b453: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b458: mov    BYTE PTR [rsp+0x10],0x0
    0x284b45d: jmp    284b47c
    0x284b45f: mov    rdi,QWORD PTR [rsp+0x20]
    0x284b464: mov    BYTE PTR [rsp+0xf],0x0
    0x284b469: lea    rsi,[rsp+0xf]
    0x284b46e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b473: mov    QWORD PTR [rsp+0x18],0x0
    0x284b47c: lea    rdi,[rsp+0x10]
    0x284b481: xor    esi,esi
    0x284b483: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284b488: mov    rax,QWORD PTR [rsp+0x40]
    0x284b48d: mov    QWORD PTR [rsp+0x20],rax
    0x284b492: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284b497: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284b49c: xorps  xmm0,xmm0
    0x284b49f: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284b4a4: mov    QWORD PTR [rsp+0x40],0x0
    0x284b4ad: lea    rdi,[rsp+0x30]
    0x284b4b2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b4b7: mov    al,BYTE PTR [rsp+0x10]
    0x284b4bb: test   al,0x1
    0x284b4bd: je     284b4cb
    0x284b4bf: mov    rax,QWORD PTR [rsp+0x18]
    0x284b4c4: test   rax,rax
    0x284b4c7: jne    284b4d5
    0x284b4c9: jmp    284b537
    0x284b4cb: shr    al,1
    0x284b4cd: movzx  eax,al
    0x284b4d0: test   rax,rax
    0x284b4d3: je     284b537
    0x284b4d5: lea    rsi,[rip+0x6d4959]        # 2f1fe35 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x155>
    0x284b4dc: lea    rdi,[rsp+0x30]
    0x284b4e1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b4e6: lea    rdi,[rsp+0xb0]
    0x284b4ee: lea    rsi,[rsp+0x30]
    0x284b4f3: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284b4f8: lea    rdi,[rsp+0x30]
    0x284b4fd: call   1e2f960 <Localization::String::~String()@plt>
    0x284b502: test   BYTE PTR [rsp+0x10],0x1
    0x284b507: lea    rsi,[rsp+0x11]
    0x284b50c: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284b512: lea    rdi,[rsp+0xb0]
    0x284b51a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284b51f: lea    rdi,[rsp+0xb0]
    0x284b527: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b52c: mov    rdi,r14
    0x284b52f: mov    rsi,rax
    0x284b532: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b537: lea    rdi,[rsp+0x30]
    0x284b53c: xor    edx,edx
    0x284b53e: xor    ecx,ecx
    0x284b540: call   1e50130 <GameCore::City::Advisor::GetHelpfulTechs(GameCore::City::Instance const*, bool, bool)@plt>
    0x284b545: test   BYTE PTR [rsp+0x10],0x1
    0x284b54a: jne    284b567
    0x284b54c: lea    rdi,[rsp+0x11]
    0x284b551: mov    BYTE PTR [rsp+0xf],0x0
    0x284b556: lea    rsi,[rsp+0xf]
    0x284b55b: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b560: mov    BYTE PTR [rsp+0x10],0x0
    0x284b565: jmp    284b584
    0x284b567: mov    rdi,QWORD PTR [rsp+0x20]
    0x284b56c: mov    BYTE PTR [rsp+0xf],0x0
    0x284b571: lea    rsi,[rsp+0xf]
    0x284b576: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b57b: mov    QWORD PTR [rsp+0x18],0x0
    0x284b584: lea    rdi,[rsp+0x10]
    0x284b589: xor    esi,esi
    0x284b58b: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284b590: mov    rax,QWORD PTR [rsp+0x40]
    0x284b595: mov    QWORD PTR [rsp+0x20],rax
    0x284b59a: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284b59f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284b5a4: xorps  xmm0,xmm0
    0x284b5a7: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284b5ac: mov    QWORD PTR [rsp+0x40],0x0
    0x284b5b5: lea    rdi,[rsp+0x30]
    0x284b5ba: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b5bf: mov    al,BYTE PTR [rsp+0x10]
    0x284b5c3: test   al,0x1
    0x284b5c5: je     284b5d3
    0x284b5c7: mov    rax,QWORD PTR [rsp+0x18]
    0x284b5cc: test   rax,rax
    0x284b5cf: jne    284b5dd
    0x284b5d1: jmp    284b63f
    0x284b5d3: shr    al,1
    0x284b5d5: movzx  eax,al
    0x284b5d8: test   rax,rax
    0x284b5db: je     284b63f
    0x284b5dd: lea    rsi,[rip+0x6d47ec]        # 2f1fdd0 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0xf0>
    0x284b5e4: lea    rdi,[rsp+0x30]
    0x284b5e9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b5ee: lea    rdi,[rsp+0xb0]
    0x284b5f6: lea    rsi,[rsp+0x30]
    0x284b5fb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284b600: lea    rdi,[rsp+0x30]
    0x284b605: call   1e2f960 <Localization::String::~String()@plt>
    0x284b60a: test   BYTE PTR [rsp+0x10],0x1
    0x284b60f: lea    rsi,[rsp+0x11]
    0x284b614: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284b61a: lea    rdi,[rsp+0xb0]
    0x284b622: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284b627: lea    rdi,[rsp+0xb0]
    0x284b62f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b634: mov    rdi,r14
    0x284b637: mov    rsi,rax
    0x284b63a: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b63f: lea    rdi,[rsp+0x30]
    0x284b644: xor    edx,edx
    0x284b646: xor    ecx,ecx
    0x284b648: call   1f7c8b0 <GameCore::City::Advisor::GetHelpfulCivics(GameCore::City::Instance const*, bool, bool)@plt>
    0x284b64d: test   BYTE PTR [rsp+0x10],0x1
    0x284b652: jne    284b66f
    0x284b654: lea    rdi,[rsp+0x11]
    0x284b659: mov    BYTE PTR [rsp+0xf],0x0
    0x284b65e: lea    rsi,[rsp+0xf]
    0x284b663: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b668: mov    BYTE PTR [rsp+0x10],0x0
    0x284b66d: jmp    284b68c
    0x284b66f: mov    rdi,QWORD PTR [rsp+0x20]
    0x284b674: mov    BYTE PTR [rsp+0xf],0x0
    0x284b679: lea    rsi,[rsp+0xf]
    0x284b67e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x284b683: mov    QWORD PTR [rsp+0x18],0x0
    0x284b68c: lea    rdi,[rsp+0x10]
    0x284b691: xor    esi,esi
    0x284b693: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x284b698: mov    rax,QWORD PTR [rsp+0x40]
    0x284b69d: mov    QWORD PTR [rsp+0x20],rax
    0x284b6a2: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x284b6a7: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x284b6ac: xorps  xmm0,xmm0
    0x284b6af: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x284b6b4: mov    QWORD PTR [rsp+0x40],0x0
    0x284b6bd: lea    rdi,[rsp+0x30]
    0x284b6c2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b6c7: mov    al,BYTE PTR [rsp+0x10]
    0x284b6cb: test   al,0x1
    0x284b6cd: je     284b6db
    0x284b6cf: mov    rax,QWORD PTR [rsp+0x18]
    0x284b6d4: test   rax,rax
    0x284b6d7: jne    284b6e5
    0x284b6d9: jmp    284b747
    0x284b6db: shr    al,1
    0x284b6dd: movzx  eax,al
    0x284b6e0: test   rax,rax
    0x284b6e3: je     284b747
    0x284b6e5: lea    rsi,[rip+0x6d4703]        # 2f1fdef <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x10f>
    0x284b6ec: lea    rdi,[rsp+0x30]
    0x284b6f1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b6f6: lea    rdi,[rsp+0xb0]
    0x284b6fe: lea    rsi,[rsp+0x30]
    0x284b703: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x284b708: lea    rdi,[rsp+0x30]
    0x284b70d: call   1e2f960 <Localization::String::~String()@plt>
    0x284b712: test   BYTE PTR [rsp+0x10],0x1
    0x284b717: lea    rsi,[rsp+0x11]
    0x284b71c: cmovne rsi,QWORD PTR [rsp+0x20]
    0x284b722: lea    rdi,[rsp+0xb0]
    0x284b72a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x284b72f: lea    rdi,[rsp+0xb0]
    0x284b737: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b73c: mov    rdi,r14
    0x284b73f: mov    rsi,rax
    0x284b742: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b747: lea    rdi,[rsp+0xb0]
    0x284b74f: call   1e2f960 <Localization::String::~String()@plt>
    0x284b754: lea    rdi,[rsp+0x10]
    0x284b759: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b75e: mov    rax,r14
    0x284b761: add    rsp,0x130
    0x284b768: pop    rbx
    0x284b769: pop    r14
    0x284b76b: pop    r15
    0x284b76d: ret
    0x284b76e: jmp    284b77e
    0x284b770: jmp    284b7de
    0x284b772: jmp    284b77e
    0x284b774: jmp    284b7de
    0x284b776: jmp    284b77e
    0x284b778: jmp    284b7de
    0x284b77a: jmp    284b77e
    0x284b77c: jmp    284b7de
    0x284b77e: mov    rbx,rax
    0x284b781: lea    rdi,[rsp+0x30]
    0x284b786: call   1e2f960 <Localization::String::~String()@plt>
    0x284b78b: jmp    284b7e1
    0x284b78d: jmp    284b7de
    0x284b78f: mov    rdi,rax
    0x284b792: call   1fcd1f0 <__clang_call_terminate>
    0x284b797: jmp    284b7de
    0x284b799: mov    rdi,rax
    0x284b79c: call   1fcd1f0 <__clang_call_terminate>
    0x284b7a1: jmp    284b7de
    0x284b7a3: mov    rdi,rax
    0x284b7a6: call   1fcd1f0 <__clang_call_terminate>
    0x284b7ab: jmp    284b7de
    0x284b7ad: mov    rdi,rax
    0x284b7b0: call   1fcd1f0 <__clang_call_terminate>
    0x284b7b5: jmp    284b7de
    0x284b7b7: mov    rdi,rax
    0x284b7ba: call   1fcd1f0 <__clang_call_terminate>
    0x284b7bf: jmp    284b7de
    0x284b7c1: mov    rbx,rax
    0x284b7c4: jmp    284b7ee
    0x284b7c6: mov    rbx,rax
    0x284b7c9: lea    rdi,[rsp+0xb0]
    0x284b7d1: call   1e2f960 <Localization::String::~String()@plt>
    0x284b7d6: mov    rdi,rbx
    0x284b7d9: call   1f76d40 <_Unwind_Resume@plt>
    0x284b7de: mov    rbx,rax
    0x284b7e1: lea    rdi,[rsp+0xb0]
    0x284b7e9: call   1e2f960 <Localization::String::~String()@plt>
    0x284b7ee: lea    rdi,[rsp+0x10]
    0x284b7f3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b7f8: mov    rdi,r14
    0x284b7fb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b800: mov    rdi,rbx
    0x284b803: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284b190";
}
// XP2 pending 0x284b960
std::__1::string GameCore::City::Advisor::GetLoyaltyAdvice(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x284b960: push   r15
    0x284b962: push   r14
    0x284b964: push   r12
    0x284b966: push   rbx
    0x284b967: sub    rsp,0xa8
    0x284b96e: mov    r12,rsi
    0x284b971: mov    r15,rdi
    0x284b974: lea    rsi,[rip+0x6d44d6]        # 2f1fe51 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x171>
    0x284b97b: lea    rbx,[rsp+0x28]
    0x284b980: mov    rdi,rbx
    0x284b983: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b988: mov    rdi,rbx
    0x284b98b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b990: mov    rbx,rax
    0x284b993: xorps  xmm0,xmm0
    0x284b996: movups XMMWORD PTR [r15],xmm0
    0x284b99a: mov    QWORD PTR [r15+0x10],0x0
    0x284b9a2: mov    rdi,rbx
    0x284b9a5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284b9aa: mov    rdi,r15
    0x284b9ad: mov    rsi,rbx
    0x284b9b0: mov    rdx,rax
    0x284b9b3: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284b9b8: lea    rdi,[rsp+0x28]
    0x284b9bd: call   1e2f960 <Localization::String::~String()@plt>
    0x284b9c2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x284b9c7: test   r12,r12
    0x284b9ca: je     284bd28
    0x284b9d0: test   rax,rax
    0x284b9d3: je     284bd28
    0x284b9d9: mov    rdi,r12
    0x284b9dc: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284b9e1: cmp    eax,0xffffffff
    0x284b9e4: je     284bd28
    0x284b9ea: mov    rdi,r12
    0x284b9ed: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284b9f2: mov    edi,eax
    0x284b9f4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x284b9f9: mov    r14,rax
    0x284b9fc: mov    rdi,r12
    0x284b9ff: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x284ba04: lea    rdi,[rsp+0x20]
    0x284ba09: mov    rsi,rax
    0x284ba0c: call   1ee78f0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const@plt>
    0x284ba11: lea    rdi,[rsp+0x28]
    0x284ba16: xor    esi,esi
    0x284ba18: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x284ba1d: lea    rdi,[rsp+0x20]
    0x284ba22: lea    rsi,[rsp+0x28]
    0x284ba27: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x284ba2c: test   al,al
    0x284ba2e: je     284ba94
    0x284ba30: mov    rdi,r12
    0x284ba33: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x284ba38: lea    rdi,[rsp+0x18]
    0x284ba3d: mov    rsi,rax
    0x284ba40: call   1f8b6d0 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const@plt>
    0x284ba45: lea    rdi,[rsp+0x10]
    0x284ba4a: xor    esi,esi
    0x284ba4c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x284ba51: lea    rdi,[rsp+0x18]
    0x284ba56: lea    rsi,[rsp+0x10]
    0x284ba5b: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x284ba60: test   al,al
    0x284ba62: je     284ba94
    0x284ba64: lea    rsi,[rip+0x6d440a]        # 2f1fe75 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x195>
    0x284ba6b: lea    rdi,[rsp+0x28]
    0x284ba70: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284ba75: lea    rdi,[rsp+0x28]
    0x284ba7a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284ba7f: mov    rdi,r15
    0x284ba82: mov    rsi,rax
    0x284ba85: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284ba8a: lea    rdi,[rsp+0x28]
    0x284ba8f: call   1e2f960 <Localization::String::~String()@plt>
    0x284ba94: mov    rdi,r14
    0x284ba97: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x284ba9c: mov    rdi,rax
    0x284ba9f: mov    rsi,r12
    0x284baa2: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x284baa7: test   rax,rax
    0x284baaa: jne    284badc
    0x284baac: lea    rsi,[rip+0x6d43e4]        # 2f1fe97 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x1b7>
    0x284bab3: lea    rdi,[rsp+0x28]
    0x284bab8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284babd: lea    rdi,[rsp+0x28]
    0x284bac2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bac7: mov    rdi,r15
    0x284baca: mov    rsi,rax
    0x284bacd: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bad2: lea    rdi,[rsp+0x28]
    0x284bad7: call   1e2f960 <Localization::String::~String()@plt>
    0x284badc: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x284bae1: mov    rbx,rax
    0x284bae4: mov    rdi,r12
    0x284bae7: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284baec: mov    rdi,rbx
    0x284baef: mov    esi,eax
    0x284baf1: call   1efa460 <GameCore::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const@plt>
    0x284baf6: test   al,al
    0x284baf8: je     284bb22
    0x284bafa: lea    rsi,[rip+0x6d43b5]        # 2f1feb6 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x1d6>
    0x284bb01: lea    rdi,[rsp+0x28]
    0x284bb06: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bb0b: lea    rdi,[rsp+0x28]
    0x284bb10: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bb15: mov    rdi,r15
    0x284bb18: mov    rsi,rax
    0x284bb1b: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bb20: jmp    284bb66
    0x284bb22: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x284bb27: mov    rbx,rax
    0x284bb2a: mov    rdi,r12
    0x284bb2d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284bb32: mov    rdi,rbx
    0x284bb35: mov    esi,eax
    0x284bb37: call   1f608b0 <GameCore::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const@plt>
    0x284bb3c: test   al,al
    0x284bb3e: jne    284bb70
    0x284bb40: lea    rsi,[rip+0x6d438e]        # 2f1fed5 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x1f5>
    0x284bb47: lea    rdi,[rsp+0x28]
    0x284bb4c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bb51: lea    rdi,[rsp+0x28]
    0x284bb56: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bb5b: mov    rdi,r15
    0x284bb5e: mov    rsi,rax
    0x284bb61: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bb66: lea    rdi,[rsp+0x28]
    0x284bb6b: call   1e2f960 <Localization::String::~String()@plt>
    0x284bb70: mov    rdi,r12
    0x284bb73: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x284bb78: mov    rdi,rax
    0x284bb7b: call   1fb9258 <GameCore::City::Growth::GetHappiness() const@plt>
    0x284bb80: mov    ebx,eax
    0x284bb82: call   1e77520 <GameCore::Definitions::GetHappinessDefinitions()@plt>
    0x284bb87: mov    rdi,rax
    0x284bb8a: mov    esi,ebx
    0x284bb8c: call   1e5c4d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::Find(unsigned int) const@plt>
    0x284bb91: test   rax,rax
    0x284bb94: je     284bbe1
    0x284bb96: lea    rdi,[rsp+0x28]
    0x284bb9b: mov    rsi,rax
    0x284bb9e: call   1ea5ca0 <GameCore::Definition::Happiness::GetMaximumAmenityScore() const@plt>
    0x284bba3: lea    rdi,[rsp+0x28]
    0x284bba8: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x284bbad: test   al,al
    0x284bbaf: je     284bbe1
    0x284bbb1: lea    rsi,[rip+0x6d433e]        # 2f1fef6 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x216>
    0x284bbb8: lea    rdi,[rsp+0x28]
    0x284bbbd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bbc2: lea    rdi,[rsp+0x28]
    0x284bbc7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bbcc: mov    rdi,r15
    0x284bbcf: mov    rsi,rax
    0x284bbd2: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bbd7: lea    rdi,[rsp+0x28]
    0x284bbdc: call   1e2f960 <Localization::String::~String()@plt>
    0x284bbe1: mov    rdi,r12
    0x284bbe4: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x284bbe9: lea    rdi,[rsp+0x8]
    0x284bbee: mov    rsi,rax
    0x284bbf1: call   1e22820 <GameCore::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const@plt>
    0x284bbf6: lea    rdi,[rsp+0x28]
    0x284bbfb: xor    esi,esi
    0x284bbfd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x284bc02: lea    rdi,[rsp+0x8]
    0x284bc07: lea    rsi,[rsp+0x28]
    0x284bc0c: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x284bc11: test   al,al
    0x284bc13: je     284bc45
    0x284bc15: lea    rsi,[rip+0x6d42ff]        # 2f1ff1b <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x23b>
    0x284bc1c: lea    rdi,[rsp+0x28]
    0x284bc21: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bc26: lea    rdi,[rsp+0x28]
    0x284bc2b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bc30: mov    rdi,r15
    0x284bc33: mov    rsi,rax
    0x284bc36: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bc3b: lea    rdi,[rsp+0x28]
    0x284bc40: call   1e2f960 <Localization::String::~String()@plt>
    0x284bc45: lea    rsi,[rip+0x6d42f5]        # 2f1ff41 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x261>
    0x284bc4c: lea    rdi,[rsp+0x28]
    0x284bc51: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bc56: lea    rdi,[rsp+0x28]
    0x284bc5b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bc60: mov    rdi,r15
    0x284bc63: mov    rsi,rax
    0x284bc66: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bc6b: lea    rdi,[rsp+0x28]
    0x284bc70: call   1e2f960 <Localization::String::~String()@plt>
    0x284bc75: lea    rsi,[rip+0x6d42ea]        # 2f1ff66 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x286>
    0x284bc7c: lea    rdi,[rsp+0x28]
    0x284bc81: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bc86: lea    rdi,[rsp+0x28]
    0x284bc8b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bc90: mov    rdi,r15
    0x284bc93: mov    rsi,rax
    0x284bc96: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bc9b: lea    rdi,[rsp+0x28]
    0x284bca0: call   1e2f960 <Localization::String::~String()@plt>
    0x284bca5: lea    rsi,[rip+0x6d42e3]        # 2f1ff8f <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x2af>
    0x284bcac: lea    rdi,[rsp+0x28]
    0x284bcb1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bcb6: lea    rdi,[rsp+0x28]
    0x284bcbb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bcc0: mov    rdi,r15
    0x284bcc3: mov    rsi,rax
    0x284bcc6: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bccb: lea    rdi,[rsp+0x28]
    0x284bcd0: call   1e2f960 <Localization::String::~String()@plt>
    0x284bcd5: mov    edi,0x40c39831
    0x284bcda: call   1e6cd80 <GameCore::Types::GetIndex(GameCore::AllianceTypes)@plt>
    0x284bcdf: mov    ebx,eax
    0x284bce1: mov    rdi,r14
    0x284bce4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x284bce9: mov    rdi,rax
    0x284bcec: mov    esi,ebx
    0x284bcee: call   1f63d80 <GameCore::Player::Diplomacy::GetPlayerWithAllianceType(GameCore::AllianceTypes) const@plt>
    0x284bcf3: cmp    eax,0xffffffff
    0x284bcf6: jne    284bd28
    0x284bcf8: lea    rsi,[rip+0x6d42ba]        # 2f1ffb9 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x2d9>
    0x284bcff: lea    rdi,[rsp+0x28]
    0x284bd04: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bd09: lea    rdi,[rsp+0x28]
    0x284bd0e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bd13: mov    rdi,r15
    0x284bd16: mov    rsi,rax
    0x284bd19: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284bd1e: lea    rdi,[rsp+0x28]
    0x284bd23: call   1e2f960 <Localization::String::~String()@plt>
    0x284bd28: mov    rax,r15
    0x284bd2b: add    rsp,0xa8
    0x284bd32: pop    rbx
    0x284bd33: pop    r12
    0x284bd35: pop    r14
    0x284bd37: pop    r15
    0x284bd39: ret
    0x284bd3a: jmp    284bd96
    0x284bd3c: jmp    284bd96
    0x284bd3e: jmp    284bd96
    0x284bd40: jmp    284bd96
    0x284bd42: jmp    284bd96
    0x284bd44: jmp    284bd96
    0x284bd46: jmp    284bd6e
    0x284bd48: jmp    284bd96
    0x284bd4a: jmp    284bd6e
    0x284bd4c: jmp    284bd96
    0x284bd4e: jmp    284bd6e
    0x284bd50: jmp    284bd96
    0x284bd52: jmp    284bd6e
    0x284bd54: jmp    284bd6e
    0x284bd56: jmp    284bd96
    0x284bd58: jmp    284bd96
    0x284bd5a: jmp    284bd96
    0x284bd5c: jmp    284bd96
    0x284bd5e: jmp    284bd96
    0x284bd60: jmp    284bd6e
    0x284bd62: jmp    284bd96
    0x284bd64: jmp    284bd6e
    0x284bd66: jmp    284bd96
    0x284bd68: jmp    284bd96
    0x284bd6a: jmp    284bd6e
    0x284bd6c: jmp    284bd6e
    0x284bd6e: mov    rbx,rax
    0x284bd71: lea    rdi,[rsp+0x28]
    0x284bd76: call   1e2f960 <Localization::String::~String()@plt>
    0x284bd7b: jmp    284bd99
    0x284bd7d: jmp    284bd96
    0x284bd7f: jmp    284bd96
    0x284bd81: mov    rbx,rax
    0x284bd84: lea    rdi,[rsp+0x28]
    0x284bd89: call   1e2f960 <Localization::String::~String()@plt>
    0x284bd8e: mov    rdi,rbx
    0x284bd91: call   1f76d40 <_Unwind_Resume@plt>
    0x284bd96: mov    rbx,rax
    0x284bd99: mov    rdi,r15
    0x284bd9c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284bda1: mov    rdi,rbx
    0x284bda4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284b960";
}
// XP2 pending 0x284bdb0
std::__1::string GameCore::City::Advisor::GetPowerAdvice(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x284bdb0: push   r15
    0x284bdb2: push   r14
    0x284bdb4: push   rbx
    0x284bdb5: sub    rsp,0x80
    0x284bdbc: mov    r15,rsi
    0x284bdbf: mov    r14,rdi
    0x284bdc2: lea    rsi,[rip+0x6d4218]        # 2f1ffe1 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x301>
    0x284bdc9: mov    rbx,rsp
    0x284bdcc: mov    rdi,rbx
    0x284bdcf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bdd4: mov    rdi,rbx
    0x284bdd7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284bddc: mov    rbx,rax
    0x284bddf: xorps  xmm0,xmm0
    0x284bde2: movups XMMWORD PTR [r14],xmm0
    0x284bde6: mov    QWORD PTR [r14+0x10],0x0
    0x284bdee: mov    rdi,rbx
    0x284bdf1: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284bdf6: mov    rdi,r14
    0x284bdf9: mov    rsi,rbx
    0x284bdfc: mov    rdx,rax
    0x284bdff: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284be04: mov    rdi,rsp
    0x284be07: call   1e2f960 <Localization::String::~String()@plt>
    0x284be0c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x284be11: test   r15,r15
    0x284be14: je     284bec1
    0x284be1a: test   rax,rax
    0x284be1d: je     284bec1
    0x284be23: mov    rdi,r15
    0x284be26: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284be2b: cmp    eax,0xffffffff
    0x284be2e: je     284bec1
    0x284be34: mov    rdi,r15
    0x284be37: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284be3c: mov    edi,eax
    0x284be3e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x284be43: lea    rsi,[rip+0x6d41b9]        # 2f20003 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x323>
    0x284be4a: mov    rdi,rsp
    0x284be4d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284be52: mov    rdi,rsp
    0x284be55: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284be5a: mov    rdi,r14
    0x284be5d: mov    rsi,rax
    0x284be60: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284be65: mov    rdi,rsp
    0x284be68: call   1e2f960 <Localization::String::~String()@plt>
    0x284be6d: lea    rsi,[rip+0x6d41b2]        # 2f20026 <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x346>
    0x284be74: mov    rdi,rsp
    0x284be77: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284be7c: mov    rdi,rsp
    0x284be7f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284be84: mov    rdi,r14
    0x284be87: mov    rsi,rax
    0x284be8a: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284be8f: mov    rdi,rsp
    0x284be92: call   1e2f960 <Localization::String::~String()@plt>
    0x284be97: lea    rsi,[rip+0x6d41b0]        # 2f2004e <typeinfo name for std::__1::__function::__base<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*)>+0x36e>
    0x284be9e: mov    rdi,rsp
    0x284bea1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284bea6: mov    rdi,rsp
    0x284bea9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284beae: mov    rdi,r14
    0x284beb1: mov    rsi,rax
    0x284beb4: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284beb9: mov    rdi,rsp
    0x284bebc: call   1e2f960 <Localization::String::~String()@plt>
    0x284bec1: mov    rax,r14
    0x284bec4: add    rsp,0x80
    0x284becb: pop    rbx
    0x284becc: pop    r14
    0x284bece: pop    r15
    0x284bed0: ret
    0x284bed1: jmp    284beea
    0x284bed3: jmp    284beea
    0x284bed5: jmp    284beea
    0x284bed7: jmp    284beea
    0x284bed9: jmp    284bedd
    0x284bedb: jmp    284bedd
    0x284bedd: mov    rbx,rax
    0x284bee0: mov    rdi,rsp
    0x284bee3: call   1e2f960 <Localization::String::~String()@plt>
    0x284bee8: jmp    284beed
    0x284beea: mov    rbx,rax
    0x284beed: mov    rdi,r14
    0x284bef0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284bef5: mov    rdi,rbx
    0x284bef8: call   1f76d40 <_Unwind_Resume@plt>
    0x284befd: mov    rbx,rax
    0x284bf00: mov    rdi,rsp
    0x284bf03: call   1e2f960 <Localization::String::~String()@plt>
    0x284bf08: mov    rdi,rbx
    0x284bf0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284bdb0";
}
// XP2 pending 0x284ad20
std::__1::string GameCore::City::Advisor::GetHelpfulBuildings(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities) {
    /* XP2 assembly
    0x284ad20: push   rbp
    0x284ad21: push   r15
    0x284ad23: push   r14
    0x284ad25: push   r13
    0x284ad27: push   r12
    0x284ad29: push   rbx
    0x284ad2a: sub    rsp,0xa8
    0x284ad31: mov    DWORD PTR [rsp+0x18],ecx
    0x284ad35: mov    DWORD PTR [rsp+0x1c],edx
    0x284ad39: mov    r14,rsi
    0x284ad3c: mov    rbp,rdi
    0x284ad3f: xorps  xmm0,xmm0
    0x284ad42: movups XMMWORD PTR [rbp+0x0],xmm0
    0x284ad46: mov    QWORD PTR [rbp+0x10],0x0
    0x284ad4e: lea    rbx,[rip+0x5b1ffd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x284ad55: mov    rdi,rbx
    0x284ad58: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284ad5d: mov    QWORD PTR [rsp+0x8],rbp
    0x284ad62: mov    rdi,rbp
    0x284ad65: mov    rsi,rbx
    0x284ad68: mov    rdx,rax
    0x284ad6b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284ad70: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x284ad75: mov    r12,rax
    0x284ad78: mov    rdi,r12
    0x284ad7b: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x284ad80: mov    rbp,rax
    0x284ad83: mov    rdi,r12
    0x284ad86: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x284ad8b: cmp    rbp,rax
    0x284ad8e: je     284aeed
    0x284ad94: xor    eax,eax
    0x284ad96: mov    QWORD PTR [rsp+0x10],rax
    0x284ad9b: lea    rbx,[rsp+0x28]
    0x284ada0: mov    QWORD PTR [rsp+0x20],r12
    0x284ada5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x284adb0: mov    r13,rbx
    0x284adb3: mov    rdi,r14
    0x284adb6: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x284adbb: mov    rbx,rax
    0x284adbe: mov    rdi,QWORD PTR [rbp+0x0]
    0x284adc2: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x284adc7: mov    rdi,rbx
    0x284adca: mov    esi,eax
    0x284adcc: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x284add1: test   al,al
    0x284add3: je     284ade0
    0x284add5: mov    rbx,r13
    0x284add8: jmp    284aed8
    0x284addd: nop    DWORD PTR [rax]
    0x284ade0: mov    rdi,r14
    0x284ade3: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x284ade8: mov    r15,rax
    0x284adeb: mov    r12,r14
    0x284adee: mov    rdi,QWORD PTR [rbp+0x0]
    0x284adf2: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x284adf7: mov    r14d,eax
    0x284adfa: mov    rbx,r13
    0x284adfd: mov    rdi,rbx
    0x284ae00: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x284ae05: mov    edx,0x1
    0x284ae0a: mov    r8d,0x0
    0x284ae10: mov    r9d,0x0
    0x284ae16: mov    rdi,r15
    0x284ae19: mov    esi,r14d
    0x284ae1c: mov    rcx,rbx
    0x284ae1f: push   0x0
    0x284ae21: push   0x0
    0x284ae23: push   0x0
    0x284ae25: push   0x0
    0x284ae27: call   1e6fea0 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*, bool, bool, bool, bool, bool) const@plt>
    0x284ae2c: add    rsp,0x20
    0x284ae30: test   al,al
    0x284ae32: je     284aed0
    0x284ae38: cmp    BYTE PTR [rsp+0x1c],0x0
    0x284ae3d: mov    r14,r12
    0x284ae40: mov    r12,QWORD PTR [rsp+0x20]
    0x284ae45: je     284ae54
    0x284ae47: mov    rdi,QWORD PTR [rbp+0x0]
    0x284ae4b: call   1e97540 <GameCore::Definition::Building::GetHousing() const@plt>
    0x284ae50: test   eax,eax
    0x284ae52: jg     284ae70
    0x284ae54: cmp    BYTE PTR [rsp+0x18],0x0
    0x284ae59: je     284add5
    0x284ae5f: mov    rdi,QWORD PTR [rbp+0x0]
    0x284ae63: call   1e7c630 <GameCore::Definition::Building::GetEntertainment() const@plt>
    0x284ae68: test   eax,eax
    0x284ae6a: jle    284add5
    0x284ae70: cmp    DWORD PTR [rsp+0x10],0x0
    0x284ae75: jle    284ae88
    0x284ae77: mov    rdi,QWORD PTR [rsp+0x8]
    0x284ae7c: lea    rsi,[rip+0x5e18e1]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x284ae83: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284ae88: mov    rdi,QWORD PTR [rbp+0x0]
    0x284ae8c: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x284ae91: mov    rbx,r13
    0x284ae94: mov    rdi,rbx
    0x284ae97: mov    rsi,rax
    0x284ae9a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284ae9f: mov    rdi,rbx
    0x284aea2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284aea7: mov    rdi,QWORD PTR [rsp+0x8]
    0x284aeac: mov    rsi,rax
    0x284aeaf: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284aeb4: mov    rax,QWORD PTR [rsp+0x10]
    0x284aeb9: add    eax,0x1
    0x284aebc: mov    QWORD PTR [rsp+0x10],rax
    0x284aec1: mov    rdi,rbx
    0x284aec4: call   1e2f960 <Localization::String::~String()@plt>
    0x284aec9: jmp    284aed8
    0x284aecb: nop    DWORD PTR [rax+rax*1+0x0]
    0x284aed0: mov    r14,r12
    0x284aed3: mov    r12,QWORD PTR [rsp+0x20]
    0x284aed8: add    rbp,0x8
    0x284aedc: mov    rdi,r12
    0x284aedf: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x284aee4: cmp    rbp,rax
    0x284aee7: jne    284adb0
    0x284aeed: mov    rax,QWORD PTR [rsp+0x8]
    0x284aef2: add    rsp,0xa8
    0x284aef9: pop    rbx
    0x284aefa: pop    r12
    0x284aefc: pop    r13
    0x284aefe: pop    r14
    0x284af00: pop    r15
    0x284af02: pop    rbp
    0x284af03: ret
    0x284af04: jmp    284af19
    0x284af06: mov    rbx,rax
    0x284af09: lea    rdi,[rsp+0x28]
    0x284af0e: call   1e2f960 <Localization::String::~String()@plt>
    0x284af13: jmp    284af1c
    0x284af15: jmp    284af19
    0x284af17: jmp    284af19
    0x284af19: mov    rbx,rax
    0x284af1c: mov    rdi,QWORD PTR [rsp+0x8]
    0x284af21: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284af26: mov    rdi,rbx
    0x284af29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284ad20";
}
// XP2 pending 0x284af30
std::__1::string GameCore::City::Advisor::GetHelpfulDistricts(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities) {
    /* XP2 assembly
    0x284af30: push   rbp
    0x284af31: push   r15
    0x284af33: push   r14
    0x284af35: push   r13
    0x284af37: push   r12
    0x284af39: push   rbx
    0x284af3a: sub    rsp,0x98
    0x284af41: mov    DWORD PTR [rsp+0x10],ecx
    0x284af45: mov    DWORD PTR [rsp+0x14],edx
    0x284af49: mov    r14,rsi
    0x284af4c: mov    rbp,rdi
    0x284af4f: xorps  xmm0,xmm0
    0x284af52: movups XMMWORD PTR [rbp+0x0],xmm0
    0x284af56: mov    QWORD PTR [rbp+0x10],0x0
    0x284af5e: lea    rbx,[rip+0x5b1ded]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x284af65: mov    rdi,rbx
    0x284af68: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284af6d: mov    QWORD PTR [rsp],rbp
    0x284af71: mov    rdi,rbp
    0x284af74: mov    rsi,rbx
    0x284af77: mov    rdx,rax
    0x284af7a: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284af7f: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x284af84: mov    r13,rax
    0x284af87: mov    rdi,r13
    0x284af8a: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x284af8f: mov    rbp,rax
    0x284af92: mov    rdi,r13
    0x284af95: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x284af9a: cmp    rbp,rax
    0x284af9d: je     284b0c8
    0x284afa3: xor    eax,eax
    0x284afa5: mov    QWORD PTR [rsp+0x8],rax
    0x284afaa: nop    WORD PTR [rax+rax*1+0x0]
    0x284afb0: mov    rdi,r14
    0x284afb3: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x284afb8: mov    rbx,rax
    0x284afbb: mov    rdi,QWORD PTR [rbp+0x0]
    0x284afbf: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x284afc4: mov    edx,0x1
    0x284afc9: xor    ecx,ecx
    0x284afcb: mov    rdi,rbx
    0x284afce: mov    esi,eax
    0x284afd0: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x284afd5: test   al,al
    0x284afd7: jne    284b0b3
    0x284afdd: mov    rdi,r14
    0x284afe0: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x284afe5: mov    r15,rax
    0x284afe8: mov    r12,r14
    0x284afeb: mov    rdi,QWORD PTR [rbp+0x0]
    0x284afef: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x284aff4: mov    r14d,eax
    0x284aff7: lea    rbx,[rsp+0x18]
    0x284affc: mov    rdi,rbx
    0x284afff: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x284b004: mov    edx,0x1
    0x284b009: xor    r8d,r8d
    0x284b00c: mov    rdi,r15
    0x284b00f: mov    esi,r14d
    0x284b012: mov    rcx,rbx
    0x284b015: call   1f50720 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x284b01a: test   al,al
    0x284b01c: je     284b0b0
    0x284b022: cmp    BYTE PTR [rsp+0x14],0x0
    0x284b027: mov    r14,r12
    0x284b02a: je     284b039
    0x284b02c: mov    rdi,QWORD PTR [rbp+0x0]
    0x284b030: call   1f78540 <GameCore::Definition::District::GetHousing() const@plt>
    0x284b035: test   eax,eax
    0x284b037: jg     284b04d
    0x284b039: cmp    BYTE PTR [rsp+0x10],0x0
    0x284b03e: je     284b0b3
    0x284b040: mov    rdi,QWORD PTR [rbp+0x0]
    0x284b044: call   1f59310 <GameCore::Definition::District::GetEntertainment() const@plt>
    0x284b049: test   eax,eax
    0x284b04b: jle    284b0b3
    0x284b04d: cmp    DWORD PTR [rsp+0x8],0x0
    0x284b052: jle    284b064
    0x284b054: mov    rdi,QWORD PTR [rsp]
    0x284b058: lea    rsi,[rip+0x5e1705]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x284b05f: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b064: mov    rdi,QWORD PTR [rbp+0x0]
    0x284b068: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x284b06d: lea    rbx,[rsp+0x18]
    0x284b072: mov    rdi,rbx
    0x284b075: mov    rsi,rax
    0x284b078: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b07d: mov    rdi,rbx
    0x284b080: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b085: mov    rdi,QWORD PTR [rsp]
    0x284b089: mov    rsi,rax
    0x284b08c: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b091: mov    rax,QWORD PTR [rsp+0x8]
    0x284b096: add    eax,0x1
    0x284b099: mov    QWORD PTR [rsp+0x8],rax
    0x284b09e: mov    rdi,rbx
    0x284b0a1: call   1e2f960 <Localization::String::~String()@plt>
    0x284b0a6: jmp    284b0b3
    0x284b0a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x284b0b0: mov    r14,r12
    0x284b0b3: add    rbp,0x8
    0x284b0b7: mov    rdi,r13
    0x284b0ba: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x284b0bf: cmp    rbp,rax
    0x284b0c2: jne    284afb0
    0x284b0c8: mov    rax,QWORD PTR [rsp]
    0x284b0cc: add    rsp,0x98
    0x284b0d3: pop    rbx
    0x284b0d4: pop    r12
    0x284b0d6: pop    r13
    0x284b0d8: pop    r14
    0x284b0da: pop    r15
    0x284b0dc: pop    rbp
    0x284b0dd: ret
    0x284b0de: jmp    284b0f3
    0x284b0e0: mov    rbx,rax
    0x284b0e3: lea    rdi,[rsp+0x18]
    0x284b0e8: call   1e2f960 <Localization::String::~String()@plt>
    0x284b0ed: jmp    284b0f6
    0x284b0ef: jmp    284b0f3
    0x284b0f1: jmp    284b0f3
    0x284b0f3: mov    rbx,rax
    0x284b0f6: mov    rdi,QWORD PTR [rsp]
    0x284b0fa: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b0ff: mov    rdi,rbx
    0x284b102: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284af30";
}
// XP2 pending 0x284b810
std::__1::string GameCore::City::Advisor::GetHelpfulImprovements(const GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x284b810: push   rbp
    0x284b811: push   r15
    0x284b813: push   r14
    0x284b815: push   r13
    0x284b817: push   r12
    0x284b819: push   rbx
    0x284b81a: sub    rsp,0x88
    0x284b821: mov    r14,rsi
    0x284b824: mov    r15,rdi
    0x284b827: xorps  xmm0,xmm0
    0x284b82a: movups XMMWORD PTR [r15],xmm0
    0x284b82e: mov    QWORD PTR [r15+0x10],0x0
    0x284b836: lea    rbx,[rip+0x5b1515]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x284b83d: mov    rdi,rbx
    0x284b840: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284b845: mov    rdi,r15
    0x284b848: mov    rsi,rbx
    0x284b84b: mov    rdx,rax
    0x284b84e: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284b853: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x284b858: mov    r12,rax
    0x284b85b: mov    rdi,r12
    0x284b85e: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x284b863: mov    rbx,rax
    0x284b866: mov    rdi,r12
    0x284b869: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x284b86e: cmp    rbx,rax
    0x284b871: je     284b922
    0x284b877: mov    DWORD PTR [rsp+0x4],0x0
    0x284b87f: lea    rbp,[rsp+0x8]
    0x284b884: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x284b890: mov    rdi,QWORD PTR [rbx]
    0x284b893: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x284b898: mov    r13d,eax
    0x284b89b: mov    rdi,r14
    0x284b89e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x284b8a3: mov    edx,0xffffffff
    0x284b8a8: xor    ecx,ecx
    0x284b8aa: mov    edi,r13d
    0x284b8ad: mov    esi,eax
    0x284b8af: call   1f64700 <GameCore::Map::Improvement::Builder::CanBuildImprovement(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::UnitTypes, bool)@plt>
    0x284b8b4: test   al,al
    0x284b8b6: je     284b90d
    0x284b8b8: mov    rdi,QWORD PTR [rbx]
    0x284b8bb: call   1f568c0 <GameCore::Definition::Improvement::GetHousing() const@plt>
    0x284b8c0: test   eax,eax
    0x284b8c2: jle    284b90d
    0x284b8c4: cmp    DWORD PTR [rsp+0x4],0x0
    0x284b8c9: jle    284b8da
    0x284b8cb: mov    rdi,r15
    0x284b8ce: lea    rsi,[rip+0x5e0e8f]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x284b8d5: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b8da: mov    rdi,QWORD PTR [rbx]
    0x284b8dd: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x284b8e2: mov    rdi,rbp
    0x284b8e5: mov    rsi,rax
    0x284b8e8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x284b8ed: mov    rdi,rbp
    0x284b8f0: call   1e68110 <Localization::String::toUTF8()@plt>
    0x284b8f5: mov    rdi,r15
    0x284b8f8: mov    rsi,rax
    0x284b8fb: call   1ef07a0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::append(char const*)@plt>
    0x284b900: add    DWORD PTR [rsp+0x4],0x1
    0x284b905: mov    rdi,rbp
    0x284b908: call   1e2f960 <Localization::String::~String()@plt>
    0x284b90d: add    rbx,0x8
    0x284b911: mov    rdi,r12
    0x284b914: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x284b919: cmp    rbx,rax
    0x284b91c: jne    284b890
    0x284b922: mov    rax,r15
    0x284b925: add    rsp,0x88
    0x284b92c: pop    rbx
    0x284b92d: pop    r12
    0x284b92f: pop    r13
    0x284b931: pop    r14
    0x284b933: pop    r15
    0x284b935: pop    rbp
    0x284b936: ret
    0x284b937: jmp    284b94a
    0x284b939: mov    rbx,rax
    0x284b93c: lea    rdi,[rsp+0x8]
    0x284b941: call   1e2f960 <Localization::String::~String()@plt>
    0x284b946: jmp    284b94d
    0x284b948: jmp    284b94a
    0x284b94a: mov    rbx,rax
    0x284b94d: mov    rdi,r15
    0x284b950: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x284b955: mov    rdi,rbx
    0x284b958: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x284b810";
}
// XP2 pending 0x284b110
std::__1::string GameCore::City::Advisor::GetHelpfulTechs(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities) {
    /* XP2 assembly
    0x284b110: push   r14
    0x284b112: push   rbx
    0x284b113: push   rax
    0x284b114: mov    rbx,rdi
    0x284b117: xorps  xmm0,xmm0
    0x284b11a: movups XMMWORD PTR [rbx],xmm0
    0x284b11d: mov    QWORD PTR [rbx+0x10],0x0
    0x284b125: lea    r14,[rip+0x5b1c26]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x284b12c: mov    rdi,r14
    0x284b12f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284b134: mov    rdi,rbx
    0x284b137: mov    rsi,r14
    0x284b13a: mov    rdx,rax
    0x284b13d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284b142: mov    rax,rbx
    0x284b145: add    rsp,0x8
    0x284b149: pop    rbx
    0x284b14a: pop    r14
    0x284b14c: ret
    */
    throw "TODO: reconstruct 0x284b110";
}
// XP2 pending 0x284b150
std::__1::string GameCore::City::Advisor::GetHelpfulCivics(const GameCore::City::Instance * pkCity, bool bHousing, bool bAmenities) {
    /* XP2 assembly
    0x284b150: push   r14
    0x284b152: push   rbx
    0x284b153: push   rax
    0x284b154: mov    rbx,rdi
    0x284b157: xorps  xmm0,xmm0
    0x284b15a: movups XMMWORD PTR [rbx],xmm0
    0x284b15d: mov    QWORD PTR [rbx+0x10],0x0
    0x284b165: lea    r14,[rip+0x5b1be6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x284b16c: mov    rdi,r14
    0x284b16f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x284b174: mov    rdi,rbx
    0x284b177: mov    rsi,r14
    0x284b17a: mov    rdx,rax
    0x284b17d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x284b182: mov    rax,rbx
    0x284b185: add    rsp,0x8
    0x284b189: pop    rbx
    0x284b18a: pop    r14
    0x284b18c: ret
    */
    throw "TODO: reconstruct 0x284b150";
}
#endif // XP2 scaffold
