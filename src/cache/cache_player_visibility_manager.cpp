
#if 0 // XP2 scaffold
// GameCore::Cache::Map::Player::Visibility::Manager
// XP2 pending 0x27c40f0
GameCore::Cache::Map::Player::Visibility::Manager::~Manager() {
    /* XP2 assembly
    0x27c40f0: push   r14
    0x27c40f2: push   rbx
    0x27c40f3: push   rax
    0x27c40f4: mov    rbx,rdi
    0x27c40f7: mov    r14,QWORD PTR [rbx+0x28]
    0x27c40fb: mov    QWORD PTR [rbx+0x28],0x0
    0x27c4103: test   r14,r14
    0x27c4106: je     27c4118
    0x27c4108: mov    rdi,r14
    0x27c410b: call   1e728d0 <GameCore::Cache::Map::Player::Visibility::Instance::~Instance()@plt>
    0x27c4110: mov    rdi,r14
    0x27c4113: call   1e79f60 <operator delete(void*)@plt>
    0x27c4118: mov    r14,QWORD PTR [rbx+0x20]
    0x27c411c: mov    QWORD PTR [rbx+0x20],0x0
    0x27c4124: test   r14,r14
    0x27c4127: je     27c4139
    0x27c4129: mov    rdi,r14
    0x27c412c: call   1e728d0 <GameCore::Cache::Map::Player::Visibility::Instance::~Instance()@plt>
    0x27c4131: mov    rdi,r14
    0x27c4134: call   1e79f60 <operator delete(void*)@plt>
    0x27c4139: add    rbx,0x8
    0x27c413d: mov    rdi,rbx
    0x27c4140: add    rsp,0x8
    0x27c4144: pop    rbx
    0x27c4145: pop    r14
    0x27c4147: jmp    1f6c5c0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> > > >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x27c40f0";
}
// XP2 pending 0x27f5660
GameCore::Cache::Map::Player::Visibility::Manager::Manager() {
    /* XP2 assembly
    0x27f5660: mov    BYTE PTR [rdi],0x0
    0x27f5663: xorps  xmm0,xmm0
    0x27f5666: movups XMMWORD PTR [rdi+0x18],xmm0
    0x27f566a: movups XMMWORD PTR [rdi+0x8],xmm0
    0x27f566e: mov    QWORD PTR [rdi+0x28],0x0
    0x27f5676: mov    QWORD PTR [rip+0x140e033],rdi        # 3c036b0 <GameCore::Cache::Map::Player::Visibility::ms_pkInstance>
    0x27f567d: ret
    */
    throw "TODO: reconstruct 0x27f5660";
}
// XP2 pending 0x27f5680
void GameCore::Cache::Map::Player::Visibility::Manager::Initialize(uint uiPlotCount, uint uiGridWidth) {
    /* XP2 assembly
    0x27f5680: mov    ecx,edx
    0x27f5682: mov    DWORD PTR [rdi+0x30],ecx
    0x27f5685: test   ecx,ecx
    0x27f5687: je     27f5691
    0x27f5689: xor    edx,edx
    0x27f568b: mov    eax,esi
    0x27f568d: div    ecx
    0x27f568f: jmp    27f5693
    0x27f5691: xor    eax,eax
    0x27f5693: mov    DWORD PTR [rdi+0x34],eax
    0x27f5696: mov    DWORD PTR [rdi+0x38],esi
    0x27f5699: ret
    */
    throw "TODO: reconstruct 0x27f5680";
}
// XP2 pending 0x27f56a0
void GameCore::Cache::Map::Player::Visibility::Manager::Destroy() {
    /* XP2 assembly
    0x27f56a0: push   r15
    0x27f56a2: push   r14
    0x27f56a4: push   r12
    0x27f56a6: push   rbx
    0x27f56a7: push   rax
    0x27f56a8: mov    r14,rdi
    0x27f56ab: mov    r15,QWORD PTR [r14+0x8]
    0x27f56af: mov    rbx,QWORD PTR [r14+0x10]
    0x27f56b3: cmp    rbx,r15
    0x27f56b6: je     27f56ea
    0x27f56b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f56c0: mov    r12,QWORD PTR [rbx-0x8]
    0x27f56c4: mov    QWORD PTR [rbx-0x8],0x0
    0x27f56cc: lea    rbx,[rbx-0x8]
    0x27f56d0: test   r12,r12
    0x27f56d3: je     27f56e5
    0x27f56d5: mov    rdi,r12
    0x27f56d8: call   1e728d0 <GameCore::Cache::Map::Player::Visibility::Instance::~Instance()@plt>
    0x27f56dd: mov    rdi,r12
    0x27f56e0: call   1e79f60 <operator delete(void*)@plt>
    0x27f56e5: cmp    r15,rbx
    0x27f56e8: jne    27f56c0
    0x27f56ea: mov    QWORD PTR [r14+0x10],r15
    0x27f56ee: mov    BYTE PTR [r14],0x0
    0x27f56f2: add    rsp,0x8
    0x27f56f6: pop    rbx
    0x27f56f7: pop    r12
    0x27f56f9: pop    r14
    0x27f56fb: pop    r15
    0x27f56fd: ret
    */
    throw "TODO: reconstruct 0x27f56a0";
}
// XP2 pending 0x27f5710
void GameCore::Cache::Map::Player::Visibility::Manager::Initialize(const GameCore::Map::Player::Visibility::Manager & kManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f5710: push   rbp
    0x27f5711: push   r15
    0x27f5713: push   r14
    0x27f5715: push   r13
    0x27f5717: push   r12
    0x27f5719: push   rbx
    0x27f571a: push   rax
    0x27f571b: mov    ebx,edx
    0x27f571d: mov    r14,rsi
    0x27f5720: mov    r15,rdi
    0x27f5723: mov    BYTE PTR [r15],0x1
    0x27f5727: mov    rdi,r14
    0x27f572a: call   1e88620 <GameCore::Map::Player::Visibility::Manager::GetPlayerCount() const@plt>
    0x27f572f: mov    DWORD PTR [r15+0x4],eax
    0x27f5733: test   ebx,ebx
    0x27f5735: je     27f58fa
    0x27f573b: mov    DWORD PTR [rsp+0x4],ebx
    0x27f573f: mov    rdi,r14
    0x27f5742: call   1f00930 <GameCore::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    0x27f5747: mov    r13d,eax
    0x27f574a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f574f: mov    r12d,eax
    0x27f5752: lea    rdx,[rip+0x7200d9]        # 2f15832 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x92>
    0x27f5759: mov    edi,0x108
    0x27f575e: mov    ecx,0x3e
    0x27f5763: mov    r8d,0x33
    0x27f5769: xor    r9d,r9d
    0x27f576c: mov    esi,r12d
    0x27f576f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27f5774: mov    rbp,rax
    0x27f5777: mov    rdi,rbp
    0x27f577a: call   1f30100 <GameCore::Cache::Map::Player::Visibility::Instance::Instance()@plt>
    0x27f577f: mov    rbx,QWORD PTR [r15+0x20]
    0x27f5783: mov    QWORD PTR [r15+0x20],rbp
    0x27f5787: test   rbx,rbx
    0x27f578a: je     27f579c
    0x27f578c: mov    rdi,rbx
    0x27f578f: call   1e728d0 <GameCore::Cache::Map::Player::Visibility::Instance::~Instance()@plt>
    0x27f5794: mov    rdi,rbx
    0x27f5797: call   1e79f60 <operator delete(void*)@plt>
    0x27f579c: mov    rdi,QWORD PTR [r15+0x20]
    0x27f57a0: mov    esi,DWORD PTR [r15+0x38]
    0x27f57a4: mov    edx,DWORD PTR [r15+0x30]
    0x27f57a8: call   1f8e260 <GameCore::Cache::Map::Player::Visibility::Instance::Initialize(unsigned int, unsigned int)@plt>
    0x27f57ad: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f57b2: mov    r12d,eax
    0x27f57b5: lea    rdx,[rip+0x720076]        # 2f15832 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x92>
    0x27f57bc: mov    edi,0x108
    0x27f57c1: mov    ecx,0x41
    0x27f57c6: mov    r8d,0x33
    0x27f57cc: xor    r9d,r9d
    0x27f57cf: mov    esi,r12d
    0x27f57d2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27f57d7: mov    rbp,rax
    0x27f57da: mov    rdi,rbp
    0x27f57dd: call   1f30100 <GameCore::Cache::Map::Player::Visibility::Instance::Instance()@plt>
    0x27f57e2: mov    rbx,QWORD PTR [r15+0x28]
    0x27f57e6: mov    QWORD PTR [r15+0x28],rbp
    0x27f57ea: test   rbx,rbx
    0x27f57ed: je     27f57ff
    0x27f57ef: mov    rdi,rbx
    0x27f57f2: call   1e728d0 <GameCore::Cache::Map::Player::Visibility::Instance::~Instance()@plt>
    0x27f57f7: mov    rdi,rbx
    0x27f57fa: call   1e79f60 <operator delete(void*)@plt>
    0x27f57ff: mov    rdi,QWORD PTR [r15+0x28]
    0x27f5803: mov    esi,DWORD PTR [r15+0x38]
    0x27f5807: mov    edx,DWORD PTR [r15+0x30]
    0x27f580b: call   1f8e260 <GameCore::Cache::Map::Player::Visibility::Instance::Initialize(unsigned int, unsigned int)@plt>
    0x27f5810: mov    rbp,QWORD PTR [r15+0x28]
    0x27f5814: test   r13d,r13d
    0x27f5817: je     27f5840
    0x27f5819: xor    ebx,ebx
    0x27f581b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f5820: mov    rdi,r14
    0x27f5823: mov    esi,ebx
    0x27f5825: call   1ec95f0 <GameCore::Map::Player::Visibility::Manager::GetLayerIndexID(unsigned int) const@plt>
    0x27f582a: mov    rdi,rbp
    0x27f582d: mov    esi,eax
    0x27f582f: call   1e87420 <GameCore::Cache::Map::Player::Visibility::Instance::AddLayer(unsigned int)@plt>
    0x27f5834: add    ebx,0x1
    0x27f5837: mov    rbp,QWORD PTR [r15+0x28]
    0x27f583b: cmp    r13d,ebx
    0x27f583e: jne    27f5820
    0x27f5840: mov    rdi,r14
    0x27f5843: call   1f965d0 <GameCore::Map::Player::Visibility::Manager::GetAllVisibilityInstance() const@plt>
    0x27f5848: movzx  edx,BYTE PTR [rsp+0x4]
    0x27f584d: mov    rdi,rbp
    0x27f5850: mov    rsi,rax
    0x27f5853: call   1f634d0 <GameCore::Cache::Map::Player::Visibility::Instance::Initialize(GameCore::Map::Player::Visibility::Instance const*, bool)@plt>
    0x27f5858: mov    rdi,QWORD PTR [r15+0x28]
    0x27f585c: mov    esi,0xf7a356cf
    0x27f5861: call   1e51760 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(unsigned int)@plt>
    0x27f5866: mov    rdi,rax
    0x27f5869: call   1e6ed70 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetIndex() const@plt>
    0x27f586e: mov    DWORD PTR [r15+0x3c],eax
    0x27f5872: mov    rdi,QWORD PTR [r15+0x28]
    0x27f5876: mov    esi,0xd180288f
    0x27f587b: call   1e51760 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(unsigned int)@plt>
    0x27f5880: mov    rdi,rax
    0x27f5883: call   1e6ed70 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetIndex() const@plt>
    0x27f5888: mov    DWORD PTR [r15+0x40],eax
    0x27f588c: mov    rdi,QWORD PTR [r15+0x28]
    0x27f5890: mov    esi,0xa8a6f95c
    0x27f5895: call   1e51760 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(unsigned int)@plt>
    0x27f589a: mov    rdi,rax
    0x27f589d: call   1e6ed70 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetIndex() const@plt>
    0x27f58a2: mov    DWORD PTR [r15+0x44],eax
    0x27f58a6: mov    rdi,QWORD PTR [r15+0x28]
    0x27f58aa: mov    esi,DWORD PTR [r15+0x4c]
    0x27f58ae: call   1e51760 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayer(unsigned int)@plt>
    0x27f58b3: mov    rdi,rax
    0x27f58b6: call   1e6ed70 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetIndex() const@plt>
    0x27f58bb: mov    DWORD PTR [r15+0x48],eax
    0x27f58bf: cmp    DWORD PTR [r15+0x4],0x0
    0x27f58c4: je     27f58fa
    0x27f58c6: xor    ebp,ebp
    0x27f58c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f58d0: mov    rdi,r14
    0x27f58d3: mov    esi,ebp
    0x27f58d5: call   1f06170 <GameCore::Map::Player::Visibility::Manager::GetVisibilityByIndex(unsigned int) const@plt>
    0x27f58da: mov    rdi,rax
    0x27f58dd: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x27f58e2: mov    edx,0x1
    0x27f58e7: mov    rdi,r15
    0x27f58ea: mov    esi,eax
    0x27f58ec: call   1f41290 <GameCore::Cache::Map::Player::Visibility::Manager::InitializePlayer(GameCore::PlayerTypes, bool)@plt>
    0x27f58f1: add    ebp,0x1
    0x27f58f4: cmp    ebp,DWORD PTR [r15+0x4]
    0x27f58f8: jb     27f58d0
    0x27f58fa: add    rsp,0x8
    0x27f58fe: pop    rbx
    0x27f58ff: pop    r12
    0x27f5901: pop    r13
    0x27f5903: pop    r14
    0x27f5905: pop    r15
    0x27f5907: pop    rbp
    0x27f5908: ret
    0x27f5909: mov    rbx,rax
    0x27f590c: lea    rdx,[rip+0x71ff1f]        # 2f15832 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x92>
    0x27f5913: mov    ecx,0x41
    0x27f5918: jmp    27f5929
    0x27f591a: mov    rbx,rax
    0x27f591d: lea    rdx,[rip+0x71ff0e]        # 2f15832 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x92>
    0x27f5924: mov    ecx,0x3e
    0x27f5929: mov    r8d,0x33
    0x27f592f: xor    r9d,r9d
    0x27f5932: mov    rdi,rbp
    0x27f5935: mov    esi,r12d
    0x27f5938: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x27f593d: mov    rdi,rbx
    0x27f5940: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f5710";
}
// XP2 pending 0x27f5b00
void GameCore::Cache::Map::Player::Visibility::Manager::Uninitialize() {
    /* XP2 assembly
    0x27f5b00: jmp    1f1af70 <GameCore::Cache::Map::Player::Visibility::Manager::Destroy()@plt>
    */
    throw "TODO: reconstruct 0x27f5b00";
}
// XP2 pending 0x27f5b10
void GameCore::Cache::Map::Player::Visibility::Manager::Update(const GameCore::Map::Player::Visibility::Manager & kManager, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27f5b10: push   rbp
    0x27f5b11: push   r15
    0x27f5b13: push   r14
    0x27f5b15: push   r13
    0x27f5b17: push   r12
    0x27f5b19: push   rbx
    0x27f5b1a: push   rax
    0x27f5b1b: mov    r14d,edx
    0x27f5b1e: mov    r15,rsi
    0x27f5b21: mov    r13,rdi
    0x27f5b24: cmp    DWORD PTR [r13+0x4],0x0
    0x27f5b29: je     27f5b72
    0x27f5b2b: xor    ebx,ebx
    0x27f5b2d: movzx  r12d,r14b
    0x27f5b31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27f5b40: mov    rax,QWORD PTR [r13+0x8]
    0x27f5b44: mov    rbp,QWORD PTR [rax+rbx*8]
    0x27f5b48: test   rbp,rbp
    0x27f5b4b: je     27f5b65
    0x27f5b4d: mov    rdi,r15
    0x27f5b50: mov    esi,ebx
    0x27f5b52: call   1f06170 <GameCore::Map::Player::Visibility::Manager::GetVisibilityByIndex(unsigned int) const@plt>
    0x27f5b57: mov    rdi,rbp
    0x27f5b5a: mov    rsi,rax
    0x27f5b5d: mov    edx,r12d
    0x27f5b60: call   1eee7d0 <GameCore::Cache::Map::Player::Visibility::Instance::Update(GameCore::Map::Player::Visibility::Instance const*, bool)@plt>
    0x27f5b65: add    rbx,0x1
    0x27f5b69: mov    eax,DWORD PTR [r13+0x4]
    0x27f5b6d: cmp    rbx,rax
    0x27f5b70: jb     27f5b40
    0x27f5b72: mov    rbx,QWORD PTR [r13+0x28]
    0x27f5b76: test   rbx,rbx
    0x27f5b79: je     27f5ba0
    0x27f5b7b: mov    rdi,r15
    0x27f5b7e: call   1f965d0 <GameCore::Map::Player::Visibility::Manager::GetAllVisibilityInstance() const@plt>
    0x27f5b83: movzx  edx,r14b
    0x27f5b87: mov    rdi,rbx
    0x27f5b8a: mov    rsi,rax
    0x27f5b8d: add    rsp,0x8
    0x27f5b91: pop    rbx
    0x27f5b92: pop    r12
    0x27f5b94: pop    r13
    0x27f5b96: pop    r14
    0x27f5b98: pop    r15
    0x27f5b9a: pop    rbp
    0x27f5b9b: jmp    1eee7d0 <GameCore::Cache::Map::Player::Visibility::Instance::Update(GameCore::Map::Player::Visibility::Instance const*, bool)@plt>
    0x27f5ba0: add    rsp,0x8
    0x27f5ba4: pop    rbx
    0x27f5ba5: pop    r12
    0x27f5ba7: pop    r13
    0x27f5ba9: pop    r14
    0x27f5bab: pop    r15
    0x27f5bad: pop    rbp
    0x27f5bae: ret
    */
    throw "TODO: reconstruct 0x27f5b10";
}
// XP2 pending 0x27f5950
void GameCore::Cache::Map::Player::Visibility::Manager::InitializePlayer(GameCore::PlayerTypes ePlayer, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f5950: push   rbp
    0x27f5951: push   r15
    0x27f5953: push   r14
    0x27f5955: push   r13
    0x27f5957: push   r12
    0x27f5959: push   rbx
    0x27f595a: push   rax
    0x27f595b: mov    DWORD PTR [rsp+0x4],edx
    0x27f595f: mov    ebx,esi
    0x27f5961: mov    r12,rdi
    0x27f5964: cmp    BYTE PTR [r12],0x0
    0x27f5969: je     27f5a75
    0x27f596f: call   1f83ce0 <GameCore::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27f5974: mov    r14,rax
    0x27f5977: mov    rdi,r14
    0x27f597a: call   1f00930 <GameCore::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    0x27f597f: mov    r13d,eax
    0x27f5982: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x27f5987: movsxd rcx,ebx
    0x27f598a: movsxd r15,DWORD PTR [rax+rcx*4]
    0x27f598e: test   r15,r15
    0x27f5991: js     27f5a75
    0x27f5997: lea    rbx,[r12+0x8]
    0x27f599c: mov    rax,QWORD PTR [r12+0x10]
    0x27f59a1: sub    rax,QWORD PTR [r12+0x8]
    0x27f59a6: sar    rax,0x3
    0x27f59aa: cmp    rax,r15
    0x27f59ad: ja     27f59bb
    0x27f59af: lea    rsi,[r15+0x1]
    0x27f59b3: mov    rdi,rbx
    0x27f59b6: call   1fa0430 <std::__1::vector<std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::Map::Player::Visibility::Instance, std::__1::default_delete<GameCore::Cache::Map::Player::Visibility::Instance> > > >::resize(unsigned long)@plt>
    0x27f59bb: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27f59c0: lea    rdx,[rip+0x71fe6b]        # 2f15832 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x92>
    0x27f59c7: mov    edi,0x108
    0x27f59cc: mov    ecx,0x6b
    0x27f59d1: mov    r8d,0x33
    0x27f59d7: xor    r9d,r9d
    0x27f59da: mov    DWORD PTR [rsp],eax
    0x27f59dd: mov    esi,eax
    0x27f59df: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27f59e4: mov    rbp,rax
    0x27f59e7: mov    rdi,rbp
    0x27f59ea: call   1f30100 <GameCore::Cache::Map::Player::Visibility::Instance::Instance()@plt>
    0x27f59ef: mov    rax,QWORD PTR [rbx]
    0x27f59f2: mov    rbx,QWORD PTR [rax+r15*8]
    0x27f59f6: mov    QWORD PTR [rax+r15*8],rbp
    0x27f59fa: test   rbx,rbx
    0x27f59fd: je     27f5a0f
    0x27f59ff: mov    rdi,rbx
    0x27f5a02: call   1e728d0 <GameCore::Cache::Map::Player::Visibility::Instance::~Instance()@plt>
    0x27f5a07: mov    rdi,rbx
    0x27f5a0a: call   1e79f60 <operator delete(void*)@plt>
    0x27f5a0f: test   rbp,rbp
    0x27f5a12: je     27f5a75
    0x27f5a14: mov    edx,DWORD PTR [r12+0x30]
    0x27f5a19: mov    esi,DWORD PTR [r12+0x38]
    0x27f5a1e: mov    rdi,rbp
    0x27f5a21: call   1f8e260 <GameCore::Cache::Map::Player::Visibility::Instance::Initialize(unsigned int, unsigned int)@plt>
    0x27f5a26: test   r13d,r13d
    0x27f5a29: je     27f5a4c
    0x27f5a2b: xor    ebx,ebx
    0x27f5a2d: nop    DWORD PTR [rax]
    0x27f5a30: mov    rdi,r14
    0x27f5a33: mov    esi,ebx
    0x27f5a35: call   1ec95f0 <GameCore::Map::Player::Visibility::Manager::GetLayerIndexID(unsigned int) const@plt>
    0x27f5a3a: mov    rdi,rbp
    0x27f5a3d: mov    esi,eax
    0x27f5a3f: call   1e87420 <GameCore::Cache::Map::Player::Visibility::Instance::AddLayer(unsigned int)@plt>
    0x27f5a44: add    ebx,0x1
    0x27f5a47: cmp    r13d,ebx
    0x27f5a4a: jne    27f5a30
    0x27f5a4c: mov    rdi,r14
    0x27f5a4f: mov    esi,r15d
    0x27f5a52: call   1f06170 <GameCore::Map::Player::Visibility::Manager::GetVisibilityByIndex(unsigned int) const@plt>
    0x27f5a57: movzx  edx,BYTE PTR [rsp+0x4]
    0x27f5a5c: mov    rdi,rbp
    0x27f5a5f: mov    rsi,rax
    0x27f5a62: add    rsp,0x8
    0x27f5a66: pop    rbx
    0x27f5a67: pop    r12
    0x27f5a69: pop    r13
    0x27f5a6b: pop    r14
    0x27f5a6d: pop    r15
    0x27f5a6f: pop    rbp
    0x27f5a70: jmp    1f634d0 <GameCore::Cache::Map::Player::Visibility::Instance::Initialize(GameCore::Map::Player::Visibility::Instance const*, bool)@plt>
    0x27f5a75: add    rsp,0x8
    0x27f5a79: pop    rbx
    0x27f5a7a: pop    r12
    0x27f5a7c: pop    r13
    0x27f5a7e: pop    r14
    0x27f5a80: pop    r15
    0x27f5a82: pop    rbp
    0x27f5a83: ret
    0x27f5a84: mov    rbx,rax
    0x27f5a87: lea    rdx,[rip+0x71fda4]        # 2f15832 <typeinfo name for GameCore::Cache::PlayerTreasury::EventStream::Manager+0x92>
    0x27f5a8e: mov    ecx,0x6b
    0x27f5a93: mov    r8d,0x33
    0x27f5a99: xor    r9d,r9d
    0x27f5a9c: mov    rdi,rbp
    0x27f5a9f: mov    esi,DWORD PTR [rsp]
    0x27f5aa2: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x27f5aa7: mov    rdi,rbx
    0x27f5aaa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27f5950";
}
// XP2 pending 0x27f5ab0
void GameCore::Cache::Map::Player::Visibility::Manager::UninitializePlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27f5ab0: push   rbp
    0x27f5ab1: push   rbx
    0x27f5ab2: push   rax
    0x27f5ab3: mov    ebp,esi
    0x27f5ab5: mov    rbx,rdi
    0x27f5ab8: cmp    BYTE PTR [rbx],0x0
    0x27f5abb: je     27f5af3
    0x27f5abd: call   1f83ce0 <GameCore::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27f5ac2: mov    rdi,rax
    0x27f5ac5: call   1f00930 <GameCore::Map::Player::Visibility::Manager::GetLayerCount() const@plt>
    0x27f5aca: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x27f5acf: movsxd rcx,ebp
    0x27f5ad2: movsxd rax,DWORD PTR [rax+rcx*4]
    0x27f5ad6: test   rax,rax
    0x27f5ad9: js     27f5af3
    0x27f5adb: mov    rcx,QWORD PTR [rbx+0x8]
    0x27f5adf: mov    rdi,QWORD PTR [rcx+rax*8]
    0x27f5ae3: test   rdi,rdi
    0x27f5ae6: je     27f5af3
    0x27f5ae8: add    rsp,0x8
    0x27f5aec: pop    rbx
    0x27f5aed: pop    rbp
    0x27f5aee: jmp    1edb8e0 <GameCore::Cache::Map::Player::Visibility::Instance::Destroy()@plt>
    0x27f5af3: add    rsp,0x8
    0x27f5af7: pop    rbx
    0x27f5af8: pop    rbp
    0x27f5af9: ret
    */
    throw "TODO: reconstruct 0x27f5ab0";
}
// XP2 pending 0x2722830
const GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2722830: push   rbp
    0x2722831: push   rbx
    0x2722832: push   rax
    0x2722833: mov    ebp,esi
    0x2722835: mov    rbx,rdi
    0x2722838: cmp    ebp,0xffffffff
    0x272283b: je     2722875
    0x272283d: cmp    ebp,0x3e8
    0x2722843: jne    272284b
    0x2722845: add    rbx,0x28
    0x2722849: jmp    2722879
    0x272284b: mov    rdi,rbx
    0x272284e: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x2722853: movsxd rbp,ebp
    0x2722856: cmp    DWORD PTR [rax+rbp*4],0xffffffff
    0x272285a: je     2722875
    0x272285c: mov    rdi,rbx
    0x272285f: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x2722864: movsxd rax,DWORD PTR [rax+rbp*4]
    0x2722868: shl    rax,0x3
    0x272286c: add    rax,QWORD PTR [rbx+0x8]
    0x2722870: mov    rbx,rax
    0x2722873: jmp    2722879
    0x2722875: add    rbx,0x20
    0x2722879: mov    rax,QWORD PTR [rbx]
    0x272287c: add    rsp,0x8
    0x2722880: pop    rbx
    0x2722881: pop    rbp
    0x2722882: ret
    */
    throw "TODO: reconstruct 0x2722830";
}
// XP2 pending 0x2722790
bool GameCore::Cache::Map::Player::Visibility::Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2722790: push   rbx
    0x2722791: mov    ebx,esi
    0x2722793: cmp    ebx,0x3f
    0x2722796: ja     27227a9
    0x2722798: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x272279d: movsxd rcx,ebx
    0x27227a0: cmp    DWORD PTR [rax+rcx*4],0xffffffff
    0x27227a4: setne  al
    0x27227a7: jmp    27227ab
    0x27227a9: xor    eax,eax
    0x27227ab: pop    rbx
    0x27227ac: ret
    */
    throw "TODO: reconstruct 0x2722790";
}
// XP2 pending 0x2c91eb0
bool GameCore::Cache::Map::Player::Visibility::Manager::IsValid(int iX, int iY) const {
    /* XP2 assembly
    0x2c91eb0: cmp    DWORD PTR [rdi+0x30],esi
    0x2c91eb3: jbe    2c91ebc
    0x2c91eb5: cmp    DWORD PTR [rdi+0x34],edx
    0x2c91eb8: seta   al
    0x2c91ebb: ret
    0x2c91ebc: xor    eax,eax
    0x2c91ebe: ret
    */
    throw "TODO: reconstruct 0x2c91eb0";
}
// XP2 pending 0x2c91ee0
bool GameCore::Cache::Map::Player::Visibility::Manager::IsValid(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2c91ee0: mov    eax,DWORD PTR [rsi]
    0x2c91ee2: cmp    eax,DWORD PTR [rdi+0x30]
    0x2c91ee5: jae    2c91ef1
    0x2c91ee7: mov    eax,DWORD PTR [rsi+0x4]
    0x2c91eea: cmp    eax,DWORD PTR [rdi+0x34]
    0x2c91eed: setb   al
    0x2c91ef0: ret
    0x2c91ef1: xor    eax,eax
    0x2c91ef3: ret
    */
    throw "TODO: reconstruct 0x2c91ee0";
}
// XP2 pending 0x2c91f10
bool GameCore::Cache::Map::Player::Visibility::Manager::IsValid(uint uiPlotIndex) const {
    /* XP2 assembly
    0x2c91f10: mov    eax,DWORD PTR [rdi+0x34]
    0x2c91f13: imul   eax,DWORD PTR [rdi+0x30]
    0x2c91f17: cmp    eax,esi
    0x2c91f19: seta   al
    0x2c91f1c: ret
    */
    throw "TODO: reconstruct 0x2c91f10";
}
// XP2 pending 0x27f5bb0
GameCore::ImprovementTypes GameCore::Cache::Map::Player::Visibility::Manager::GetRevealedImprovementType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const {
    /* XP2 assembly
    0x27f5bb0: push   rbp
    0x27f5bb1: push   rbx
    0x27f5bb2: push   rax
    0x27f5bb3: mov    ebp,edx
    0x27f5bb5: mov    rbx,rdi
    0x27f5bb8: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5bbd: mov    esi,DWORD PTR [rbx+0x3c]
    0x27f5bc0: mov    rdi,rax
    0x27f5bc3: call   1f20240 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(unsigned int) const@plt>
    0x27f5bc8: test   rax,rax
    0x27f5bcb: je     27f5bda
    0x27f5bcd: mov    rdi,rax
    0x27f5bd0: mov    esi,ebp
    0x27f5bd2: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f5bd7: cwde
    0x27f5bd8: jmp    27f5bdf
    0x27f5bda: mov    eax,0xffffffff
    0x27f5bdf: add    rsp,0x8
    0x27f5be3: pop    rbx
    0x27f5be4: pop    rbp
    0x27f5be5: ret
    */
    throw "TODO: reconstruct 0x27f5bb0";
}
// XP2 pending 0x27f5bf0
GameCore::ResourceTypes GameCore::Cache::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const {
    /* XP2 assembly
    0x27f5bf0: push   rbp
    0x27f5bf1: push   rbx
    0x27f5bf2: push   rax
    0x27f5bf3: mov    ebp,edx
    0x27f5bf5: mov    rbx,rdi
    0x27f5bf8: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5bfd: mov    esi,DWORD PTR [rbx+0x40]
    0x27f5c00: mov    rdi,rax
    0x27f5c03: call   1f20240 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(unsigned int) const@plt>
    0x27f5c08: test   rax,rax
    0x27f5c0b: je     27f5c1a
    0x27f5c0d: mov    rdi,rax
    0x27f5c10: mov    esi,ebp
    0x27f5c12: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f5c17: cwde
    0x27f5c18: jmp    27f5c1f
    0x27f5c1a: mov    eax,0xffffffff
    0x27f5c1f: add    rsp,0x8
    0x27f5c23: pop    rbx
    0x27f5c24: pop    rbp
    0x27f5c25: ret
    */
    throw "TODO: reconstruct 0x27f5bf0";
}
// XP2 pending 0x27f5c30
GameCore::RouteTypes GameCore::Cache::Map::Player::Visibility::Manager::GetRevealedRouteType(GameCore::PlayerTypes ePlayer, int iPlotIndex) const {
    /* XP2 assembly
    0x27f5c30: push   rbp
    0x27f5c31: push   rbx
    0x27f5c32: push   rax
    0x27f5c33: mov    ebp,edx
    0x27f5c35: mov    rbx,rdi
    0x27f5c38: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5c3d: mov    esi,DWORD PTR [rbx+0x44]
    0x27f5c40: mov    rdi,rax
    0x27f5c43: call   1f20240 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndex(unsigned int) const@plt>
    0x27f5c48: test   rax,rax
    0x27f5c4b: je     27f5c5a
    0x27f5c4d: mov    rdi,rax
    0x27f5c50: mov    esi,ebp
    0x27f5c52: call   1ec0500 <GameCore::Cache::Map::Player::Visibility::Instance::Layer::GetCount(unsigned int) const@plt>
    0x27f5c57: cwde
    0x27f5c58: jmp    27f5c5f
    0x27f5c5a: mov    eax,0xffffffff
    0x27f5c5f: add    rsp,0x8
    0x27f5c63: pop    rbx
    0x27f5c64: pop    rbp
    0x27f5c65: ret
    */
    throw "TODO: reconstruct 0x27f5c30";
}
// XP2 pending 0x27f5c70
bool GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int iPlotIndex) const {
    /* XP2 assembly
    0x27f5c70: push   rbp
    0x27f5c71: push   r15
    0x27f5c73: push   r14
    0x27f5c75: push   r12
    0x27f5c77: push   rbx
    0x27f5c78: mov    r14d,esi
    0x27f5c7b: mov    r15,rdi
    0x27f5c7e: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5c83: mov    rdi,rax
    0x27f5c86: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27f5c8b: mov    rbx,rax
    0x27f5c8e: mov    rdi,rbx
    0x27f5c91: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27f5c96: mov    rbp,rax
    0x27f5c99: mov    rdi,rbx
    0x27f5c9c: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27f5ca1: mov    r12,rax
    0x27f5ca4: cmp    rbp,r12
    0x27f5ca7: je     27f5ceb
    0x27f5ca9: nop    DWORD PTR [rax+0x0]
    0x27f5cb0: mov    rbx,QWORD PTR [rbp+0x0]
    0x27f5cb4: mov    rdi,rbx
    0x27f5cb7: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x27f5cbc: test   al,al
    0x27f5cbe: je     27f5ce2
    0x27f5cc0: mov    rdi,rbx
    0x27f5cc3: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f5cc8: mov    rdi,r15
    0x27f5ccb: mov    esi,eax
    0x27f5ccd: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5cd2: mov    rdi,rax
    0x27f5cd5: mov    esi,r14d
    0x27f5cd8: call   1f2db20 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x27f5cdd: test   ax,ax
    0x27f5ce0: jg     27f5cef
    0x27f5ce2: add    rbp,0x8
    0x27f5ce6: cmp    r12,rbp
    0x27f5ce9: jne    27f5cb0
    0x27f5ceb: xor    eax,eax
    0x27f5ced: jmp    27f5cf1
    0x27f5cef: mov    al,0x1
    0x27f5cf1: pop    rbx
    0x27f5cf2: pop    r12
    0x27f5cf4: pop    r14
    0x27f5cf6: pop    r15
    0x27f5cf8: pop    rbp
    0x27f5cf9: ret
    */
    throw "TODO: reconstruct 0x27f5c70";
}
// XP2 pending 0x2c91f30
bool GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int iX, int iY) const {
    /* XP2 assembly
    0x2c91f30: imul   edx,DWORD PTR [rdi+0x30]
    0x2c91f34: add    esi,edx
    0x2c91f36: jmp    1eeb300 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyHuman(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91f30";
}
// XP2 pending 0x27f5d00
bool GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int iPlotIndex) const {
    /* XP2 assembly
    0x27f5d00: push   rbp
    0x27f5d01: push   r15
    0x27f5d03: push   r14
    0x27f5d05: push   rbx
    0x27f5d06: push   rax
    0x27f5d07: mov    r14d,esi
    0x27f5d0a: mov    r15,rdi
    0x27f5d0d: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5d12: mov    rdi,rax
    0x27f5d15: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27f5d1a: mov    rbx,rax
    0x27f5d1d: mov    rdi,rbx
    0x27f5d20: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27f5d25: mov    rbp,rax
    0x27f5d28: mov    rdi,rbx
    0x27f5d2b: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27f5d30: mov    rbx,rax
    0x27f5d33: cmp    rbp,rbx
    0x27f5d36: je     27f5d6c
    0x27f5d38: nop    DWORD PTR [rax+rax*1+0x0]
    0x27f5d40: mov    rdi,QWORD PTR [rbp+0x0]
    0x27f5d44: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f5d49: mov    rdi,r15
    0x27f5d4c: mov    esi,eax
    0x27f5d4e: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5d53: mov    rdi,rax
    0x27f5d56: mov    esi,r14d
    0x27f5d59: call   1f2db20 <GameCore::Cache::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x27f5d5e: test   ax,ax
    0x27f5d61: jg     27f5d70
    0x27f5d63: add    rbp,0x8
    0x27f5d67: cmp    rbx,rbp
    0x27f5d6a: jne    27f5d40
    0x27f5d6c: xor    eax,eax
    0x27f5d6e: jmp    27f5d72
    0x27f5d70: mov    al,0x1
    0x27f5d72: add    rsp,0x8
    0x27f5d76: pop    rbx
    0x27f5d77: pop    r14
    0x27f5d79: pop    r15
    0x27f5d7b: pop    rbp
    0x27f5d7c: ret
    */
    throw "TODO: reconstruct 0x27f5d00";
}
// XP2 pending 0x2c91f50
bool GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int iX, int iY) const {
    /* XP2 assembly
    0x2c91f50: imul   edx,DWORD PTR [rdi+0x30]
    0x2c91f54: add    esi,edx
    0x2c91f56: jmp    1f03810 <GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToAnyPlayer(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c91f50";
}
// XP2 pending 0x27f5d80
bool GameCore::Cache::Map::Player::Visibility::Manager::IsVisibleToNonOwner(const GameCore::Cache::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x27f5d80: push   rbp
    0x27f5d81: push   r15
    0x27f5d83: push   r14
    0x27f5d85: push   r12
    0x27f5d87: push   rbx
    0x27f5d88: mov    r15,rsi
    0x27f5d8b: mov    r14,rdi
    0x27f5d8e: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5d93: mov    rdi,rax
    0x27f5d96: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27f5d9b: mov    rbp,rax
    0x27f5d9e: mov    rdi,rbp
    0x27f5da1: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27f5da6: mov    rbx,rax
    0x27f5da9: mov    rdi,rbp
    0x27f5dac: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27f5db1: mov    r12,rax
    0x27f5db4: cmp    rbx,r12
    0x27f5db7: je     27f5df0
    0x27f5db9: nop    DWORD PTR [rax+0x0]
    0x27f5dc0: mov    ebp,DWORD PTR [rbx]
    0x27f5dc2: mov    rdi,r15
    0x27f5dc5: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27f5dca: cmp    ebp,eax
    0x27f5dcc: je     27f5de7
    0x27f5dce: mov    rdi,r14
    0x27f5dd1: mov    esi,ebp
    0x27f5dd3: call   1e90b40 <GameCore::Cache::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x27f5dd8: mov    rdi,rax
    0x27f5ddb: mov    rsi,r15
    0x27f5dde: call   1e4a520 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::Cache::Unit::Instance const*) const@plt>
    0x27f5de3: test   al,al
    0x27f5de5: jne    27f5df4
    0x27f5de7: add    rbx,0x4
    0x27f5deb: cmp    r12,rbx
    0x27f5dee: jne    27f5dc0
    0x27f5df0: xor    eax,eax
    0x27f5df2: jmp    27f5df6
    0x27f5df4: mov    al,0x1
    0x27f5df6: pop    rbx
    0x27f5df7: pop    r12
    0x27f5df9: pop    r14
    0x27f5dfb: pop    r15
    0x27f5dfd: pop    rbp
    0x27f5dfe: ret
    */
    throw "TODO: reconstruct 0x27f5d80";
}
// XP2 pending 0x27f5e00
uint GameCore::Cache::Map::Player::Visibility::Manager::GetLayerCount() const {
    /* XP2 assembly
    0x27f5e00: mov    rax,QWORD PTR [rdi+0x10]
    0x27f5e04: cmp    rax,QWORD PTR [rdi+0x8]
    0x27f5e08: jne    27f5e0d
    0x27f5e0a: xor    eax,eax
    0x27f5e0c: ret
    0x27f5e0d: mov    rax,QWORD PTR [rdi+0x8]
    0x27f5e11: mov    rdi,QWORD PTR [rax]
    0x27f5e14: jmp    1e20170 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerCount() const@plt>
    */
    throw "TODO: reconstruct 0x27f5e00";
}
// XP2 pending 0x27f5e20
uint GameCore::Cache::Map::Player::Visibility::Manager::GetLayerIndexID(uint uiIndex) const {
    /* XP2 assembly
    0x27f5e20: mov    rax,QWORD PTR [rdi+0x10]
    0x27f5e24: cmp    rax,QWORD PTR [rdi+0x8]
    0x27f5e28: jne    27f5e2d
    0x27f5e2a: xor    eax,eax
    0x27f5e2c: ret
    0x27f5e2d: mov    rax,QWORD PTR [rdi+0x8]
    0x27f5e31: mov    rdi,QWORD PTR [rax]
    0x27f5e34: jmp    1e188d0 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerIndexID(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27f5e20";
}
// XP2 pending 0x27f5310
uint GameCore::Cache::Map::Player::Visibility::Manager::GetHiddenVisibilityLayerIndex(GameCore::HiddenVisibilityTypes eType) const {
    /* XP2 assembly
    0x27f5310: movsxd rax,esi
    0x27f5313: mov    eax,DWORD PTR [rdi+rax*4+0x48]
    0x27f5317: ret
    */
    throw "TODO: reconstruct 0x27f5310";
}
// XP2 pending 0x27227d0
GameCore::Cache::Map::Player::Visibility::Instance & GameCore::Cache::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27227d0: push   rbp
    0x27227d1: push   rbx
    0x27227d2: push   rax
    0x27227d3: mov    ebp,esi
    0x27227d5: mov    rbx,rdi
    0x27227d8: cmp    ebp,0xffffffff
    0x27227db: je     2722815
    0x27227dd: cmp    ebp,0x3e8
    0x27227e3: jne    27227eb
    0x27227e5: add    rbx,0x28
    0x27227e9: jmp    2722819
    0x27227eb: mov    rdi,rbx
    0x27227ee: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x27227f3: movsxd rbp,ebp
    0x27227f6: cmp    DWORD PTR [rax+rbp*4],0xffffffff
    0x27227fa: je     2722815
    0x27227fc: mov    rdi,rbx
    0x27227ff: call   1ee9d50 <GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const@plt>
    0x2722804: movsxd rax,DWORD PTR [rax+rbp*4]
    0x2722808: shl    rax,0x3
    0x272280c: add    rax,QWORD PTR [rbx+0x8]
    0x2722810: mov    rbx,rax
    0x2722813: jmp    2722819
    0x2722815: add    rbx,0x20
    0x2722819: mov    rax,QWORD PTR [rbx]
    0x272281c: add    rsp,0x8
    0x2722820: pop    rbx
    0x2722821: pop    rbp
    0x2722822: ret
    */
    throw "TODO: reconstruct 0x27227d0";
}
// XP2 pending 0x27f5e40
GameCore::Cache::Map::Player::Visibility::Manager & GameCore::Cache::Map::Player::Visibility::Manager::GetInstance() {
    /* XP2 assembly
    0x27f5e40: mov    rax,QWORD PTR [rip+0x140d869]        # 3c036b0 <GameCore::Cache::Map::Player::Visibility::ms_pkInstance>
    0x27f5e47: ret
    */
    throw "TODO: reconstruct 0x27f5e40";
}
// XP2 pending 0x27f5700
const int * GameCore::Cache::Map::Player::Visibility::Manager::GetPlayerToIndex() const {
    /* XP2 assembly
    0x27f5700: push   rax
    0x27f5701: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27f5706: mov    rdi,rax
    0x27f5709: pop    rax
    0x27f570a: jmp    1f4a4d0 <GameCore::Cache::Player::Manager::GetPlayerToIndex() const@plt>
    */
    throw "TODO: reconstruct 0x27f5700";
}
#endif // XP2 scaffold
