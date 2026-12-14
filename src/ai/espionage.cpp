
#if 0 // XP2 scaffold
// GameCore::AI::Espionage
// XP2 pending 0x20b1410
GameCore::AI::Espionage::Espionage() {
    /* XP2 assembly
    0x20b1410: push   rbp
    0x20b1411: push   r15
    0x20b1413: push   r14
    0x20b1415: push   r13
    0x20b1417: push   r12
    0x20b1419: push   rbx
    0x20b141a: sub    rsp,0xd8
    0x20b1421: mov    rbx,rdi
    0x20b1424: lea    rsi,[rip+0xd58b4d]        # 2e09f78 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x48>
    0x20b142b: lea    rdi,[rsp+0x8]
    0x20b1430: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b1435: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x20b143a: lea    rdx,[rsp+0x8]
    0x20b143f: mov    rdi,rbx
    0x20b1442: mov    rsi,rbx
    0x20b1445: mov    rcx,rax
    0x20b1448: call   1ec5ca0 <FAutoArchiveClassContainer<GameCore::AI::Espionage>::FAutoArchiveClassContainer(GameCore::AI::Espionage&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x20b144d: lea    rdi,[rsp+0x8]
    0x20b1452: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1457: mov    BYTE PTR [rbx+0x98],0x0
    0x20b145e: mov    QWORD PTR [rbx+0xa0],0x0
    0x20b1469: lea    rsi,[rip+0xd4b44c]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x20b1470: lea    rdi,[rsp+0x8]
    0x20b1475: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b147a: lea    r14,[rbx+0xa8]
    0x20b1481: mov    DWORD PTR [rsp+0x28],0x2
    0x20b1489: lea    rsi,[rsp+0x8]
    0x20b148e: lea    rcx,[rsp+0x28]
    0x20b1493: xor    r8d,r8d
    0x20b1496: mov    rdi,r14
    0x20b1499: mov    rdx,rbx
    0x20b149c: call   1f1d1b0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x20b14a1: lea    rdi,[rsp+0x8]
    0x20b14a6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b14ab: lea    rsi,[rip+0xd58ad4]        # 2e09f86 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x56>
    0x20b14b2: lea    rdi,[rsp+0x8]
    0x20b14b7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b14bc: lea    r15,[rbx+0xc0]
    0x20b14c3: lea    rsi,[rsp+0x8]
    0x20b14c8: mov    rdi,r15
    0x20b14cb: mov    rdx,rbx
    0x20b14ce: call   1ee6f60 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20b14d3: lea    rdi,[rsp+0x8]
    0x20b14d8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b14dd: lea    r12,[rbx+0xe8]
    0x20b14e4: mov    rdi,r12
    0x20b14e7: call   1f21ea0 <GameCore::AI::EspionageAnalyzer::EspionageAnalyzer()@plt>
    0x20b14ec: lea    rsi,[rip+0xd58a9e]        # 2e09f91 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x61>
    0x20b14f3: lea    rdi,[rsp+0x8]
    0x20b14f8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b14fd: lea    r13,[rbx+0x120]
    0x20b1504: lea    rsi,[rsp+0x8]
    0x20b1509: mov    rdi,r13
    0x20b150c: mov    rdx,rbx
    0x20b150f: call   1f1bf60 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20b1514: lea    rdi,[rsp+0x8]
    0x20b1519: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b151e: lea    rsi,[rip+0xd58a82]        # 2e09fa7 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x77>
    0x20b1525: lea    rdi,[rsp+0x8]
    0x20b152a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b152f: lea    rbp,[rbx+0x148]
    0x20b1536: lea    rsi,[rsp+0x8]
    0x20b153b: mov    rdi,rbp
    0x20b153e: mov    rdx,rbx
    0x20b1541: call   1e80810 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20b1546: lea    rdi,[rsp+0x8]
    0x20b154b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1550: lea    rsi,[rip+0xd58a68]        # 2e09fbf <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x8f>
    0x20b1557: lea    rdi,[rsp+0x8]
    0x20b155c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b1561: lea    rdi,[rbx+0x170]
    0x20b1568: lea    rsi,[rsp+0x8]
    0x20b156d: mov    QWORD PTR [rsp+0xd0],rdi
    0x20b1575: mov    rdx,rbx
    0x20b1578: call   1e80810 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20b157d: lea    rdi,[rsp+0x8]
    0x20b1582: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1587: lea    rsi,[rip+0xd58a45]        # 2e09fd3 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0xa3>
    0x20b158e: lea    rdi,[rsp+0x8]
    0x20b1593: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b1598: lea    rdi,[rbx+0x198]
    0x20b159f: lea    rsi,[rsp+0x8]
    0x20b15a4: mov    QWORD PTR [rsp+0xc8],rdi
    0x20b15ac: mov    rdx,rbx
    0x20b15af: call   1e80810 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x20b15b4: lea    rdi,[rsp+0x8]
    0x20b15b9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b15be: lea    rdi,[rbx+0x1c0]
    0x20b15c5: mov    QWORD PTR [rsp+0xc0],rdi
    0x20b15cd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b15d2: lea    rdi,[rbx+0x1d0]
    0x20b15d9: mov    QWORD PTR [rsp+0xb8],rdi
    0x20b15e1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b15e6: lea    rdi,[rbx+0x1e0]
    0x20b15ed: mov    QWORD PTR [rsp+0xb0],rdi
    0x20b15f5: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b15fa: lea    rdi,[rbx+0x1f0]
    0x20b1601: mov    QWORD PTR [rsp+0xa8],rdi
    0x20b1609: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b160e: lea    rdi,[rbx+0x200]
    0x20b1615: mov    QWORD PTR [rsp+0xa0],rdi
    0x20b161d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b1622: lea    rdi,[rbx+0x210]
    0x20b1629: mov    QWORD PTR [rsp+0x98],rdi
    0x20b1631: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b1636: lea    rdi,[rbx+0x220]
    0x20b163d: mov    QWORD PTR [rsp+0x90],rdi
    0x20b1645: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b164a: lea    rdi,[rbx+0x230]
    0x20b1651: mov    QWORD PTR [rsp+0x88],rdi
    0x20b1659: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b165e: lea    rdi,[rbx+0x240]
    0x20b1665: mov    QWORD PTR [rsp+0x80],rdi
    0x20b166d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b1672: lea    rdi,[rbx+0x250]
    0x20b1679: mov    QWORD PTR [rsp+0x78],rdi
    0x20b167e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b1683: lea    rdi,[rbx+0x260]
    0x20b168a: mov    QWORD PTR [rsp+0x70],rdi
    0x20b168f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b1694: lea    rdi,[rbx+0x270]
    0x20b169b: mov    QWORD PTR [rsp+0x68],rdi
    0x20b16a0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b16a5: lea    rdi,[rbx+0x280]
    0x20b16ac: mov    QWORD PTR [rsp+0x60],rdi
    0x20b16b1: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x20b16b6: lea    rsi,[rip+0xd4b20a]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x20b16bd: lea    rdi,[rsp+0x8]
    0x20b16c2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20b16c7: lea    rdi,[rbx+0x290]
    0x20b16ce: mov    BYTE PTR [rsp+0x28],0x0
    0x20b16d3: lea    rsi,[rsp+0x8]
    0x20b16d8: lea    rcx,[rsp+0x28]
    0x20b16dd: xor    r8d,r8d
    0x20b16e0: mov    QWORD PTR [rsp+0x58],rdi
    0x20b16e5: mov    rdx,rbx
    0x20b16e8: call   1f5dc40 <FAutoVariable<bool, GameCore::AI::Espionage>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x20b16ed: lea    rdi,[rsp+0x8]
    0x20b16f2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b16f7: lea    rdi,[rsp+0x8]
    0x20b16fc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20b1701: mov    QWORD PTR [rsp+0x30],rbp
    0x20b1706: mov    QWORD PTR [rsp+0x38],r13
    0x20b170b: mov    QWORD PTR [rsp+0x40],r12
    0x20b1710: mov    QWORD PTR [rsp+0x48],r15
    0x20b1715: mov    QWORD PTR [rsp+0x50],r14
    0x20b171a: lea    rdi,[rsp+0x28]
    0x20b171f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20b1724: lea    rsi,[rip+0xd588bf]        # 2e09fea <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0xba>
    0x20b172b: lea    rdi,[rsp+0x8]
    0x20b1730: call   1e13c50 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Assign(char const*)@plt>
    0x20b1735: lea    r15,[rip+0xd7b04e]        # 2e2c78a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32a>
    0x20b173c: lea    r12,[rsp+0x28]
    0x20b1741: lea    r13,[rsp+0x8]
    0x20b1746: xor    ebp,ebp
    0x20b1748: nop    DWORD PTR [rax+rax*1+0x0]
    0x20b1750: mov    edi,ebp
    0x20b1752: call   1f342b0 <GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b1757: mov    r14d,eax
    0x20b175a: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b175f: mov    rdi,rax
    0x20b1762: mov    esi,r14d
    0x20b1765: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x20b176a: test   rax,rax
    0x20b176d: je     20b179d
    0x20b176f: mov    rdi,rax
    0x20b1772: call   1ef7370 <GameCore::Definition::UnitOperation::GetTypeName() const@plt>
    0x20b1777: mov    rcx,rax
    0x20b177a: xor    eax,eax
    0x20b177c: mov    rdi,r12
    0x20b177f: mov    rsi,r15
    0x20b1782: mov    rdx,rcx
    0x20b1785: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20b178a: mov    rdi,r12
    0x20b178d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20b1792: mov    rdi,r13
    0x20b1795: mov    rsi,rax
    0x20b1798: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x20b179d: add    ebp,0x1
    0x20b17a0: cmp    ebp,0xb
    0x20b17a3: jb     20b1750
    0x20b17a5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20b17aa: mov    rbp,rax
    0x20b17ad: mov    rax,QWORD PTR [rbp+0x0]
    0x20b17b1: mov    r14,QWORD PTR [rax+0x40]
    0x20b17b5: lea    rdi,[rsp+0x8]
    0x20b17ba: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20b17bf: lea    rdx,[rip+0xd5899a]        # 2e0a160 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x230>
    0x20b17c6: mov    esi,0x20100190
    0x20b17cb: xor    ecx,ecx
    0x20b17cd: mov    rdi,rbp
    0x20b17d0: mov    r8,rax
    0x20b17d3: call   r14
    0x20b17d6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20b17db: mov    rbp,rax
    0x20b17de: mov    rax,QWORD PTR [rbp+0x0]
    0x20b17e2: mov    r14,QWORD PTR [rax+0x28]
    0x20b17e6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20b17eb: mov    rcx,QWORD PTR [rax]
    0x20b17ee: mov    esi,0x10b39140
    0x20b17f3: mov    rdi,rax
    0x20b17f6: call   QWORD PTR [rcx+0x20]
    0x20b17f9: movzx  edx,al
    0x20b17fc: mov    esi,0x20100190
    0x20b1801: mov    rdi,rbp
    0x20b1804: call   r14
    0x20b1807: lea    rdi,[rsp+0x28]
    0x20b180c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b1811: lea    rdi,[rsp+0x8]
    0x20b1816: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b181b: add    rsp,0xd8
    0x20b1822: pop    rbx
    0x20b1823: pop    r12
    0x20b1825: pop    r13
    0x20b1827: pop    r14
    0x20b1829: pop    r15
    0x20b182b: pop    rbp
    0x20b182c: ret
    0x20b182d: mov    QWORD PTR [rsp],rax
    0x20b1831: jmp    20b19a1
    0x20b1836: mov    QWORD PTR [rsp],rax
    0x20b183a: jmp    20b19c4
    0x20b183f: mov    QWORD PTR [rsp],rax
    0x20b1843: lea    rdi,[rsp+0x8]
    0x20b1848: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b184d: jmp    20b19ce
    0x20b1852: mov    QWORD PTR [rsp],rax
    0x20b1856: jmp    20b19ce
    0x20b185b: mov    QWORD PTR [rsp],rax
    0x20b185f: jmp    20b19d8
    0x20b1864: mov    QWORD PTR [rsp],rax
    0x20b1868: jmp    20b19e2
    0x20b186d: mov    QWORD PTR [rsp],rax
    0x20b1871: jmp    20b19ec
    0x20b1876: mov    QWORD PTR [rsp],rax
    0x20b187a: jmp    20b19f6
    0x20b187f: mov    QWORD PTR [rsp],rax
    0x20b1883: jmp    20b1a03
    0x20b1888: mov    QWORD PTR [rsp],rax
    0x20b188c: jmp    20b1a10
    0x20b1891: mov    QWORD PTR [rsp],rax
    0x20b1895: jmp    20b1a1d
    0x20b189a: mov    QWORD PTR [rsp],rax
    0x20b189e: jmp    20b1a2a
    0x20b18a3: mov    QWORD PTR [rsp],rax
    0x20b18a7: jmp    20b1a37
    0x20b18ac: mov    QWORD PTR [rsp],rax
    0x20b18b0: jmp    20b1a44
    0x20b18b5: mov    QWORD PTR [rsp],rax
    0x20b18b9: jmp    20b1a51
    0x20b18be: mov    QWORD PTR [rsp],rax
    0x20b18c2: jmp    20b1a5e
    0x20b18c7: mov    QWORD PTR [rsp],rax
    0x20b18cb: jmp    20b1a6b
    0x20b18d0: mov    QWORD PTR [rsp],rax
    0x20b18d4: lea    rdi,[rsp+0x8]
    0x20b18d9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b18de: jmp    20b1a78
    0x20b18e3: mov    QWORD PTR [rsp],rax
    0x20b18e7: jmp    20b1a78
    0x20b18ec: mov    QWORD PTR [rsp],rax
    0x20b18f0: lea    rdi,[rsp+0x8]
    0x20b18f5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b18fa: jmp    20b1a85
    0x20b18ff: mov    QWORD PTR [rsp],rax
    0x20b1903: jmp    20b1a85
    0x20b1908: mov    QWORD PTR [rsp],rax
    0x20b190c: lea    rdi,[rsp+0x8]
    0x20b1911: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1916: jmp    20b1a8d
    0x20b191b: mov    QWORD PTR [rsp],rax
    0x20b191f: jmp    20b1a8d
    0x20b1924: mov    rbp,rax
    0x20b1927: lea    rdi,[rsp+0x8]
    0x20b192c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1931: jmp    20b1a99
    0x20b1936: mov    rbp,rax
    0x20b1939: jmp    20b1a99
    0x20b193e: mov    rbp,rax
    0x20b1941: jmp    20b1aa1
    0x20b1946: mov    rbp,rax
    0x20b1949: lea    rdi,[rsp+0x8]
    0x20b194e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1953: jmp    20b1aa9
    0x20b1958: mov    rbp,rax
    0x20b195b: jmp    20b1aa9
    0x20b1960: mov    rbp,rax
    0x20b1963: lea    rdi,[rsp+0x8]
    0x20b1968: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b196d: jmp    20b1ab1
    0x20b1972: mov    rbp,rax
    0x20b1975: jmp    20b1ab1
    0x20b197a: jmp    20b1993
    0x20b197c: mov    rbp,rax
    0x20b197f: lea    rdi,[rsp+0x8]
    0x20b1984: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b1989: mov    rdi,rbp
    0x20b198c: call   1f76d40 <_Unwind_Resume@plt>
    0x20b1991: jmp    20b1993
    0x20b1993: mov    QWORD PTR [rsp],rax
    0x20b1997: lea    rdi,[rsp+0x28]
    0x20b199c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b19a1: mov    r14,QWORD PTR [rsp+0x50]
    0x20b19a6: mov    r15,QWORD PTR [rsp+0x48]
    0x20b19ab: mov    r12,QWORD PTR [rsp+0x40]
    0x20b19b0: mov    r13,QWORD PTR [rsp+0x38]
    0x20b19b5: mov    rbp,QWORD PTR [rsp+0x30]
    0x20b19ba: lea    rdi,[rsp+0x8]
    0x20b19bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b19c4: mov    rdi,QWORD PTR [rsp+0x58]
    0x20b19c9: call   1f35fe0 <FAutoVariable<bool, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b19ce: mov    rdi,QWORD PTR [rsp+0x60]
    0x20b19d3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b19d8: mov    rdi,QWORD PTR [rsp+0x68]
    0x20b19dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b19e2: mov    rdi,QWORD PTR [rsp+0x70]
    0x20b19e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b19ec: mov    rdi,QWORD PTR [rsp+0x78]
    0x20b19f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b19f6: mov    rdi,QWORD PTR [rsp+0x80]
    0x20b19fe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a03: mov    rdi,QWORD PTR [rsp+0x88]
    0x20b1a0b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a10: mov    rdi,QWORD PTR [rsp+0x90]
    0x20b1a18: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a1d: mov    rdi,QWORD PTR [rsp+0x98]
    0x20b1a25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a2a: mov    rdi,QWORD PTR [rsp+0xa0]
    0x20b1a32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a37: mov    rdi,QWORD PTR [rsp+0xa8]
    0x20b1a3f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a44: mov    rdi,QWORD PTR [rsp+0xb0]
    0x20b1a4c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a51: mov    rdi,QWORD PTR [rsp+0xb8]
    0x20b1a59: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a5e: mov    rdi,QWORD PTR [rsp+0xc0]
    0x20b1a66: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1a6b: mov    rdi,QWORD PTR [rsp+0xc8]
    0x20b1a73: call   1eb46a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1a78: mov    rdi,QWORD PTR [rsp+0xd0]
    0x20b1a80: call   1eb46a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1a85: mov    rdi,rbp
    0x20b1a88: call   1eb46a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1a8d: mov    rdi,r13
    0x20b1a90: call   1e66410 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1a95: mov    rbp,QWORD PTR [rsp]
    0x20b1a99: mov    rdi,r12
    0x20b1a9c: call   1e147b0 <Platform::Job::~Job()@plt>
    0x20b1aa1: mov    rdi,r15
    0x20b1aa4: call   1e6de00 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1aa9: mov    rdi,r14
    0x20b1aac: call   1e6a700 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1ab1: mov    rdi,rbx
    0x20b1ab4: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x20b1ab9: mov    rdi,rbp
    0x20b1abc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b1410";
}
// XP2 pending 0x20b1b30
GameCore::AI::Espionage::~Espionage() {
    /* XP2 assembly
    0x20b1b30: push   rbx
    0x20b1b31: mov    rbx,rdi
    0x20b1b34: lea    rdi,[rbx+0x290]
    0x20b1b3b: call   1f35fe0 <FAutoVariable<bool, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1b40: lea    rdi,[rbx+0x280]
    0x20b1b47: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b4c: lea    rdi,[rbx+0x270]
    0x20b1b53: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b58: lea    rdi,[rbx+0x260]
    0x20b1b5f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b64: lea    rdi,[rbx+0x250]
    0x20b1b6b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b70: lea    rdi,[rbx+0x240]
    0x20b1b77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b7c: lea    rdi,[rbx+0x230]
    0x20b1b83: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b88: lea    rdi,[rbx+0x220]
    0x20b1b8f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1b94: lea    rdi,[rbx+0x210]
    0x20b1b9b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1ba0: lea    rdi,[rbx+0x200]
    0x20b1ba7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1bac: lea    rdi,[rbx+0x1f0]
    0x20b1bb3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1bb8: lea    rdi,[rbx+0x1e0]
    0x20b1bbf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1bc4: lea    rdi,[rbx+0x1d0]
    0x20b1bcb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1bd0: lea    rdi,[rbx+0x1c0]
    0x20b1bd7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20b1bdc: lea    rdi,[rbx+0x198]
    0x20b1be3: call   1eb46a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1be8: lea    rdi,[rbx+0x170]
    0x20b1bef: call   1eb46a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1bf4: lea    rdi,[rbx+0x148]
    0x20b1bfb: call   1eb46a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1c00: lea    rdi,[rbx+0x120]
    0x20b1c07: call   1e66410 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1c0c: lea    rdi,[rbx+0xe8]
    0x20b1c13: call   1e147b0 <Platform::Job::~Job()@plt>
    0x20b1c18: lea    rdi,[rbx+0xc0]
    0x20b1c1f: call   1e6de00 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1c24: lea    rdi,[rbx+0xa8]
    0x20b1c2b: call   1e6a700 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Espionage>::~FAutoVariable()@plt>
    0x20b1c30: mov    rdi,rbx
    0x20b1c33: pop    rbx
    0x20b1c34: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x20b1b30";
}
// XP2 pending 0x20b1c40
bool GameCore::AI::Espionage::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20b1c40: push   rbx
    0x20b1c41: sub    rsp,0x10
    0x20b1c45: mov    rbx,rdi
    0x20b1c48: cmp    BYTE PTR [rbx+0x98],0x0
    0x20b1c4f: jne    20b1ceb
    0x20b1c55: mov    QWORD PTR [rbx+0xa0],rsi
    0x20b1c5c: mov    BYTE PTR [rsp+0xb],0x0
    0x20b1c61: lea    rdi,[rbx+0x290]
    0x20b1c68: lea    rsi,[rsp+0xb]
    0x20b1c6d: call   1f2af80 <FAutoVariable<bool, GameCore::AI::Espionage>::operator=(bool&&)@plt>
    0x20b1c72: mov    rdi,rbx
    0x20b1c75: call   1eb5c70 <GameCore::AI::Espionage::InitArchive()@plt>
    0x20b1c7a: mov    rdi,rbx
    0x20b1c7d: call   1f44a10 <GameCore::AI::Espionage::InitializeSignals()@plt>
    0x20b1c82: lea    rdi,[rbx+0x120]
    0x20b1c89: call   1f89720 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b1c8e: mov    rdi,rax
    0x20b1c91: call   1fb4560 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20b1c96: lea    rdi,[rbx+0x148]
    0x20b1c9d: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b1ca2: mov    rdi,rax
    0x20b1ca5: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20b1caa: lea    rdi,[rbx+0x170]
    0x20b1cb1: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b1cb6: mov    rdi,rax
    0x20b1cb9: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20b1cbe: lea    rdi,[rbx+0x198]
    0x20b1cc5: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b1cca: mov    DWORD PTR [rsp+0xc],0x0
    0x20b1cd2: lea    rdx,[rsp+0xc]
    0x20b1cd7: mov    esi,0xb
    0x20b1cdc: mov    rdi,rax
    0x20b1cdf: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x20b1ce4: mov    BYTE PTR [rbx+0x98],0x1
    0x20b1ceb: mov    al,0x1
    0x20b1ced: add    rsp,0x10
    0x20b1cf1: pop    rbx
    0x20b1cf2: ret
    */
    throw "TODO: reconstruct 0x20b1c40";
}
// XP2 pending 0x20b1d00
void GameCore::AI::Espionage::Uninitialize() {
    /* XP2 assembly
    0x20b1d00: push   rbx
    0x20b1d01: mov    rbx,rdi
    0x20b1d04: cmp    BYTE PTR [rbx+0x98],0x0
    0x20b1d0b: je     20b1db6
    0x20b1d11: lea    rdi,[rbx+0x1c0]
    0x20b1d18: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d1d: lea    rdi,[rbx+0x1e0]
    0x20b1d24: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d29: lea    rdi,[rbx+0x1d0]
    0x20b1d30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d35: lea    rdi,[rbx+0x1f0]
    0x20b1d3c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d41: lea    rdi,[rbx+0x200]
    0x20b1d48: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d4d: lea    rdi,[rbx+0x210]
    0x20b1d54: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d59: lea    rdi,[rbx+0x220]
    0x20b1d60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d65: lea    rdi,[rbx+0x230]
    0x20b1d6c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d71: lea    rdi,[rbx+0x240]
    0x20b1d78: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d7d: lea    rdi,[rbx+0x250]
    0x20b1d84: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d89: lea    rdi,[rbx+0x270]
    0x20b1d90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1d95: lea    rdi,[rbx+0x260]
    0x20b1d9c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x20b1da1: mov    BYTE PTR [rbx+0x98],0x0
    0x20b1da8: mov    esi,0xffffffff
    0x20b1dad: mov    rdi,rbx
    0x20b1db0: pop    rbx
    0x20b1db1: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x20b1db6: pop    rbx
    0x20b1db7: ret
    */
    throw "TODO: reconstruct 0x20b1d00";
}
// XP2 pending 0x20b1dc0
GameCore::PlayerTypes GameCore::AI::Espionage::GetOwner() const {
    /* XP2 assembly
    0x20b1dc0: mov    rdi,QWORD PTR [rdi+0xa0]
    0x20b1dc7: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x20b1dc0";
}
// XP2 pending 0x20b1dd0
GameCore::AI::EspionageAct GameCore::AI::Espionage::GetBestOpFor(GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const {
    /* XP2 assembly
    0x20b1dd0: push   rbp
    0x20b1dd1: push   r15
    0x20b1dd3: push   r14
    0x20b1dd5: push   r13
    0x20b1dd7: push   r12
    0x20b1dd9: push   rbx
    0x20b1dda: sub    rsp,0x78
    0x20b1dde: mov    rbp,rdx
    0x20b1de1: mov    QWORD PTR [rsp+0x48],rsi
    0x20b1de6: mov    rbx,rdi
    0x20b1de9: lea    rdi,[rsp+0x10]
    0x20b1dee: xor    esi,esi
    0x20b1df0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b1df5: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20b1dfc: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20b1e01: lea    rdi,[rsp+0x30]
    0x20b1e06: mov    rsi,rax
    0x20b1e09: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20b1e0e: add    rbx,0xd0
    0x20b1e15: mov    rdi,rbx
    0x20b1e18: call   1e25fd0 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20b1e1d: mov    r15,rax
    0x20b1e20: mov    rdi,rbx
    0x20b1e23: call   1ee1d60 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20b1e28: mov    QWORD PTR [rsp+0x40],rax
    0x20b1e2d: cmp    r15,rax
    0x20b1e30: je     20b2022
    0x20b1e36: mov    QWORD PTR [rsp+0x50],rbp
    0x20b1e3b: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x20b1e43: lea    r14,[rsp+0x28]
    0x20b1e48: nop    DWORD PTR [rax+rax*1+0x0]
    0x20b1e50: mov    rdi,r15
    0x20b1e53: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b1e58: mov    rdi,rax
    0x20b1e5b: mov    rbx,QWORD PTR [rsp+0x48]
    0x20b1e60: mov    rsi,rbx
    0x20b1e63: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x20b1e68: test   al,al
    0x20b1e6a: je     20b2011
    0x20b1e70: mov    rdi,rbx
    0x20b1e73: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20b1e78: mov    QWORD PTR [rsp+0x58],rax
    0x20b1e7d: test   rax,rax
    0x20b1e80: je     20b2011
    0x20b1e86: xor    ebp,ebp
    0x20b1e88: lea    rbx,[rsp+0x10]
    0x20b1e8d: mov    QWORD PTR [rsp+0x38],r15
    0x20b1e92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b1ea0: mov    rdi,r14
    0x20b1ea3: mov    rsi,r15
    0x20b1ea6: mov    edx,ebp
    0x20b1ea8: call   1e9dbb0 <GameCore::AI::EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct) const@plt>
    0x20b1ead: mov    rdi,r14
    0x20b1eb0: mov    rsi,rbx
    0x20b1eb3: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b1eb8: test   al,al
    0x20b1eba: je     20b2005
    0x20b1ec0: mov    edi,ebp
    0x20b1ec2: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b1ec7: mov    ebx,eax
    0x20b1ec9: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b1ece: mov    r15,rax
    0x20b1ed1: mov    r12,QWORD PTR [rsp+0x58]
    0x20b1ed6: mov    rdi,r12
    0x20b1ed9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b1ede: mov    QWORD PTR [rsp],rax
    0x20b1ee2: mov    edx,0x4
    0x20b1ee7: xor    r9d,r9d
    0x20b1eea: lea    r14,[rsp+0x18]
    0x20b1eef: lea    r13,[rsp+0x20]
    0x20b1ef4: mov    rdi,r13
    0x20b1ef7: mov    rsi,r15
    0x20b1efa: mov    ecx,ebx
    0x20b1efc: mov    r15,QWORD PTR [rsp+0x50]
    0x20b1f01: mov    r8,r15
    0x20b1f04: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x20b1f09: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b1f0e: mov    r13,rax
    0x20b1f11: mov    rdi,r12
    0x20b1f14: mov    r12d,ebx
    0x20b1f17: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b1f1c: mov    QWORD PTR [rsp],rax
    0x20b1f20: mov    edx,0x5
    0x20b1f25: xor    r9d,r9d
    0x20b1f28: mov    rdi,r14
    0x20b1f2b: mov    rsi,r13
    0x20b1f2e: lea    rbx,[rsp+0x10]
    0x20b1f33: mov    ecx,r12d
    0x20b1f36: mov    r8,r15
    0x20b1f39: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x20b1f3e: lea    r13,[rsp+0x70]
    0x20b1f43: mov    rdi,r13
    0x20b1f46: lea    rsi,[rsp+0x20]
    0x20b1f4b: mov    rdx,r14
    0x20b1f4e: lea    r14,[rsp+0x28]
    0x20b1f53: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20b1f58: mov    rdi,r14
    0x20b1f5b: mov    rsi,r13
    0x20b1f5e: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20b1f63: mov    rdi,r14
    0x20b1f66: mov    rsi,rbx
    0x20b1f69: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b1f6e: test   al,al
    0x20b1f70: je     20b2000
    0x20b1f76: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b1f7b: mov    rdi,rax
    0x20b1f7e: mov    esi,r12d
    0x20b1f81: mov    rdx,r15
    0x20b1f84: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x20b1f89: mov    ebx,eax
    0x20b1f8b: lea    r12,[rsp+0x68]
    0x20b1f90: mov    rdi,r12
    0x20b1f93: mov    rsi,r14
    0x20b1f96: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b1f9b: lea    r13,[rsp+0x60]
    0x20b1fa0: mov    rdi,r13
    0x20b1fa3: lea    rsi,[rsp+0x30]
    0x20b1fa8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b1fad: lea    r15,[rsp+0x18]
    0x20b1fb2: mov    rdi,r15
    0x20b1fb5: mov    rsi,r12
    0x20b1fb8: mov    rdx,r13
    0x20b1fbb: mov    ecx,ebx
    0x20b1fbd: lea    rbx,[rsp+0x10]
    0x20b1fc2: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20b1fc7: mov    rdi,r14
    0x20b1fca: mov    rsi,r15
    0x20b1fcd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b1fd2: mov    rdi,r14
    0x20b1fd5: mov    rsi,rbx
    0x20b1fd8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b1fdd: test   al,al
    0x20b1fdf: mov    r15,QWORD PTR [rsp+0x38]
    0x20b1fe4: je     20b2005
    0x20b1fe6: mov    rdi,rbx
    0x20b1fe9: mov    rsi,r14
    0x20b1fec: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b1ff1: mov    DWORD PTR [rsp+0x14],ebp
    0x20b1ff5: jmp    20b2005
    0x20b1ff7: nop    WORD PTR [rax+rax*1+0x0]
    0x20b2000: mov    r15,QWORD PTR [rsp+0x38]
    0x20b2005: add    ebp,0x1
    0x20b2008: cmp    ebp,0xb
    0x20b200b: jne    20b1ea0
    0x20b2011: add    r15,0x38
    0x20b2015: cmp    r15,QWORD PTR [rsp+0x40]
    0x20b201a: jne    20b1e50
    0x20b2020: jmp    20b202a
    0x20b2022: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x20b202a: mov    eax,DWORD PTR [rsp+0x14]
    0x20b202e: add    rsp,0x78
    0x20b2032: pop    rbx
    0x20b2033: pop    r12
    0x20b2035: pop    r13
    0x20b2037: pop    r14
    0x20b2039: pop    r15
    0x20b203b: pop    rbp
    0x20b203c: ret
    */
    throw "TODO: reconstruct 0x20b1dd0";
}
// XP2 pending 0x20b2040
void GameCore::AI::Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x20b2040: push   rbp
    0x20b2041: push   r15
    0x20b2043: push   r14
    0x20b2045: push   r13
    0x20b2047: push   r12
    0x20b2049: push   rbx
    0x20b204a: sub    rsp,0x198
    0x20b2051: mov    ebx,edx
    0x20b2053: mov    r12,rdi
    0x20b2056: cmp    DWORD PTR [r12+0xb8],esi
    0x20b205e: jne    20b29cb
    0x20b2064: mov    rdi,QWORD PTR [r12+0xa0]
    0x20b206c: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20b2071: test   al,al
    0x20b2073: jne    20b29cb
    0x20b2079: test   bl,bl
    0x20b207b: je     20b29cb
    0x20b2081: mov    rdi,QWORD PTR [r12+0xa0]
    0x20b2089: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20b208e: lea    rdi,[rsp+0x88]
    0x20b2096: mov    rsi,rax
    0x20b2099: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20b209e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b20a3: mov    rdi,rax
    0x20b20a6: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20b20ab: mov    rdi,rax
    0x20b20ae: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x20b20b3: mov    QWORD PTR [rsp+0xa8],rax
    0x20b20bb: call   1ef89c0 <GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql()@plt>
    0x20b20c0: mov    QWORD PTR [rsp+0xa0],rax
    0x20b20c8: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20b20cd: mov    rcx,QWORD PTR [rax]
    0x20b20d0: mov    esi,0x20100190
    0x20b20d5: mov    rdi,rax
    0x20b20d8: call   QWORD PTR [rcx+0x48]
    0x20b20db: mov    r13,rax
    0x20b20de: test   r13,r13
    0x20b20e1: mov    QWORD PTR [rsp+0x38],r12
    0x20b20e6: je     20b227d
    0x20b20ec: mov    rax,QWORD PTR [r13+0x0]
    0x20b20f0: mov    rdi,r13
    0x20b20f3: call   QWORD PTR [rax+0x38]
    0x20b20f6: test   al,al
    0x20b20f8: je     20b227d
    0x20b20fe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b2103: mov    rdi,rax
    0x20b2106: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20b210b: mov    DWORD PTR [rsp+0x30],eax
    0x20b210f: lea    rbx,[r12+0xd0]
    0x20b2117: mov    rdi,rbx
    0x20b211a: call   1e25fd0 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20b211f: mov    r14,rax
    0x20b2122: mov    rdi,rbx
    0x20b2125: call   1ee1d60 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20b212a: mov    rbx,rax
    0x20b212d: cmp    r14,rbx
    0x20b2130: je     20b227d
    0x20b2136: mov    rdi,r14
    0x20b2139: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b213e: mov    rdi,rax
    0x20b2141: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20b2146: mov    r15,rax
    0x20b2149: test   r15,r15
    0x20b214c: je     20b2270
    0x20b2152: lea    rdi,[rsp+0xb8]
    0x20b215a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20b215f: lea    rdi,[rsp+0x48]
    0x20b2164: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20b2169: mov    rdi,r14
    0x20b216c: call   1eb8bb0 <GameCore::AI::EspionageCityAnalysis::begin() const@plt>
    0x20b2171: mov    rbp,rax
    0x20b2174: mov    rdi,r14
    0x20b2177: call   1e309b0 <GameCore::AI::EspionageCityAnalysis::end() const@plt>
    0x20b217c: mov    r12,rax
    0x20b217f: cmp    rbp,r12
    0x20b2182: je     20b21d2
    0x20b2184: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b2190: mov    rdi,rbp
    0x20b2193: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x20b2198: cvtss2sd xmm0,xmm0
    0x20b219c: mov    al,0x1
    0x20b219e: lea    rdi,[rsp+0x48]
    0x20b21a3: lea    rsi,[rip+0xd76038]        # 2e281e2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3a2>
    0x20b21aa: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20b21af: lea    rdi,[rsp+0x48]
    0x20b21b4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20b21b9: lea    rdi,[rsp+0xb8]
    0x20b21c1: mov    rsi,rax
    0x20b21c4: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x20b21c9: add    rbp,0x4
    0x20b21cd: cmp    r12,rbp
    0x20b21d0: jne    20b2190
    0x20b21d2: lea    rdi,[rsp+0x20]
    0x20b21d7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20b21dc: mov    rax,QWORD PTR [rsp+0x38]
    0x20b21e1: mov    rdi,QWORD PTR [rax+0xa0]
    0x20b21e8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b21ed: mov    r12d,eax
    0x20b21f0: mov    rax,QWORD PTR [r15]
    0x20b21f3: mov    rdi,r15
    0x20b21f6: call   QWORD PTR [rax+0x30]
    0x20b21f9: mov    rbp,rax
    0x20b21fc: xor    eax,eax
    0x20b21fe: lea    rdi,[rsp+0x20]
    0x20b2203: lea    rsi,[rip+0xd51f93]        # 2e0419d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5fd>
    0x20b220a: mov    edx,DWORD PTR [rsp+0x30]
    0x20b220e: mov    ecx,r12d
    0x20b2211: mov    r8,rbp
    0x20b2214: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x20b2219: lea    rdi,[rsp+0x20]
    0x20b221e: lea    rsi,[rsp+0xb8]
    0x20b2226: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20b222b: mov    rax,QWORD PTR [r13+0x0]
    0x20b222f: mov    rbp,QWORD PTR [rax+0x10]
    0x20b2233: lea    rdi,[rsp+0x20]
    0x20b2238: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20b223d: mov    rcx,rax
    0x20b2240: xor    eax,eax
    0x20b2242: mov    rdi,r13
    0x20b2245: mov    rsi,rcx
    0x20b2248: call   rbp
    0x20b224a: lea    rdi,[rsp+0x20]
    0x20b224f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b2254: lea    rdi,[rsp+0x48]
    0x20b2259: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b225e: lea    rdi,[rsp+0xb8]
    0x20b2266: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b226b: mov    r12,QWORD PTR [rsp+0x38]
    0x20b2270: add    r14,0x38
    0x20b2274: cmp    r14,rbx
    0x20b2277: jne    20b2136
    0x20b227d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20b2282: mov    rdi,rax
    0x20b2285: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20b228a: mov    r14d,eax
    0x20b228d: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20b2292: mov    rdi,rax
    0x20b2295: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b229a: mov    esi,0x1
    0x20b229f: mov    rdi,rax
    0x20b22a2: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x20b22a7: mov    ebx,eax
    0x20b22a9: lea    r12,[r12+0x180]
    0x20b22b1: mov    rdi,r12
    0x20b22b4: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b22b9: test   eax,eax
    0x20b22bb: je     20b23c7
    0x20b22c1: sub    r14d,ebx
    0x20b22c4: mov    rax,QWORD PTR [rsp+0x38]
    0x20b22c9: lea    rcx,[rax+0x170]
    0x20b22d0: mov    QWORD PTR [rsp+0x30],rcx
    0x20b22d5: lea    rcx,[rax+0x120]
    0x20b22dc: mov    QWORD PTR [rsp+0x28],rcx
    0x20b22e1: lea    r15,[rax+0x148]
    0x20b22e8: xor    r13d,r13d
    0x20b22eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20b22f0: mov    rdi,r12
    0x20b22f3: mov    rsi,r13
    0x20b22f6: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20b22fb: cmp    DWORD PTR [rax],r14d
    0x20b22fe: jge    20b23b0
    0x20b2304: mov    rbx,QWORD PTR [rsp+0x28]
    0x20b2309: mov    rdi,rbx
    0x20b230c: call   1f89720 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2311: mov    ebp,r14d
    0x20b2314: mov    r14,rax
    0x20b2317: mov    rdi,rbx
    0x20b231a: call   1f89720 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b231f: mov    rdi,rax
    0x20b2322: mov    esi,r13d
    0x20b2325: call   1ef4c60 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20b232a: mov    rdi,r14
    0x20b232d: mov    r14d,ebp
    0x20b2330: mov    rsi,rax
    0x20b2333: call   1ebd880 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Player::CityID*)@plt>
    0x20b2338: mov    rdi,r15
    0x20b233b: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2340: mov    rbx,rax
    0x20b2343: mov    rdi,r15
    0x20b2346: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b234b: mov    rdi,rax
    0x20b234e: mov    esi,r13d
    0x20b2351: call   1f66600 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20b2356: mov    rdi,rbx
    0x20b2359: mov    rsi,rax
    0x20b235c: call   1e99b90 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::erase(int*)@plt>
    0x20b2361: mov    rbp,QWORD PTR [rsp+0x30]
    0x20b2366: mov    rdi,rbp
    0x20b2369: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b236e: mov    rbx,rax
    0x20b2371: mov    rdi,rbp
    0x20b2374: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2379: mov    rdi,rax
    0x20b237c: mov    esi,r13d
    0x20b237f: call   1f66600 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::get_iterator(unsigned int) const@plt>
    0x20b2384: mov    rdi,rbx
    0x20b2387: mov    rsi,rax
    0x20b238a: call   1e99b90 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::erase(int*)@plt>
    0x20b238f: mov    rdi,r12
    0x20b2392: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b2397: mov    r13d,0x0
    0x20b239d: test   eax,eax
    0x20b239f: jne    20b22f0
    0x20b23a5: jmp    20b23c7
    0x20b23a7: nop    WORD PTR [rax+rax*1+0x0]
    0x20b23b0: add    r13,0x1
    0x20b23b4: mov    rdi,r12
    0x20b23b7: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b23bc: mov    eax,eax
    0x20b23be: cmp    r13,rax
    0x20b23c1: jb     20b22f0
    0x20b23c7: mov    r12,QWORD PTR [rsp+0x38]
    0x20b23cc: mov    rdi,QWORD PTR [r12+0xa0]
    0x20b23d4: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x20b23d9: mov    rbx,rax
    0x20b23dc: mov    rdi,rbx
    0x20b23df: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x20b23e4: mov    QWORD PTR [rsp+0x20],rax
    0x20b23e9: mov    rdi,rbx
    0x20b23ec: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x20b23f1: mov    QWORD PTR [rsp+0x98],rax
    0x20b23f9: lea    rdi,[rsp+0x20]
    0x20b23fe: lea    rsi,[rsp+0x98]
    0x20b2406: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x20b240b: test   al,al
    0x20b240d: je     20b29cb
    0x20b2413: lea    r13,[r12+0xd0]
    0x20b241b: lea    rbp,[rsp+0x20]
    0x20b2420: lea    r14,[rsp+0x98]
    0x20b2428: lea    rbx,[rsp+0x10]
    0x20b242d: nop    DWORD PTR [rax]
    0x20b2430: mov    rdi,rbp
    0x20b2433: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x20b2438: mov    r15,rax
    0x20b243b: mov    rdi,r15
    0x20b243e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20b2443: cmp    eax,0xffffffff
    0x20b2446: je     20b29b0
    0x20b244c: mov    rdi,r15
    0x20b244f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20b2454: test   al,al
    0x20b2456: jne    20b29b0
    0x20b245c: mov    rdi,r15
    0x20b245f: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20b2464: cmp    eax,0xffffffff
    0x20b2467: jne    20b29b0
    0x20b246d: mov    rdi,r15
    0x20b2470: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x20b2475: mov    rdi,rax
    0x20b2478: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x20b247d: test   al,al
    0x20b247f: je     20b29b0
    0x20b2485: mov    rdi,r15
    0x20b2488: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20b248d: test   rax,rax
    0x20b2490: je     20b29b0
    0x20b2496: mov    rdi,r15
    0x20b2499: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x20b249e: mov    rdi,rax
    0x20b24a1: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x20b24a6: test   al,al
    0x20b24a8: mov    QWORD PTR [rsp+0x90],r13
    0x20b24b0: je     20b2717
    0x20b24b6: mov    rdi,r15
    0x20b24b9: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x20b24be: mov    QWORD PTR [rsp+0x30],rax
    0x20b24c3: xor    esi,esi
    0x20b24c5: mov    rdi,rbx
    0x20b24c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b24cd: mov    rdi,QWORD PTR [r12+0xa0]
    0x20b24d5: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20b24da: lea    rdi,[rsp+0x40]
    0x20b24df: mov    rsi,rax
    0x20b24e2: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20b24e7: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x20b24ec: mov    rbx,rax
    0x20b24ef: mov    rdi,rbx
    0x20b24f2: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x20b24f7: mov    r13,rax
    0x20b24fa: mov    rdi,rbx
    0x20b24fd: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x20b2502: mov    QWORD PTR [rsp+0x68],rax
    0x20b2507: cmp    r13,rax
    0x20b250a: je     20b2705
    0x20b2510: mov    DWORD PTR [rsp+0x44],0xffffffff
    0x20b2518: lea    rbx,[rsp+0x48]
    0x20b251d: mov    rdi,QWORD PTR [r13+0x0]
    0x20b2521: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x20b2526: xor    edx,edx
    0x20b2528: mov    rdi,QWORD PTR [rsp+0x30]
    0x20b252d: mov    DWORD PTR [rsp+0x28],eax
    0x20b2531: mov    esi,eax
    0x20b2533: call   1e0ec10 <GameCore::Unit::Experience::CanEarnPromotion(GameCore::UnitPromotionTypes, bool) const@plt>
    0x20b2538: test   al,al
    0x20b253a: je     20b2688
    0x20b2540: mov    rdi,QWORD PTR [r13+0x0]
    0x20b2544: call   1fa20c0 <GameCore::Definition::UnitPromotion::GetUnitPromotionType() const@plt>
    0x20b2549: lea    rdi,[rsp+0xb8]
    0x20b2551: mov    rsi,QWORD PTR [rsp+0xa8]
    0x20b2559: mov    rdx,QWORD PTR [rsp+0xa0]
    0x20b2561: mov    rcx,rax
    0x20b2564: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x20b2569: mov    rdi,rbx
    0x20b256c: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20b2571: mov    rax,QWORD PTR [rsp+0xc0]
    0x20b2579: sub    rax,QWORD PTR [rsp+0xb8]
    0x20b2581: shr    rax,0x4
    0x20b2585: mov    esi,eax
    0x20b2587: mov    rdi,rbx
    0x20b258a: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20b258f: mov    QWORD PTR [rsp+0x60],r13
    0x20b2594: mov    rbx,QWORD PTR [rsp+0xb8]
    0x20b259c: mov    r12,QWORD PTR [rsp+0xc0]
    0x20b25a4: cmp    rbx,r12
    0x20b25a7: je     20b25e9
    0x20b25a9: nop    DWORD PTR [rax+0x0]
    0x20b25b0: lea    rdi,[rsp+0x48]
    0x20b25b5: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x20b25ba: mov    r13,rax
    0x20b25bd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b25c2: mov    rdi,rax
    0x20b25c5: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b25ca: mov    rdi,rax
    0x20b25cd: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x20b25d2: mov    rdi,rax
    0x20b25d5: mov    rsi,rbx
    0x20b25d8: mov    rdx,r13
    0x20b25db: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20b25e0: add    rbx,0x10
    0x20b25e4: cmp    r12,rbx
    0x20b25e7: jne    20b25b0
    0x20b25e9: lea    r13,[rsp+0xb0]
    0x20b25f1: mov    rdi,r13
    0x20b25f4: lea    rsi,[rsp+0x40]
    0x20b25f9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b25fe: mov    r12,QWORD PTR [rsp+0x38]
    0x20b2603: lea    rbx,[rsp+0x48]
    0x20b2608: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b260d: mov    rdi,rax
    0x20b2610: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b2615: xor    esi,esi
    0x20b2617: mov    rdi,rax
    0x20b261a: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x20b261f: mov    QWORD PTR [rsp],rbx
    0x20b2623: xor    ecx,ecx
    0x20b2625: lea    rdi,[rsp+0x18]
    0x20b262a: mov    esi,DWORD PTR [rsp+0x28]
    0x20b262e: mov    rdx,r13
    0x20b2631: mov    r8d,eax
    0x20b2634: mov    r9,r15
    0x20b2637: call   1e176d0 <GameCore::AI::ValueManager::Value(GameCore::UnitPromotionTypes, FixedPointT<8u>, int, int, GameCore::Unit::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20b263c: lea    rdi,[rsp+0x18]
    0x20b2641: lea    r13,[rsp+0x10]
    0x20b2646: mov    rsi,r13
    0x20b2649: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b264e: test   al,al
    0x20b2650: je     20b2669
    0x20b2652: lea    rdi,[rsp+0x10]
    0x20b2657: lea    rsi,[rsp+0x18]
    0x20b265c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b2661: mov    eax,DWORD PTR [rsp+0x28]
    0x20b2665: mov    DWORD PTR [rsp+0x44],eax
    0x20b2669: mov    rdi,rbx
    0x20b266c: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20b2671: lea    rdi,[rsp+0xb8]
    0x20b2679: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20b267e: lea    rbp,[rsp+0x20]
    0x20b2683: mov    r13,QWORD PTR [rsp+0x60]
    0x20b2688: add    r13,0x8
    0x20b268c: cmp    r13,QWORD PTR [rsp+0x68]
    0x20b2691: jne    20b251d
    0x20b2697: mov    r13d,DWORD PTR [rsp+0x44]
    0x20b269c: cmp    r13d,0xffffffff
    0x20b26a0: je     20b2705
    0x20b26a2: lea    rbx,[rsp+0xb8]
    0x20b26aa: mov    rdi,rbx
    0x20b26ad: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x20b26b2: mov    edi,r13d
    0x20b26b5: mov    rsi,rbx
    0x20b26b8: call   1f98f40 <GameCore::Unit::Commands::Promote::MakeRequests(GameCore::UnitPromotionTypes, GameCore::Unit::Commands::Request*)@plt>
    0x20b26bd: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20b26c2: mov    rbx,QWORD PTR [rax]
    0x20b26c5: xor    ecx,ecx
    0x20b26c7: xor    r8d,r8d
    0x20b26ca: mov    rdi,rax
    0x20b26cd: mov    rsi,r15
    0x20b26d0: lea    rdx,[rsp+0xb8]
    0x20b26d8: call   QWORD PTR [rbx+0x50]
    0x20b26db: test   al,al
    0x20b26dd: je     20b26f8
    0x20b26df: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x20b26e4: mov    rcx,QWORD PTR [rax]
    0x20b26e7: mov    rdi,rax
    0x20b26ea: mov    rsi,r15
    0x20b26ed: lea    rdx,[rsp+0xb8]
    0x20b26f5: call   QWORD PTR [rcx+0x60]
    0x20b26f8: lea    rdi,[rsp+0xb8]
    0x20b2700: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x20b2705: mov    r13,QWORD PTR [rsp+0x90]
    0x20b270d: lea    rbx,[rsp+0x10]
    0x20b2712: jmp    20b29a0
    0x20b2717: lea    rdi,[rsp+0xb8]
    0x20b271f: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x20b2724: mov    rdi,r15
    0x20b2727: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x20b272c: lea    r12,[rsp+0x48]
    0x20b2731: mov    DWORD PTR [rsp+0x48],eax
    0x20b2735: lea    rdi,[rsp+0x150]
    0x20b273d: mov    rsi,r12
    0x20b2740: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x20b2745: xor    esi,esi
    0x20b2747: mov    rdi,r12
    0x20b274a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b274f: mov    r12,QWORD PTR [rsp+0x38]
    0x20b2754: mov    rdi,r13
    0x20b2757: call   1e25fd0 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20b275c: mov    rdi,r13
    0x20b275f: mov    rbx,rax
    0x20b2762: call   1ee1d60 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20b2767: mov    rdi,rbx
    0x20b276a: mov    QWORD PTR [rsp+0x60],rax
    0x20b276f: cmp    rdi,rax
    0x20b2772: je     20b2949
    0x20b2778: mov    QWORD PTR [rsp+0x30],rdi
    0x20b277d: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b2782: mov    rdi,rax
    0x20b2785: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20b278a: mov    QWORD PTR [rsp+0x28],rax
    0x20b278f: test   rax,rax
    0x20b2792: lea    r12,[rsp+0x48]
    0x20b2797: lea    rbp,[rsp+0x10]
    0x20b279c: je     20b2923
    0x20b27a2: xor    ebx,ebx
    0x20b27a4: mov    rdi,rbp
    0x20b27a7: mov    rsi,QWORD PTR [rsp+0x30]
    0x20b27ac: mov    edx,ebx
    0x20b27ae: call   1e9dbb0 <GameCore::AI::EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct) const@plt>
    0x20b27b3: mov    rdi,rbp
    0x20b27b6: mov    rsi,r12
    0x20b27b9: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b27be: test   al,al
    0x20b27c0: je     20b2917
    0x20b27c6: mov    DWORD PTR [rsp+0x68],ebx
    0x20b27ca: mov    edi,ebx
    0x20b27cc: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b27d1: mov    r13d,eax
    0x20b27d4: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b27d9: mov    rbx,rax
    0x20b27dc: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b27e1: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b27e6: mov    QWORD PTR [rsp],rax
    0x20b27ea: mov    edx,0x4
    0x20b27ef: xor    r9d,r9d
    0x20b27f2: lea    rdi,[rsp+0x80]
    0x20b27fa: mov    rsi,rbx
    0x20b27fd: mov    ecx,r13d
    0x20b2800: mov    r8,r15
    0x20b2803: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x20b2808: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b280d: mov    rbx,rax
    0x20b2810: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b2815: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b281a: mov    QWORD PTR [rsp],rax
    0x20b281e: mov    edx,0x5
    0x20b2823: xor    r9d,r9d
    0x20b2826: lea    rdi,[rsp+0x18]
    0x20b282b: mov    rsi,rbx
    0x20b282e: mov    ecx,r13d
    0x20b2831: mov    r8,r15
    0x20b2834: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x20b2839: lea    rdi,[rsp+0x40]
    0x20b283e: lea    rsi,[rsp+0x80]
    0x20b2846: lea    rdx,[rsp+0x18]
    0x20b284b: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20b2850: lea    rbx,[rsp+0x10]
    0x20b2855: mov    rdi,rbx
    0x20b2858: lea    rsi,[rsp+0x40]
    0x20b285d: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20b2862: mov    rdi,rbx
    0x20b2865: lea    r12,[rsp+0x48]
    0x20b286a: mov    rsi,r12
    0x20b286d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b2872: test   al,al
    0x20b2874: je     20b290e
    0x20b287a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b287f: mov    rdi,rax
    0x20b2882: mov    esi,r13d
    0x20b2885: mov    rdx,r15
    0x20b2888: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x20b288d: mov    ebx,eax
    0x20b288f: lea    rdi,[rsp+0x78]
    0x20b2894: lea    r13,[rsp+0x10]
    0x20b2899: mov    rsi,r13
    0x20b289c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b28a1: lea    rdi,[rsp+0x70]
    0x20b28a6: lea    rsi,[rsp+0x88]
    0x20b28ae: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b28b3: lea    rdi,[rsp+0x18]
    0x20b28b8: lea    rsi,[rsp+0x78]
    0x20b28bd: lea    rdx,[rsp+0x70]
    0x20b28c2: mov    ecx,ebx
    0x20b28c4: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20b28c9: mov    rdi,r13
    0x20b28cc: lea    rsi,[rsp+0x18]
    0x20b28d1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b28d6: mov    rdi,r13
    0x20b28d9: lea    r12,[rsp+0x48]
    0x20b28de: mov    rsi,r12
    0x20b28e1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b28e6: test   al,al
    0x20b28e8: je     20b290e
    0x20b28ea: mov    rdi,r12
    0x20b28ed: lea    rsi,[rsp+0x10]
    0x20b28f2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b28f7: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b28fc: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x20b2901: mov    QWORD PTR [rsp+0x140],rax
    0x20b2909: lea    r12,[rsp+0x48]
    0x20b290e: lea    rbp,[rsp+0x10]
    0x20b2913: mov    ebx,DWORD PTR [rsp+0x68]
    0x20b2917: add    ebx,0x1
    0x20b291a: cmp    ebx,0xb
    0x20b291d: jb     20b27a4
    0x20b2923: mov    rdi,QWORD PTR [rsp+0x30]
    0x20b2928: add    rdi,0x38
    0x20b292c: cmp    rdi,QWORD PTR [rsp+0x60]
    0x20b2931: mov    r13,QWORD PTR [rsp+0x90]
    0x20b2939: mov    r12,QWORD PTR [rsp+0x38]
    0x20b293e: lea    rbp,[rsp+0x20]
    0x20b2943: jne    20b2778
    0x20b2949: xor    esi,esi
    0x20b294b: lea    rbx,[rsp+0x10]
    0x20b2950: mov    rdi,rbx
    0x20b2953: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b2958: lea    rdi,[rsp+0x48]
    0x20b295d: mov    rsi,rbx
    0x20b2960: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b2965: test   al,al
    0x20b2967: je     20b2993
    0x20b2969: mov    rdi,QWORD PTR [r12+0xa0]
    0x20b2971: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20b2976: lea    rdi,[rax+0x2b8]
    0x20b297d: mov    rax,QWORD PTR [rip+0x1a61964]        # 3b142e8 <GameCore::AI::AI_EVENT_MANAGE_SPY-0xec4ac>
    0x20b2984: mov    esi,DWORD PTR [rax]
    0x20b2986: lea    rdx,[rsp+0xb8]
    0x20b298e: call   1e70430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)@plt>
    0x20b2993: lea    rdi,[rsp+0xb8]
    0x20b299b: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x20b29a0: mov    esi,0x1
    0x20b29a5: mov    rdi,r15
    0x20b29a8: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x20b29ad: nop    DWORD PTR [rax]
    0x20b29b0: mov    rdi,rbp
    0x20b29b3: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x20b29b8: mov    rdi,rbp
    0x20b29bb: mov    rsi,r14
    0x20b29be: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x20b29c3: test   al,al
    0x20b29c5: jne    20b2430
    0x20b29cb: add    rsp,0x198
    0x20b29d2: pop    rbx
    0x20b29d3: pop    r12
    0x20b29d5: pop    r13
    0x20b29d7: pop    r14
    0x20b29d9: pop    r15
    0x20b29db: pop    rbp
    0x20b29dc: ret
    0x20b29dd: mov    rbx,rax
    0x20b29e0: lea    rdi,[rsp+0xb8]
    0x20b29e8: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x20b29ed: mov    rdi,rbx
    0x20b29f0: call   1f76d40 <_Unwind_Resume@plt>
    0x20b29f5: jmp    20b2a17
    0x20b29f7: jmp    20b2a17
    0x20b29f9: jmp    20b2a3e
    0x20b29fb: jmp    20b2a17
    0x20b29fd: mov    rbx,rax
    0x20b2a00: jmp    20b2a4b
    0x20b2a02: jmp    20b2a60
    0x20b2a04: jmp    20b2a17
    0x20b2a06: jmp    20b2a17
    0x20b2a08: jmp    20b2a17
    0x20b2a0a: jmp    20b2a3e
    0x20b2a0c: jmp    20b2a17
    0x20b2a0e: mov    rbx,rax
    0x20b2a11: jmp    20b2a6d
    0x20b2a13: jmp    20b2a17
    0x20b2a15: jmp    20b2a17
    0x20b2a17: mov    rbx,rax
    0x20b2a1a: lea    rdi,[rsp+0xb8]
    0x20b2a22: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x20b2a27: mov    rdi,rbx
    0x20b2a2a: call   1f76d40 <_Unwind_Resume@plt>
    0x20b2a2f: mov    rbx,rax
    0x20b2a32: lea    rdi,[rsp+0x20]
    0x20b2a37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b2a3c: jmp    20b2a63
    0x20b2a3e: mov    rbx,rax
    0x20b2a41: lea    rdi,[rsp+0x48]
    0x20b2a46: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20b2a4b: lea    rdi,[rsp+0xb8]
    0x20b2a53: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x20b2a58: mov    rdi,rbx
    0x20b2a5b: call   1f76d40 <_Unwind_Resume@plt>
    0x20b2a60: mov    rbx,rax
    0x20b2a63: lea    rdi,[rsp+0x48]
    0x20b2a68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b2a6d: lea    rdi,[rsp+0xb8]
    0x20b2a75: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20b2a7a: mov    rdi,rbx
    0x20b2a7d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b2040";
}
// XP2 pending 0x20b2a90
void GameCore::AI::Espionage::NoteCapturedSpy(const GameCore::Player::CityID & cityId, GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x20b2a90: push   rbp
    0x20b2a91: push   r15
    0x20b2a93: push   r14
    0x20b2a95: push   r13
    0x20b2a97: push   r12
    0x20b2a99: push   rbx
    0x20b2a9a: sub    rsp,0x18
    0x20b2a9e: mov    r15,rsi
    0x20b2aa1: mov    rbp,rdi
    0x20b2aa4: lea    rbx,[rbp+0x130]
    0x20b2aab: mov    rdi,rbx
    0x20b2aae: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b2ab3: test   eax,eax
    0x20b2ab5: je     20b2b57
    0x20b2abb: lea    r12,[rbp+0x148]
    0x20b2ac2: mov    QWORD PTR [rsp+0x10],rbp
    0x20b2ac7: lea    r13,[rbp+0x170]
    0x20b2ace: xor    ebp,ebp
    0x20b2ad0: xor    r14d,r14d
    0x20b2ad3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b2ae0: mov    rdi,rbx
    0x20b2ae3: mov    rsi,rbp
    0x20b2ae6: call   1f06730 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20b2aeb: mov    rdi,rax
    0x20b2aee: mov    rsi,r15
    0x20b2af1: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x20b2af6: test   al,al
    0x20b2af8: je     20b2b39
    0x20b2afa: mov    rdi,r12
    0x20b2afd: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2b02: mov    rdi,rax
    0x20b2b05: mov    rsi,rbp
    0x20b2b08: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20b2b0d: add    DWORD PTR [rax],0x1
    0x20b2b10: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20b2b15: mov    rdi,rax
    0x20b2b18: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20b2b1d: mov    r14d,eax
    0x20b2b20: mov    rdi,r13
    0x20b2b23: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2b28: mov    rdi,rax
    0x20b2b2b: mov    rsi,rbp
    0x20b2b2e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20b2b33: mov    DWORD PTR [rax],r14d
    0x20b2b36: mov    r14b,0x1
    0x20b2b39: add    rbp,0x1
    0x20b2b3d: mov    rdi,rbx
    0x20b2b40: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b2b45: mov    eax,eax
    0x20b2b47: cmp    rbp,rax
    0x20b2b4a: jb     20b2ae0
    0x20b2b4c: test   r14b,0x1
    0x20b2b50: mov    rbp,QWORD PTR [rsp+0x10]
    0x20b2b55: jne    20b2bbf
    0x20b2b57: lea    rdi,[rbp+0x120]
    0x20b2b5e: call   1f89720 <FAutoVariable<Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2b63: mov    rdi,rax
    0x20b2b66: mov    rsi,r15
    0x20b2b69: call   1e5d130 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Player::CityID const&)@plt>
    0x20b2b6e: lea    rdi,[rbp+0x148]
    0x20b2b75: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2b7a: mov    DWORD PTR [rsp+0xc],0x1
    0x20b2b82: lea    rsi,[rsp+0xc]
    0x20b2b87: mov    rdi,rax
    0x20b2b8a: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x20b2b8f: add    rbp,0x170
    0x20b2b96: mov    rdi,rbp
    0x20b2b99: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2b9e: mov    rbx,rax
    0x20b2ba1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20b2ba6: mov    rdi,rax
    0x20b2ba9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20b2bae: mov    DWORD PTR [rsp+0x8],eax
    0x20b2bb2: lea    rsi,[rsp+0x8]
    0x20b2bb7: mov    rdi,rbx
    0x20b2bba: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x20b2bbf: add    rsp,0x18
    0x20b2bc3: pop    rbx
    0x20b2bc4: pop    r12
    0x20b2bc6: pop    r13
    0x20b2bc8: pop    r14
    0x20b2bca: pop    r15
    0x20b2bcc: pop    rbp
    0x20b2bcd: ret
    */
    throw "TODO: reconstruct 0x20b2a90";
}
// XP2 pending 0x20b2bd0
GameCore::UnitOperationTypes GameCore::AI::Espionage::GetMostUsedSpyMission() const {
    /* XP2 assembly
    0x20b2bd0: push   r15
    0x20b2bd2: push   r14
    0x20b2bd4: push   r12
    0x20b2bd6: push   rbx
    0x20b2bd7: push   rax
    0x20b2bd8: mov    r14,rdi
    0x20b2bdb: add    r14,0x1a8
    0x20b2be2: mov    rdi,r14
    0x20b2be5: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20b2bea: mov    rbx,rax
    0x20b2bed: mov    r12,rbx
    0x20b2bf0: mov    rdi,r14
    0x20b2bf3: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20b2bf8: cmp    rbx,rax
    0x20b2bfb: je     20b2c2c
    0x20b2bfd: add    rbx,0x4
    0x20b2c01: cmp    rbx,rax
    0x20b2c04: je     20b2c2c
    0x20b2c06: cs nop WORD PTR [rax+rax*1+0x0]
    0x20b2c10: mov    ecx,DWORD PTR [r12]
    0x20b2c14: mov    r15,rbx
    0x20b2c17: cmp    ecx,DWORD PTR [rbx]
    0x20b2c19: jl     20b2c1e
    0x20b2c1b: mov    r15,r12
    0x20b2c1e: add    rbx,0x4
    0x20b2c22: mov    r12,r15
    0x20b2c25: cmp    rax,rbx
    0x20b2c28: jne    20b2c10
    0x20b2c2a: jmp    20b2c2f
    0x20b2c2c: mov    r15,r12
    0x20b2c2f: mov    rdi,r14
    0x20b2c32: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20b2c37: cmp    r15,rax
    0x20b2c3a: je     20b2c5e
    0x20b2c3c: mov    rdi,r14
    0x20b2c3f: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20b2c44: sub    r15,rax
    0x20b2c47: shr    r15,0x2
    0x20b2c4b: mov    edi,r15d
    0x20b2c4e: add    rsp,0x8
    0x20b2c52: pop    rbx
    0x20b2c53: pop    r12
    0x20b2c55: pop    r14
    0x20b2c57: pop    r15
    0x20b2c59: jmp    1f342b0 <GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b2c5e: mov    eax,0xffffffff
    0x20b2c63: add    rsp,0x8
    0x20b2c67: pop    rbx
    0x20b2c68: pop    r12
    0x20b2c6a: pop    r14
    0x20b2c6c: pop    r15
    0x20b2c6e: ret
    */
    throw "TODO: reconstruct 0x20b2bd0";
}
// XP2 pending 0x20b1ad0
GameCore::UnitOperationTypes GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct act) {
    /* XP2 assembly
    0x20b1ad0: push   r14
    0x20b1ad2: push   rbx
    0x20b1ad3: push   rax
    0x20b1ad4: cmp    edi,0xa
    0x20b1ad7: ja     20b1b15
    0x20b1ad9: movsxd rax,edi
    0x20b1adc: lea    rcx,[rip+0x195a70d]        # 3a0c1f0 <typeinfo for GameCore::AI::Espionage::InitializeSignals()::$_9+0x18>
    0x20b1ae3: mov    rbx,QWORD PTR [rcx+rax*8]
    0x20b1ae7: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b1aec: mov    r14,rax
    0x20b1aef: mov    rdi,rbx
    0x20b1af2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20b1af7: mov    rdi,r14
    0x20b1afa: mov    esi,eax
    0x20b1afc: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b1b01: test   rax,rax
    0x20b1b04: je     20b1b15
    0x20b1b06: mov    rdi,rax
    0x20b1b09: add    rsp,0x8
    0x20b1b0d: pop    rbx
    0x20b1b0e: pop    r14
    0x20b1b10: jmp    1ebadd0 <GameCore::Definition::UnitOperation::GetCollectionIndex() const@plt>
    0x20b1b15: mov    eax,0xffffffff
    0x20b1b1a: add    rsp,0x8
    0x20b1b1e: pop    rbx
    0x20b1b1f: pop    r14
    0x20b1b21: ret
    */
    throw "TODO: reconstruct 0x20b1ad0";
}
// XP2 pending 0x20b13b0
GameCore::UnitOperationTypes GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct act) {
    /* XP2 assembly
    0x20b13b0: cmp    edi,0xa
    0x20b13b3: ja     20b13cc
    0x20b13b5: mov    eax,edi
    0x20b13b7: lea    rcx,[rip+0xd58332]        # 2e096f0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Economic, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Economic*, bool (GameCore::AI::Economic::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x80>
    0x20b13be: movsxd rax,DWORD PTR [rcx+rax*4]
    0x20b13c2: add    rax,rcx
    0x20b13c5: jmp    rax
    0x20b13c7: jmp    1eb1c90 <GameCore::Unit::Operations::SpyListeningPost::GetOperationType()@plt>
    0x20b13cc: mov    eax,0xffffffff
    0x20b13d1: ret
    0x20b13d2: jmp    1e7d6f0 <GameCore::Unit::Operations::SpyGainSources::GetOperationType()@plt>
    0x20b13d7: jmp    1f54520 <GameCore::Unit::Operations::SpyStealTechBoost::GetOperationType()@plt>
    0x20b13dc: jmp    1e5cba0 <GameCore::Unit::Operations::SpyGreatWorkHeist::GetOperationType()@plt>
    0x20b13e1: jmp    1f64dd0 <GameCore::Unit::Operations::SpySabotageProduction::GetOperationType()@plt>
    0x20b13e6: jmp    1f60850 <GameCore::Unit::Operations::SpySiphonFunds::GetOperationType()@plt>
    0x20b13eb: jmp    1f1e740 <GameCore::Unit::Operations::SpyRecruitPartisans::GetOperationType()@plt>
    0x20b13f0: jmp    1edeb10 <GameCore::Unit::Operations::SpyDisruptRocketry::GetOperationType()@plt>
    0x20b13f5: jmp    1f15b20 <GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationType()@plt>
    0x20b13fa: jmp    1e33290 <GameCore::Unit::Operations::XP1::SpyFomentUnrest::GetOperationType()@plt>
    0x20b13ff: jmp    1e8d2f0 <GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationType()@plt>
    */
    throw "TODO: reconstruct 0x20b13b0";
}
// XP2 pending 0x20b9ef0
FAutoArchive & GameCore::AI::Espionage::GetAutoArchive() {
    /* XP2 assembly
    0x20b9ef0: mov    rax,rdi
    0x20b9ef3: ret
    */
    throw "TODO: reconstruct 0x20b9ef0";
}
// XP2 pending 0x20aff30
void GameCore::AI::Espionage::InitArchive() {
    /* XP2 assembly
    0x20aff30: push   r14
    0x20aff32: push   rbx
    0x20aff33: push   rax
    0x20aff34: mov    rbx,rdi
    0x20aff37: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20aff3e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x20aff43: test   al,al
    0x20aff45: je     20aff82
    0x20aff47: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20aff4e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20aff53: mov    r14,rsp
    0x20aff56: xor    edx,edx
    0x20aff58: mov    ecx,0x32
    0x20aff5d: mov    rdi,r14
    0x20aff60: mov    esi,eax
    0x20aff62: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x20aff67: mov    rdi,r14
    0x20aff6a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x20aff6f: mov    rdi,rbx
    0x20aff72: mov    rsi,rax
    0x20aff75: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x20aff7a: add    rsp,0x8
    0x20aff7e: pop    rbx
    0x20aff7f: pop    r14
    0x20aff81: ret
    0x20aff82: mov    esi,0xffffffff
    0x20aff87: mov    rdi,rbx
    0x20aff8a: add    rsp,0x8
    0x20aff8e: pop    rbx
    0x20aff8f: pop    r14
    0x20aff91: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x20aff30";
}
// XP2 pending 0x20af990
void GameCore::AI::Espionage::InitializeSignals() {
    /* XP2 assembly
    0x20af990: push   r15
    0x20af992: push   r14
    0x20af994: push   r12
    0x20af996: push   rbx
    0x20af997: sub    rsp,0x258
    0x20af99e: mov    rbx,rdi
    0x20af9a1: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20af9a8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20af9ad: lea    r14,[rax+0x1e0]
    0x20af9b4: lea    r15,[rsp+0x220]
    0x20af9bc: mov    rdi,r15
    0x20af9bf: mov    rsi,rbx
    0x20af9c2: call   20b2f40 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Espionage::InitializeSignals()::$_0, void>(GameCore::AI::Espionage::InitializeSignals()::$_0)>
    0x20af9c7: mov    rdi,rsp
    0x20af9ca: mov    rsi,r14
    0x20af9cd: mov    rdx,r15
    0x20af9d0: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x20af9d5: lea    rdi,[rbx+0x1c0]
    0x20af9dc: mov    rsi,rsp
    0x20af9df: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20af9e4: mov    rdi,rsp
    0x20af9e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20af9ec: lea    rdi,[rsp+0x220]
    0x20af9f4: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x20af9f9: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20afa00: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20afa05: lea    r14,[rax+0x1f8]
    0x20afa0c: mov    rdx,QWORD PTR [rip+0x1a6b4fd]        # 3b1af10 <GameCore::AI::Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a68ed0>
    0x20afa13: lea    r15,[rsp+0x1f0]
    0x20afa1b: xor    ecx,ecx
    0x20afa1d: mov    rdi,r15
    0x20afa20: mov    rsi,rbx
    0x20afa23: call   1f947e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage*, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x20afa28: mov    rdi,rsp
    0x20afa2b: mov    rsi,r14
    0x20afa2e: mov    rdx,r15
    0x20afa31: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x20afa36: lea    rdi,[rbx+0x1d0]
    0x20afa3d: mov    rsi,rsp
    0x20afa40: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afa45: mov    rdi,rsp
    0x20afa48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afa4d: lea    rdi,[rsp+0x1f0]
    0x20afa55: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x20afa5a: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20afa61: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x20afa66: test   al,al
    0x20afa68: je     20afacb
    0x20afa6a: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20afa71: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20afa76: lea    r14,[rax+0x258]
    0x20afa7d: mov    rdx,QWORD PTR [rip+0x1a59aa4]        # 3b09528 <GameCore::AI::Espionage::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1a568b8>
    0x20afa84: lea    r15,[rsp+0x1c0]
    0x20afa8c: xor    ecx,ecx
    0x20afa8e: mov    rdi,r15
    0x20afa91: mov    rsi,rbx
    0x20afa94: call   1f61480 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Espionage*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Espionage::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x20afa99: mov    rdi,rsp
    0x20afa9c: mov    rsi,r14
    0x20afa9f: mov    rdx,r15
    0x20afaa2: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x20afaa7: lea    rdi,[rbx+0x1e0]
    0x20afaae: mov    rsi,rsp
    0x20afab1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afab6: mov    rdi,rsp
    0x20afab9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afabe: lea    rdi,[rsp+0x1c0]
    0x20afac6: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x20afacb: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20afad0: mov    rdi,rax
    0x20afad3: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x20afad8: mov    r14,rax
    0x20afadb: lea    r15,[r14+0xf48]
    0x20afae2: lea    r12,[rsp+0x190]
    0x20afaea: mov    rdi,r12
    0x20afaed: mov    rsi,rbx
    0x20afaf0: call   20b2f60 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_1, void>(GameCore::AI::Espionage::InitializeSignals()::$_1)>
    0x20afaf5: mov    rdi,rsp
    0x20afaf8: mov    rsi,r15
    0x20afafb: mov    rdx,r12
    0x20afafe: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afb03: lea    rdi,[rbx+0x1f0]
    0x20afb0a: mov    rsi,rsp
    0x20afb0d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afb12: mov    rdi,rsp
    0x20afb15: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afb1a: lea    rdi,[rsp+0x190]
    0x20afb22: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afb27: lea    r15,[r14+0xf60]
    0x20afb2e: lea    r12,[rsp+0x160]
    0x20afb36: mov    rdi,r12
    0x20afb39: mov    rsi,rbx
    0x20afb3c: call   20b2f80 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_2, void>(GameCore::AI::Espionage::InitializeSignals()::$_2)>
    0x20afb41: mov    rdi,rsp
    0x20afb44: mov    rsi,r15
    0x20afb47: mov    rdx,r12
    0x20afb4a: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afb4f: lea    rdi,[rbx+0x200]
    0x20afb56: mov    rsi,rsp
    0x20afb59: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afb5e: mov    rdi,rsp
    0x20afb61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afb66: lea    rdi,[rsp+0x160]
    0x20afb6e: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afb73: lea    r15,[r14+0xf78]
    0x20afb7a: lea    r12,[rsp+0x130]
    0x20afb82: mov    rdi,r12
    0x20afb85: mov    rsi,rbx
    0x20afb88: call   20b2fa0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_3, void>(GameCore::AI::Espionage::InitializeSignals()::$_3)>
    0x20afb8d: mov    rdi,rsp
    0x20afb90: mov    rsi,r15
    0x20afb93: mov    rdx,r12
    0x20afb96: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afb9b: lea    rdi,[rbx+0x210]
    0x20afba2: mov    rsi,rsp
    0x20afba5: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afbaa: mov    rdi,rsp
    0x20afbad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afbb2: lea    rdi,[rsp+0x130]
    0x20afbba: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afbbf: lea    r15,[r14+0xf90]
    0x20afbc6: lea    r12,[rsp+0x100]
    0x20afbce: mov    rdi,r12
    0x20afbd1: mov    rsi,rbx
    0x20afbd4: call   20b2fc0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_4, void>(GameCore::AI::Espionage::InitializeSignals()::$_4)>
    0x20afbd9: mov    rdi,rsp
    0x20afbdc: mov    rsi,r15
    0x20afbdf: mov    rdx,r12
    0x20afbe2: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afbe7: lea    rdi,[rbx+0x220]
    0x20afbee: mov    rsi,rsp
    0x20afbf1: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afbf6: mov    rdi,rsp
    0x20afbf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afbfe: lea    rdi,[rsp+0x100]
    0x20afc06: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afc0b: lea    r15,[r14+0xfa8]
    0x20afc12: lea    r12,[rsp+0xd0]
    0x20afc1a: mov    rdi,r12
    0x20afc1d: mov    rsi,rbx
    0x20afc20: call   20b2fe0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_5, void>(GameCore::AI::Espionage::InitializeSignals()::$_5)>
    0x20afc25: mov    rdi,rsp
    0x20afc28: mov    rsi,r15
    0x20afc2b: mov    rdx,r12
    0x20afc2e: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afc33: lea    rdi,[rbx+0x230]
    0x20afc3a: mov    rsi,rsp
    0x20afc3d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afc42: mov    rdi,rsp
    0x20afc45: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afc4a: lea    rdi,[rsp+0xd0]
    0x20afc52: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afc57: lea    r15,[r14+0xfc0]
    0x20afc5e: lea    r12,[rsp+0xa0]
    0x20afc66: mov    rdi,r12
    0x20afc69: mov    rsi,rbx
    0x20afc6c: call   20b3000 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_6, void>(GameCore::AI::Espionage::InitializeSignals()::$_6)>
    0x20afc71: mov    rdi,rsp
    0x20afc74: mov    rsi,r15
    0x20afc77: mov    rdx,r12
    0x20afc7a: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afc7f: lea    rdi,[rbx+0x240]
    0x20afc86: mov    rsi,rsp
    0x20afc89: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afc8e: mov    rdi,rsp
    0x20afc91: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afc96: lea    rdi,[rsp+0xa0]
    0x20afc9e: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afca3: lea    r15,[r14+0xfd8]
    0x20afcaa: lea    r12,[rsp+0x70]
    0x20afcaf: mov    rdi,r12
    0x20afcb2: mov    rsi,rbx
    0x20afcb5: call   20b3020 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_7, void>(GameCore::AI::Espionage::InitializeSignals()::$_7)>
    0x20afcba: mov    rdi,rsp
    0x20afcbd: mov    rsi,r15
    0x20afcc0: mov    rdx,r12
    0x20afcc3: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afcc8: lea    rdi,[rbx+0x250]
    0x20afccf: mov    rsi,rsp
    0x20afcd2: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afcd7: mov    rdi,rsp
    0x20afcda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afcdf: lea    rdi,[rsp+0x70]
    0x20afce4: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afce9: lea    r15,[r14+0x1008]
    0x20afcf0: lea    r12,[rsp+0x40]
    0x20afcf5: mov    rdi,r12
    0x20afcf8: mov    rsi,rbx
    0x20afcfb: call   20b3040 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_8, void>(GameCore::AI::Espionage::InitializeSignals()::$_8)>
    0x20afd00: mov    rdi,rsp
    0x20afd03: mov    rsi,r15
    0x20afd06: mov    rdx,r12
    0x20afd09: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afd0e: lea    rdi,[rbx+0x270]
    0x20afd15: mov    rsi,rsp
    0x20afd18: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afd1d: mov    rdi,rsp
    0x20afd20: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afd25: lea    rdi,[rsp+0x40]
    0x20afd2a: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afd2f: add    r14,0xff0
    0x20afd36: lea    r15,[rsp+0x10]
    0x20afd3b: mov    rdi,r15
    0x20afd3e: mov    rsi,rbx
    0x20afd41: call   20b3060 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::function<GameCore::AI::Espionage::InitializeSignals()::$_9, void>(GameCore::AI::Espionage::InitializeSignals()::$_9)>
    0x20afd46: mov    rdi,rsp
    0x20afd49: mov    rsi,r14
    0x20afd4c: mov    rdx,r15
    0x20afd4f: call   1f05560 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>)@plt>
    0x20afd54: add    rbx,0x260
    0x20afd5b: mov    rsi,rsp
    0x20afd5e: mov    rdi,rbx
    0x20afd61: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20afd66: mov    rdi,rsp
    0x20afd69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afd6e: lea    rdi,[rsp+0x10]
    0x20afd73: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afd78: add    rsp,0x258
    0x20afd7f: pop    rbx
    0x20afd80: pop    r12
    0x20afd82: pop    r14
    0x20afd84: pop    r15
    0x20afd86: ret
    0x20afd87: mov    rbx,rax
    0x20afd8a: mov    rdi,rsp
    0x20afd8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afd92: jmp    20afd97
    0x20afd94: mov    rbx,rax
    0x20afd97: lea    rdi,[rsp+0x1c0]
    0x20afd9f: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x20afda4: mov    rdi,rbx
    0x20afda7: call   1f76d40 <_Unwind_Resume@plt>
    0x20afdac: mov    rbx,rax
    0x20afdaf: mov    rdi,rsp
    0x20afdb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afdb7: jmp    20afdbc
    0x20afdb9: mov    rbx,rax
    0x20afdbc: lea    rdi,[rsp+0x10]
    0x20afdc1: jmp    20afed5
    0x20afdc6: mov    rbx,rax
    0x20afdc9: mov    rdi,rsp
    0x20afdcc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afdd1: lea    rdi,[rsp+0x40]
    0x20afdd6: jmp    20afed5
    0x20afddb: mov    rbx,rax
    0x20afdde: lea    rdi,[rsp+0x40]
    0x20afde3: jmp    20afed5
    0x20afde8: mov    rbx,rax
    0x20afdeb: mov    rdi,rsp
    0x20afdee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afdf3: lea    rdi,[rsp+0x70]
    0x20afdf8: jmp    20afed5
    0x20afdfd: mov    rbx,rax
    0x20afe00: lea    rdi,[rsp+0x70]
    0x20afe05: jmp    20afed5
    0x20afe0a: mov    rbx,rax
    0x20afe0d: mov    rdi,rsp
    0x20afe10: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afe15: lea    rdi,[rsp+0xa0]
    0x20afe1d: jmp    20afed5
    0x20afe22: mov    rbx,rax
    0x20afe25: lea    rdi,[rsp+0xa0]
    0x20afe2d: jmp    20afed5
    0x20afe32: mov    rbx,rax
    0x20afe35: mov    rdi,rsp
    0x20afe38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afe3d: lea    rdi,[rsp+0xd0]
    0x20afe45: jmp    20afed5
    0x20afe4a: mov    rbx,rax
    0x20afe4d: lea    rdi,[rsp+0xd0]
    0x20afe55: jmp    20afed5
    0x20afe57: mov    rbx,rax
    0x20afe5a: mov    rdi,rsp
    0x20afe5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afe62: lea    rdi,[rsp+0x100]
    0x20afe6a: jmp    20afed5
    0x20afe6c: mov    rbx,rax
    0x20afe6f: lea    rdi,[rsp+0x100]
    0x20afe77: jmp    20afed5
    0x20afe79: mov    rbx,rax
    0x20afe7c: mov    rdi,rsp
    0x20afe7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afe84: lea    rdi,[rsp+0x130]
    0x20afe8c: jmp    20afed5
    0x20afe8e: mov    rbx,rax
    0x20afe91: lea    rdi,[rsp+0x130]
    0x20afe99: jmp    20afed5
    0x20afe9b: mov    rbx,rax
    0x20afe9e: mov    rdi,rsp
    0x20afea1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afea6: lea    rdi,[rsp+0x160]
    0x20afeae: jmp    20afed5
    0x20afeb0: mov    rbx,rax
    0x20afeb3: lea    rdi,[rsp+0x160]
    0x20afebb: jmp    20afed5
    0x20afebd: mov    rbx,rax
    0x20afec0: mov    rdi,rsp
    0x20afec3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afec8: jmp    20afecd
    0x20afeca: mov    rbx,rax
    0x20afecd: lea    rdi,[rsp+0x190]
    0x20afed5: call   1e71ed0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool)>::~function()@plt>
    0x20afeda: mov    rdi,rbx
    0x20afedd: call   1f76d40 <_Unwind_Resume@plt>
    0x20afee2: mov    rbx,rax
    0x20afee5: mov    rdi,rsp
    0x20afee8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20afeed: jmp    20afef2
    0x20afeef: mov    rbx,rax
    0x20afef2: lea    rdi,[rsp+0x1f0]
    0x20afefa: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x20afeff: mov    rdi,rbx
    0x20aff02: call   1f76d40 <_Unwind_Resume@plt>
    0x20aff07: mov    rbx,rax
    0x20aff0a: mov    rdi,rsp
    0x20aff0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20aff12: jmp    20aff17
    0x20aff14: mov    rbx,rax
    0x20aff17: lea    rdi,[rsp+0x220]
    0x20aff1f: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x20aff24: mov    rdi,rbx
    0x20aff27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20af990";
}
// XP2 pending 0x20b2c70
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Espionage::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x20b2c70: push   rbp
    0x20b2c71: push   r15
    0x20b2c73: push   r14
    0x20b2c75: push   r13
    0x20b2c77: push   r12
    0x20b2c79: push   rbx
    0x20b2c7a: sub    rsp,0x48
    0x20b2c7e: mov    r14,rsi
    0x20b2c81: mov    rbp,rdi
    0x20b2c84: xor    ebx,ebx
    0x20b2c86: cmp    BYTE PTR [rbp+0x2a0],0x0
    0x20b2c8d: jne    20b2ed7
    0x20b2c93: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20b2c9a: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x20b2c9f: mov    rdi,rax
    0x20b2ca2: call   1f032c0 <GameCore::AI::Research::HasAnalyzedTechTree() const@plt>
    0x20b2ca7: test   al,al
    0x20b2ca9: je     20b2ed7
    0x20b2caf: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20b2cb6: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x20b2cbb: mov    rdi,rax
    0x20b2cbe: call   1e22ff0 <GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const@plt>
    0x20b2cc3: test   al,al
    0x20b2cc5: jne    20b2cdb
    0x20b2cc7: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20b2cce: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20b2cd3: test   al,al
    0x20b2cd5: je     20b2ed7
    0x20b2cdb: mov    QWORD PTR [rsp+0x20],r14
    0x20b2ce0: lea    rax,[rbp+0x290]
    0x20b2ce7: mov    QWORD PTR [rsp+0x18],rax
    0x20b2cec: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20b2cf3: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b2cf8: mov    rdi,rax
    0x20b2cfb: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b2d00: mov    rdi,rax
    0x20b2d03: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20b2d08: mov    r14,rax
    0x20b2d0b: mov    QWORD PTR [rsp+0x10],rbp
    0x20b2d10: lea    r13,[rbp+0xc0]
    0x20b2d17: mov    rdi,r13
    0x20b2d1a: call   1f936b0 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2d1f: mov    rdi,rax
    0x20b2d22: call   1e9b480 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20b2d27: mov    rdi,r13
    0x20b2d2a: call   1f936b0 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2d2f: mov    rbx,rax
    0x20b2d32: mov    rdi,r14
    0x20b2d35: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b2d3a: mov    esi,eax
    0x20b2d3c: mov    rdi,rbx
    0x20b2d3f: call   1e0ccc0 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20b2d44: mov    rdi,r14
    0x20b2d47: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20b2d4c: mov    rbx,rax
    0x20b2d4f: mov    rdi,r14
    0x20b2d52: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20b2d57: mov    QWORD PTR [rsp+0x30],rax
    0x20b2d5c: cmp    rbx,rax
    0x20b2d5f: je     20b2e5d
    0x20b2d65: mov    rax,QWORD PTR [rsp+0x10]
    0x20b2d6a: lea    r15,[rax+0x130]
    0x20b2d71: lea    rax,[rax+0x158]
    0x20b2d78: mov    QWORD PTR [rsp+0x28],rax
    0x20b2d7d: lea    r12,[rsp+0x40]
    0x20b2d82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b2d90: mov    rdi,r13
    0x20b2d93: call   1f936b0 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2d98: mov    rdi,rax
    0x20b2d9b: call   1e0a030 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x20b2da0: mov    rdi,r15
    0x20b2da3: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b2da8: mov    ecx,0x0
    0x20b2dad: test   eax,eax
    0x20b2daf: je     20b2e0f
    0x20b2db1: xor    r14d,r14d
    0x20b2db4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b2dc0: mov    rdi,r12
    0x20b2dc3: mov    rsi,rbx
    0x20b2dc6: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20b2dcb: mov    rdi,r15
    0x20b2dce: mov    rsi,r14
    0x20b2dd1: call   1f06730 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20b2dd6: mov    rdi,r12
    0x20b2dd9: mov    rsi,rax
    0x20b2ddc: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x20b2de1: test   al,al
    0x20b2de3: jne    20b2e00
    0x20b2de5: add    r14,0x1
    0x20b2de9: mov    rdi,r15
    0x20b2dec: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20b2df1: mov    eax,eax
    0x20b2df3: cmp    r14,rax
    0x20b2df6: jb     20b2dc0
    0x20b2df8: xor    ecx,ecx
    0x20b2dfa: jmp    20b2e0f
    0x20b2dfc: nop    DWORD PTR [rax+0x0]
    0x20b2e00: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b2e05: mov    rsi,r14
    0x20b2e08: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20b2e0d: mov    ecx,DWORD PTR [rax]
    0x20b2e0f: mov    DWORD PTR [rsp+0xc],ecx
    0x20b2e13: mov    rdi,r13
    0x20b2e16: call   1f936b0 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2e1b: mov    rdi,rax
    0x20b2e1e: call   1ed3b50 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x20b2e23: mov    rbp,rax
    0x20b2e26: mov    r14,r13
    0x20b2e29: lea    r13,[rsp+0x38]
    0x20b2e2e: mov    rdi,r13
    0x20b2e31: mov    rsi,rbx
    0x20b2e34: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20b2e39: mov    rdi,rbp
    0x20b2e3c: mov    rsi,r13
    0x20b2e3f: mov    r13,r14
    0x20b2e42: mov    edx,DWORD PTR [rsp+0xc]
    0x20b2e46: call   1fa15f0 <GameCore::AI::EspionageCityAnalysis::Initialize(GameCore::Player::CityID, int)@plt>
    0x20b2e4b: add    rbx,0xe0
    0x20b2e52: cmp    rbx,QWORD PTR [rsp+0x30]
    0x20b2e57: jne    20b2d90
    0x20b2e5d: mov    rdi,r13
    0x20b2e60: call   1f936b0 <FAutoVariable<Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2e65: mov    rbx,rax
    0x20b2e68: mov    rax,QWORD PTR [rsp+0x10]
    0x20b2e6d: mov    rdi,QWORD PTR [rax+0xa0]
    0x20b2e74: lea    rbp,[rax+0xe8]
    0x20b2e7b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b2e80: mov    rdi,rbp
    0x20b2e83: mov    rsi,rbx
    0x20b2e86: mov    edx,eax
    0x20b2e88: call   1f733d0 <GameCore::AI::EspionageAnalyzer::Initialize(Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes)@plt>
    0x20b2e8d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b2e92: mov    rdi,rax
    0x20b2e95: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b2e9a: mov    rbx,rax
    0x20b2e9d: lea    rdx,[rip+0xd570d8]        # 2e09f7c <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x4c>
    0x20b2ea4: mov    rdi,rbx
    0x20b2ea7: mov    rsi,rbp
    0x20b2eaa: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x20b2eaf: mov    rdi,rbx
    0x20b2eb2: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x20b2eb7: mov    BYTE PTR [rsp+0xb],0x1
    0x20b2ebc: lea    rsi,[rsp+0xb]
    0x20b2ec1: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b2ec6: call   1f2af80 <FAutoVariable<bool, GameCore::AI::Espionage>::operator=(bool&&)@plt>
    0x20b2ecb: mov    rdi,QWORD PTR [rsp+0x20]
    0x20b2ed0: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x20b2ed5: mov    ebx,eax
    0x20b2ed7: mov    eax,ebx
    0x20b2ed9: add    rsp,0x48
    0x20b2edd: pop    rbx
    0x20b2ede: pop    r12
    0x20b2ee0: pop    r13
    0x20b2ee2: pop    r14
    0x20b2ee4: pop    r15
    0x20b2ee6: pop    rbp
    0x20b2ee7: ret
    */
    throw "TODO: reconstruct 0x20b2c70";
}
// XP2 pending 0x20b2ef0
void GameCore::AI::Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    /* XP2 assembly
    0x20b2ef0: push   rbp
    0x20b2ef1: push   r14
    0x20b2ef3: push   rbx
    0x20b2ef4: mov    r14d,esi
    0x20b2ef7: mov    rbx,rdi
    0x20b2efa: test   r8d,r8d
    0x20b2efd: je     20b2f36
    0x20b2eff: mov    rdi,rcx
    0x20b2f02: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20b2f07: mov    ebp,eax
    0x20b2f09: mov    rdi,QWORD PTR [rbx+0xa0]
    0x20b2f10: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b2f15: cmp    ebp,eax
    0x20b2f17: jne    20b2f36
    0x20b2f19: add    rbx,0x198
    0x20b2f20: mov    rdi,rbx
    0x20b2f23: call   1fae9a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Espionage>::edit()@plt>
    0x20b2f28: mov    esi,r14d
    0x20b2f2b: mov    rdi,rax
    0x20b2f2e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20b2f33: add    DWORD PTR [rax],0x1
    0x20b2f36: pop    rbx
    0x20b2f37: pop    r14
    0x20b2f39: pop    rbp
    0x20b2f3a: ret
    */
    throw "TODO: reconstruct 0x20b2ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EspionageAnalyzer
