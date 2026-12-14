
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Configuration::Manager
// XP2 pending 0x2d5d870
GameCore::WorldBuilder::Configuration::Manager::Manager() {
    /* XP2 assembly
    0x2d5d870: push   r14
    0x2d5d872: push   rbx
    0x2d5d873: push   rax
    0x2d5d874: mov    rbx,rdi
    0x2d5d877: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d5d87c: lea    rdi,[rbx+0x48]
    0x2d5d880: call   1ecdc30 <GameCore::WorldBuilder::ChangedObjects::ChangedObjects()@plt>
    0x2d5d885: add    rsp,0x8
    0x2d5d889: pop    rbx
    0x2d5d88a: pop    r14
    0x2d5d88c: ret
    0x2d5d88d: mov    r14,rax
    0x2d5d890: mov    rdi,rbx
    0x2d5d893: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d5d898: mov    rdi,r14
    0x2d5d89b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5d870";
}
// XP2 pending 0x2d5d8a0
GameCore::WorldBuilder::Configuration::Manager::~Manager() {
    /* XP2 assembly
    0x2d5d8a0: push   rbx
    0x2d5d8a1: mov    rbx,rdi
    0x2d5d8a4: lea    rdi,[rbx+0x48]
    0x2d5d8a8: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d5d8ad: mov    rdi,rbx
    0x2d5d8b0: pop    rbx
    0x2d5d8b1: jmp    1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    */
    throw "TODO: reconstruct 0x2d5d8a0";
}
// XP2 pending 0x2d5d8c0
void GameCore::WorldBuilder::Configuration::Manager::Initialize() {
    /* XP2 assembly
    0x2d5d8c0: push   rbp
    0x2d5d8c1: push   r15
    0x2d5d8c3: push   r14
    0x2d5d8c5: push   rbx
    0x2d5d8c6: push   rax
    0x2d5d8c7: mov    rbx,rdi
    0x2d5d8ca: call   1f5ce30 <GameCore::WorldBuilder::Configuration::Manager::ClearValueHandlers()@plt>
    0x2d5d8cf: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5d8d4: mov    r14d,eax
    0x2d5d8d7: lea    rdx,[rip+0x22c14c]        # 2f89a2a <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Command::BlockCommand>+0x4a>
    0x2d5d8de: mov    edi,0x10
    0x2d5d8e3: mov    ecx,0x27
    0x2d5d8e8: mov    r8d,0x33
    0x2d5d8ee: xor    r9d,r9d
    0x2d5d8f1: mov    esi,r14d
    0x2d5d8f4: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5d8f9: mov    rbp,rax
    0x2d5d8fc: lea    r15,[rbx+0x48]
    0x2d5d900: mov    rdi,rbp
    0x2d5d903: mov    rsi,r15
    0x2d5d906: call   1f3fc30 <GameCore::WorldBuilder::Configuration::MapScriptHandler::MapScriptHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5d90b: mov    esi,0x6ced5ca0
    0x2d5d910: mov    rdi,rbx
    0x2d5d913: mov    rdx,rbp
    0x2d5d916: call   1e86de0 <GameCore::WorldBuilder::Configuration::Manager::RegisterValueHandler(unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d5d91b: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5d920: lea    rdx,[rip+0x22c103]        # 2f89a2a <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Command::BlockCommand>+0x4a>
    0x2d5d927: mov    edi,0x10
    0x2d5d92c: mov    ecx,0x28
    0x2d5d931: mov    r8d,0x33
    0x2d5d937: xor    r9d,r9d
    0x2d5d93a: mov    esi,eax
    0x2d5d93c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5d941: mov    rbp,rax
    0x2d5d944: mov    rdi,rbp
    0x2d5d947: mov    rsi,r15
    0x2d5d94a: call   1f7fc30 <GameCore::WorldBuilder::Configuration::RulesetHandler::RulesetHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5d94f: mov    esi,0xc45925de
    0x2d5d954: mov    rdi,rbx
    0x2d5d957: mov    rdx,rbp
    0x2d5d95a: add    rsp,0x8
    0x2d5d95e: pop    rbx
    0x2d5d95f: pop    r14
    0x2d5d961: pop    r15
    0x2d5d963: pop    rbp
    0x2d5d964: jmp    1e86de0 <GameCore::WorldBuilder::Configuration::Manager::RegisterValueHandler(unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d5d969: mov    rbx,rax
    0x2d5d96c: lea    rdx,[rip+0x22c0b7]        # 2f89a2a <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Command::BlockCommand>+0x4a>
    0x2d5d973: mov    ecx,0x27
    0x2d5d978: mov    r8d,0x33
    0x2d5d97e: xor    r9d,r9d
    0x2d5d981: mov    rdi,rbp
    0x2d5d984: mov    esi,r14d
    0x2d5d987: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5d98c: mov    rdi,rbx
    0x2d5d98f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5d8c0";
}
// XP2 pending 0x2d5da80
void GameCore::WorldBuilder::Configuration::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d5da80: push   rbx
    0x2d5da81: mov    rbx,rdi
    0x2d5da84: call   1f5ce30 <GameCore::WorldBuilder::Configuration::Manager::ClearValueHandlers()@plt>
    0x2d5da89: add    rbx,0x48
    0x2d5da8d: mov    rdi,rbx
    0x2d5da90: pop    rbx
    0x2d5da91: jmp    1f48e70 <GameCore::WorldBuilder::ChangedObjects::Clear()@plt>
    */
    throw "TODO: reconstruct 0x2d5da80";
}
// XP2 pending 0x2d5daa0
void GameCore::WorldBuilder::Configuration::Manager::SetMapValue(uint uiType, const char * pszName, Data::TypedVariant && kValue) {
    /* XP2 assembly
    0x2d5daa0: push   rbp
    0x2d5daa1: push   r15
    0x2d5daa3: push   r14
    0x2d5daa5: push   r12
    0x2d5daa7: push   rbx
    0x2d5daa8: sub    rsp,0x30
    0x2d5daac: mov    r12,rcx
    0x2d5daaf: mov    rbx,rdx
    0x2d5dab2: mov    r14d,esi
    0x2d5dab5: mov    r15,rdi
    0x2d5dab8: lea    rbp,[rsp+0x8]
    0x2d5dabd: mov    rdi,rbp
    0x2d5dac0: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d5dac5: mov    rdi,rbp
    0x2d5dac8: mov    rsi,rbx
    0x2d5dacb: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d5dad0: lea    rdi,[rsp+0x8]
    0x2d5dad5: mov    rsi,r12
    0x2d5dad8: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d5dadd: lea    rdx,[rsp+0x8]
    0x2d5dae2: mov    rdi,r15
    0x2d5dae5: mov    esi,r14d
    0x2d5dae8: call   1e17550 <GameCore::WorldBuilder::Configuration::Manager::SetMapValue(unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d5daed: lea    rdi,[rsp+0x8]
    0x2d5daf2: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d5daf7: add    rsp,0x30
    0x2d5dafb: pop    rbx
    0x2d5dafc: pop    r12
    0x2d5dafe: pop    r14
    0x2d5db00: pop    r15
    0x2d5db02: pop    rbp
    0x2d5db03: ret
    0x2d5db04: mov    rbx,rax
    0x2d5db07: lea    rdi,[rsp+0x8]
    0x2d5db0c: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d5db11: mov    rdi,rbx
    0x2d5db14: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5daa0";
}
// XP2 pending 0x2d5db20
void GameCore::WorldBuilder::Configuration::Manager::SetMapValue(uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d5db20: push   rbp
    0x2d5db21: push   r15
    0x2d5db23: push   r14
    0x2d5db25: push   r12
    0x2d5db27: push   rbx
    0x2d5db28: sub    rsp,0x10
    0x2d5db2c: mov    r14,rdx
    0x2d5db2f: mov    ebp,esi
    0x2d5db31: call   1eddab0 <GameCore::WorldBuilder::Configuration::Manager::FindValueHandler(unsigned int)@plt>
    0x2d5db36: mov    rbx,rax
    0x2d5db39: test   rbx,rbx
    0x2d5db3c: je     2d5db60
    0x2d5db3e: mov    rax,QWORD PTR [rbx]
    0x2d5db41: mov    r12,QWORD PTR [rax+0x58]
    0x2d5db45: lea    r15,[rsp+0x8]
    0x2d5db4a: mov    rdi,r15
    0x2d5db4d: mov    esi,ebp
    0x2d5db4f: call   1ee0080 <GameCore::Configuration::MapParameterID::MapParameterID(unsigned int)@plt>
    0x2d5db54: mov    rdi,rbx
    0x2d5db57: mov    rsi,r15
    0x2d5db5a: mov    rdx,r14
    0x2d5db5d: call   r12
    0x2d5db60: add    rsp,0x10
    0x2d5db64: pop    rbx
    0x2d5db65: pop    r12
    0x2d5db67: pop    r14
    0x2d5db69: pop    r15
    0x2d5db6b: pop    rbp
    0x2d5db6c: ret
    */
    throw "TODO: reconstruct 0x2d5db20";
}
// XP2 pending 0x2d5dbb0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::Configuration::Manager::GetMapValue(uint uiType) {
    /* XP2 assembly
    0x2d5dbb0: push   rbp
    0x2d5dbb1: push   r15
    0x2d5dbb3: push   r14
    0x2d5dbb5: push   rbx
    0x2d5dbb6: push   rax
    0x2d5dbb7: mov    ebp,esi
    0x2d5dbb9: call   1eddab0 <GameCore::WorldBuilder::Configuration::Manager::FindValueHandler(unsigned int)@plt>
    0x2d5dbbe: mov    rbx,rax
    0x2d5dbc1: test   rbx,rbx
    0x2d5dbc4: je     2d5dbe7
    0x2d5dbc6: mov    rax,QWORD PTR [rbx]
    0x2d5dbc9: mov    r15,QWORD PTR [rax+0x60]
    0x2d5dbcd: mov    r14,rsp
    0x2d5dbd0: mov    rdi,r14
    0x2d5dbd3: mov    esi,ebp
    0x2d5dbd5: call   1ee0080 <GameCore::Configuration::MapParameterID::MapParameterID(unsigned int)@plt>
    0x2d5dbda: xor    edx,edx
    0x2d5dbdc: mov    rdi,rbx
    0x2d5dbdf: mov    rsi,r14
    0x2d5dbe2: call   r15
    0x2d5dbe5: jmp    2d5dbee
    0x2d5dbe7: lea    rax,[rip+0xea9f42]        # 3c07b30 <GameCore::WorldBuilder::Configuration::ms_kEmptyValueEntry>
    0x2d5dbee: add    rsp,0x8
    0x2d5dbf2: pop    rbx
    0x2d5dbf3: pop    r14
    0x2d5dbf5: pop    r15
    0x2d5dbf7: pop    rbp
    0x2d5dbf8: ret
    */
    throw "TODO: reconstruct 0x2d5dbb0";
}
// XP2 pending 0x2d5dc00
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::Configuration::Manager::GetMapValue(uint uiType, const char * pszName) {
    /* XP2 assembly
    0x2d5dc00: push   rbp
    0x2d5dc01: push   r15
    0x2d5dc03: push   r14
    0x2d5dc05: push   r12
    0x2d5dc07: push   rbx
    0x2d5dc08: sub    rsp,0x10
    0x2d5dc0c: mov    r14,rdx
    0x2d5dc0f: mov    ebp,esi
    0x2d5dc11: call   1eddab0 <GameCore::WorldBuilder::Configuration::Manager::FindValueHandler(unsigned int)@plt>
    0x2d5dc16: mov    rbx,rax
    0x2d5dc19: test   rbx,rbx
    0x2d5dc1c: je     2d5dc42
    0x2d5dc1e: mov    rax,QWORD PTR [rbx]
    0x2d5dc21: mov    r12,QWORD PTR [rax+0x60]
    0x2d5dc25: lea    r15,[rsp+0x8]
    0x2d5dc2a: mov    rdi,r15
    0x2d5dc2d: mov    esi,ebp
    0x2d5dc2f: call   1ee0080 <GameCore::Configuration::MapParameterID::MapParameterID(unsigned int)@plt>
    0x2d5dc34: mov    rdi,rbx
    0x2d5dc37: mov    rsi,r15
    0x2d5dc3a: mov    rdx,r14
    0x2d5dc3d: call   r12
    0x2d5dc40: jmp    2d5dc49
    0x2d5dc42: lea    rax,[rip+0xea9ee7]        # 3c07b30 <GameCore::WorldBuilder::Configuration::ms_kEmptyValueEntry>
    0x2d5dc49: add    rsp,0x10
    0x2d5dc4d: pop    rbx
    0x2d5dc4e: pop    r12
    0x2d5dc50: pop    r14
    0x2d5dc52: pop    r15
    0x2d5dc54: pop    rbp
    0x2d5dc55: ret
    */
    throw "TODO: reconstruct 0x2d5dc00";
}
// XP2 pending 0x2d5dc60
GameCore::WorldBuilder::Configuration::Manager & GameCore::WorldBuilder::Configuration::Manager::GetInstance() {
    /* XP2 assembly
    0x2d5dc60: push   rax
    0x2d5dc61: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5dc66: mov    rdi,rax
    0x2d5dc69: call   1e53470 <GameCore::WorldBuilder::Manager::GetConfigurationManager()@plt>
    0x2d5dc6e: pop    rcx
    0x2d5dc6f: ret
    */
    throw "TODO: reconstruct 0x2d5dc60";
}
// XP2 pending 0x2d5db70
GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * GameCore::WorldBuilder::Configuration::Manager::FindValueHandler(uint uiType) {
    /* XP2 assembly
    0x2d5db70: push   r14
    0x2d5db72: push   rbx
    0x2d5db73: push   rax
    0x2d5db74: mov    rbx,rdi
    0x2d5db77: mov    DWORD PTR [rsp+0x4],esi
    0x2d5db7b: lea    rsi,[rsp+0x4]
    0x2d5db80: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d5db85: mov    r14,rax
    0x2d5db88: mov    rdi,rbx
    0x2d5db8b: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5db90: cmp    r14,rax
    0x2d5db93: je     2d5db9b
    0x2d5db95: mov    rax,QWORD PTR [r14+0x18]
    0x2d5db99: jmp    2d5db9d
    0x2d5db9b: xor    eax,eax
    0x2d5db9d: add    rsp,0x8
    0x2d5dba1: pop    rbx
    0x2d5dba2: pop    r14
    0x2d5dba4: ret
    */
    throw "TODO: reconstruct 0x2d5db70";
}
// XP2 pending 0x2d5da00
void GameCore::WorldBuilder::Configuration::Manager::RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Configuration::ConfigurationValueHandler * pkHandler) {
    /* XP2 assembly
    0x2d5da00: push   r15
    0x2d5da02: push   r14
    0x2d5da04: push   rbx
    0x2d5da05: sub    rsp,0x10
    0x2d5da09: mov    r14,rdx
    0x2d5da0c: mov    r15,rdi
    0x2d5da0f: mov    DWORD PTR [rsp+0xc],esi
    0x2d5da13: lea    rsi,[rsp+0xc]
    0x2d5da18: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d5da1d: mov    rbx,rax
    0x2d5da20: mov    rdi,r15
    0x2d5da23: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5da28: cmp    rbx,rax
    0x2d5da2b: je     2d5da47
    0x2d5da2d: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d5da31: test   rdi,rdi
    0x2d5da34: je     2d5da3c
    0x2d5da36: mov    rax,QWORD PTR [rdi]
    0x2d5da39: call   QWORD PTR [rax+0x28]
    0x2d5da3c: test   r14,r14
    0x2d5da3f: je     2d5da5e
    0x2d5da41: mov    QWORD PTR [rbx+0x18],r14
    0x2d5da45: jmp    2d5da4c
    0x2d5da47: test   r14,r14
    0x2d5da4a: je     2d5da69
    0x2d5da4c: lea    rsi,[rsp+0xc]
    0x2d5da51: mov    rdi,r15
    0x2d5da54: call   1f89740 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::operator[](unsigned int const&)@plt>
    0x2d5da59: mov    QWORD PTR [rax],r14
    0x2d5da5c: jmp    2d5da69
    0x2d5da5e: mov    rdi,r15
    0x2d5da61: mov    rsi,rbx
    0x2d5da64: call   1e99130 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*>, void*>)@plt>
    0x2d5da69: add    rsp,0x10
    0x2d5da6d: pop    rbx
    0x2d5da6e: pop    r14
    0x2d5da70: pop    r15
    0x2d5da72: ret
    */
    throw "TODO: reconstruct 0x2d5da00";
}
// XP2 pending 0x2d5d9a0
void GameCore::WorldBuilder::Configuration::Manager::ClearValueHandlers() {
    /* XP2 assembly
    0x2d5d9a0: push   r14
    0x2d5d9a2: push   rbx
    0x2d5d9a3: push   rax
    0x2d5d9a4: mov    r14,rdi
    0x2d5d9a7: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5d9ac: mov    rbx,rax
    0x2d5d9af: jmp    2d5d9c4
    0x2d5d9b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5d9c0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d5d9c4: mov    rdi,r14
    0x2d5d9c7: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5d9cc: cmp    rax,rbx
    0x2d5d9cf: je     2d5d9e2
    0x2d5d9d1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d5d9d5: test   rdi,rdi
    0x2d5d9d8: je     2d5d9c0
    0x2d5d9da: mov    rax,QWORD PTR [rdi]
    0x2d5d9dd: call   QWORD PTR [rax+0x28]
    0x2d5d9e0: jmp    2d5d9c0
    0x2d5d9e2: mov    rdi,r14
    0x2d5d9e5: add    rsp,0x8
    0x2d5d9e9: pop    rbx
    0x2d5d9ea: pop    r14
    0x2d5d9ec: jmp    1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d5d9a0";
}
#endif // XP2 scaffold
