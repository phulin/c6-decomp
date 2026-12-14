
#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::Manager
// XP2 pending 0x27bd630
GameCore::Cache::Map::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x27bd630: push   rbx
    0x27bd631: mov    rbx,rdi
    0x27bd634: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x27bd639: mov    rax,QWORD PTR [rip+0x134f108]        # 3b0c748 <vtable for GameCore::Cache::Map::EventStream::Manager+0x54ad8>
    0x27bd640: add    rax,0x10
    0x27bd644: mov    QWORD PTR [rbx],rax
    0x27bd647: pop    rbx
    0x27bd648: ret
    */
    throw "TODO: reconstruct 0x27bd630";
}
// XP2 pending 0x27bc6c0
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects) {
    /* XP2 assembly
    0x27bc6c0: push   rbp
    0x27bc6c1: push   rbx
    0x27bc6c2: sub    rsp,0xa8
    0x27bc6c9: mov    rbx,rdx
    0x27bc6cc: mov    ebp,esi
    0x27bc6ce: mov    eax,0xffffffff
    0x27bc6d3: cmp    edi,0x77d19dc2
    0x27bc6d9: jne    27bc738
    0x27bc6db: lea    rsi,[rsp+0xc]
    0x27bc6e0: mov    rdi,rbx
    0x27bc6e3: call   1f5b4c0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Constants1*)@plt>
    0x27bc6e8: lea    rsi,[rsp+0x20]
    0x27bc6ed: xor    edx,edx
    0x27bc6ef: mov    rdi,rbx
    0x27bc6f2: call   1f69660 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Variants1*, bool)@plt>
    0x27bc6f7: lea    rsi,[rsp+0x32]
    0x27bc6fc: mov    rdi,rbx
    0x27bc6ff: call   1ee3bc0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::CacheVariants1*)@plt>
    0x27bc704: lea    rsi,[rsp+0x38]
    0x27bc709: xor    edx,edx
    0x27bc70b: mov    rdi,rbx
    0x27bc70e: call   1e4d360 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::CityAttributes1*, bool)@plt>
    0x27bc713: mov    DWORD PTR [rsp+0x8],ebp
    0x27bc717: lea    rbx,[rsp+0x50]
    0x27bc71c: lea    rsi,[rsp+0x8]
    0x27bc721: mov    rdi,rbx
    0x27bc724: call   1edfdf0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotEntry const&)@plt>
    0x27bc729: lea    rdi,[rip+0x1446730]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bc730: mov    rsi,rbx
    0x27bc733: call   1f8ea90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>&&)@plt>
    0x27bc738: add    rsp,0xa8
    0x27bc73f: pop    rbx
    0x27bc740: pop    rbp
    0x27bc741: ret
    */
    throw "TODO: reconstruct 0x27bc6c0";
}
// XP2 pending 0x27bc800
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, GameCore::PlayerTypes ePlayer, const GameCore::Map::Player::Visibility::Instance * pkVisibility, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayerType, bool bChildObjects) {
    /* XP2 assembly
    0x27bc800: push   rbp
    0x27bc801: push   r15
    0x27bc803: push   r14
    0x27bc805: push   rbx
    0x27bc806: sub    rsp,0x48
    0x27bc80a: mov    r15d,r9d
    0x27bc80d: mov    ebp,r8d
    0x27bc810: mov    rbx,rcx
    0x27bc813: mov    r14d,esi
    0x27bc816: mov    eax,0xffffffff
    0x27bc81b: cmp    edi,0xa5eea1c0
    0x27bc821: jne    27bc876
    0x27bc823: mov    DWORD PTR [rsp+0xc],edx
    0x27bc827: mov    DWORD PTR [rsp+0x10],ebp
    0x27bc82b: mov    rdi,rbx
    0x27bc82e: mov    esi,ebp
    0x27bc830: mov    edx,r15d
    0x27bc833: call   1f511e0 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int, unsigned int) const@plt>
    0x27bc838: cwde
    0x27bc839: mov    DWORD PTR [rsp+0x18],eax
    0x27bc83d: mov    DWORD PTR [rsp+0x14],r15d
    0x27bc842: mov    rdi,rbx
    0x27bc845: mov    esi,ebp
    0x27bc847: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x27bc84c: mov    BYTE PTR [rsp+0x1c],al
    0x27bc850: mov    DWORD PTR [rsp+0x8],r14d
    0x27bc855: lea    rbx,[rsp+0x20]
    0x27bc85a: lea    rsi,[rsp+0x8]
    0x27bc85f: mov    rdi,rbx
    0x27bc862: call   1f879b0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::VisibilityEntry const&)@plt>
    0x27bc867: lea    rdi,[rip+0x1446642]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bc86e: mov    rsi,rbx
    0x27bc871: call   1fac620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>&&)@plt>
    0x27bc876: add    rsp,0x48
    0x27bc87a: pop    rbx
    0x27bc87b: pop    r14
    0x27bc87d: pop    r15
    0x27bc87f: pop    rbp
    0x27bc880: ret
    */
    throw "TODO: reconstruct 0x27bc800";
}
// XP2 pending 0x27bc750
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, uint uiPlotIndex, uint hKey, Data::VariantContainer * pkProperties) {
    /* XP2 assembly
    0x27bc750: push   rbp
    0x27bc751: push   r15
    0x27bc753: push   r14
    0x27bc755: push   r12
    0x27bc757: push   rbx
    0x27bc758: sub    rsp,0x50
    0x27bc75c: mov    r14,r8
    0x27bc75f: mov    r15d,ecx
    0x27bc762: mov    r12d,edx
    0x27bc765: mov    ebp,esi
    0x27bc767: mov    ebx,0xffffffff
    0x27bc76c: cmp    edi,0xece93677
    0x27bc772: jne    27bc7c3
    0x27bc774: mov    rbx,rsp
    0x27bc777: mov    rdi,rbx
    0x27bc77a: call   1e13090 <GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry()@plt>
    0x27bc77f: mov    DWORD PTR [rsp],ebp
    0x27bc782: mov    DWORD PTR [rsp+0x8],r15d
    0x27bc787: mov    DWORD PTR [rsp+0x4],r12d
    0x27bc78c: mov    QWORD PTR [rsp+0x10],r14
    0x27bc791: lea    rdi,[rsp+0x20]
    0x27bc796: mov    rsi,rbx
    0x27bc799: call   1e6e7d0 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotPropertiesEntry&&)@plt>
    0x27bc79e: lea    rdi,[rip+0x144675b]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bc7a5: lea    rsi,[rsp+0x20]
    0x27bc7aa: call   1f9aa80 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>&&)@plt>
    0x27bc7af: mov    ebx,eax
    0x27bc7b1: lea    rdi,[rsp+0x20]
    0x27bc7b6: call   1e3c960 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27bc7bb: mov    rdi,rsp
    0x27bc7be: call   1ecc8e0 <GameCore::Cache::Map::EventStream::PlotPropertiesEntry::~PlotPropertiesEntry()@plt>
    0x27bc7c3: mov    eax,ebx
    0x27bc7c5: add    rsp,0x50
    0x27bc7c9: pop    rbx
    0x27bc7ca: pop    r12
    0x27bc7cc: pop    r14
    0x27bc7ce: pop    r15
    0x27bc7d0: pop    rbp
    0x27bc7d1: ret
    0x27bc7d2: mov    rbx,rax
    0x27bc7d5: lea    rdi,[rsp+0x20]
    0x27bc7da: call   1e3c960 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>::~BlockAllocatorEventStreamNodePolicy()@plt>
    0x27bc7df: jmp    27bc7e4
    0x27bc7e1: mov    rbx,rax
    0x27bc7e4: mov    rdi,rsp
    0x27bc7e7: call   1ecc8e0 <GameCore::Cache::Map::EventStream::PlotPropertiesEntry::~PlotPropertiesEntry()@plt>
    0x27bc7ec: mov    rdi,rbx
    0x27bc7ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27bc750";
}
// XP2 pending 0x27bc890
uint GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::PlotAppealEntry && kEntry) {
    /* XP2 assembly
    0x27bc890: push   rbx
    0x27bc891: sub    rsp,0x20
    0x27bc895: mov    eax,0xffffffff
    0x27bc89a: cmp    edi,0xbad9f9d9
    0x27bc8a0: jne    27bc8bc
    0x27bc8a2: mov    rbx,rsp
    0x27bc8a5: mov    rdi,rbx
    0x27bc8a8: call   1eefc60 <GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>::BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotAppealEntry&&)@plt>
    0x27bc8ad: lea    rdi,[rip+0x144669c]        # 3c02f50 <GameCore::Cache::Map::EventStream::ms_aPlotAppealEventInstances>
    0x27bc8b4: mov    rsi,rbx
    0x27bc8b7: call   1f190d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>&&)@plt>
    0x27bc8bc: add    rsp,0x20
    0x27bc8c0: pop    rbx
    0x27bc8c1: ret
    */
    throw "TODO: reconstruct 0x27bc890";
}
// XP2 pending 0x27bc8d0
void GameCore::Cache::Map::EventStream::Manager::Process(GameCore::Cache::Map::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x27bc8d0: push   rbp
    0x27bc8d1: push   r15
    0x27bc8d3: push   r14
    0x27bc8d5: push   rbx
    0x27bc8d6: push   rax
    0x27bc8d7: mov    ebx,esi
    0x27bc8d9: mov    ebp,edi
    0x27bc8db: cmp    ebp,0xece93676
    0x27bc8e1: jg     27bc956
    0x27bc8e3: cmp    ebp,0xa5eea1c0
    0x27bc8e9: je     27bc9c2
    0x27bc8ef: cmp    ebp,0xbad9f9d9
    0x27bc8f5: jne    27bca82
    0x27bc8fb: lea    rdi,[rip+0x144664e]        # 3c02f50 <GameCore::Cache::Map::EventStream::ms_aPlotAppealEventInstances>
    0x27bc902: mov    esi,ebx
    0x27bc904: call   1ec9660 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::is_element_valid(unsigned int) const@plt>
    0x27bc909: test   al,al
    0x27bc90b: je     27bca82
    0x27bc911: lea    rdi,[rip+0x1446638]        # 3c02f50 <GameCore::Cache::Map::EventStream::ms_aPlotAppealEventInstances>
    0x27bc918: mov    esi,ebx
    0x27bc91a: call   1e8c2a0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::operator[](unsigned int)@plt>
    0x27bc91f: mov    r14,rax
    0x27bc922: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27bc927: mov    esi,DWORD PTR [r14+0x4]
    0x27bc92b: cmp    esi,0xffffffff
    0x27bc92e: je     27bca6f
    0x27bc934: mov    rcx,QWORD PTR [rax]
    0x27bc937: mov    rdi,rax
    0x27bc93a: call   QWORD PTR [rcx+0x40]
    0x27bc93d: add    r14,0x8
    0x27bc941: mov    edx,0x1
    0x27bc946: mov    rdi,rax
    0x27bc949: mov    rsi,r14
    0x27bc94c: call   1f76790 <GameCore::Cache::Map::Plot::Instance::Update(GameCore::Cache::Map::EventStream::PlotAppealEntryValue const&, bool)@plt>
    0x27bc951: jmp    27bca6f
    0x27bc956: cmp    ebp,0xece93677
    0x27bc95c: je     27bca2a
    0x27bc962: cmp    ebp,0x77d19dc2
    0x27bc968: jne    27bca82
    0x27bc96e: lea    rdi,[rip+0x14464eb]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bc975: mov    esi,ebx
    0x27bc977: call   1f46810 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::is_element_valid(unsigned int) const@plt>
    0x27bc97c: test   al,al
    0x27bc97e: je     27bca82
    0x27bc984: lea    rdi,[rip+0x14464d5]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bc98b: mov    esi,ebx
    0x27bc98d: call   1f0dbe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::operator[](unsigned int)@plt>
    0x27bc992: mov    r14,rax
    0x27bc995: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27bc99a: mov    rcx,QWORD PTR [rax]
    0x27bc99d: movsx  esi,WORD PTR [r14+0x4]
    0x27bc9a2: movsx  edx,WORD PTR [r14+0x6]
    0x27bc9a7: mov    rdi,rax
    0x27bc9aa: call   QWORD PTR [rcx+0x60]
    0x27bc9ad: mov    edx,0x1
    0x27bc9b2: mov    rdi,rax
    0x27bc9b5: mov    rsi,r14
    0x27bc9b8: call   1effe60 <GameCore::Cache::Map::Plot::Instance::Update(GameCore::Cache::Map::EventStream::PlotEntry const&, bool)@plt>
    0x27bc9bd: jmp    27bca6f
    0x27bc9c2: lea    rdi,[rip+0x14464e7]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bc9c9: mov    esi,ebx
    0x27bc9cb: call   1f30bf0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::is_element_valid(unsigned int) const@plt>
    0x27bc9d0: test   al,al
    0x27bc9d2: je     27bca82
    0x27bc9d8: lea    rdi,[rip+0x14464d1]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bc9df: mov    esi,ebx
    0x27bc9e1: call   1f13a00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::operator[](unsigned int)@plt>
    0x27bc9e6: mov    r14,rax
    0x27bc9e9: mov    edi,DWORD PTR [r14+0x4]
    0x27bc9ed: call   1e8d4a0 <GameCore::Cache::Context::EditPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x27bc9f2: mov    r15,rax
    0x27bc9f5: mov    esi,DWORD PTR [r14+0xc]
    0x27bc9f9: mov    rdi,r15
    0x27bc9fc: call   1e74da0 <GameCore::Cache::Map::Player::Visibility::Instance::FindLayer(unsigned int)@plt>
    0x27bca01: test   rax,rax
    0x27bca04: je     27bca17
    0x27bca06: mov    esi,DWORD PTR [r14+0x8]
    0x27bca0a: movsx  edx,WORD PTR [r14+0x10]
    0x27bca0f: mov    rdi,rax
    0x27bca12: call   1ecb990 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::SetCount(unsigned int, short)@plt>
    0x27bca17: mov    esi,DWORD PTR [r14+0x8]
    0x27bca1b: movzx  edx,BYTE PTR [r14+0x14]
    0x27bca20: mov    rdi,r15
    0x27bca23: call   1e3fc90 <GameCore::Cache::Map::Player::Visibility::Instance::SetRevealed(unsigned int, bool)@plt>
    0x27bca28: jmp    27bca6f
    0x27bca2a: lea    rdi,[rip+0x14464cf]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bca31: mov    esi,ebx
    0x27bca33: call   1fa8620 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::is_element_valid(unsigned int) const@plt>
    0x27bca38: test   al,al
    0x27bca3a: je     27bca82
    0x27bca3c: lea    rdi,[rip+0x14464bd]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bca43: mov    esi,ebx
    0x27bca45: call   1f7b050 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::operator[](unsigned int)@plt>
    0x27bca4a: mov    r14,rax
    0x27bca4d: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27bca52: mov    rcx,QWORD PTR [rax]
    0x27bca55: mov    esi,DWORD PTR [r14+0x4]
    0x27bca59: mov    rdi,rax
    0x27bca5c: call   QWORD PTR [rcx+0x40]
    0x27bca5f: mov    edx,0x1
    0x27bca64: mov    rdi,rax
    0x27bca67: mov    rsi,r14
    0x27bca6a: call   1fae630 <GameCore::Cache::Map::Plot::Instance::Update(GameCore::Cache::Map::EventStream::PlotPropertiesEntry const&, bool)@plt>
    0x27bca6f: mov    edi,ebp
    0x27bca71: mov    esi,ebx
    0x27bca73: add    rsp,0x8
    0x27bca77: pop    rbx
    0x27bca78: pop    r14
    0x27bca7a: pop    r15
    0x27bca7c: pop    rbp
    0x27bca7d: jmp    1e04530 <GameCore::Cache::Map::EventStream::Manager::Destroy(GameCore::Cache::Map::EventStream::Type, unsigned int)@plt>
    0x27bca82: add    rsp,0x8
    0x27bca86: pop    rbx
    0x27bca87: pop    r14
    0x27bca89: pop    r15
    0x27bca8b: pop    rbp
    0x27bca8c: ret
    */
    throw "TODO: reconstruct 0x27bc8d0";
}
// XP2 pending 0x27bca90
void GameCore::Cache::Map::EventStream::Manager::Destroy(GameCore::Cache::Map::EventStream::Type eType, uint uiID) {
    /* XP2 assembly
    0x27bca90: cmp    edi,0xece93676
    0x27bca96: jg     27bcab4
    0x27bca98: cmp    edi,0xa5eea1c0
    0x27bca9e: je     27bcad1
    0x27bcaa0: cmp    edi,0xbad9f9d9
    0x27bcaa6: jne    27bcad0
    0x27bcaa8: lea    rdi,[rip+0x14464a1]        # 3c02f50 <GameCore::Cache::Map::EventStream::ms_aPlotAppealEventInstances>
    0x27bcaaf: jmp    1f93cb0 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>&, unsigned int)@plt>
    0x27bcab4: cmp    edi,0xece93677
    0x27bcaba: je     27bcadd
    0x27bcabc: cmp    edi,0x77d19dc2
    0x27bcac2: jne    27bcad0
    0x27bcac4: lea    rdi,[rip+0x1446395]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bcacb: jmp    1f66620 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>&, unsigned int)@plt>
    0x27bcad0: ret
    0x27bcad1: lea    rdi,[rip+0x14463d8]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bcad8: jmp    1eeee80 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>&, unsigned int)@plt>
    0x27bcadd: lea    rdi,[rip+0x144641c]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bcae4: jmp    1ef1f50 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27bca90";
}
// XP2 pending 0x27bcaf0
void GameCore::Cache::Map::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x27bcaf0: push   rax
    0x27bcaf1: lea    rdi,[rip+0x1446368]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bcaf8: call   1f0b190 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::clear()@plt>
    0x27bcafd: lea    rdi,[rip+0x14463fc]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bcb04: call   1f7bc90 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::clear()@plt>
    0x27bcb09: lea    rdi,[rip+0x14463a0]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bcb10: pop    rax
    0x27bcb11: jmp    1f848e0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27bcaf0";
}
// XP2 pending 0x27bbdd0
void GameCore::Cache::Map::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x27bbdd0: push   rbx
    0x27bbdd1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27bbdd6: lea    rdx,[rip+0x758d5d]        # 2f14b3a <typeinfo name for GameCore::Cache::Map::Component::IInstance+0x2a>
    0x27bbddd: mov    edi,0x8
    0x27bbde2: mov    ecx,0x67
    0x27bbde7: mov    r8d,0x33
    0x27bbded: xor    r9d,r9d
    0x27bbdf0: mov    esi,eax
    0x27bbdf2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27bbdf7: mov    rbx,rax
    0x27bbdfa: mov    rdi,rbx
    0x27bbdfd: call   1e79810 <GameCore::Cache::Map::EventStream::Manager::Manager()@plt>
    0x27bbe02: mov    rdi,rbx
    0x27bbe05: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x27bbe0a: lea    rdi,[rip+0x7d70e8]        # 2f92ef9 <typeinfo name for GameCore::Unit::Commands::HeroNavalGoldRaid::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Commands::Command const&, bool, Data::TypedVariantMap*)::$_0+0x1b9>
    0x27bbe11: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27bbe16: lea    rdi,[rip+0x758d6e]        # 2f14b8b <typeinfo name for GameCore::Cache::Map::Component::IInstance+0x7b>
    0x27bbe1d: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27bbe22: lea    rdi,[rip+0x758d72]        # 2f14b9b <typeinfo name for GameCore::Cache::Map::Component::IInstance+0x8b>
    0x27bbe29: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27bbe2e: lea    rdi,[rip+0x657bda]        # 2e13a0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f5f>
    0x27bbe35: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x27bbe3a: pop    rbx
    0x27bbe3b: jmp    1e3a230 <GameCore::Cache::Map::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x27bbdd0";
}
// XP2 pending 0x27bc440
void GameCore::Cache::Map::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x27bc440: push   rax
    0x27bc441: lea    rdi,[rip+0x1446a18]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bc448: call   1eb92d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::destroy()@plt>
    0x27bc44d: lea    rdi,[rip+0x1446a5c]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bc454: call   1e1a110 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::destroy()@plt>
    0x27bc459: lea    rdi,[rip+0x1446aa0]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bc460: call   1f5e580 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::destroy()@plt>
    0x27bc465: lea    rdi,[rip+0x1446ae4]        # 3c02f50 <GameCore::Cache::Map::EventStream::ms_aPlotAppealEventInstances>
    0x27bc46c: pop    rax
    0x27bc46d: jmp    1f2e7b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x27bc440";
}
// XP2 pending 0x27bcee0
void GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x27bcee0: push   rbp
    0x27bcee1: push   r15
    0x27bcee3: push   r14
    0x27bcee5: push   rbx
    0x27bcee6: push   rax
    0x27bcee7: mov    rbx,rdx
    0x27bceea: mov    ebp,esi
    0x27bceec: mov    r14d,edi
    0x27bceef: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x27bcef4: mov    rcx,QWORD PTR [rax]
    0x27bcef7: mov    rdi,rax
    0x27bcefa: mov    rsi,rbx
    0x27bcefd: call   QWORD PTR [rcx+0x78]
    0x27bcf00: test   rax,rax
    0x27bcf03: je     27bcf4b
    0x27bcf05: mov    edi,0x77d19dc2
    0x27bcf0a: xor    ecx,ecx
    0x27bcf0c: mov    esi,ebp
    0x27bcf0e: mov    rdx,rax
    0x27bcf11: call   1e7fe80 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::Command, GameCore::Map::Plot::Instance const*, bool)@plt>
    0x27bcf16: mov    ebp,eax
    0x27bcf18: cmp    ebp,0xffffffff
    0x27bcf1b: je     27bcf4b
    0x27bcf1d: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bcf22: mov    rbx,rax
    0x27bcf25: mov    rax,QWORD PTR [rbx]
    0x27bcf28: mov    r15,QWORD PTR [rax+0xb8]
    0x27bcf2f: mov    rdi,rsp
    0x27bcf32: mov    esi,0x77d19dc2
    0x27bcf37: mov    edx,ebp
    0x27bcf39: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bcf3e: mov    rdx,QWORD PTR [rsp]
    0x27bcf42: mov    rdi,rbx
    0x27bcf45: mov    esi,r14d
    0x27bcf48: call   r15
    0x27bcf4b: add    rsp,0x8
    0x27bcf4f: pop    rbx
    0x27bcf50: pop    r14
    0x27bcf52: pop    r15
    0x27bcf54: pop    rbp
    0x27bcf55: ret
    */
    throw "TODO: reconstruct 0x27bcee0";
}
// XP2 pending 0x27bd370
void GameCore::Cache::Map::EventStream::Manager::PublishVisibilityCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer, GameCore::VisibilityLayerTypes eLayer) {
    /* XP2 assembly
    0x27bd370: push   rbp
    0x27bd371: push   r15
    0x27bd373: push   r14
    0x27bd375: push   r13
    0x27bd377: push   r12
    0x27bd379: push   rbx
    0x27bd37a: sub    rsp,0x18
    0x27bd37e: mov    r15d,r8d
    0x27bd381: mov    ebx,ecx
    0x27bd383: mov    rbp,rdx
    0x27bd386: mov    r13d,esi
    0x27bd389: mov    r14d,edi
    0x27bd38c: cmp    ebx,0xffffffff
    0x27bd38f: je     27bd41d
    0x27bd395: mov    edi,ebx
    0x27bd397: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x27bd39c: mov    r12,rax
    0x27bd39f: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x27bd3a4: mov    rcx,QWORD PTR [rax]
    0x27bd3a7: mov    rdi,rax
    0x27bd3aa: mov    rsi,rbp
    0x27bd3ad: call   QWORD PTR [rcx+0x78]
    0x27bd3b0: test   rax,rax
    0x27bd3b3: je     27bd41d
    0x27bd3b5: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27bd3ba: mov    rdi,rax
    0x27bd3bd: mov    rsi,rbp
    0x27bd3c0: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x27bd3c5: mov    DWORD PTR [rsp],0x0
    0x27bd3cc: mov    edi,0xa5eea1c0
    0x27bd3d1: mov    esi,r13d
    0x27bd3d4: mov    edx,ebx
    0x27bd3d6: mov    rcx,r12
    0x27bd3d9: mov    r8d,eax
    0x27bd3dc: mov    r9d,r15d
    0x27bd3df: call   1eda730 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::Command, GameCore::PlayerTypes, GameCore::Map::Player::Visibility::Instance const*, unsigned int, GameCore::VisibilityLayerTypes, bool)@plt>
    0x27bd3e4: mov    ebx,eax
    0x27bd3e6: cmp    ebx,0xffffffff
    0x27bd3e9: je     27bd41d
    0x27bd3eb: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bd3f0: mov    rbp,rax
    0x27bd3f3: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd3f7: mov    r15,QWORD PTR [rax+0xb8]
    0x27bd3fe: lea    rdi,[rsp+0x10]
    0x27bd403: mov    esi,0xa5eea1c0
    0x27bd408: mov    edx,ebx
    0x27bd40a: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bd40f: mov    rdx,QWORD PTR [rsp+0x10]
    0x27bd414: mov    rdi,rbp
    0x27bd417: mov    esi,r14d
    0x27bd41a: call   r15
    0x27bd41d: add    rsp,0x18
    0x27bd421: pop    rbx
    0x27bd422: pop    r12
    0x27bd424: pop    r13
    0x27bd426: pop    r14
    0x27bd428: pop    r15
    0x27bd42a: pop    rbp
    0x27bd42b: ret
    */
    throw "TODO: reconstruct 0x27bd370";
}
// XP2 pending 0x27bd050
void GameCore::Cache::Map::EventStream::Manager::PublishMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, bool bForceRemove) {
    /* XP2 assembly
    0x27bd050: push   rbp
    0x27bd051: push   r15
    0x27bd053: push   r14
    0x27bd055: push   r13
    0x27bd057: push   r12
    0x27bd059: push   rbx
    0x27bd05a: sub    rsp,0x88
    0x27bd061: mov    r15d,edx
    0x27bd064: mov    rbx,rsi
    0x27bd067: mov    r14d,edi
    0x27bd06a: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27bd06f: mov    rbp,rax
    0x27bd072: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd076: mov    rdi,rbp
    0x27bd079: mov    rsi,rbx
    0x27bd07c: call   QWORD PTR [rax+0x78]
    0x27bd07f: mov    rbx,rax
    0x27bd082: test   rbx,rbx
    0x27bd085: je     27bd27b
    0x27bd08b: mov    rdi,rbx
    0x27bd08e: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x27bd093: mov    r12d,eax
    0x27bd096: mov    rdi,rbx
    0x27bd099: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x27bd09e: mov    r13d,eax
    0x27bd0a1: cmp    r13d,0xffffffff
    0x27bd0a5: je     27bd1ab
    0x27bd0ab: cmp    r12d,0xffffffff
    0x27bd0af: je     27bd27b
    0x27bd0b5: lea    rdi,[rsp+0x30]
    0x27bd0ba: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27bd0bf: mov    rdi,rbp
    0x27bd0c2: call   1f2b960 <GameCore::Map::Instance::GetImprovementYields()@plt>
    0x27bd0c7: lea    rdi,[rsp+0x18]
    0x27bd0cc: mov    rsi,rax
    0x27bd0cf: call   1ebce00 <GameCore::Exports::YieldManager::YieldManager(GameCore::Map::Improvement::Yields*)@plt>
    0x27bd0d4: mov    rdi,rbx
    0x27bd0d7: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27bd0dc: lea    rdi,[rsp+0x18]
    0x27bd0e1: lea    r9,[rsp+0x30]
    0x27bd0e6: mov    ecx,0xffffffff
    0x27bd0eb: mov    esi,r13d
    0x27bd0ee: mov    edx,r12d
    0x27bd0f1: mov    r8d,eax
    0x27bd0f4: call   1ecd190 <GameCore::Exports::YieldManager::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::ImprovementTypes, GameCore::YieldTypes, unsigned int, Data::TypedVariantMap*)@plt>
    0x27bd0f9: lea    rdi,[rsp+0x30]
    0x27bd0fe: mov    esi,0x1b05a8d9
    0x27bd103: call   1ee7910 <Data::TypedVariantMap::FindVariant(unsigned int)@plt>
    0x27bd108: test   rax,rax
    0x27bd10b: je     27bd208
    0x27bd111: lea    r15,[rsp+0x30]
    0x27bd116: mov    rdi,r15
    0x27bd119: call   1f093b0 <Data::TypedVariantKeyedContainer::GetManager()@plt>
    0x27bd11e: mov    rbp,rax
    0x27bd121: mov    rdi,r15
    0x27bd124: call   1e01a00 <Data::TypedVariantMap::GetType() const@plt>
    0x27bd129: mov    rdi,rbp
    0x27bd12c: mov    esi,eax
    0x27bd12e: call   1e89390 <Data::TypedVariantManager::CreateKeyedTypedVariantContainer(Data::VariantContainerTypes)@plt>
    0x27bd133: mov    rbp,rax
    0x27bd136: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd13a: lea    rsi,[rsp+0x30]
    0x27bd13f: mov    rdi,rbp
    0x27bd142: call   QWORD PTR [rax+0x1b8]
    0x27bd148: mov    rdi,rbx
    0x27bd14b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27bd150: mov    edi,0xece93677
    0x27bd155: mov    esi,0xc
    0x27bd15a: mov    ecx,0x544591fc
    0x27bd15f: mov    edx,eax
    0x27bd161: mov    r8,rbp
    0x27bd164: call   1e57770 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::Command, unsigned int, unsigned int, Data::VariantContainer*)@plt>
    0x27bd169: mov    ebx,eax
    0x27bd16b: cmp    ebx,0xffffffff
    0x27bd16e: je     27bd267
    0x27bd174: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bd179: mov    rbp,rax
    0x27bd17c: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd180: mov    r15,QWORD PTR [rax+0xb8]
    0x27bd187: lea    rdi,[rsp+0x10]
    0x27bd18c: mov    esi,0xece93677
    0x27bd191: mov    edx,ebx
    0x27bd193: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bd198: mov    rdx,QWORD PTR [rsp+0x10]
    0x27bd19d: mov    rdi,rbp
    0x27bd1a0: mov    esi,r14d
    0x27bd1a3: call   r15
    0x27bd1a6: jmp    27bd267
    0x27bd1ab: mov    rdi,rbx
    0x27bd1ae: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27bd1b3: mov    edi,0xece93677
    0x27bd1b8: mov    esi,0xc
    0x27bd1bd: mov    ecx,0x544591fc
    0x27bd1c2: xor    r8d,r8d
    0x27bd1c5: mov    edx,eax
    0x27bd1c7: call   1e57770 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::Command, unsigned int, unsigned int, Data::VariantContainer*)@plt>
    0x27bd1cc: mov    ebx,eax
    0x27bd1ce: cmp    ebx,0xffffffff
    0x27bd1d1: je     27bd27b
    0x27bd1d7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bd1dc: mov    rbp,rax
    0x27bd1df: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd1e3: mov    r15,QWORD PTR [rax+0xb8]
    0x27bd1ea: mov    rdi,rsp
    0x27bd1ed: mov    esi,0xece93677
    0x27bd1f2: mov    edx,ebx
    0x27bd1f4: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bd1f9: mov    rdx,QWORD PTR [rsp]
    0x27bd1fd: mov    rdi,rbp
    0x27bd200: mov    esi,r14d
    0x27bd203: call   r15
    0x27bd206: jmp    27bd27b
    0x27bd208: test   r15b,r15b
    0x27bd20b: je     27bd267
    0x27bd20d: mov    rdi,rbx
    0x27bd210: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27bd215: mov    edi,0xece93677
    0x27bd21a: mov    esi,0xc
    0x27bd21f: mov    ecx,0x544591fc
    0x27bd224: xor    r8d,r8d
    0x27bd227: mov    edx,eax
    0x27bd229: call   1e57770 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::Command, unsigned int, unsigned int, Data::VariantContainer*)@plt>
    0x27bd22e: mov    ebx,eax
    0x27bd230: cmp    ebx,0xffffffff
    0x27bd233: je     27bd267
    0x27bd235: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bd23a: mov    rbp,rax
    0x27bd23d: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd241: mov    r15,QWORD PTR [rax+0xb8]
    0x27bd248: lea    rdi,[rsp+0x8]
    0x27bd24d: mov    esi,0xece93677
    0x27bd252: mov    edx,ebx
    0x27bd254: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bd259: mov    rdx,QWORD PTR [rsp+0x8]
    0x27bd25e: mov    rdi,rbp
    0x27bd261: mov    esi,r14d
    0x27bd264: call   r15
    0x27bd267: lea    rdi,[rsp+0x18]
    0x27bd26c: call   1f9cc10 <GameCore::Exports::YieldManager::~YieldManager()@plt>
    0x27bd271: lea    rdi,[rsp+0x30]
    0x27bd276: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27bd27b: add    rsp,0x88
    0x27bd282: pop    rbx
    0x27bd283: pop    r12
    0x27bd285: pop    r13
    0x27bd287: pop    r14
    0x27bd289: pop    r15
    0x27bd28b: pop    rbp
    0x27bd28c: ret
    0x27bd28d: jmp    27bd298
    0x27bd28f: jmp    27bd298
    0x27bd291: jmp    27bd298
    0x27bd293: mov    rbx,rax
    0x27bd296: jmp    27bd2a5
    0x27bd298: mov    rbx,rax
    0x27bd29b: lea    rdi,[rsp+0x18]
    0x27bd2a0: call   1f9cc10 <GameCore::Exports::YieldManager::~YieldManager()@plt>
    0x27bd2a5: lea    rdi,[rsp+0x30]
    0x27bd2aa: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27bd2af: mov    rdi,rbx
    0x27bd2b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27bd050";
}
// XP2 pending 0x27bd2c0
void GameCore::Cache::Map::EventStream::Manager::PublishAdjacentMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x27bd2c0: push   rbp
    0x27bd2c1: push   r15
    0x27bd2c3: push   r14
    0x27bd2c5: push   r12
    0x27bd2c7: push   rbx
    0x27bd2c8: sub    rsp,0x10
    0x27bd2cc: mov    r15,rsi
    0x27bd2cf: mov    r14d,edi
    0x27bd2d2: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27bd2d7: mov    rbp,rax
    0x27bd2da: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd2de: mov    rdi,rbp
    0x27bd2e1: mov    rsi,r15
    0x27bd2e4: call   QWORD PTR [rax+0x78]
    0x27bd2e7: test   rax,rax
    0x27bd2ea: je     27bd358
    0x27bd2ec: xor    ebx,ebx
    0x27bd2ee: lea    r12,[rsp+0x8]
    0x27bd2f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27bd300: mov    rdi,r12
    0x27bd303: mov    rsi,rbp
    0x27bd306: mov    rdx,r15
    0x27bd309: mov    ecx,ebx
    0x27bd30b: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x27bd310: mov    rdi,r12
    0x27bd313: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27bd318: test   al,al
    0x27bd31a: je     27bd350
    0x27bd31c: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd320: mov    rdi,rbp
    0x27bd323: mov    rsi,r12
    0x27bd326: call   QWORD PTR [rax+0x78]
    0x27bd329: test   rax,rax
    0x27bd32c: je     27bd350
    0x27bd32e: mov    rdi,rax
    0x27bd331: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x27bd336: cmp    eax,0xffffffff
    0x27bd339: je     27bd350
    0x27bd33b: mov    edx,0x1
    0x27bd340: mov    edi,r14d
    0x27bd343: mov    rsi,r12
    0x27bd346: call   1f8b9d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&, bool)@plt>
    0x27bd34b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27bd350: add    ebx,0x1
    0x27bd353: cmp    ebx,0x6
    0x27bd356: jne    27bd300
    0x27bd358: add    rsp,0x10
    0x27bd35c: pop    rbx
    0x27bd35d: pop    r12
    0x27bd35f: pop    r14
    0x27bd361: pop    r15
    0x27bd363: pop    rbp
    0x27bd364: ret
    */
    throw "TODO: reconstruct 0x27bd2c0";
}
// XP2 pending 0x27bcf60
void GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheDynamicPropertyUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, uint uiKey) {
    /* XP2 assembly
    0x27bcf60: push   rbp
    0x27bcf61: push   r15
    0x27bcf63: push   r14
    0x27bcf65: push   r12
    0x27bcf67: push   rbx
    0x27bcf68: sub    rsp,0x10
    0x27bcf6c: mov    r15d,edx
    0x27bcf6f: mov    rbx,rsi
    0x27bcf72: mov    r14d,edi
    0x27bcf75: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x27bcf7a: mov    rcx,QWORD PTR [rax]
    0x27bcf7d: mov    rdi,rax
    0x27bcf80: mov    rsi,rbx
    0x27bcf83: call   QWORD PTR [rcx+0x78]
    0x27bcf86: mov    rbx,rax
    0x27bcf89: test   rbx,rbx
    0x27bcf8c: je     27bd038
    0x27bcf92: mov    rax,QWORD PTR [rbx]
    0x27bcf95: mov    rdi,rbx
    0x27bcf98: call   QWORD PTR [rax+0x50]
    0x27bcf9b: mov    rcx,QWORD PTR [rax]
    0x27bcf9e: mov    rdi,rax
    0x27bcfa1: mov    esi,r15d
    0x27bcfa4: call   QWORD PTR [rcx+0x60]
    0x27bcfa7: mov    rbp,rax
    0x27bcfaa: test   rbp,rbp
    0x27bcfad: je     27bd038
    0x27bcfb3: mov    rax,QWORD PTR [rbx]
    0x27bcfb6: mov    rdi,rbx
    0x27bcfb9: call   QWORD PTR [rax+0x50]
    0x27bcfbc: mov    rcx,QWORD PTR [rax]
    0x27bcfbf: mov    rdi,rax
    0x27bcfc2: call   QWORD PTR [rcx+0x30]
    0x27bcfc5: mov    esi,0x5
    0x27bcfca: mov    rdi,rax
    0x27bcfcd: call   1e5ae10 <Data::TypedVariantManager::CreateVariantContainer(Data::VariantContainerTypes)@plt>
    0x27bcfd2: mov    r12,rax
    0x27bcfd5: mov    rdi,r12
    0x27bcfd8: mov    rsi,rbp
    0x27bcfdb: call   1e004b0 <Data::TypedVariantSingle::SetVariant(Data::TypedVariant const&)@plt>
    0x27bcfe0: mov    rdi,rbx
    0x27bcfe3: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27bcfe8: mov    edi,0xece93677
    0x27bcfed: mov    esi,0xc
    0x27bcff2: mov    edx,eax
    0x27bcff4: mov    ecx,r15d
    0x27bcff7: mov    r8,r12
    0x27bcffa: call   1e57770 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::Command, unsigned int, unsigned int, Data::VariantContainer*)@plt>
    0x27bcfff: mov    ebx,eax
    0x27bd001: cmp    ebx,0xffffffff
    0x27bd004: je     27bd038
    0x27bd006: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bd00b: mov    rbp,rax
    0x27bd00e: mov    rax,QWORD PTR [rbp+0x0]
    0x27bd012: mov    r15,QWORD PTR [rax+0xb8]
    0x27bd019: lea    rdi,[rsp+0x8]
    0x27bd01e: mov    esi,0xece93677
    0x27bd023: mov    edx,ebx
    0x27bd025: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bd02a: mov    rdx,QWORD PTR [rsp+0x8]
    0x27bd02f: mov    rdi,rbp
    0x27bd032: mov    esi,r14d
    0x27bd035: call   r15
    0x27bd038: add    rsp,0x10
    0x27bd03c: pop    rbx
    0x27bd03d: pop    r12
    0x27bd03f: pop    r14
    0x27bd041: pop    r15
    0x27bd043: pop    rbp
    0x27bd044: ret
    */
    throw "TODO: reconstruct 0x27bcf60";
}
// XP2 pending 0x27bc490
const char * GameCore::Cache::Map::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27bc490: lea    rax,[rip+0x66e8d9]        # 2e2ad70 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xc0>
    0x27bc497: ret
    */
    throw "TODO: reconstruct 0x27bc490";
}
// XP2 pending 0x27bc4a0
void GameCore::Cache::Map::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27bc4a0: push   rbp
    0x27bc4a1: push   r14
    0x27bc4a3: push   rbx
    0x27bc4a4: sub    rsp,0x20
    0x27bc4a8: mov    rbx,rsi
    0x27bc4ab: lea    r14,[rsp+0x8]
    0x27bc4b0: mov    rdi,r14
    0x27bc4b3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27bc4b8: mov    rdi,rbx
    0x27bc4bb: mov    rsi,r14
    0x27bc4be: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27bc4c3: mov    rdi,rbx
    0x27bc4c6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc4cb: mov    DWORD PTR [rax],0x77d19dc2
    0x27bc4d1: lea    r14,[rip+0x1446988]        # 3c02e60 <GameCore::Cache::Map::EventStream::ms_aPlotEventInstances>
    0x27bc4d8: mov    rdi,r14
    0x27bc4db: call   1f15920 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::size() const@plt>
    0x27bc4e0: mov    ebp,eax
    0x27bc4e2: mov    rdi,rbx
    0x27bc4e5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc4ea: mov    DWORD PTR [rax+0x4],ebp
    0x27bc4ed: mov    rdi,r14
    0x27bc4f0: call   1e042d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::capacity() const@plt>
    0x27bc4f5: mov    ebp,eax
    0x27bc4f7: mov    rdi,rbx
    0x27bc4fa: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc4ff: mov    DWORD PTR [rax+0x8],ebp
    0x27bc502: mov    rdi,r14
    0x27bc505: call   1ebcc10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::entry_size() const@plt>
    0x27bc50a: mov    ebp,eax
    0x27bc50c: mov    rdi,rbx
    0x27bc50f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc514: mov    DWORD PTR [rax+0x14],ebp
    0x27bc517: mov    rdi,r14
    0x27bc51a: call   1e68c10 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::max_allocated() const@plt>
    0x27bc51f: mov    ebp,eax
    0x27bc521: mov    rdi,rbx
    0x27bc524: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc529: mov    DWORD PTR [rax+0xc],ebp
    0x27bc52c: lea    rbp,[rsp+0x8]
    0x27bc531: mov    rdi,rbp
    0x27bc534: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27bc539: mov    rdi,rbx
    0x27bc53c: mov    rsi,rbp
    0x27bc53f: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27bc544: mov    rdi,rbx
    0x27bc547: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc54c: mov    DWORD PTR [rax],0xece93677
    0x27bc552: lea    r14,[rip+0x14469a7]        # 3c02f00 <GameCore::Cache::Map::EventStream::ms_aPlotPropertiesEventInstances>
    0x27bc559: mov    rdi,r14
    0x27bc55c: call   1f14040 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::size() const@plt>
    0x27bc561: mov    ebp,eax
    0x27bc563: mov    rdi,rbx
    0x27bc566: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc56b: mov    DWORD PTR [rax+0x4],ebp
    0x27bc56e: mov    rdi,r14
    0x27bc571: call   1f902d0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::capacity() const@plt>
    0x27bc576: mov    ebp,eax
    0x27bc578: mov    rdi,rbx
    0x27bc57b: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc580: mov    DWORD PTR [rax+0x8],ebp
    0x27bc583: mov    rdi,r14
    0x27bc586: call   1f49010 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::entry_size() const@plt>
    0x27bc58b: mov    ebp,eax
    0x27bc58d: mov    rdi,rbx
    0x27bc590: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc595: mov    DWORD PTR [rax+0x14],ebp
    0x27bc598: mov    rdi,r14
    0x27bc59b: call   1e73330 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::max_allocated() const@plt>
    0x27bc5a0: mov    ebp,eax
    0x27bc5a2: mov    rdi,rbx
    0x27bc5a5: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc5aa: mov    DWORD PTR [rax+0xc],ebp
    0x27bc5ad: lea    rbp,[rsp+0x8]
    0x27bc5b2: mov    rdi,rbp
    0x27bc5b5: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27bc5ba: mov    rdi,rbx
    0x27bc5bd: mov    rsi,rbp
    0x27bc5c0: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27bc5c5: mov    rdi,rbx
    0x27bc5c8: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc5cd: mov    DWORD PTR [rax],0xbad9f9d9
    0x27bc5d3: lea    r14,[rip+0x1446976]        # 3c02f50 <GameCore::Cache::Map::EventStream::ms_aPlotAppealEventInstances>
    0x27bc5da: mov    rdi,r14
    0x27bc5dd: call   1eee3b0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::size() const@plt>
    0x27bc5e2: mov    ebp,eax
    0x27bc5e4: mov    rdi,rbx
    0x27bc5e7: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc5ec: mov    DWORD PTR [rax+0x4],ebp
    0x27bc5ef: mov    rdi,r14
    0x27bc5f2: call   1f17d00 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::capacity() const@plt>
    0x27bc5f7: mov    ebp,eax
    0x27bc5f9: mov    rdi,rbx
    0x27bc5fc: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc601: mov    DWORD PTR [rax+0x8],ebp
    0x27bc604: mov    rdi,r14
    0x27bc607: call   1f85080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::entry_size() const@plt>
    0x27bc60c: mov    ebp,eax
    0x27bc60e: mov    rdi,rbx
    0x27bc611: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc616: mov    DWORD PTR [rax+0x14],ebp
    0x27bc619: mov    rdi,r14
    0x27bc61c: call   1eafbb0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::max_allocated() const@plt>
    0x27bc621: mov    ebp,eax
    0x27bc623: mov    rdi,rbx
    0x27bc626: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc62b: mov    DWORD PTR [rax+0xc],ebp
    0x27bc62e: lea    rbp,[rsp+0x8]
    0x27bc633: mov    rdi,rbp
    0x27bc636: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27bc63b: mov    rdi,rbx
    0x27bc63e: mov    rsi,rbp
    0x27bc641: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27bc646: mov    rdi,rbx
    0x27bc649: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc64e: mov    DWORD PTR [rax],0xa5eea1c0
    0x27bc654: lea    r14,[rip+0x1446855]        # 3c02eb0 <GameCore::Cache::Map::EventStream::ms_aVisibilityEventInstances>
    0x27bc65b: mov    rdi,r14
    0x27bc65e: call   1eb6d30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::size() const@plt>
    0x27bc663: mov    ebp,eax
    0x27bc665: mov    rdi,rbx
    0x27bc668: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc66d: mov    DWORD PTR [rax+0x4],ebp
    0x27bc670: mov    rdi,r14
    0x27bc673: call   1e0a590 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::capacity() const@plt>
    0x27bc678: mov    ebp,eax
    0x27bc67a: mov    rdi,rbx
    0x27bc67d: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc682: mov    DWORD PTR [rax+0x8],ebp
    0x27bc685: mov    rdi,r14
    0x27bc688: call   1f80a30 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::entry_size() const@plt>
    0x27bc68d: mov    ebp,eax
    0x27bc68f: mov    rdi,rbx
    0x27bc692: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc697: mov    DWORD PTR [rax+0x14],ebp
    0x27bc69a: mov    rdi,r14
    0x27bc69d: call   1f66d40 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::max_allocated() const@plt>
    0x27bc6a2: mov    ebp,eax
    0x27bc6a4: mov    rdi,rbx
    0x27bc6a7: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27bc6ac: mov    DWORD PTR [rax+0xc],ebp
    0x27bc6af: add    rsp,0x20
    0x27bc6b3: pop    rbx
    0x27bc6b4: pop    r14
    0x27bc6b6: pop    rbp
    0x27bc6b7: ret
    */
    throw "TODO: reconstruct 0x27bc4a0";
}
// XP2 pending 0x27bbe40
void GameCore::Cache::Map::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x27bbe40: push   r15
    0x27bbe42: push   r14
    0x27bbe44: push   r12
    0x27bbe46: push   rbx
    0x27bbe47: sub    rsp,0x4e8
    0x27bbe4e: mov    rsi,QWORD PTR [rip+0x135b303]        # 3b17158 <GameCore::Cache::Map::EventStream::Manager::OnResourceAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135a638>
    0x27bbe55: lea    r15,[rsp+0x4d0]
    0x27bbe5d: mov    rdi,r15
    0x27bbe60: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbe65: mov    r14,QWORD PTR [rip+0x13616dc]        # 3b1d548 <GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate(GameCore::Events::CacheEventData const&)+0x1360a18>
    0x27bbe6c: lea    rbx,[rsp+0x4b8]
    0x27bbe74: mov    rdi,rbx
    0x27bbe77: mov    rsi,r14
    0x27bbe7a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbe7f: mov    edi,0x195088c7
    0x27bbe84: mov    rsi,r15
    0x27bbe87: mov    rdx,rbx
    0x27bbe8a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbe8f: mov    rsi,QWORD PTR [rip+0x1351b7a]        # 3b0da10 <GameCore::Cache::Map::EventStream::Manager::OnResourceRemovedFromMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1350ed0>
    0x27bbe96: lea    r15,[rsp+0x4a0]
    0x27bbe9e: mov    rdi,r15
    0x27bbea1: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbea6: lea    rbx,[rsp+0x488]
    0x27bbeae: mov    rdi,rbx
    0x27bbeb1: mov    rsi,r14
    0x27bbeb4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbeb9: mov    edi,0x265857f7
    0x27bbebe: mov    rsi,r15
    0x27bbec1: mov    rdx,rbx
    0x27bbec4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbec9: mov    rsi,QWORD PTR [rip+0x135b098]        # 3b16f68 <GameCore::Cache::Map::EventStream::Manager::OnResourceChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135a3e8>
    0x27bbed0: lea    r15,[rsp+0x470]
    0x27bbed8: mov    rdi,r15
    0x27bbedb: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbee0: lea    rbx,[rsp+0x458]
    0x27bbee8: mov    rdi,rbx
    0x27bbeeb: mov    rsi,r14
    0x27bbeee: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbef3: mov    edi,0x8c087865
    0x27bbef8: mov    rsi,r15
    0x27bbefb: mov    rdx,rbx
    0x27bbefe: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbf03: mov    rsi,QWORD PTR [rip+0x135511e]        # 3b11028 <GameCore::Cache::Map::EventStream::Manager::OnResourceVisibilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1354498>
    0x27bbf0a: lea    r15,[rsp+0x440]
    0x27bbf12: mov    rdi,r15
    0x27bbf15: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbf1a: lea    rbx,[rsp+0x428]
    0x27bbf22: mov    rdi,rbx
    0x27bbf25: mov    rsi,r14
    0x27bbf28: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbf2d: mov    edi,0x9aea8529
    0x27bbf32: mov    rsi,r15
    0x27bbf35: mov    rdx,rbx
    0x27bbf38: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbf3d: mov    rsi,QWORD PTR [rip+0x135c094]        # 3b17fd8 <GameCore::Cache::Map::EventStream::Manager::OnImprovementAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135b3f8>
    0x27bbf44: lea    r15,[rsp+0x410]
    0x27bbf4c: mov    rdi,r15
    0x27bbf4f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbf54: lea    rbx,[rsp+0x3f8]
    0x27bbf5c: mov    rdi,rbx
    0x27bbf5f: mov    rsi,r14
    0x27bbf62: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbf67: mov    edi,0xe5b20b82
    0x27bbf6c: mov    rsi,r15
    0x27bbf6f: mov    rdx,rbx
    0x27bbf72: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbf77: mov    rsi,QWORD PTR [rip+0x134c8aa]        # 3b08828 <GameCore::Cache::Map::EventStream::Manager::OnImprovementRemovedFromMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134bc08>
    0x27bbf7e: lea    r15,[rsp+0x3e0]
    0x27bbf86: mov    rdi,r15
    0x27bbf89: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbf8e: lea    rbx,[rsp+0x3c8]
    0x27bbf96: mov    rdi,rbx
    0x27bbf99: mov    rsi,r14
    0x27bbf9c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbfa1: mov    edi,0xb1a27578
    0x27bbfa6: mov    rsi,r15
    0x27bbfa9: mov    rdx,rbx
    0x27bbfac: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbfb1: mov    rsi,QWORD PTR [rip+0x134c578]        # 3b08530 <GameCore::Cache::Map::EventStream::Manager::OnImprovementChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134b8d0>
    0x27bbfb8: lea    r15,[rsp+0x3b0]
    0x27bbfc0: mov    rdi,r15
    0x27bbfc3: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bbfc8: lea    rbx,[rsp+0x398]
    0x27bbfd0: mov    rdi,rbx
    0x27bbfd3: mov    rsi,r14
    0x27bbfd6: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bbfdb: mov    edi,0x30ae2a3d
    0x27bbfe0: mov    rsi,r15
    0x27bbfe3: mov    rdx,rbx
    0x27bbfe6: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bbfeb: mov    rsi,QWORD PTR [rip+0x1364846]        # 3b20838 <GameCore::Cache::Map::EventStream::Manager::OnImprovementVisibilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1363b98>
    0x27bbff2: lea    r15,[rsp+0x380]
    0x27bbffa: mov    rdi,r15
    0x27bbffd: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc002: lea    rbx,[rsp+0x368]
    0x27bc00a: mov    rdi,rbx
    0x27bc00d: mov    rsi,r14
    0x27bc010: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc015: mov    edi,0xf391d7b3
    0x27bc01a: mov    rsi,r15
    0x27bc01d: mov    rdx,rbx
    0x27bc020: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc025: mov    rsi,QWORD PTR [rip+0x135b674]        # 3b176a0 <GameCore::Cache::Map::EventStream::Manager::OnPlotVisibilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135a9b0>
    0x27bc02c: lea    r15,[rsp+0x350]
    0x27bc034: mov    rdi,r15
    0x27bc037: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc03c: lea    rbx,[rsp+0x338]
    0x27bc044: mov    rdi,rbx
    0x27bc047: mov    rsi,r14
    0x27bc04a: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc04f: mov    edi,0x827289e6
    0x27bc054: mov    rsi,r15
    0x27bc057: mov    rdx,rbx
    0x27bc05a: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc05f: mov    rsi,QWORD PTR [rip+0x13501ca]        # 3b0c230 <GameCore::Cache::Map::EventStream::Manager::OnPlotStateChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134f4f0>
    0x27bc066: lea    r15,[rsp+0x320]
    0x27bc06e: mov    rdi,r15
    0x27bc071: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc076: lea    rbx,[rsp+0x308]
    0x27bc07e: mov    rdi,rbx
    0x27bc081: mov    rsi,r14
    0x27bc084: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc089: mov    edi,0x24a71ff8
    0x27bc08e: mov    rsi,r15
    0x27bc091: mov    rdx,rbx
    0x27bc094: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc099: mov    rsi,QWORD PTR [rip+0x1355bc0]        # 3b11c60 <GameCore::Cache::Map::EventStream::Manager::OnPlotTerrainChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1354f10>
    0x27bc0a0: lea    r15,[rsp+0x2f0]
    0x27bc0a8: mov    rdi,r15
    0x27bc0ab: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc0b0: lea    rbx,[rsp+0x2d8]
    0x27bc0b8: mov    rdi,rbx
    0x27bc0bb: mov    rsi,r14
    0x27bc0be: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc0c3: mov    edi,0x13ae3a55
    0x27bc0c8: mov    rsi,r15
    0x27bc0cb: mov    rdx,rbx
    0x27bc0ce: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc0d3: mov    rsi,QWORD PTR [rip+0x1364fb6]        # 3b21090 <GameCore::Cache::Map::EventStream::Manager::OnPlotMarkerChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1364330>
    0x27bc0da: lea    r15,[rsp+0x2c0]
    0x27bc0e2: mov    rdi,r15
    0x27bc0e5: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc0ea: lea    rbx,[rsp+0x2a8]
    0x27bc0f2: mov    rdi,rbx
    0x27bc0f5: mov    rsi,r14
    0x27bc0f8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc0fd: mov    edi,0x9aeed0e9
    0x27bc102: mov    rsi,r15
    0x27bc105: mov    rdx,rbx
    0x27bc108: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc10d: mov    rsi,QWORD PTR [rip+0x134a1bc]        # 3b062d0 <GameCore::Cache::Map::EventStream::Manager::OnPlotOwnershipChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1349560>
    0x27bc114: lea    r15,[rsp+0x290]
    0x27bc11c: mov    rdi,r15
    0x27bc11f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc124: lea    rbx,[rsp+0x278]
    0x27bc12c: mov    rdi,rbx
    0x27bc12f: mov    rsi,r14
    0x27bc132: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc137: mov    edi,0xf4fe1b62
    0x27bc13c: mov    rsi,r15
    0x27bc13f: mov    rdx,rbx
    0x27bc142: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc147: mov    rsi,QWORD PTR [rip+0x135ba72]        # 3b17bc0 <GameCore::Cache::Map::EventStream::Manager::OnPlotWorkersChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135ae40>
    0x27bc14e: lea    r15,[rsp+0x260]
    0x27bc156: mov    rdi,r15
    0x27bc159: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc15e: lea    rbx,[rsp+0x248]
    0x27bc166: mov    rdi,rbx
    0x27bc169: mov    rsi,r14
    0x27bc16c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc171: mov    edi,0x67001fe1
    0x27bc176: mov    rsi,r15
    0x27bc179: mov    rdx,rbx
    0x27bc17c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc181: mov    r15,QWORD PTR [rip+0x1359d88]        # 3b15f10 <GameCore::Cache::Map::EventStream::Manager::OnPlotRiversChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1359180>
    0x27bc188: lea    r12,[rsp+0x230]
    0x27bc190: mov    rdi,r12
    0x27bc193: mov    rsi,r15
    0x27bc196: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc19b: lea    rbx,[rsp+0x218]
    0x27bc1a3: mov    rdi,rbx
    0x27bc1a6: mov    rsi,r14
    0x27bc1a9: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc1ae: mov    edi,0x2d1591e5
    0x27bc1b3: mov    rsi,r12
    0x27bc1b6: mov    rdx,rbx
    0x27bc1b9: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc1be: lea    r12,[rsp+0x200]
    0x27bc1c6: mov    rdi,r12
    0x27bc1c9: mov    rsi,r15
    0x27bc1cc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc1d1: lea    rbx,[rsp+0x1e8]
    0x27bc1d9: mov    rdi,rbx
    0x27bc1dc: mov    rsi,r14
    0x27bc1df: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc1e4: mov    edi,0x932ee748
    0x27bc1e9: mov    rsi,r12
    0x27bc1ec: mov    rdx,rbx
    0x27bc1ef: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc1f4: mov    r15,QWORD PTR [rip+0x1359185]        # 3b15380 <GameCore::Cache::Map::EventStream::Manager::OnPlotCliffsChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13585e0>
    0x27bc1fb: lea    r12,[rsp+0x1d0]
    0x27bc203: mov    rdi,r12
    0x27bc206: mov    rsi,r15
    0x27bc209: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc20e: lea    rbx,[rsp+0x1b8]
    0x27bc216: mov    rdi,rbx
    0x27bc219: mov    rsi,r14
    0x27bc21c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc221: mov    edi,0x1ee4173a
    0x27bc226: mov    rsi,r12
    0x27bc229: mov    rdx,rbx
    0x27bc22c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc231: lea    r12,[rsp+0x1a0]
    0x27bc239: mov    rdi,r12
    0x27bc23c: mov    rsi,r15
    0x27bc23f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc244: lea    rbx,[rsp+0x188]
    0x27bc24c: mov    rdi,rbx
    0x27bc24f: mov    rsi,r14
    0x27bc252: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc257: mov    edi,0xbad6985f
    0x27bc25c: mov    rsi,r12
    0x27bc25f: mov    rdx,rbx
    0x27bc262: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc267: mov    r15,QWORD PTR [rip+0x134a9da]        # 3b06c48 <GameCore::Cache::Map::EventStream::Manager::OnPlotFeatureChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1349e98>
    0x27bc26e: lea    r12,[rsp+0x170]
    0x27bc276: mov    rdi,r12
    0x27bc279: mov    rsi,r15
    0x27bc27c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc281: lea    rbx,[rsp+0x158]
    0x27bc289: mov    rdi,rbx
    0x27bc28c: mov    rsi,r14
    0x27bc28f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc294: mov    edi,0xb39c906a
    0x27bc299: mov    rsi,r12
    0x27bc29c: mov    rdx,rbx
    0x27bc29f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc2a4: lea    r12,[rsp+0x140]
    0x27bc2ac: mov    rdi,r12
    0x27bc2af: mov    rsi,r15
    0x27bc2b2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc2b7: lea    rbx,[rsp+0x128]
    0x27bc2bf: mov    rdi,rbx
    0x27bc2c2: mov    rsi,r14
    0x27bc2c5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc2ca: mov    edi,0xda20b653
    0x27bc2cf: mov    rsi,r12
    0x27bc2d2: mov    rdx,rbx
    0x27bc2d5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc2da: mov    rsi,QWORD PTR [rip+0x135e7bf]        # 3b1aaa0 <GameCore::Cache::Map::EventStream::Manager::OnPlotPropertyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135dce0>
    0x27bc2e1: lea    r15,[rsp+0x110]
    0x27bc2e9: mov    rdi,r15
    0x27bc2ec: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc2f1: lea    rbx,[rsp+0xf8]
    0x27bc2f9: mov    rdi,rbx
    0x27bc2fc: mov    rsi,r14
    0x27bc2ff: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc304: mov    edi,0x6195d70f
    0x27bc309: mov    rsi,r15
    0x27bc30c: mov    rdx,rbx
    0x27bc30f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc314: mov    rsi,QWORD PTR [rip+0x13634ad]        # 3b1f7c8 <GameCore::Cache::Map::EventStream::Manager::OnPlotPassabilityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13629f8>
    0x27bc31b: lea    r15,[rsp+0xe0]
    0x27bc323: mov    rdi,r15
    0x27bc326: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc32b: lea    rbx,[rsp+0xc8]
    0x27bc333: mov    rdi,rbx
    0x27bc336: mov    rsi,r14
    0x27bc339: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc33e: mov    edi,0x73d763a3
    0x27bc343: mov    rsi,r15
    0x27bc346: mov    rdx,rbx
    0x27bc349: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc34e: mov    rsi,QWORD PTR [rip+0x1353153]        # 3b0f4a8 <GameCore::Cache::Map::EventStream::Manager::OnPlotAppealChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13526c8>
    0x27bc355: lea    r15,[rsp+0xb0]
    0x27bc35d: mov    rdi,r15
    0x27bc360: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc365: lea    rbx,[rsp+0x98]
    0x27bc36d: mov    rdi,rbx
    0x27bc370: mov    rsi,r14
    0x27bc373: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc378: mov    edi,0x359703a2
    0x27bc37d: mov    rsi,r15
    0x27bc380: mov    rdx,rbx
    0x27bc383: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc388: mov    rsi,QWORD PTR [rip+0x134e341]        # 3b0a6d0 <GameCore::Cache::Map::EventStream::Manager::OnRouteAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x134d830>
    0x27bc38f: lea    r15,[rsp+0x80]
    0x27bc397: mov    rdi,r15
    0x27bc39a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc39f: lea    rbx,[rsp+0x68]
    0x27bc3a4: mov    rdi,rbx
    0x27bc3a7: mov    rsi,r14
    0x27bc3aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc3af: mov    edi,0x5d0f4014
    0x27bc3b4: mov    rsi,r15
    0x27bc3b7: mov    rdx,rbx
    0x27bc3ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc3bf: mov    rsi,QWORD PTR [rip+0x13574aa]        # 3b13870 <GameCore::Cache::Map::EventStream::Manager::OnRouteRemovedFromMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13569c0>
    0x27bc3c6: lea    r15,[rsp+0x50]
    0x27bc3cb: mov    rdi,r15
    0x27bc3ce: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc3d3: lea    rbx,[rsp+0x38]
    0x27bc3d8: mov    rdi,rbx
    0x27bc3db: mov    rsi,r14
    0x27bc3de: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc3e3: mov    edi,0xc197426a
    0x27bc3e8: mov    rsi,r15
    0x27bc3eb: mov    rdx,rbx
    0x27bc3ee: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc3f3: mov    rsi,QWORD PTR [rip+0x135f6be]        # 3b1bab8 <GameCore::Cache::Map::EventStream::Manager::OnRouteChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x135ebf8>
    0x27bc3fa: lea    r15,[rsp+0x20]
    0x27bc3ff: mov    rdi,r15
    0x27bc402: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27bc407: lea    rbx,[rsp+0x8]
    0x27bc40c: mov    rdi,rbx
    0x27bc40f: mov    rsi,r14
    0x27bc412: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27bc417: mov    edi,0x7b65ff2e
    0x27bc41c: mov    rsi,r15
    0x27bc41f: mov    rdx,rbx
    0x27bc422: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27bc427: add    rsp,0x4e8
    0x27bc42e: pop    rbx
    0x27bc42f: pop    r12
    0x27bc431: pop    r14
    0x27bc433: pop    r15
    0x27bc435: ret
    */
    throw "TODO: reconstruct 0x27bbe40";
}
// XP2 pending 0x27bc480
void GameCore::Cache::Map::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27bc480: ret
    */
    throw "TODO: reconstruct 0x27bc480";
}
// XP2 pending 0x27bcb20
void GameCore::Cache::Map::EventStream::Manager::OnResourceAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcb20: lea    rdx,[rsi+0x48]
    0x27bcb24: mov    esi,0x1
    0x27bcb29: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcb20";
}
// XP2 pending 0x27bcb40
void GameCore::Cache::Map::EventStream::Manager::OnResourceRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcb40: push   rbp
    0x27bcb41: push   rbx
    0x27bcb42: push   rax
    0x27bcb43: mov    rbx,rsi
    0x27bcb46: mov    ebp,edi
    0x27bcb48: add    rbx,0x48
    0x27bcb4c: mov    esi,0x1
    0x27bcb51: mov    rdx,rbx
    0x27bcb54: call   1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    0x27bcb59: call   1ed6520 <GameCore::Cache::Context::GetLocalObserver()@plt>
    0x27bcb5e: mov    esi,0x3
    0x27bcb63: mov    r8d,0xd180288f
    0x27bcb69: mov    edi,ebp
    0x27bcb6b: mov    rdx,rbx
    0x27bcb6e: mov    ecx,eax
    0x27bcb70: add    rsp,0x8
    0x27bcb74: pop    rbx
    0x27bcb75: pop    rbp
    0x27bcb76: jmp    1ee6700 <GameCore::Cache::Map::EventStream::Manager::PublishVisibilityCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::VisibilityLayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x27bcb40";
}
// XP2 pending 0x27bcb80
void GameCore::Cache::Map::EventStream::Manager::OnResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcb80: lea    rdx,[rsi+0x48]
    0x27bcb84: mov    esi,0x1
    0x27bcb89: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcb80";
}
// XP2 pending 0x27bcb90
void GameCore::Cache::Map::EventStream::Manager::OnResourceVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcb90: push   rbp
    0x27bcb91: push   r14
    0x27bcb93: push   rbx
    0x27bcb94: mov    rbx,rsi
    0x27bcb97: mov    r14d,edi
    0x27bcb9a: test   rdx,rdx
    0x27bcb9d: je     27bcbd2
    0x27bcb9f: mov    rdi,rdx
    0x27bcba2: call   1edc220 <GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(Data::TypedVariantMap const*)@plt>
    0x27bcba7: mov    ebp,eax
    0x27bcba9: call   1ed6520 <GameCore::Cache::Context::GetLocalObserver()@plt>
    0x27bcbae: cmp    ebp,eax
    0x27bcbb0: jne    27bcbd2
    0x27bcbb2: add    rbx,0x48
    0x27bcbb6: mov    esi,0x3
    0x27bcbbb: mov    r8d,0xd180288f
    0x27bcbc1: mov    edi,r14d
    0x27bcbc4: mov    rdx,rbx
    0x27bcbc7: mov    ecx,ebp
    0x27bcbc9: pop    rbx
    0x27bcbca: pop    r14
    0x27bcbcc: pop    rbp
    0x27bcbcd: jmp    1ee6700 <GameCore::Cache::Map::EventStream::Manager::PublishVisibilityCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::VisibilityLayerTypes)@plt>
    0x27bcbd2: pop    rbx
    0x27bcbd3: pop    r14
    0x27bcbd5: pop    rbp
    0x27bcbd6: ret
    */
    throw "TODO: reconstruct 0x27bcb90";
}
// XP2 pending 0x27bcbe0
void GameCore::Cache::Map::EventStream::Manager::OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcbe0: push   rbp
    0x27bcbe1: push   rbx
    0x27bcbe2: push   rax
    0x27bcbe3: mov    rbx,rsi
    0x27bcbe6: mov    ebp,edi
    0x27bcbe8: add    rbx,0x48
    0x27bcbec: mov    esi,0x2
    0x27bcbf1: mov    rdx,rbx
    0x27bcbf4: call   1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    0x27bcbf9: xor    edx,edx
    0x27bcbfb: mov    edi,ebp
    0x27bcbfd: mov    rsi,rbx
    0x27bcc00: call   1f8b9d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&, bool)@plt>
    0x27bcc05: mov    edi,ebp
    0x27bcc07: mov    rsi,rbx
    0x27bcc0a: add    rsp,0x8
    0x27bcc0e: pop    rbx
    0x27bcc0f: pop    rbp
    0x27bcc10: jmp    1e9a3e0 <GameCore::Cache::Map::EventStream::Manager::PublishAdjacentMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcbe0";
}
// XP2 pending 0x27bcc20
void GameCore::Cache::Map::EventStream::Manager::OnImprovementRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcc20: push   rbp
    0x27bcc21: push   rbx
    0x27bcc22: push   rax
    0x27bcc23: mov    rbx,rsi
    0x27bcc26: mov    ebp,edi
    0x27bcc28: add    rbx,0x48
    0x27bcc2c: mov    esi,0x2
    0x27bcc31: mov    rdx,rbx
    0x27bcc34: call   1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    0x27bcc39: xor    edx,edx
    0x27bcc3b: mov    edi,ebp
    0x27bcc3d: mov    rsi,rbx
    0x27bcc40: call   1f8b9d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&, bool)@plt>
    0x27bcc45: mov    edi,ebp
    0x27bcc47: mov    rsi,rbx
    0x27bcc4a: add    rsp,0x8
    0x27bcc4e: pop    rbx
    0x27bcc4f: pop    rbp
    0x27bcc50: jmp    1e9a3e0 <GameCore::Cache::Map::EventStream::Manager::PublishAdjacentMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcc20";
}
// XP2 pending 0x27bcc60
void GameCore::Cache::Map::EventStream::Manager::OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcc60: push   rbp
    0x27bcc61: push   rbx
    0x27bcc62: push   rax
    0x27bcc63: mov    rbx,rsi
    0x27bcc66: mov    ebp,edi
    0x27bcc68: add    rbx,0x48
    0x27bcc6c: mov    esi,0x2
    0x27bcc71: mov    rdx,rbx
    0x27bcc74: call   1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    0x27bcc79: xor    edx,edx
    0x27bcc7b: mov    edi,ebp
    0x27bcc7d: mov    rsi,rbx
    0x27bcc80: call   1f8b9d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&, bool)@plt>
    0x27bcc85: mov    edi,ebp
    0x27bcc87: mov    rsi,rbx
    0x27bcc8a: add    rsp,0x8
    0x27bcc8e: pop    rbx
    0x27bcc8f: pop    rbp
    0x27bcc90: jmp    1e9a3e0 <GameCore::Cache::Map::EventStream::Manager::PublishAdjacentMapPlotImprovementYieldCacheUpdate(unsigned int, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcc60";
}
// XP2 pending 0x27bcca0
void GameCore::Cache::Map::EventStream::Manager::OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcca0: push   rbp
    0x27bcca1: push   r14
    0x27bcca3: push   rbx
    0x27bcca4: mov    rbx,rsi
    0x27bcca7: mov    r14d,edi
    0x27bccaa: test   rdx,rdx
    0x27bccad: je     27bcce2
    0x27bccaf: mov    rdi,rdx
    0x27bccb2: call   1edc220 <GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(Data::TypedVariantMap const*)@plt>
    0x27bccb7: mov    ebp,eax
    0x27bccb9: call   1ed6520 <GameCore::Cache::Context::GetLocalObserver()@plt>
    0x27bccbe: cmp    ebp,eax
    0x27bccc0: jne    27bcce2
    0x27bccc2: add    rbx,0x48
    0x27bccc6: mov    esi,0x3
    0x27bcccb: mov    r8d,0xf7a356cf
    0x27bccd1: mov    edi,r14d
    0x27bccd4: mov    rdx,rbx
    0x27bccd7: mov    ecx,ebp
    0x27bccd9: pop    rbx
    0x27bccda: pop    r14
    0x27bccdc: pop    rbp
    0x27bccdd: jmp    1ee6700 <GameCore::Cache::Map::EventStream::Manager::PublishVisibilityCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::VisibilityLayerTypes)@plt>
    0x27bcce2: pop    rbx
    0x27bcce3: pop    r14
    0x27bcce5: pop    rbp
    0x27bcce6: ret
    */
    throw "TODO: reconstruct 0x27bcca0";
}
// XP2 pending 0x27bccf0
void GameCore::Cache::Map::EventStream::Manager::OnPlotVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bccf0: push   rbp
    0x27bccf1: push   r14
    0x27bccf3: push   rbx
    0x27bccf4: mov    rbx,rsi
    0x27bccf7: mov    r14d,edi
    0x27bccfa: test   rdx,rdx
    0x27bccfd: je     27bcd32
    0x27bccff: mov    rdi,rdx
    0x27bcd02: call   1edc220 <GameCore::Cache::Map::EventStream::GetPlayerOrLocalObserver(Data::TypedVariantMap const*)@plt>
    0x27bcd07: mov    ebp,eax
    0x27bcd09: call   1ed6520 <GameCore::Cache::Context::GetLocalObserver()@plt>
    0x27bcd0e: cmp    ebp,eax
    0x27bcd10: jne    27bcd32
    0x27bcd12: add    rbx,0x48
    0x27bcd16: mov    esi,0x3
    0x27bcd1b: mov    r8d,0x11351026
    0x27bcd21: mov    edi,r14d
    0x27bcd24: mov    rdx,rbx
    0x27bcd27: mov    ecx,ebp
    0x27bcd29: pop    rbx
    0x27bcd2a: pop    r14
    0x27bcd2c: pop    rbp
    0x27bcd2d: jmp    1ee6700 <GameCore::Cache::Map::EventStream::Manager::PublishVisibilityCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::VisibilityLayerTypes)@plt>
    0x27bcd32: pop    rbx
    0x27bcd33: pop    r14
    0x27bcd35: pop    rbp
    0x27bcd36: ret
    */
    throw "TODO: reconstruct 0x27bccf0";
}
// XP2 pending 0x27bcd50
void GameCore::Cache::Map::EventStream::Manager::OnPlotTerrainChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcd50: lea    rdx,[rsi+0x48]
    0x27bcd54: mov    esi,0x4
    0x27bcd59: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcd50";
}
// XP2 pending 0x27bcd60
void GameCore::Cache::Map::EventStream::Manager::OnPlotMarkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcd60: lea    rdx,[rsi+0x48]
    0x27bcd64: mov    esi,0x5
    0x27bcd69: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcd60";
}
// XP2 pending 0x27bcd70
void GameCore::Cache::Map::EventStream::Manager::OnPlotOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcd70: lea    rdx,[rsi+0x48]
    0x27bcd74: mov    esi,0x6
    0x27bcd79: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcd70";
}
// XP2 pending 0x27bcd80
void GameCore::Cache::Map::EventStream::Manager::OnPlotWorkersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcd80: lea    rdx,[rsi+0x48]
    0x27bcd84: mov    esi,0x7
    0x27bcd89: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcd80";
}
// XP2 pending 0x27bcd40
void GameCore::Cache::Map::EventStream::Manager::OnPlotStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcd40: lea    rdx,[rsi+0x48]
    0x27bcd44: xor    esi,esi
    0x27bcd46: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcd40";
}
// XP2 pending 0x27bcd90
void GameCore::Cache::Map::EventStream::Manager::OnPlotRiversChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcd90: lea    rdx,[rsi+0x48]
    0x27bcd94: mov    esi,0x8
    0x27bcd99: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcd90";
}
// XP2 pending 0x27bcda0
void GameCore::Cache::Map::EventStream::Manager::OnPlotCliffsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcda0: lea    rdx,[rsi+0x48]
    0x27bcda4: mov    esi,0x9
    0x27bcda9: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcda0";
}
// XP2 pending 0x27bcdb0
void GameCore::Cache::Map::EventStream::Manager::OnPlotFeatureChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcdb0: lea    rdx,[rsi+0x48]
    0x27bcdb4: mov    esi,0xa
    0x27bcdb9: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcdb0";
}
// XP2 pending 0x27bcdc0
void GameCore::Cache::Map::EventStream::Manager::OnPlotPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcdc0: mov    edx,DWORD PTR [rsi+0x50]
    0x27bcdc3: add    rsi,0x48
    0x27bcdc7: jmp    1fb4a30 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheDynamicPropertyUpdate(unsigned int, GameCore::PlotCoord const&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27bcdc0";
}
// XP2 pending 0x27bcdd0
void GameCore::Cache::Map::EventStream::Manager::OnPlotPassabilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcdd0: lea    rdx,[rsi+0x48]
    0x27bcdd4: mov    esi,0xb
    0x27bcdd9: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcdd0";
}
// XP2 pending 0x27bcde0
void GameCore::Cache::Map::EventStream::Manager::OnPlotAppealChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcde0: push   rbp
    0x27bcde1: push   r15
    0x27bcde3: push   r14
    0x27bcde5: push   rbx
    0x27bcde6: sub    rsp,0x28
    0x27bcdea: mov    r14d,edi
    0x27bcded: add    rsi,0x48
    0x27bcdf1: lea    rbx,[rsp+0x20]
    0x27bcdf6: mov    rdi,rbx
    0x27bcdf9: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x27bcdfe: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x27bce03: mov    rcx,QWORD PTR [rax]
    0x27bce06: mov    rdi,rax
    0x27bce09: mov    rsi,rbx
    0x27bce0c: call   QWORD PTR [rcx+0x78]
    0x27bce0f: mov    rbx,rax
    0x27bce12: test   rbx,rbx
    0x27bce15: je     27bce95
    0x27bce17: lea    r15,[rsp+0x8]
    0x27bce1c: mov    rdi,r15
    0x27bce1f: call   1e48900 <GameCore::Cache::Map::EventStream::PlotAppealEntry::PlotAppealEntry()@plt>
    0x27bce24: mov    DWORD PTR [rsp+0x8],0xe
    0x27bce2c: mov    rdi,rbx
    0x27bce2f: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x27bce34: mov    DWORD PTR [rsp+0xc],eax
    0x27bce38: lea    rbp,[rsp+0x10]
    0x27bce3d: mov    rdi,rbx
    0x27bce40: call   1f73430 <GameCore::Map::Plot::Instance::GetCachedAppeal() const@plt>
    0x27bce45: mov    rdi,rbp
    0x27bce48: mov    esi,eax
    0x27bce4a: call   1e67970 <GameCore::Cache::Map::EventStream::PlotAppealEntryValue::Set(int)@plt>
    0x27bce4f: mov    edi,0xbad9f9d9
    0x27bce54: mov    rsi,r15
    0x27bce57: call   1eac7d0 <GameCore::Cache::Map::EventStream::Manager::Add(GameCore::Cache::Map::EventStream::Type, GameCore::Cache::Map::EventStream::PlotAppealEntry&&)@plt>
    0x27bce5c: mov    ebx,eax
    0x27bce5e: cmp    ebx,0xffffffff
    0x27bce61: je     27bce95
    0x27bce63: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27bce68: mov    rbp,rax
    0x27bce6b: mov    rax,QWORD PTR [rbp+0x0]
    0x27bce6f: mov    r15,QWORD PTR [rax+0xb8]
    0x27bce76: lea    rdi,[rsp+0x18]
    0x27bce7b: mov    esi,0xbad9f9d9
    0x27bce80: mov    edx,ebx
    0x27bce82: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27bce87: mov    rdx,QWORD PTR [rsp+0x18]
    0x27bce8c: mov    rdi,rbp
    0x27bce8f: mov    esi,r14d
    0x27bce92: call   r15
    0x27bce95: add    rsp,0x28
    0x27bce99: pop    rbx
    0x27bce9a: pop    r14
    0x27bce9c: pop    r15
    0x27bce9e: pop    rbp
    0x27bce9f: ret
    */
    throw "TODO: reconstruct 0x27bcde0";
}
// XP2 pending 0x27bcea0
void GameCore::Cache::Map::EventStream::Manager::OnRouteAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcea0: lea    rdx,[rsi+0x48]
    0x27bcea4: mov    esi,0xf
    0x27bcea9: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcea0";
}
// XP2 pending 0x27bceb0
void GameCore::Cache::Map::EventStream::Manager::OnRouteRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bceb0: lea    rdx,[rsi+0x48]
    0x27bceb4: mov    esi,0xf
    0x27bceb9: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bceb0";
}
// XP2 pending 0x27bcec0
void GameCore::Cache::Map::EventStream::Manager::OnRouteChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27bcec0: mov    rax,rsi
    0x27bcec3: cmp    DWORD PTR [rax+0x4],0xa5eea1c0
    0x27bceca: jne    27bcecd
    0x27bcecc: ret
    0x27bcecd: add    rax,0x48
    0x27bced1: mov    esi,0xf
    0x27bced6: mov    rdx,rax
    0x27bced9: jmp    1e333d0 <GameCore::Cache::Map::EventStream::Manager::PublishMapPlotCacheUpdate(unsigned int, GameCore::Cache::Map::EventStream::Command, GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x27bcec0";
}
// XP2 pending 0x27bcb30
void GameCore::Cache::Map::EventStream::Manager::OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x27bcb30: mov    eax,DWORD PTR [rdi+0x8]
    0x27bcb33: mov    esi,DWORD PTR [rdi+0xc]
    0x27bcb36: mov    edi,eax
    0x27bcb38: jmp    1e4fbc0 <GameCore::Cache::Map::EventStream::Manager::Process(GameCore::Cache::Map::EventStream::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x27bcb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotAppealEntry
// XP2 pending 0x27bde60
GameCore::Cache::Map::EventStream::PlotAppealEntry::PlotAppealEntry() {
    /* XP2 assembly
    0x27bde60: add    rdi,0x8
    0x27bde64: jmp    1e17870 <GameCore::Cache::Map::EventStream::PlotAppealEntryValue::PlotAppealEntryValue()@plt>
    */
    throw "TODO: reconstruct 0x27bde60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotAppealEntryValue
// XP2 pending 0x27be1d0
GameCore::Cache::Map::EventStream::PlotAppealEntryValue::PlotAppealEntryValue() {
    /* XP2 assembly
    0x27be1d0: mov    DWORD PTR [rdi],0x0
    0x27be1d6: ret
    */
    throw "TODO: reconstruct 0x27be1d0";
}
// XP2 pending 0x27bde70
void GameCore::Cache::Map::EventStream::PlotAppealEntryValue::Set(int iAppeal) {
    /* XP2 assembly
    0x27bde70: mov    DWORD PTR [rdi],esi
    0x27bde72: ret
    */
    throw "TODO: reconstruct 0x27bde70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotPropertiesEntry
// XP2 pending 0x27bbd40
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry() {
    /* XP2 assembly
    0x27bbd40: mov    QWORD PTR [rdi+0x10],0x0
    0x27bbd48: ret
    */
    throw "TODO: reconstruct 0x27bbd40";
}
// XP2 pending 0x27bbd50
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & rhs) {
    /* XP2 assembly
    0x27bbd50: mov    eax,DWORD PTR [rsi]
    0x27bbd52: mov    DWORD PTR [rdi],eax
    0x27bbd54: mov    eax,DWORD PTR [rsi+0x4]
    0x27bbd57: mov    DWORD PTR [rdi+0x4],eax
    0x27bbd5a: mov    eax,DWORD PTR [rsi+0x8]
    0x27bbd5d: mov    DWORD PTR [rdi+0x8],eax
    0x27bbd60: mov    QWORD PTR [rdi+0x10],0x0
    0x27bbd68: ret
    */
    throw "TODO: reconstruct 0x27bbd50";
}
// XP2 pending 0x27bbd70
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::PlotPropertiesEntry(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && rhs) {
    /* XP2 assembly
    0x27bbd70: mov    eax,DWORD PTR [rsi]
    0x27bbd72: mov    DWORD PTR [rdi],eax
    0x27bbd74: mov    eax,DWORD PTR [rsi+0x4]
    0x27bbd77: mov    DWORD PTR [rdi+0x4],eax
    0x27bbd7a: mov    eax,DWORD PTR [rsi+0x8]
    0x27bbd7d: mov    DWORD PTR [rdi+0x8],eax
    0x27bbd80: mov    rax,QWORD PTR [rsi+0x10]
    0x27bbd84: mov    QWORD PTR [rdi+0x10],rax
    0x27bbd88: mov    QWORD PTR [rsi+0x10],0x0
    0x27bbd90: ret
    */
    throw "TODO: reconstruct 0x27bbd70";
}
// XP2 pending 0x27bbda0
GameCore::Cache::Map::EventStream::PlotPropertiesEntry::~PlotPropertiesEntry() {
    /* XP2 assembly
    0x27bbda0: jmp    1e29570 <GameCore::Cache::Map::EventStream::PlotPropertiesEntry::Clear()@plt>
    */
    throw "TODO: reconstruct 0x27bbda0";
}
// XP2 pending 0x27bbdb0
void GameCore::Cache::Map::EventStream::PlotPropertiesEntry::Clear() {
    /* XP2 assembly
    0x27bbdb0: push   rbx
    0x27bbdb1: mov    rbx,rdi
    0x27bbdb4: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bbdb8: test   rdi,rdi
    0x27bbdbb: je     27bbdc3
    0x27bbdbd: mov    rax,QWORD PTR [rdi]
    0x27bbdc0: call   QWORD PTR [rax+0x8]
    0x27bbdc3: mov    QWORD PTR [rbx+0x10],0x0
    0x27bbdcb: pop    rbx
    0x27bbdcc: ret
    */
    throw "TODO: reconstruct 0x27bbdb0";
}
#endif // XP2 scaffold