// XP2 pending 0x20b4700
GameCore::AI::EspionageAnalyzer::~EspionageAnalyzer() {
    /* XP2 assembly
    0x20b4700: push   rbx
    0x20b4701: mov    rbx,rdi
    0x20b4704: call   1e147b0 <Platform::Job::~Job()@plt>
    0x20b4709: mov    rdi,rbx
    0x20b470c: pop    rbx
    0x20b470d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20b4700";
}
// XP2 pending 0x20b0140
GameCore::AI::EspionageAnalyzer::EspionageAnalyzer() {
    /* XP2 assembly
    0x20b0140: push   rbx
    0x20b0141: mov    rbx,rdi
    0x20b0144: call   1f4b010 <Platform::Job::Job()@plt>
    0x20b0149: mov    rax,QWORD PTR [rip+0x1a604e8]        # 3b10638 <vtable for GameCore::AI::EspionageAnalyzer+0x104998>
    0x20b0150: add    rax,0x10
    0x20b0154: mov    QWORD PTR [rbx],rax
    0x20b0157: mov    QWORD PTR [rbx+0x28],0x0
    0x20b015f: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x20b0166: mov    BYTE PTR [rbx+0x34],0x0
    0x20b016a: pop    rbx
    0x20b016b: ret
    */
    throw "TODO: reconstruct 0x20b0140";
}
// XP2 pending 0x20b0170
void GameCore::AI::EspionageAnalyzer::Initialize(Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId) {
    /* XP2 assembly
    0x20b0170: mov    QWORD PTR [rdi+0x28],rsi
    0x20b0174: mov    DWORD PTR [rdi+0x30],edx
    0x20b0177: mov    BYTE PTR [rdi+0x34],0x0
    0x20b017b: ret
    */
    throw "TODO: reconstruct 0x20b0170";
}
// XP2 pending 0x20b0180
void GameCore::AI::EspionageAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x20b0180: push   rbp
    0x20b0181: push   r15
    0x20b0183: push   r14
    0x20b0185: push   r13
    0x20b0187: push   r12
    0x20b0189: push   rbx
    0x20b018a: sub    rsp,0x128
    0x20b0191: mov    QWORD PTR [rsp+0x8],rdi
    0x20b0196: cmp    QWORD PTR [rdi+0x28],0x0
    0x20b019b: je     20b136d
    0x20b01a1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b01a6: mov    rbx,QWORD PTR [rsp+0x8]
    0x20b01ab: mov    esi,DWORD PTR [rbx+0x30]
    0x20b01ae: mov    rdi,rax
    0x20b01b1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b01b6: mov    QWORD PTR [rsp],rax
    0x20b01ba: mov    rbx,QWORD PTR [rbx+0x28]
    0x20b01be: mov    rdi,rbx
    0x20b01c1: call   1f26eb0 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20b01c6: mov    r12,rax
    0x20b01c9: mov    rdi,rbx
    0x20b01cc: call   1fb5670 <Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20b01d1: mov    r15,rax
    0x20b01d4: cmp    r12,r15
    0x20b01d7: je     20b136d
    0x20b01dd: mov    r13,QWORD PTR [rip+0x1a5c1a4]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b01e4: lea    r14,[rsp+0x80]
    0x20b01ec: mov    QWORD PTR [rsp+0x30],r15
    0x20b01f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0200: lea    rbx,[r12+0x8]
    0x20b0205: mov    ebp,0xc
    0x20b020a: mov    QWORD PTR [rsp+0x48],rbx
    0x20b020f: nop
    0x20b0210: mov    rdi,rbx
    0x20b0213: mov    rsi,r13
    0x20b0216: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b021b: add    rbx,0x4
    0x20b021f: add    rbp,0xffffffffffffffff
    0x20b0223: cmp    rbp,0x1
    0x20b0227: ja     20b0210
    0x20b0229: mov    rdi,r12
    0x20b022c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20b0231: mov    QWORD PTR [rsp+0x28],rax
    0x20b0236: test   rax,rax
    0x20b0239: je     20b1360
    0x20b023f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b0244: mov    rbx,rax
    0x20b0247: mov    rdi,r12
    0x20b024a: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20b024f: mov    rdi,rbx
    0x20b0252: mov    esi,eax
    0x20b0254: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20b0259: mov    rbp,rax
    0x20b025c: mov    rdi,rbp
    0x20b025f: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x20b0264: test   al,al
    0x20b0266: je     20b05e0
    0x20b026c: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0271: mov    rbx,rax
    0x20b0274: call   1e4bfb0 <GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationHash()@plt>
    0x20b0279: mov    rdi,rbx
    0x20b027c: mov    esi,eax
    0x20b027e: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0283: test   rax,rax
    0x20b0286: je     20b05e0
    0x20b028c: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0291: mov    r15,rax
    0x20b0294: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0299: mov    QWORD PTR [rsp+0x18],rbp
    0x20b029e: mov    ebp,DWORD PTR [rax+0x30]
    0x20b02a1: mov    edi,0x8
    0x20b02a6: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b02ab: mov    ebx,eax
    0x20b02ad: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b02b2: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b02b7: lea    r14,[rsp+0x120]
    0x20b02bf: mov    rdi,r14
    0x20b02c2: mov    rsi,rax
    0x20b02c5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b02ca: mov    rdi,r15
    0x20b02cd: mov    r15,QWORD PTR [rsp+0x30]
    0x20b02d2: mov    esi,ebp
    0x20b02d4: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b02d9: mov    r13,QWORD PTR [rip+0x1a5c0a8]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b02e0: mov    edx,ebx
    0x20b02e2: mov    rcx,r14
    0x20b02e5: lea    r14,[rsp+0x80]
    0x20b02ed: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b02f2: test   al,al
    0x20b02f4: jne    20b05e0
    0x20b02fa: mov    rdi,QWORD PTR [rsp]
    0x20b02fe: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b0303: mov    rdi,rax
    0x20b0306: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b030b: mov    rbx,rax
    0x20b030e: mov    rdi,r12
    0x20b0311: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b0316: lea    rbp,[rsp+0x118]
    0x20b031e: mov    rdi,rbp
    0x20b0321: mov    rsi,rax
    0x20b0324: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b0329: mov    rdi,rbx
    0x20b032c: mov    rsi,rbp
    0x20b032f: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b0334: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b0339: test   rax,rax
    0x20b033c: je     20b05e0
    0x20b0342: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20b0347: mov    rdi,rax
    0x20b034a: call   1f72800 <GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() const@plt>
    0x20b034f: mov    r15d,eax
    0x20b0352: mov    rbp,QWORD PTR [rsp]
    0x20b0356: mov    rdi,rbp
    0x20b0359: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x20b035e: lea    r14,[rsp+0xa0]
    0x20b0366: mov    rdi,r14
    0x20b0369: mov    rsi,rax
    0x20b036c: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20b0371: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20b0376: mov    rdi,rax
    0x20b0379: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20b037e: mov    esi,0x1
    0x20b0383: mov    rdi,rax
    0x20b0386: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x20b038b: mov    ebx,eax
    0x20b038d: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b0392: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20b0397: mov    rdi,rax
    0x20b039a: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x20b039f: mov    ecx,0x0
    0x20b03a4: lea    rdi,[rsp+0x80]
    0x20b03ac: mov    esi,r15d
    0x20b03af: mov    rdx,r14
    0x20b03b2: lea    r14,[rsp+0x80]
    0x20b03ba: mov    r8d,ebx
    0x20b03bd: mov    r9,rbp
    0x20b03c0: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b03c5: push   rax
    0x20b03c6: push   rbp
    0x20b03c7: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20b03cc: add    rsp,0x10
    0x20b03d0: mov    rdi,rbp
    0x20b03d3: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b03d8: mov    rdi,rax
    0x20b03db: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b03e0: cmp    eax,0xffffffff
    0x20b03e3: lea    r13,[rsp+0x10]
    0x20b03e8: je     20b04d5
    0x20b03ee: mov    rdi,rbp
    0x20b03f1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b03f6: mov    rdi,rax
    0x20b03f9: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b03fe: mov    ebx,eax
    0x20b0400: mov    rdi,QWORD PTR [rsp]
    0x20b0404: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0409: cmp    ebx,eax
    0x20b040b: je     20b04d5
    0x20b0411: mov    rdi,rbp
    0x20b0414: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b0419: mov    rdi,rax
    0x20b041c: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x20b0421: mov    ebx,eax
    0x20b0423: mov    rdi,rbp
    0x20b0426: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b042b: mov    rbp,rax
    0x20b042e: mov    rdi,QWORD PTR [rsp]
    0x20b0432: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0437: mov    rdi,rbp
    0x20b043a: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b043f: mov    esi,eax
    0x20b0441: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20b0446: sub    ebx,eax
    0x20b0448: cmp    ebx,r15d
    0x20b044b: jg     20b04d5
    0x20b0451: mov    esi,0x4b
    0x20b0456: mov    rdi,r13
    0x20b0459: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b045e: mov    rdi,r14
    0x20b0461: mov    rsi,r13
    0x20b0464: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b0469: mov    rdi,QWORD PTR [rsp]
    0x20b046d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0472: mov    rbx,rax
    0x20b0475: mov    rdi,rbp
    0x20b0478: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b047d: mov    rdi,rax
    0x20b0480: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b0485: mov    rdi,rbx
    0x20b0488: mov    esi,eax
    0x20b048a: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20b048f: test   al,al
    0x20b0491: jne    20b04bd
    0x20b0493: mov    rdi,QWORD PTR [rsp]
    0x20b0497: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b049c: mov    rbx,rax
    0x20b049f: mov    rdi,rbp
    0x20b04a2: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20b04a7: mov    rdi,rax
    0x20b04aa: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20b04af: mov    rdi,rbx
    0x20b04b2: mov    esi,eax
    0x20b04b4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b04b9: test   al,al
    0x20b04bb: je     20b04d5
    0x20b04bd: mov    esi,0x4b
    0x20b04c2: mov    rdi,r13
    0x20b04c5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b04ca: mov    rdi,r14
    0x20b04cd: mov    rsi,r13
    0x20b04d0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b04d5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20b04da: mov    rdi,rax
    0x20b04dd: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20b04e2: mov    rbx,rax
    0x20b04e5: mov    rdi,rbx
    0x20b04e8: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20b04ed: mov    rbp,rax
    0x20b04f0: mov    rdi,rbx
    0x20b04f3: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20b04f8: mov    r15,rax
    0x20b04fb: cmp    rbp,r15
    0x20b04fe: je     20b05b8
    0x20b0504: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0510: mov    rdi,QWORD PTR [rbp+0x0]
    0x20b0514: cmp    rdi,QWORD PTR [rsp]
    0x20b0518: je     20b05ab
    0x20b051e: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x20b0523: mov    rdi,rax
    0x20b0526: mov    rsi,QWORD PTR [rsp+0x28]
    0x20b052b: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x20b0530: test   rax,rax
    0x20b0533: je     20b05ab
    0x20b0535: mov    esi,0x19
    0x20b053a: mov    rdi,r13
    0x20b053d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0542: mov    rdi,r14
    0x20b0545: mov    rsi,r13
    0x20b0548: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b054d: mov    rdi,QWORD PTR [rsp]
    0x20b0551: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0556: mov    rbx,rax
    0x20b0559: mov    rdi,QWORD PTR [rbp+0x0]
    0x20b055d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0562: mov    rdi,rbx
    0x20b0565: mov    esi,eax
    0x20b0567: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20b056c: test   al,al
    0x20b056e: jne    20b0593
    0x20b0570: mov    rdi,QWORD PTR [rsp]
    0x20b0574: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0579: mov    rbx,rax
    0x20b057c: mov    rdi,QWORD PTR [rbp+0x0]
    0x20b0580: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0585: mov    rdi,rbx
    0x20b0588: mov    esi,eax
    0x20b058a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b058f: test   al,al
    0x20b0591: je     20b05ab
    0x20b0593: mov    esi,0x19
    0x20b0598: mov    rdi,r13
    0x20b059b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b05a0: mov    rdi,r14
    0x20b05a3: mov    rsi,r13
    0x20b05a6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b05ab: add    rbp,0x8
    0x20b05af: cmp    r15,rbp
    0x20b05b2: jne    20b0510
    0x20b05b8: lea    rdi,[r12+0x28]
    0x20b05bd: xor    esi,esi
    0x20b05bf: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20b05c4: mov    r15,QWORD PTR [rsp+0x30]
    0x20b05c9: mov    r13,QWORD PTR [rip+0x1a5bdb8]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b05d0: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b05d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b05e0: mov    rdi,rbp
    0x20b05e3: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x20b05e8: test   al,al
    0x20b05ea: je     20b1360
    0x20b05f0: mov    rdi,rbp
    0x20b05f3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b05f8: mov    rcx,QWORD PTR [rsp+0x8]
    0x20b05fd: cmp    eax,DWORD PTR [rcx+0x30]
    0x20b0600: je     20b1360
    0x20b0606: mov    rdi,QWORD PTR [rsp]
    0x20b060a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b060f: mov    rbx,rax
    0x20b0612: mov    rdi,rbp
    0x20b0615: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b061a: mov    edx,0xc298a89c
    0x20b061f: xor    ecx,ecx
    0x20b0621: xor    r8d,r8d
    0x20b0624: xor    r9d,r9d
    0x20b0627: mov    rdi,rbx
    0x20b062a: mov    esi,eax
    0x20b062c: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x20b0631: test   al,al
    0x20b0633: jne    20b1360
    0x20b0639: mov    rdi,rbp
    0x20b063c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0641: mov    rcx,QWORD PTR [rsp+0x8]
    0x20b0646: cmp    eax,DWORD PTR [rcx+0x30]
    0x20b0649: mov    QWORD PTR [rsp+0x18],rbp
    0x20b064e: je     20b073e
    0x20b0654: mov    rdi,QWORD PTR [rsp]
    0x20b0658: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b065d: mov    rbx,rax
    0x20b0660: mov    rdi,rbp
    0x20b0663: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0668: mov    rdi,rbx
    0x20b066b: mov    esi,eax
    0x20b066d: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20b0672: cmp    eax,0x3
    0x20b0675: jg     20b073e
    0x20b067b: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0680: mov    r15,rax
    0x20b0683: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0688: mov    ebp,DWORD PTR [rax+0x30]
    0x20b068b: xor    edi,edi
    0x20b068d: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0692: mov    ebx,eax
    0x20b0694: mov    rdi,QWORD PTR [rsp+0x28]
    0x20b0699: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b069e: lea    r13,[rsp+0x110]
    0x20b06a6: mov    rdi,r13
    0x20b06a9: mov    rsi,rax
    0x20b06ac: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b06b1: mov    rdi,r15
    0x20b06b4: mov    esi,ebp
    0x20b06b6: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b06bb: mov    edx,ebx
    0x20b06bd: mov    rcx,r13
    0x20b06c0: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b06c5: test   al,al
    0x20b06c7: jne    20b073e
    0x20b06c9: mov    rbp,QWORD PTR [rsp]
    0x20b06cd: mov    rdi,rbp
    0x20b06d0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b06d5: mov    rbx,rax
    0x20b06d8: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b06dd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b06e2: mov    rdi,rbx
    0x20b06e5: mov    esi,eax
    0x20b06e7: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x20b06ec: mov    rdi,r14
    0x20b06ef: mov    esi,eax
    0x20b06f1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b06f6: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b06fb: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x20b0700: mov    ebx,eax
    0x20b0702: mov    rdi,rbp
    0x20b0705: mov    rbp,QWORD PTR [rsp+0x18]
    0x20b070a: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x20b070f: xor    esi,esi
    0x20b0711: cmp    ebx,eax
    0x20b0713: setg   sil
    0x20b0717: add    esi,esi
    0x20b0719: lea    rbx,[rsp+0x10]
    0x20b071e: mov    rdi,rbx
    0x20b0721: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0726: mov    rdi,r14
    0x20b0729: mov    rsi,rbx
    0x20b072c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b0731: mov    rdi,QWORD PTR [rsp+0x48]
    0x20b0736: mov    rsi,r14
    0x20b0739: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b073e: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0743: mov    ebx,DWORD PTR [rax+0x30]
    0x20b0746: mov    rdi,rbp
    0x20b0749: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b074e: mov    edi,ebx
    0x20b0750: mov    esi,eax
    0x20b0752: call   1e139d0 <GameCore::Unit::Operations::SpyStealTechBoost::FindBestBoostToSteal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x20b0757: mov    ebp,eax
    0x20b0759: cmp    ebp,0xffffffff
    0x20b075c: mov    r13,QWORD PTR [rsp+0x28]
    0x20b0761: je     20b0862
    0x20b0767: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b076c: mov    rbx,rax
    0x20b076f: call   1e57070 <GameCore::Unit::Operations::SpyStealTechBoost::GetOperationHash()@plt>
    0x20b0774: mov    rdi,rbx
    0x20b0777: mov    esi,eax
    0x20b0779: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b077e: mov    rbx,rax
    0x20b0781: test   rbx,rbx
    0x20b0784: je     20b0862
    0x20b078a: mov    rdi,r13
    0x20b078d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0792: mov    r15,rax
    0x20b0795: mov    rdi,rbx
    0x20b0798: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b079d: mov    rdi,rax
    0x20b07a0: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b07a5: mov    edx,0x1
    0x20b07aa: mov    rdi,r15
    0x20b07ad: mov    esi,eax
    0x20b07af: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b07b4: test   rax,rax
    0x20b07b7: je     20b0862
    0x20b07bd: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b07c2: mov    QWORD PTR [rsp+0x38],rax
    0x20b07c7: mov    rax,QWORD PTR [rsp+0x8]
    0x20b07cc: mov    eax,DWORD PTR [rax+0x30]
    0x20b07cf: mov    DWORD PTR [rsp+0x20],eax
    0x20b07d3: mov    edi,0x2
    0x20b07d8: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b07dd: mov    DWORD PTR [rsp+0x44],eax
    0x20b07e1: mov    rdi,r13
    0x20b07e4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b07e9: mov    r15,rax
    0x20b07ec: mov    rdi,rbx
    0x20b07ef: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b07f4: mov    rdi,rax
    0x20b07f7: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b07fc: mov    edx,0x1
    0x20b0801: mov    rdi,r15
    0x20b0804: mov    esi,eax
    0x20b0806: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b080b: mov    rdi,rax
    0x20b080e: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0813: lea    rbx,[rsp+0x108]
    0x20b081b: mov    rdi,rbx
    0x20b081e: mov    rsi,rax
    0x20b0821: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0826: mov    rdi,QWORD PTR [rsp+0x38]
    0x20b082b: mov    esi,DWORD PTR [rsp+0x20]
    0x20b082f: mov    edx,DWORD PTR [rsp+0x44]
    0x20b0833: mov    rcx,rbx
    0x20b0836: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b083b: test   al,al
    0x20b083d: jne    20b0862
    0x20b083f: mov    rdi,QWORD PTR [rsp]
    0x20b0843: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x20b0848: mov    rdi,r14
    0x20b084b: mov    rsi,rax
    0x20b084e: mov    edx,ebp
    0x20b0850: call   1eb31b0 <GameCore::AI::Research::TechValue(GameCore::TechTypes) const@plt>
    0x20b0855: lea    rdi,[r12+0x10]
    0x20b085a: mov    rsi,r14
    0x20b085d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0862: mov    QWORD PTR [rsp+0x20],r12
    0x20b0867: mov    rdi,r13
    0x20b086a: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b086f: xor    esi,esi
    0x20b0871: xor    edx,edx
    0x20b0873: xor    ecx,ecx
    0x20b0875: xor    r8d,r8d
    0x20b0878: xor    r9d,r9d
    0x20b087b: mov    rdi,rax
    0x20b087e: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20b0883: test   eax,eax
    0x20b0885: jle    20b0992
    0x20b088b: mov    rax,QWORD PTR [rsp+0x20]
    0x20b0890: lea    rax,[rax+0x14]
    0x20b0894: mov    QWORD PTR [rsp+0x38],rax
    0x20b0899: xor    r15d,r15d
    0x20b089c: nop    DWORD PTR [rax+0x0]
    0x20b08a0: mov    rdi,r13
    0x20b08a3: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b08a8: mov    rdi,rax
    0x20b08ab: mov    esi,r15d
    0x20b08ae: call   1e74c80 <GameCore::City::Districts::GetDistrictByIndex(unsigned int) const@plt>
    0x20b08b3: mov    rbx,rax
    0x20b08b6: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b08bb: mov    rbp,rax
    0x20b08be: mov    rax,QWORD PTR [rsp+0x8]
    0x20b08c3: mov    r14d,DWORD PTR [rax+0x30]
    0x20b08c7: mov    edi,0x8
    0x20b08cc: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b08d1: mov    r12d,eax
    0x20b08d4: mov    r13,rbx
    0x20b08d7: mov    rdi,rbx
    0x20b08da: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b08df: lea    rbx,[rsp+0x100]
    0x20b08e7: mov    rdi,rbx
    0x20b08ea: mov    rsi,rax
    0x20b08ed: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b08f2: mov    rdi,rbp
    0x20b08f5: mov    esi,r14d
    0x20b08f8: lea    r14,[rsp+0x80]
    0x20b0900: mov    edx,r12d
    0x20b0903: mov    rcx,rbx
    0x20b0906: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b090b: test   al,al
    0x20b090d: jne    20b0964
    0x20b090f: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0914: mov    edi,DWORD PTR [rax+0x30]
    0x20b0917: mov    rsi,r13
    0x20b091a: call   1f3f350 <GameCore::Unit::Operations::SpyGreatWorkHeist::FindBestGreatWorkToSteal(GameCore::PlayerTypes, GameCore::District::Instance const*)@plt>
    0x20b091f: cmp    eax,0xffffffff
    0x20b0922: je     20b0964
    0x20b0924: mov    esi,0xfa
    0x20b0929: lea    rbp,[rsp+0x98]
    0x20b0931: mov    rdi,rbp
    0x20b0934: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0939: mov    rax,QWORD PTR [rip+0x1a66f50]        # 3b17890 <GameCore::PSEUDOYIELD_GPP_ARTIST-0xe8e60>
    0x20b0940: mov    edx,DWORD PTR [rax]
    0x20b0942: mov    r8d,0xffffffff
    0x20b0948: mov    rdi,r14
    0x20b094b: mov    rsi,rbp
    0x20b094e: mov    rcx,QWORD PTR [rsp]
    0x20b0952: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20b0957: mov    rdi,QWORD PTR [rsp+0x38]
    0x20b095c: mov    rsi,r14
    0x20b095f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0964: add    r15d,0x1
    0x20b0968: mov    r13,QWORD PTR [rsp+0x28]
    0x20b096d: mov    rdi,r13
    0x20b0970: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0975: xor    esi,esi
    0x20b0977: xor    edx,edx
    0x20b0979: xor    ecx,ecx
    0x20b097b: xor    r8d,r8d
    0x20b097e: xor    r9d,r9d
    0x20b0981: mov    rdi,rax
    0x20b0984: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20b0989: cmp    r15d,eax
    0x20b098c: jl     20b08a0
    0x20b0992: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0997: mov    rbx,rax
    0x20b099a: call   1f13fa0 <GameCore::Unit::Operations::SpySabotageProduction::GetOperationHash()@plt>
    0x20b099f: mov    rdi,rbx
    0x20b09a2: mov    esi,eax
    0x20b09a4: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b09a9: mov    rbx,rax
    0x20b09ac: test   rbx,rbx
    0x20b09af: je     20b0b82
    0x20b09b5: mov    rdi,r13
    0x20b09b8: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b09bd: mov    rbp,rax
    0x20b09c0: mov    rdi,rbx
    0x20b09c3: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b09c8: mov    rdi,rax
    0x20b09cb: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b09d0: mov    edx,0x1
    0x20b09d5: mov    rdi,rbp
    0x20b09d8: mov    esi,eax
    0x20b09da: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b09df: test   rax,rax
    0x20b09e2: je     20b0b82
    0x20b09e8: mov    rdi,r13
    0x20b09eb: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b09f0: mov    rbp,rax
    0x20b09f3: mov    rdi,rbx
    0x20b09f6: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b09fb: mov    rdi,rax
    0x20b09fe: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0a03: mov    edx,0x1
    0x20b0a08: mov    rdi,rbp
    0x20b0a0b: mov    esi,eax
    0x20b0a0d: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0a12: mov    rbx,rax
    0x20b0a15: test   rbx,rbx
    0x20b0a18: je     20b0b82
    0x20b0a1e: mov    rdi,rbx
    0x20b0a21: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0a26: test   al,al
    0x20b0a28: je     20b0b82
    0x20b0a2e: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0a33: mov    r12,rax
    0x20b0a36: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0a3b: mov    r15d,DWORD PTR [rax+0x30]
    0x20b0a3f: mov    edi,0x4
    0x20b0a44: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0a49: mov    ebp,eax
    0x20b0a4b: mov    rdi,rbx
    0x20b0a4e: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0a53: lea    r13,[rsp+0xf8]
    0x20b0a5b: mov    rdi,r13
    0x20b0a5e: mov    rsi,rax
    0x20b0a61: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0a66: mov    rdi,r12
    0x20b0a69: mov    esi,r15d
    0x20b0a6c: mov    edx,ebp
    0x20b0a6e: mov    rcx,r13
    0x20b0a71: mov    r13,QWORD PTR [rsp+0x28]
    0x20b0a76: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0a7b: test   al,al
    0x20b0a7d: jne    20b0b82
    0x20b0a83: xor    esi,esi
    0x20b0a85: lea    rdi,[rsp+0x10]
    0x20b0a8a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0a8f: mov    rdi,r14
    0x20b0a92: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20b0a97: mov    rdi,r13
    0x20b0a9a: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20b0a9f: mov    rbp,rax
    0x20b0aa2: mov    rdi,rbx
    0x20b0aa5: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20b0aaa: mov    rdi,rax
    0x20b0aad: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20b0ab2: mov    rdi,rbp
    0x20b0ab5: mov    esi,eax
    0x20b0ab7: mov    rdx,r14
    0x20b0aba: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20b0abf: mov    rdi,r14
    0x20b0ac2: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20b0ac7: mov    rbx,rax
    0x20b0aca: mov    rdi,r14
    0x20b0acd: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20b0ad2: mov    rbp,rax
    0x20b0ad5: cmp    rbx,rbp
    0x20b0ad8: mov    r15,QWORD PTR [rsp+0x20]
    0x20b0add: lea    r12,[rsp+0x78]
    0x20b0ae2: je     20b0b34
    0x20b0ae4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0af0: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20b0af5: mov    esi,DWORD PTR [rbx]
    0x20b0af7: mov    rdi,rax
    0x20b0afa: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20b0aff: mov    rdi,rax
    0x20b0b02: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x20b0b07: xorps  xmm0,xmm0
    0x20b0b0a: cvtsi2ss xmm0,eax
    0x20b0b0e: mulss  xmm0,DWORD PTR [rip+0xd4b83e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20b0b16: mov    rdi,r12
    0x20b0b19: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20b0b1e: lea    rdi,[rsp+0x10]
    0x20b0b23: mov    rsi,r12
    0x20b0b26: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20b0b2b: add    rbx,0x4
    0x20b0b2f: cmp    rbp,rbx
    0x20b0b32: jne    20b0af0
    0x20b0b34: lea    rbx,[rsp+0x70]
    0x20b0b39: mov    rdi,rbx
    0x20b0b3c: lea    rsi,[rsp+0x10]
    0x20b0b41: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b0b46: mov    rax,QWORD PTR [rip+0x1a5bd0b]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20b0b4d: mov    edx,DWORD PTR [rax]
    0x20b0b4f: mov    rdi,r12
    0x20b0b52: mov    rsi,rbx
    0x20b0b55: mov    rcx,QWORD PTR [rsp]
    0x20b0b59: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20b0b5e: lea    rbx,[rsp+0x10]
    0x20b0b63: mov    rdi,rbx
    0x20b0b66: mov    rsi,r12
    0x20b0b69: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0b6e: lea    rdi,[r15+0x18]
    0x20b0b72: mov    rsi,rbx
    0x20b0b75: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0b7a: mov    rdi,r14
    0x20b0b7d: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20b0b82: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0b87: mov    rbx,rax
    0x20b0b8a: call   1ef6090 <GameCore::Unit::Operations::SpySiphonFunds::GetOperationHash()@plt>
    0x20b0b8f: mov    rdi,rbx
    0x20b0b92: mov    esi,eax
    0x20b0b94: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0b99: mov    rbp,rax
    0x20b0b9c: test   rbp,rbp
    0x20b0b9f: je     20b0cf5
    0x20b0ba5: mov    rdi,r13
    0x20b0ba8: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0bad: mov    rbx,rax
    0x20b0bb0: mov    rdi,rbp
    0x20b0bb3: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0bb8: mov    rdi,rax
    0x20b0bbb: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0bc0: mov    edx,0x1
    0x20b0bc5: mov    rdi,rbx
    0x20b0bc8: mov    esi,eax
    0x20b0bca: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0bcf: test   rax,rax
    0x20b0bd2: je     20b0cf5
    0x20b0bd8: mov    rdi,r13
    0x20b0bdb: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0be0: mov    rbx,rax
    0x20b0be3: mov    rdi,rbp
    0x20b0be6: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0beb: mov    rdi,rax
    0x20b0bee: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0bf3: mov    edx,0x1
    0x20b0bf8: mov    rdi,rbx
    0x20b0bfb: mov    esi,eax
    0x20b0bfd: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0c02: mov    rbx,rax
    0x20b0c05: test   rbx,rbx
    0x20b0c08: je     20b0cf5
    0x20b0c0e: mov    rdi,rbx
    0x20b0c11: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0c16: test   al,al
    0x20b0c18: je     20b0cf5
    0x20b0c1e: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0c23: mov    r15,rax
    0x20b0c26: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0c2b: mov    r12d,DWORD PTR [rax+0x30]
    0x20b0c2f: mov    edi,0x5
    0x20b0c34: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0c39: mov    r13d,eax
    0x20b0c3c: mov    rdi,rbx
    0x20b0c3f: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0c44: lea    rbx,[rsp+0xf0]
    0x20b0c4c: mov    rdi,rbx
    0x20b0c4f: mov    rsi,rax
    0x20b0c52: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0c57: mov    rdi,r15
    0x20b0c5a: mov    esi,r12d
    0x20b0c5d: mov    edx,r13d
    0x20b0c60: mov    r13,QWORD PTR [rsp+0x28]
    0x20b0c65: mov    rcx,rbx
    0x20b0c68: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0c6d: test   al,al
    0x20b0c6f: jne    20b0cf5
    0x20b0c75: mov    rax,QWORD PTR [rip+0x1a5bd84]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20b0c7c: mov    r15,rax
    0x20b0c7f: mov    edx,DWORD PTR [r15]
    0x20b0c82: lea    rbx,[rsp+0x68]
    0x20b0c87: mov    rdi,rbx
    0x20b0c8a: mov    rsi,r13
    0x20b0c8d: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20b0c92: mov    rdi,rbp
    0x20b0c95: call   1e278c0 <GameCore::Definition::UnitOperation::GetTurns() const@plt>
    0x20b0c9a: lea    rbp,[rsp+0x10]
    0x20b0c9f: mov    rdi,rbp
    0x20b0ca2: mov    esi,eax
    0x20b0ca4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0ca9: mov    rdi,r14
    0x20b0cac: mov    rsi,rbx
    0x20b0caf: mov    rdx,rbp
    0x20b0cb2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20b0cb7: lea    rbx,[rsp+0x60]
    0x20b0cbc: mov    rdi,rbx
    0x20b0cbf: mov    rsi,r14
    0x20b0cc2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b0cc7: mov    edx,DWORD PTR [r15]
    0x20b0cca: mov    rdi,rbp
    0x20b0ccd: mov    rsi,rbx
    0x20b0cd0: mov    rcx,QWORD PTR [rsp]
    0x20b0cd4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20b0cd9: mov    rdi,r14
    0x20b0cdc: mov    rsi,rbp
    0x20b0cdf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0ce4: mov    rax,QWORD PTR [rsp+0x20]
    0x20b0ce9: lea    rdi,[rax+0x1c]
    0x20b0ced: mov    rsi,r14
    0x20b0cf0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0cf5: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0cfa: mov    rbx,rax
    0x20b0cfd: call   1fb1300 <GameCore::Unit::Operations::SpyRecruitPartisans::GetOperationHash()@plt>
    0x20b0d02: mov    rdi,rbx
    0x20b0d05: mov    esi,eax
    0x20b0d07: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0d0c: mov    rbx,rax
    0x20b0d0f: mov    rdi,QWORD PTR [rsp]
    0x20b0d13: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b0d18: mov    rbp,rax
    0x20b0d1b: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b0d20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0d25: mov    rdi,rbp
    0x20b0d28: mov    esi,eax
    0x20b0d2a: call   1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x20b0d2f: test   rbx,rbx
    0x20b0d32: je     20b0e66
    0x20b0d38: test   al,al
    0x20b0d3a: jne    20b0e66
    0x20b0d40: mov    rdi,r13
    0x20b0d43: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0d48: mov    rbp,rax
    0x20b0d4b: mov    rdi,rbx
    0x20b0d4e: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0d53: mov    rdi,rax
    0x20b0d56: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0d5b: mov    edx,0x1
    0x20b0d60: mov    rdi,rbp
    0x20b0d63: mov    esi,eax
    0x20b0d65: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0d6a: test   rax,rax
    0x20b0d6d: je     20b0e66
    0x20b0d73: mov    rdi,r13
    0x20b0d76: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0d7b: mov    rbp,rax
    0x20b0d7e: mov    rdi,rbx
    0x20b0d81: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0d86: mov    rdi,rax
    0x20b0d89: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0d8e: mov    edx,0x1
    0x20b0d93: mov    rdi,rbp
    0x20b0d96: mov    esi,eax
    0x20b0d98: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0d9d: mov    rbx,rax
    0x20b0da0: test   rbx,rbx
    0x20b0da3: je     20b0e66
    0x20b0da9: mov    rdi,rbx
    0x20b0dac: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0db1: test   al,al
    0x20b0db3: je     20b0e66
    0x20b0db9: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0dbe: mov    r12,rax
    0x20b0dc1: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0dc6: mov    r15d,DWORD PTR [rax+0x30]
    0x20b0dca: mov    edi,0x6
    0x20b0dcf: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0dd4: mov    ebp,eax
    0x20b0dd6: mov    rdi,rbx
    0x20b0dd9: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0dde: lea    rbx,[rsp+0xe8]
    0x20b0de6: mov    rdi,rbx
    0x20b0de9: mov    rsi,rax
    0x20b0dec: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0df1: mov    rdi,r12
    0x20b0df4: mov    esi,r15d
    0x20b0df7: mov    edx,ebp
    0x20b0df9: mov    rcx,rbx
    0x20b0dfc: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0e01: test   al,al
    0x20b0e03: jne    20b0e66
    0x20b0e05: mov    rdi,QWORD PTR [rsp]
    0x20b0e09: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b0e0e: mov    rdi,rax
    0x20b0e11: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b0e16: mov    rbx,rax
    0x20b0e19: mov    rdi,QWORD PTR [rsp+0x20]
    0x20b0e1e: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b0e23: lea    rbp,[rsp+0xe0]
    0x20b0e2b: mov    rdi,rbp
    0x20b0e2e: mov    rsi,rax
    0x20b0e31: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b0e36: mov    rdi,rbx
    0x20b0e39: mov    rsi,rbp
    0x20b0e3c: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b0e41: test   rax,rax
    0x20b0e44: je     20b0e66
    0x20b0e46: mov    rdi,r14
    0x20b0e49: mov    rsi,rax
    0x20b0e4c: mov    rdx,QWORD PTR [rsp]
    0x20b0e50: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20b0e55: mov    rax,QWORD PTR [rsp+0x20]
    0x20b0e5a: lea    rdi,[rax+0x20]
    0x20b0e5e: mov    rsi,r14
    0x20b0e61: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b0e66: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b0e6b: mov    rbx,rax
    0x20b0e6e: call   1eb4270 <GameCore::Unit::Operations::SpyDisruptRocketry::GetOperationHash()@plt>
    0x20b0e73: mov    rdi,rbx
    0x20b0e76: mov    esi,eax
    0x20b0e78: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b0e7d: mov    rbx,rax
    0x20b0e80: test   rbx,rbx
    0x20b0e83: je     20b104d
    0x20b0e89: mov    rdi,r13
    0x20b0e8c: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0e91: mov    rbp,rax
    0x20b0e94: mov    rdi,rbx
    0x20b0e97: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0e9c: mov    rdi,rax
    0x20b0e9f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0ea4: mov    edx,0x1
    0x20b0ea9: mov    rdi,rbp
    0x20b0eac: mov    esi,eax
    0x20b0eae: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0eb3: test   rax,rax
    0x20b0eb6: je     20b104d
    0x20b0ebc: mov    rdi,r13
    0x20b0ebf: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20b0ec4: mov    rbp,rax
    0x20b0ec7: mov    rdi,rbx
    0x20b0eca: call   1ee5ba0 <GameCore::Definition::UnitOperation::GetTargetDistrictReference() const@plt>
    0x20b0ecf: mov    rdi,rax
    0x20b0ed2: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20b0ed7: mov    edx,0x1
    0x20b0edc: mov    rdi,rbp
    0x20b0edf: mov    esi,eax
    0x20b0ee1: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20b0ee6: mov    rbx,rax
    0x20b0ee9: test   rbx,rbx
    0x20b0eec: je     20b104d
    0x20b0ef2: mov    rdi,rbx
    0x20b0ef5: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x20b0efa: test   al,al
    0x20b0efc: je     20b104d
    0x20b0f02: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b0f07: mov    r12,rax
    0x20b0f0a: mov    rax,QWORD PTR [rsp+0x8]
    0x20b0f0f: mov    r15d,DWORD PTR [rax+0x30]
    0x20b0f13: mov    edi,0x7
    0x20b0f18: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b0f1d: mov    ebp,eax
    0x20b0f1f: mov    rdi,rbx
    0x20b0f22: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20b0f27: lea    rbx,[rsp+0xd8]
    0x20b0f2f: mov    rdi,rbx
    0x20b0f32: mov    rsi,rax
    0x20b0f35: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b0f3a: mov    rdi,r12
    0x20b0f3d: mov    esi,r15d
    0x20b0f40: mov    edx,ebp
    0x20b0f42: mov    rcx,rbx
    0x20b0f45: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b0f4a: test   al,al
    0x20b0f4c: jne    20b104d
    0x20b0f52: mov    rdi,QWORD PTR [rsp]
    0x20b0f56: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b0f5b: mov    rdi,rax
    0x20b0f5e: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b0f63: mov    rbx,rax
    0x20b0f66: mov    rdi,QWORD PTR [rsp+0x20]
    0x20b0f6b: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b0f70: lea    rbp,[rsp+0xd0]
    0x20b0f78: mov    rdi,rbp
    0x20b0f7b: mov    rsi,rax
    0x20b0f7e: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b0f83: mov    rdi,rbx
    0x20b0f86: mov    rsi,rbp
    0x20b0f89: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b0f8e: test   rax,rax
    0x20b0f91: je     20b104d
    0x20b0f97: mov    rbp,QWORD PTR [rsp]
    0x20b0f9b: mov    rdi,rbp
    0x20b0f9e: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20b0fa3: mov    rdi,rax
    0x20b0fa6: call   1f11850 <GameCore::AI::Diplomatic::GetNumMajorsMet() const@plt>
    0x20b0fab: mov    ebx,eax
    0x20b0fad: mov    rdi,rbp
    0x20b0fb0: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20b0fb5: mov    rbp,rax
    0x20b0fb8: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b0fbd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20b0fc2: mov    rdi,rbp
    0x20b0fc5: mov    esi,eax
    0x20b0fc7: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x20b0fcc: sub    ebx,eax
    0x20b0fce: imul   esi,ebx,0x96
    0x20b0fd4: mov    rdi,r14
    0x20b0fd7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b0fdc: mov    rdi,r13
    0x20b0fdf: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20b0fe4: mov    rdi,rax
    0x20b0fe7: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x20b0fec: cmp    eax,0xffffffff
    0x20b0fef: je     20b103c
    0x20b0ff1: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20b0ff6: mov    rbx,rax
    0x20b0ff9: mov    rdi,r13
    0x20b0ffc: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20b1001: mov    rdi,rax
    0x20b1004: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x20b1009: mov    rdi,rbx
    0x20b100c: mov    esi,eax
    0x20b100e: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x20b1013: mov    rdi,rax
    0x20b1016: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x20b101b: test   al,al
    0x20b101d: je     20b103c
    0x20b101f: mov    esi,0x3
    0x20b1024: lea    rbx,[rsp+0x10]
    0x20b1029: mov    rdi,rbx
    0x20b102c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b1031: mov    rdi,r14
    0x20b1034: mov    rsi,rbx
    0x20b1037: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20b103c: mov    rax,QWORD PTR [rsp+0x20]
    0x20b1041: lea    rdi,[rax+0x24]
    0x20b1045: mov    rsi,r14
    0x20b1048: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b104d: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b1052: mov    rbx,rax
    0x20b1055: call   1e5b0b0 <GameCore::Unit::Operations::XP1::SpyFomentUnrest::GetOperationHash()@plt>
    0x20b105a: mov    rdi,rbx
    0x20b105d: mov    esi,eax
    0x20b105f: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b1064: test   rax,rax
    0x20b1067: mov    r12,QWORD PTR [rsp+0x20]
    0x20b106c: je     20b11b5
    0x20b1072: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b1077: mov    r15,rax
    0x20b107a: mov    rax,QWORD PTR [rsp+0x8]
    0x20b107f: mov    ebp,DWORD PTR [rax+0x30]
    0x20b1082: mov    edi,0x9
    0x20b1087: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b108c: mov    ebx,eax
    0x20b108e: mov    rdi,r13
    0x20b1091: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b1096: lea    r13,[rsp+0xc8]
    0x20b109e: mov    rdi,r13
    0x20b10a1: mov    rsi,rax
    0x20b10a4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b10a9: mov    rdi,r15
    0x20b10ac: mov    esi,ebp
    0x20b10ae: mov    edx,ebx
    0x20b10b0: mov    rcx,r13
    0x20b10b3: mov    r13,QWORD PTR [rsp+0x28]
    0x20b10b8: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b10bd: test   al,al
    0x20b10bf: jne    20b11b5
    0x20b10c5: mov    rdi,QWORD PTR [rsp]
    0x20b10c9: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b10ce: mov    rdi,rax
    0x20b10d1: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b10d6: mov    rbx,rax
    0x20b10d9: mov    rdi,r12
    0x20b10dc: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b10e1: lea    rbp,[rsp+0xc0]
    0x20b10e9: mov    rdi,rbp
    0x20b10ec: mov    rsi,rax
    0x20b10ef: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b10f4: mov    rdi,rbx
    0x20b10f7: mov    rsi,rbp
    0x20b10fa: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b10ff: mov    rbx,rax
    0x20b1102: test   rbx,rbx
    0x20b1105: je     20b11b5
    0x20b110b: lea    rbp,[rsp+0x58]
    0x20b1110: mov    rdi,rbp
    0x20b1113: mov    rsi,rbx
    0x20b1116: call   1e4ee00 <GameCore::AI::CityKnowledge::GetLoyaltyChange() const@plt>
    0x20b111b: xor    esi,esi
    0x20b111d: mov    rdi,r14
    0x20b1120: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b1125: mov    rdi,rbp
    0x20b1128: mov    rsi,r14
    0x20b112b: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20b1130: test   al,al
    0x20b1132: je     20b1146
    0x20b1134: mov    rdi,rbx
    0x20b1137: call   1e9dc90 <GameCore::AI::CityKnowledge::GetNextHighestIdentity() const@plt>
    0x20b113c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20b1141: cmp    eax,DWORD PTR [rcx+0x30]
    0x20b1144: je     20b1199
    0x20b1146: mov    rdi,QWORD PTR [rsp]
    0x20b114a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b114f: mov    rbp,rax
    0x20b1152: mov    rdi,rbx
    0x20b1155: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20b115a: mov    rdi,rbp
    0x20b115d: mov    esi,eax
    0x20b115f: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b1164: test   al,al
    0x20b1166: je     20b11b5
    0x20b1168: lea    r15,[rsp+0x50]
    0x20b116d: mov    rdi,r15
    0x20b1170: mov    rsi,rbx
    0x20b1173: call   1edd770 <GameCore::AI::CityKnowledge::GetLoyalty() const@plt>
    0x20b1178: mov    esi,0x14
    0x20b117d: lea    rbp,[rsp+0x10]
    0x20b1182: mov    rdi,rbp
    0x20b1185: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b118a: mov    rdi,r15
    0x20b118d: mov    rsi,rbp
    0x20b1190: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20b1195: test   al,al
    0x20b1197: je     20b11b5
    0x20b1199: mov    rdi,r14
    0x20b119c: mov    rsi,rbx
    0x20b119f: mov    rdx,QWORD PTR [rsp]
    0x20b11a3: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20b11a8: lea    rdi,[r12+0x2c]
    0x20b11ad: mov    rsi,r14
    0x20b11b0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b11b5: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20b11ba: mov    rbx,rax
    0x20b11bd: call   1e7b730 <GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationHash()@plt>
    0x20b11c2: mov    rdi,rbx
    0x20b11c5: mov    esi,eax
    0x20b11c7: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x20b11cc: test   rax,rax
    0x20b11cf: je     20b12f9
    0x20b11d5: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x20b11da: mov    r15,rax
    0x20b11dd: mov    rax,QWORD PTR [rsp+0x8]
    0x20b11e2: mov    ebp,DWORD PTR [rax+0x30]
    0x20b11e5: mov    edi,0xa
    0x20b11ea: call   1e92d00 <GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct)@plt>
    0x20b11ef: mov    ebx,eax
    0x20b11f1: mov    rdi,r13
    0x20b11f4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20b11f9: lea    r13,[rsp+0xb8]
    0x20b1201: mov    rdi,r13
    0x20b1204: mov    rsi,rax
    0x20b1207: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20b120c: mov    rdi,r15
    0x20b120f: mov    esi,ebp
    0x20b1211: mov    edx,ebx
    0x20b1213: mov    rcx,r13
    0x20b1216: call   1ed8e20 <GameCore::Rules::Espionage::Instance::DoesPlayerHaveMissionUnderwayAt(GameCore::PlayerTypes, GameCore::UnitOperationTypes, GameCore::PlotCoord)@plt>
    0x20b121b: test   al,al
    0x20b121d: jne    20b12f9
    0x20b1223: mov    rdi,QWORD PTR [rsp]
    0x20b1227: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20b122c: mov    rdi,rax
    0x20b122f: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20b1234: mov    rbx,rax
    0x20b1237: mov    rdi,r12
    0x20b123a: call   1e80960 <GameCore::AI::EspionageCityAnalysis::GetCity() const@plt>
    0x20b123f: lea    rbp,[rsp+0xb0]
    0x20b1247: mov    rdi,rbp
    0x20b124a: mov    rsi,rax
    0x20b124d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x20b1252: mov    rdi,rbx
    0x20b1255: mov    rsi,rbp
    0x20b1258: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20b125d: mov    rbx,rax
    0x20b1260: test   rbx,rbx
    0x20b1263: je     20b12f9
    0x20b1269: mov    rdi,QWORD PTR [rsp]
    0x20b126d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b1272: mov    rbp,rax
    0x20b1275: mov    rdi,rbx
    0x20b1278: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20b127d: mov    rdi,rbp
    0x20b1280: mov    esi,eax
    0x20b1282: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20b1287: test   al,al
    0x20b1289: jne    20b12ad
    0x20b128b: mov    rdi,QWORD PTR [rsp]
    0x20b128f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20b1294: mov    rbp,rax
    0x20b1297: mov    rdi,rbx
    0x20b129a: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20b129f: mov    rdi,rbp
    0x20b12a2: mov    esi,eax
    0x20b12a4: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20b12a9: test   al,al
    0x20b12ab: je     20b12f9
    0x20b12ad: mov    rdi,QWORD PTR [rsp+0x18]
    0x20b12b2: call   1fa49c0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const&)@plt>
    0x20b12b7: mov    rbp,rax
    0x20b12ba: lea    r15,[rsp+0xa8]
    0x20b12c2: mov    rdi,r15
    0x20b12c5: mov    rsi,rbx
    0x20b12c8: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20b12cd: mov    rdi,rbp
    0x20b12d0: mov    rsi,r15
    0x20b12d3: call   1e10bd0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::Player::CityID) const@plt>
    0x20b12d8: test   rax,rax
    0x20b12db: je     20b12f9
    0x20b12dd: mov    rdi,r14
    0x20b12e0: mov    rsi,rbx
    0x20b12e3: mov    rdx,QWORD PTR [rsp]
    0x20b12e7: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20b12ec: lea    rdi,[r12+0x30]
    0x20b12f1: mov    rsi,r14
    0x20b12f4: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b12f9: cmp    DWORD PTR [r12+0x34],0x0
    0x20b12ff: mov    r15,QWORD PTR [rsp+0x30]
    0x20b1304: mov    r13,QWORD PTR [rip+0x1a5b07d]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b130b: mov    rbp,QWORD PTR [rsp+0x48]
    0x20b1310: jle    20b1360
    0x20b1312: mov    ebx,0x2c
    0x20b1317: nop    WORD PTR [rax+rax*1+0x0]
    0x20b1320: xor    esi,esi
    0x20b1322: mov    rdi,r14
    0x20b1325: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b132a: mov    rdi,rbp
    0x20b132d: mov    rsi,r14
    0x20b1330: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20b1335: test   al,al
    0x20b1337: je     20b1355
    0x20b1339: imul   esi,DWORD PTR [r12+0x34],0x96
    0x20b1342: mov    rdi,r14
    0x20b1345: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20b134a: mov    rdi,rbp
    0x20b134d: mov    rsi,r14
    0x20b1350: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x20b1355: add    rbp,0x4
    0x20b1359: add    rbx,0xfffffffffffffffc
    0x20b135d: jne    20b1320
    0x20b135f: nop
    0x20b1360: add    r12,0x38
    0x20b1364: cmp    r12,r15
    0x20b1367: jne    20b0200
    0x20b136d: mov    rax,QWORD PTR [rsp+0x8]
    0x20b1372: mov    BYTE PTR [rax+0x34],0x1
    0x20b1376: add    rsp,0x128
    0x20b137d: pop    rbx
    0x20b137e: pop    r12
    0x20b1380: pop    r13
    0x20b1382: pop    r14
    0x20b1384: pop    r15
    0x20b1386: pop    rbp
    0x20b1387: ret
    0x20b1388: jmp    20b138c
    0x20b138a: jmp    20b138c
    0x20b138c: mov    rbx,rax
    0x20b138f: lea    rdi,[rsp+0x80]
    0x20b1397: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20b139c: mov    rdi,rbx
    0x20b139f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20b0180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EspionageCityAnalysis
