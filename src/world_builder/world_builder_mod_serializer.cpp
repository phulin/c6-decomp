
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::Serializer
// XP2 pending 0x2d699c0
bool GameCore::WorldBuilder::Mod::Serializer::Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase, bool bIsFullMod) {
    /* XP2 assembly
    0x2d699c0: push   rbp
    0x2d699c1: push   r15
    0x2d699c3: push   r14
    0x2d699c5: push   rbx
    0x2d699c6: push   rax
    0x2d699c7: mov    ebp,esi
    0x2d699c9: mov    r14,rdi
    0x2d699cc: mov    bl,0x1
    0x2d699ce: call   1f84750 <GameCore::WorldBuilder::Mod::Manager::GetInstance()@plt>
    0x2d699d3: mov    r15,rax
    0x2d699d6: test   ebp,ebp
    0x2d699d8: je     2d69a20
    0x2d699da: mov    rdi,r15
    0x2d699dd: call   1fa5230 <GameCore::WorldBuilder::Mod::Manager::GetMetaData() const@plt>
    0x2d699e2: mov    rdi,r14
    0x2d699e5: mov    rsi,rax
    0x2d699e8: call   1e039e0 <GameCore::WorldBuilder::Mod::WriteModMetaData(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Mod::MetaData const&)@plt>
    0x2d699ed: mov    rdi,r15
    0x2d699f0: call   1e7d000 <GameCore::WorldBuilder::Mod::Manager::GetMapSettings() const@plt>
    0x2d699f5: mov    rbx,rax
    0x2d699f8: mov    rdi,r15
    0x2d699fb: call   1e265a0 <GameCore::WorldBuilder::Mod::Manager::GetWorldBuilderSettings() const@plt>
    0x2d69a00: mov    rdi,r14
    0x2d69a03: mov    rsi,rbx
    0x2d69a06: mov    rdx,rax
    0x2d69a09: call   1e48880 <GameCore::WorldBuilder::Mod::WriteModSettings(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Mod::MapSettings const&, GameCore::WorldBuilder::Mod::WorldBuilderSettings const&)@plt>
    0x2d69a0e: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2d69a13: mov    rdi,r14
    0x2d69a16: mov    rsi,rax
    0x2d69a19: call   1e2f250 <GameCore::WorldBuilder::Mod::WriteRequiredMods(Database::IDatabaseConnection1*, GameCore::Configuration::Game::Instance const&)@plt>
    0x2d69a1e: mov    ebx,eax
    0x2d69a20: mov    rdi,r15
    0x2d69a23: call   1e6dc40 <GameCore::WorldBuilder::Mod::Manager::GetLocalizationStrings() const@plt>
    0x2d69a28: mov    rdi,r14
    0x2d69a2b: mov    rsi,rax
    0x2d69a2e: call   1f8e8c0 <GameCore::WorldBuilder::Mod::WriteModText(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Mod::LocalizationStringTable const&)@plt>
    0x2d69a33: mov    eax,ebx
    0x2d69a35: add    rsp,0x8
    0x2d69a39: pop    rbx
    0x2d69a3a: pop    r14
    0x2d69a3c: pop    r15
    0x2d69a3e: pop    rbp
    0x2d69a3f: ret
    */
    throw "TODO: reconstruct 0x2d699c0";
}
// XP2 pending 0x2d69a40
bool GameCore::WorldBuilder::Mod::Serializer::Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d69a40: push   r14
    0x2d69a42: push   rbx
    0x2d69a43: push   rax
    0x2d69a44: mov    r14,rdi
    0x2d69a47: call   1f84750 <GameCore::WorldBuilder::Mod::Manager::GetInstance()@plt>
    0x2d69a4c: mov    rbx,rax
    0x2d69a4f: mov    rdi,rbx
    0x2d69a52: call   1f5bfb0 <GameCore::WorldBuilder::Mod::Manager::EditMetaData()@plt>
    0x2d69a57: mov    rdi,r14
    0x2d69a5a: mov    rsi,rax
    0x2d69a5d: call   1e2e990 <GameCore::WorldBuilder::Mod::ReadModMetaData(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Mod::MetaData&)@plt>
    0x2d69a62: mov    rdi,rbx
    0x2d69a65: call   1f1e590 <GameCore::WorldBuilder::Mod::Manager::EditMapSettings()@plt>
    0x2d69a6a: mov    rdi,r14
    0x2d69a6d: mov    rsi,rax
    0x2d69a70: call   1efa9f0 <GameCore::WorldBuilder::Mod::ReadModSettings(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Mod::MapSettings&)@plt>
    0x2d69a75: mov    rdi,rbx
    0x2d69a78: call   1e318e0 <GameCore::WorldBuilder::Mod::Manager::EditLocalizationStrings()@plt>
    0x2d69a7d: mov    rdi,r14
    0x2d69a80: mov    rsi,rax
    0x2d69a83: call   1f529e0 <GameCore::WorldBuilder::Mod::ReadModText(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Mod::LocalizationStringTable&)@plt>
    0x2d69a88: mov    al,0x1
    0x2d69a8a: add    rsp,0x8
    0x2d69a8e: pop    rbx
    0x2d69a8f: pop    r14
    0x2d69a91: ret
    */
    throw "TODO: reconstruct 0x2d69a40";
}
// XP2 pending 0x2d69860
bool GameCore::WorldBuilder::Mod::Serializer::ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, Data::TypedVariantMap & rSettings) {
    /* XP2 assembly
    0x2d69860: push   r15
    0x2d69862: push   r14
    0x2d69864: push   r13
    0x2d69866: push   r12
    0x2d69868: push   rbx
    0x2d69869: sub    rsp,0x70
    0x2d6986d: mov    r14,rsi
    0x2d69870: mov    rax,QWORD PTR [rdi]
    0x2d69873: lea    rsi,[rip+0x22216a]        # 2f8b9e4 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x494>
    0x2d6987a: mov    edx,0xffffffff
    0x2d6987f: call   QWORD PTR [rax+0x18]
    0x2d69882: mov    rbx,rax
    0x2d69885: test   rbx,rbx
    0x2d69888: je     2d69966
    0x2d6988e: lea    rdi,[rsp+0x10]
    0x2d69893: xor    esi,esi
    0x2d69895: mov    edx,0x400
    0x2d6989a: xor    ecx,ecx
    0x2d6989c: call   1f6acd0 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GenericDocument(rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>*, unsigned long, rapidjson::CrtAllocator*)@plt>
    0x2d698a1: lea    r15,[rip+0x21ae8b]        # 2f84733 <typeinfo name for GameCore::Messages::BaseMessage+0x53>
    0x2d698a8: lea    r12,[rsp+0xc]
    0x2d698ad: lea    r13,[rsp+0x10]
    0x2d698b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d698c0: mov    rax,QWORD PTR [rbx]
    0x2d698c3: mov    rdi,rbx
    0x2d698c6: call   QWORD PTR [rax+0x20]
    0x2d698c9: test   al,al
    0x2d698cb: je     2d69954
    0x2d698d1: mov    rax,QWORD PTR [rbx]
    0x2d698d4: xor    esi,esi
    0x2d698d6: mov    rdi,rbx
    0x2d698d9: call   QWORD PTR [rax+0xe8]
    0x2d698df: mov    rcx,rax
    0x2d698e2: xor    eax,eax
    0x2d698e4: mov    rdi,rcx
    0x2d698e7: mov    rsi,r15
    0x2d698ea: mov    rdx,r12
    0x2d698ed: call   1f48b50 <sscanf@plt>
    0x2d698f2: cmp    eax,0x1
    0x2d698f5: jne    2d698c0
    0x2d698f7: mov    rax,QWORD PTR [rbx]
    0x2d698fa: mov    esi,0x1
    0x2d698ff: mov    rdi,rbx
    0x2d69902: call   QWORD PTR [rax+0xe8]
    0x2d69908: mov    rdi,r13
    0x2d6990b: mov    rsi,rax
    0x2d6990e: call   1f75750 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::Parse(char const*)@plt>
    0x2d69913: mov    rax,QWORD PTR [r14]
    0x2d69916: mov    esi,DWORD PTR [rsp+0xc]
    0x2d6991a: xor    edx,edx
    0x2d6991c: xor    ecx,ecx
    0x2d6991e: mov    rdi,r14
    0x2d69921: call   QWORD PTR [rax+0x150]
    0x2d69927: mov    rdi,r13
    0x2d6992a: mov    rsi,rax
    0x2d6992d: call   1f8ad60 <Data::FromJSON(rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> > const&, Data::TypedVariant&)@plt>
    0x2d69932: cmp    eax,0x2
    0x2d69935: jne    2d69947
    0x2d69937: mov    rax,QWORD PTR [r14]
    0x2d6993a: mov    esi,DWORD PTR [rsp+0xc]
    0x2d6993e: mov    rdi,r14
    0x2d69941: call   QWORD PTR [rax+0x148]
    0x2d69947: mov    rdi,r13
    0x2d6994a: call   1f9b460 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::RemoveAllMembers()@plt>
    0x2d6994f: jmp    2d698c0
    0x2d69954: lea    rdi,[rsp+0x10]
    0x2d69959: call   1f8d380 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::~GenericDocument()@plt>
    0x2d6995e: mov    rdi,rbx
    0x2d69961: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d69966: mov    al,0x1
    0x2d69968: add    rsp,0x70
    0x2d6996c: pop    rbx
    0x2d6996d: pop    r12
    0x2d6996f: pop    r13
    0x2d69971: pop    r14
    0x2d69973: pop    r15
    0x2d69975: ret
    0x2d69976: mov    r14,rax
    0x2d69979: jmp    2d69990
    0x2d6997b: jmp    2d69983
    0x2d6997d: jmp    2d69983
    0x2d6997f: jmp    2d69983
    0x2d69981: jmp    2d69983
    0x2d69983: mov    r14,rax
    0x2d69986: lea    rdi,[rsp+0x10]
    0x2d6998b: call   1f8d380 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::~GenericDocument()@plt>
    0x2d69990: mov    rdi,rbx
    0x2d69993: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x2d69998: mov    rdi,r14
    0x2d6999b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d69860";
}
// XP2 pending 0x2d699a0
bool GameCore::WorldBuilder::Mod::Serializer::ReadGameConfig(GameCore::WorldBuilder::IDatabasePtr pDatabase, GameCore::Configuration::Game::Instance & rConfigOut) {
    /* XP2 assembly
    0x2d699a0: push   rbx
    0x2d699a1: mov    rbx,rdi
    0x2d699a4: mov    rdi,rsi
    0x2d699a7: call   1f39d90 <GameCore::Configuration::Game::Instance::EditGameValues()@plt>
    0x2d699ac: mov    rdi,rbx
    0x2d699af: mov    rsi,rax
    0x2d699b2: call   1f92d50 <GameCore::WorldBuilder::Mod::Serializer::ReadGameConfig(Database::IDatabaseConnection1*, Data::TypedVariantMap&)@plt>
    0x2d699b7: mov    al,0x1
    0x2d699b9: pop    rbx
    0x2d699ba: ret
    */
    throw "TODO: reconstruct 0x2d699a0";
}
#endif // XP2 scaffold