// XP2 pending 0x20b6680
GameCore::AI::EspionageCityAnalysis::EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&) {
    /* XP2 assembly
    0x20b6680: push   r15
    0x20b6682: push   r14
    0x20b6684: push   r13
    0x20b6686: push   r12
    0x20b6688: push   rbx
    0x20b6689: mov    r14,rsi
    0x20b668c: mov    r15,rdi
    0x20b668f: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x20b6694: lea    r12,[r14+0x8]
    0x20b6698: lea    rbx,[r15+0x8]
    0x20b669c: mov    r13d,0xb
    0x20b66a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b66b0: mov    rdi,rbx
    0x20b66b3: mov    rsi,r12
    0x20b66b6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b66bb: add    r12,0x4
    0x20b66bf: add    rbx,0x4
    0x20b66c3: add    r13,0xffffffffffffffff
    0x20b66c7: jne    20b66b0
    0x20b66c9: mov    eax,DWORD PTR [r14+0x34]
    0x20b66cd: mov    DWORD PTR [r15+0x34],eax
    0x20b66d1: pop    rbx
    0x20b66d2: pop    r12
    0x20b66d4: pop    r13
    0x20b66d6: pop    r14
    0x20b66d8: pop    r15
    0x20b66da: ret
    */
    throw "TODO: reconstruct 0x20b6680";
}
// XP2 pending 0x20b00a0
GameCore::AI::EspionageCityAnalysis::EspionageCityAnalysis() {
    /* XP2 assembly
    0x20b00a0: push   r14
    0x20b00a2: push   rbx
    0x20b00a3: push   rax
    0x20b00a4: mov    rbx,rdi
    0x20b00a7: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x20b00ac: add    rbx,0x8
    0x20b00b0: mov    r14d,0x2c
    0x20b00b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20b00c0: mov    rdi,rbx
    0x20b00c3: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20b00c8: add    rbx,0x4
    0x20b00cc: add    r14,0xfffffffffffffffc
    0x20b00d0: jne    20b00c0
    0x20b00d2: add    rsp,0x8
    0x20b00d6: pop    rbx
    0x20b00d7: pop    r14
    0x20b00d9: ret
    */
    throw "TODO: reconstruct 0x20b00a0";
}
// XP2 pending 0x20b00e0
void GameCore::AI::EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    /* XP2 assembly
    0x20b00e0: push   rbp
    0x20b00e1: push   r15
    0x20b00e3: push   r14
    0x20b00e5: push   r12
    0x20b00e7: push   rbx
    0x20b00e8: mov    r14d,edx
    0x20b00eb: mov    r15,rdi
    0x20b00ee: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x20b00f3: lea    rbp,[r15+0x8]
    0x20b00f7: mov    ebx,0x2c
    0x20b00fc: mov    r12,QWORD PTR [rip+0x1a5c285]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x20b0103: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0110: mov    rdi,rbp
    0x20b0113: mov    rsi,r12
    0x20b0116: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20b011b: add    rbp,0x4
    0x20b011f: add    rbx,0xfffffffffffffffc
    0x20b0123: jne    20b0110
    0x20b0125: mov    DWORD PTR [r15+0x34],r14d
    0x20b0129: pop    rbx
    0x20b012a: pop    r12
    0x20b012c: pop    r14
    0x20b012e: pop    r15
    0x20b0130: pop    rbp
    0x20b0131: ret
    */
    throw "TODO: reconstruct 0x20b00e0";
}
// XP2 pending 0x20b3da0
const GameCore::Player::CityID & GameCore::AI::EspionageCityAnalysis::GetCity() const {
    /* XP2 assembly
    0x20b3da0: mov    rax,rdi
    0x20b3da3: ret
    */
    throw "TODO: reconstruct 0x20b3da0";
}
// XP2 pending 0x20b42a0
GameCore::FixedPoint GameCore::AI::EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    /* XP2 assembly
    0x20b42a0: push   rbx
    0x20b42a1: mov    rbx,rdi
    0x20b42a4: movsxd rax,edx
    0x20b42a7: lea    rsi,[rsi+rax*4]
    0x20b42ab: add    rsi,0x8
    0x20b42af: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20b42b4: mov    rax,rbx
    0x20b42b7: pop    rbx
    0x20b42b8: ret
    */
    throw "TODO: reconstruct 0x20b42a0";
}
// XP2 pending 0x20afff0
AutoVariableString GameCore::AI::EspionageCityAnalysis::toString() const {
    /* XP2 assembly
    0x20afff0: push   rbp
    0x20afff1: push   r15
    0x20afff3: push   r14
    0x20afff5: push   rbx
    0x20afff6: push   rax
    0x20afff7: mov    rbx,rsi
    0x20afffa: mov    r14,rdi
    0x20afffd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20b0002: mov    esi,0x40
    0x20b0007: mov    rdi,r14
    0x20b000a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20b000f: mov    rdi,rbx
    0x20b0012: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20b0017: mov    ebp,eax
    0x20b0019: mov    rdi,rbx
    0x20b001c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x20b0021: mov    ecx,eax
    0x20b0023: lea    rsi,[rip+0xd59f39]        # 2e09f63 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x33>
    0x20b002a: xor    eax,eax
    0x20b002c: mov    rdi,r14
    0x20b002f: mov    edx,ebp
    0x20b0031: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20b0036: add    rbx,0x8
    0x20b003a: xor    ebp,ebp
    0x20b003c: lea    r15,[rip+0xd7c721]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x20b0043: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0050: test   rbp,rbp
    0x20b0053: je     20b0060
    0x20b0055: mov    rdi,r14
    0x20b0058: mov    rsi,r15
    0x20b005b: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20b0060: mov    rdi,r14
    0x20b0063: mov    rsi,rbx
    0x20b0066: call   1e51ec0 <operator<<(AutoVariableString&, FixedPointT<8u> const&)@plt>
    0x20b006b: add    rbp,0x1
    0x20b006f: add    rbx,0x4
    0x20b0073: cmp    rbp,0xb
    0x20b0077: jb     20b0050
    0x20b0079: mov    rax,r14
    0x20b007c: add    rsp,0x8
    0x20b0080: pop    rbx
    0x20b0081: pop    r14
    0x20b0083: pop    r15
    0x20b0085: pop    rbp
    0x20b0086: ret
    0x20b0087: jmp    20b0089
    0x20b0089: mov    rbx,rax
    0x20b008c: mov    rdi,r14
    0x20b008f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b0094: mov    rdi,rbx
    0x20b0097: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20afff0";
}
// XP2 pending 0x20b42d0
GameCore::AI::EspionageCityAnalysis::const_iterator GameCore::AI::EspionageCityAnalysis::begin() const {
    /* XP2 assembly
    0x20b42d0: lea    rax,[rdi+0x8]
    0x20b42d4: ret
    */
    throw "TODO: reconstruct 0x20b42d0";
}
// XP2 pending 0x20b42e0
GameCore::AI::EspionageCityAnalysis::const_iterator GameCore::AI::EspionageCityAnalysis::end() const {
    /* XP2 assembly
    0x20b42e0: lea    rax,[rdi+0x34]
    0x20b42e4: ret
    */
    throw "TODO: reconstruct 0x20b42e0";
}
#endif // XP2 scaffold
