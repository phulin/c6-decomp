
#if 0 // XP2 scaffold
// GameCore::Exports::MapFeatureManager
// XP2 pending 0x2c8afb0
GameCore::Exports::MapFeatureManager::MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager) {
    /* XP2 assembly
    0x2c8afb0: push   r14
    0x2c8afb2: push   rbx
    0x2c8afb3: push   rax
    0x2c8afb4: mov    r14,rsi
    0x2c8afb7: mov    rbx,rdi
    0x2c8afba: call   1e7c6b0 <GameCore::Interfaces::IMapFeatureManager1::IMapFeatureManager1()@plt>
    0x2c8afbf: mov    rax,QWORD PTR [rip+0xe82f82]        # 3b0df48 <vtable for GameCore::Exports::MapFeatureManager+0x1fb28>
    0x2c8afc6: add    rax,0x10
    0x2c8afca: mov    QWORD PTR [rbx],rax
    0x2c8afcd: mov    QWORD PTR [rbx+0x8],r14
    0x2c8afd1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8afd9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8afe0: add    rsp,0x8
    0x2c8afe4: pop    rbx
    0x2c8afe5: pop    r14
    0x2c8afe7: ret
    */
    throw "TODO: reconstruct 0x2c8afb0";
}
// XP2 pending 0x2c8aff0
GameCore::Exports::MapFeatureManager::MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager) {
    /* XP2 assembly
    0x2c8aff0: push   r14
    0x2c8aff2: push   rbx
    0x2c8aff3: push   rax
    0x2c8aff4: mov    r14,rsi
    0x2c8aff7: mov    rbx,rdi
    0x2c8affa: call   1e7c6b0 <GameCore::Interfaces::IMapFeatureManager1::IMapFeatureManager1()@plt>
    0x2c8afff: mov    rax,QWORD PTR [rip+0xe82f42]        # 3b0df48 <vtable for GameCore::Exports::MapFeatureManager+0x1fb28>
    0x2c8b006: add    rax,0x10
    0x2c8b00a: mov    QWORD PTR [rbx],rax
    0x2c8b00d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8b015: mov    QWORD PTR [rbx+0x10],r14
    0x2c8b019: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8b020: add    rsp,0x8
    0x2c8b024: pop    rbx
    0x2c8b025: pop    r14
    0x2c8b027: ret
    */
    throw "TODO: reconstruct 0x2c8aff0";
}
// XP2 pending 0x2c8b030
GameCore::Exports::MapFeatureManager::~MapFeatureManager() {
    /* XP2 assembly
    0x2c8b030: ret
    */
    throw "TODO: reconstruct 0x2c8b030";
}
// XP2 pending 0x2c8b040
void * GameCore::Exports::MapFeatureManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8b040: push   r15
    0x2c8b042: push   r14
    0x2c8b044: push   rbx
    0x2c8b045: mov    r15,rdx
    0x2c8b048: mov    rbx,rsi
    0x2c8b04b: mov    r14,rdi
    0x2c8b04e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8b053: mov    rcx,rdx
    0x2c8b056: mov    rdi,rbx
    0x2c8b059: mov    rsi,r15
    0x2c8b05c: mov    rdx,rax
    0x2c8b05f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8b064: test   al,al
    0x2c8b066: jne    2c8b082
    0x2c8b068: call   1f23b40 <GameCore::Interfaces::IMapFeatureManager1::GetInterfaceId()@plt>
    0x2c8b06d: mov    rcx,rdx
    0x2c8b070: mov    rdi,rbx
    0x2c8b073: mov    rsi,r15
    0x2c8b076: mov    rdx,rax
    0x2c8b079: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8b07e: test   al,al
    0x2c8b080: je     2c8b08c
    0x2c8b082: mov    rdi,r14
    0x2c8b085: call   1e269a0 <GameCore::Exports::MapFeatureManager::IncrementReference()@plt>
    0x2c8b08a: jmp    2c8b08f
    0x2c8b08c: xor    r14d,r14d
    0x2c8b08f: mov    rax,r14
    0x2c8b092: pop    rbx
    0x2c8b093: pop    r14
    0x2c8b095: pop    r15
    0x2c8b097: ret
    */
    throw "TODO: reconstruct 0x2c8b040";
}
// XP2 pending 0x2c8b0b0
bool GameCore::Exports::MapFeatureManager::IsVolcano(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b0b0: mov    rax,rdi
    0x2c8b0b3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b0b7: test   rdi,rdi
    0x2c8b0ba: je     2c8b0c5
    0x2c8b0bc: mov    rax,QWORD PTR [rdi]
    0x2c8b0bf: mov    rax,QWORD PTR [rax+0x58]
    0x2c8b0c3: jmp    rax
    0x2c8b0c5: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b0c9: test   rdi,rdi
    0x2c8b0cc: je     2c8b0d7
    0x2c8b0ce: mov    rax,QWORD PTR [rdi]
    0x2c8b0d1: mov    rax,QWORD PTR [rax+0x68]
    0x2c8b0d5: jmp    rax
    0x2c8b0d7: xor    eax,eax
    0x2c8b0d9: ret
    */
    throw "TODO: reconstruct 0x2c8b0b0";
}
// XP2 pending 0x2c8b0e0
uint GameCore::Exports::MapFeatureManager::GetNumVolcanoes() const {
    /* XP2 assembly
    0x2c8b0e0: mov    rax,rdi
    0x2c8b0e3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b0e7: test   rdi,rdi
    0x2c8b0ea: je     2c8b0f2
    0x2c8b0ec: mov    rax,QWORD PTR [rdi]
    0x2c8b0ef: jmp    QWORD PTR [rax+0x60]
    0x2c8b0f2: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b0f6: test   rdi,rdi
    0x2c8b0f9: je     2c8b101
    0x2c8b0fb: mov    rax,QWORD PTR [rdi]
    0x2c8b0fe: jmp    QWORD PTR [rax+0x70]
    0x2c8b101: xor    eax,eax
    0x2c8b103: ret
    */
    throw "TODO: reconstruct 0x2c8b0e0";
}
// XP2 pending 0x2c8b110
GameCore::NamedVolcanoTypes GameCore::Exports::MapFeatureManager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x2c8b110: mov    rax,rdi
    0x2c8b113: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b117: test   rdi,rdi
    0x2c8b11a: je     2c8b125
    0x2c8b11c: mov    rax,QWORD PTR [rdi]
    0x2c8b11f: mov    rax,QWORD PTR [rax+0x68]
    0x2c8b123: jmp    rax
    0x2c8b125: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b129: test   rdi,rdi
    0x2c8b12c: je     2c8b13a
    0x2c8b12e: mov    rax,QWORD PTR [rdi]
    0x2c8b131: mov    rax,QWORD PTR [rax+0x80]
    0x2c8b138: jmp    rax
    0x2c8b13a: mov    eax,0xffffffff
    0x2c8b13f: ret
    */
    throw "TODO: reconstruct 0x2c8b110";
}
// XP2 pending 0x2c8b140
GameCore::NamedVolcanoTypes GameCore::Exports::MapFeatureManager::GetVolcanoType(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b140: mov    rax,rdi
    0x2c8b143: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b147: test   rdi,rdi
    0x2c8b14a: je     2c8b155
    0x2c8b14c: mov    rax,QWORD PTR [rdi]
    0x2c8b14f: mov    rax,QWORD PTR [rax+0x70]
    0x2c8b153: jmp    rax
    0x2c8b155: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b159: test   rdi,rdi
    0x2c8b15c: je     2c8b16a
    0x2c8b15e: mov    rax,QWORD PTR [rdi]
    0x2c8b161: mov    rax,QWORD PTR [rax+0x88]
    0x2c8b168: jmp    rax
    0x2c8b16a: mov    eax,0xffffffff
    0x2c8b16f: ret
    */
    throw "TODO: reconstruct 0x2c8b140";
}
// XP2 pending 0x2c8b170
GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GameCore::Exports::MapFeatureManager::GetVolcanosEffecting(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b170: push   rbx
    0x2c8b171: mov    rax,rsi
    0x2c8b174: mov    rbx,rdi
    0x2c8b177: mov    rsi,QWORD PTR [rax+0x8]
    0x2c8b17b: test   rsi,rsi
    0x2c8b17e: je     2c8b18b
    0x2c8b180: mov    rax,QWORD PTR [rsi]
    0x2c8b183: mov    rdi,rbx
    0x2c8b186: call   QWORD PTR [rax+0x78]
    0x2c8b189: jmp    2c8b1aa
    0x2c8b18b: mov    rsi,QWORD PTR [rax+0x10]
    0x2c8b18f: test   rsi,rsi
    0x2c8b192: je     2c8b1a2
    0x2c8b194: mov    rax,QWORD PTR [rsi]
    0x2c8b197: mov    rdi,rbx
    0x2c8b19a: call   QWORD PTR [rax+0x90]
    0x2c8b1a0: jmp    2c8b1aa
    0x2c8b1a2: mov    rdi,rbx
    0x2c8b1a5: call   1f26ba0 <eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>::vector()@plt>
    0x2c8b1aa: mov    rax,rbx
    0x2c8b1ad: pop    rbx
    0x2c8b1ae: ret
    */
    throw "TODO: reconstruct 0x2c8b170";
}
// XP2 pending 0x2c8b1b0
Localization::String GameCore::Exports::MapFeatureManager::GetVolcanoName(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b1b0: push   rbx
    0x2c8b1b1: mov    rax,rsi
    0x2c8b1b4: mov    rbx,rdi
    0x2c8b1b7: mov    rsi,QWORD PTR [rax+0x8]
    0x2c8b1bb: test   rsi,rsi
    0x2c8b1be: je     2c8b1ce
    0x2c8b1c0: mov    rax,QWORD PTR [rsi]
    0x2c8b1c3: mov    rdi,rbx
    0x2c8b1c6: call   QWORD PTR [rax+0x80]
    0x2c8b1cc: jmp    2c8b1ed
    0x2c8b1ce: mov    rsi,QWORD PTR [rax+0x10]
    0x2c8b1d2: test   rsi,rsi
    0x2c8b1d5: je     2c8b1e5
    0x2c8b1d7: mov    rax,QWORD PTR [rsi]
    0x2c8b1da: mov    rdi,rbx
    0x2c8b1dd: call   QWORD PTR [rax+0x98]
    0x2c8b1e3: jmp    2c8b1ed
    0x2c8b1e5: mov    rdi,rbx
    0x2c8b1e8: call   1eeb740 <Localization::String::String()@plt>
    0x2c8b1ed: mov    rax,rbx
    0x2c8b1f0: pop    rbx
    0x2c8b1f1: ret
    */
    throw "TODO: reconstruct 0x2c8b1b0";
}
// XP2 pending 0x2c8b200
Localization::String GameCore::Exports::MapFeatureManager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    /* XP2 assembly
    0x2c8b200: push   rbx
    0x2c8b201: mov    rax,rsi
    0x2c8b204: mov    rbx,rdi
    0x2c8b207: mov    rsi,QWORD PTR [rax+0x8]
    0x2c8b20b: test   rsi,rsi
    0x2c8b20e: je     2c8b21e
    0x2c8b210: mov    rax,QWORD PTR [rsi]
    0x2c8b213: mov    rdi,rbx
    0x2c8b216: call   QWORD PTR [rax+0x88]
    0x2c8b21c: jmp    2c8b23d
    0x2c8b21e: mov    rsi,QWORD PTR [rax+0x10]
    0x2c8b222: test   rsi,rsi
    0x2c8b225: je     2c8b235
    0x2c8b227: mov    rax,QWORD PTR [rsi]
    0x2c8b22a: mov    rdi,rbx
    0x2c8b22d: call   QWORD PTR [rax+0xa0]
    0x2c8b233: jmp    2c8b23d
    0x2c8b235: mov    rdi,rbx
    0x2c8b238: call   1eeb740 <Localization::String::String()@plt>
    0x2c8b23d: mov    rax,rbx
    0x2c8b240: pop    rbx
    0x2c8b241: ret
    */
    throw "TODO: reconstruct 0x2c8b200";
}
// XP2 pending 0x2c8b250
GameCore::PlotCoord GameCore::Exports::MapFeatureManager::GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const {
    /* XP2 assembly
    0x2c8b250: push   rbx
    0x2c8b251: mov    rax,rsi
    0x2c8b254: mov    rbx,rdi
    0x2c8b257: mov    rsi,QWORD PTR [rax+0x8]
    0x2c8b25b: test   rsi,rsi
    0x2c8b25e: je     2c8b26e
    0x2c8b260: mov    rax,QWORD PTR [rsi]
    0x2c8b263: mov    rdi,rbx
    0x2c8b266: call   QWORD PTR [rax+0x90]
    0x2c8b26c: jmp    2c8b28d
    0x2c8b26e: mov    rsi,QWORD PTR [rax+0x10]
    0x2c8b272: test   rsi,rsi
    0x2c8b275: je     2c8b285
    0x2c8b277: mov    rax,QWORD PTR [rsi]
    0x2c8b27a: mov    rdi,rbx
    0x2c8b27d: call   QWORD PTR [rax+0xa8]
    0x2c8b283: jmp    2c8b28d
    0x2c8b285: mov    rdi,rbx
    0x2c8b288: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2c8b28d: mov    rax,rbx
    0x2c8b290: pop    rbx
    0x2c8b291: ret
    */
    throw "TODO: reconstruct 0x2c8b250";
}
// XP2 pending 0x2c8b2a0
int GameCore::Exports::MapFeatureManager::GetPercentVolcanoesActive() const {
    /* XP2 assembly
    0x2c8b2a0: mov    rax,rdi
    0x2c8b2a3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b2a7: test   rdi,rdi
    0x2c8b2aa: je     2c8b2b5
    0x2c8b2ac: mov    rax,QWORD PTR [rdi]
    0x2c8b2af: jmp    QWORD PTR [rax+0xa0]
    0x2c8b2b5: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b2b9: test   rdi,rdi
    0x2c8b2bc: je     2c8b2c7
    0x2c8b2be: mov    rax,QWORD PTR [rdi]
    0x2c8b2c1: jmp    QWORD PTR [rax+0xb8]
    0x2c8b2c7: xor    eax,eax
    0x2c8b2c9: ret
    */
    throw "TODO: reconstruct 0x2c8b2a0";
}
// XP2 pending 0x2c8b2d0
int GameCore::Exports::MapFeatureManager::GetNumActiveVolcanoes() const {
    /* XP2 assembly
    0x2c8b2d0: mov    rax,rdi
    0x2c8b2d3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b2d7: test   rdi,rdi
    0x2c8b2da: je     2c8b2e5
    0x2c8b2dc: mov    rax,QWORD PTR [rdi]
    0x2c8b2df: jmp    QWORD PTR [rax+0xa8]
    0x2c8b2e5: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b2e9: test   rdi,rdi
    0x2c8b2ec: je     2c8b2f7
    0x2c8b2ee: mov    rax,QWORD PTR [rdi]
    0x2c8b2f1: jmp    QWORD PTR [rax+0xc0]
    0x2c8b2f7: xor    eax,eax
    0x2c8b2f9: ret
    */
    throw "TODO: reconstruct 0x2c8b2d0";
}
// XP2 pending 0x2c8b300
int GameCore::Exports::MapFeatureManager::GetTotalVolcanoes() const {
    /* XP2 assembly
    0x2c8b300: mov    rax,rdi
    0x2c8b303: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b307: test   rdi,rdi
    0x2c8b30a: je     2c8b315
    0x2c8b30c: mov    rax,QWORD PTR [rdi]
    0x2c8b30f: jmp    QWORD PTR [rax+0xb0]
    0x2c8b315: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b319: test   rdi,rdi
    0x2c8b31c: je     2c8b327
    0x2c8b31e: mov    rax,QWORD PTR [rdi]
    0x2c8b321: jmp    QWORD PTR [rax+0xc8]
    0x2c8b327: xor    eax,eax
    0x2c8b329: ret
    */
    throw "TODO: reconstruct 0x2c8b300";
}
// XP2 pending 0x2c8b330
int GameCore::Exports::MapFeatureManager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    /* XP2 assembly
    0x2c8b330: mov    rax,rdi
    0x2c8b333: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b337: test   rdi,rdi
    0x2c8b33a: je     2c8b34c
    0x2c8b33c: mov    rax,QWORD PTR [rdi]
    0x2c8b33f: mov    rax,QWORD PTR [rax+0xb8]
    0x2c8b346: movzx  esi,sil
    0x2c8b34a: jmp    rax
    0x2c8b34c: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b350: test   rdi,rdi
    0x2c8b353: je     2c8b365
    0x2c8b355: mov    rax,QWORD PTR [rdi]
    0x2c8b358: mov    rax,QWORD PTR [rax+0xd0]
    0x2c8b35f: movzx  esi,sil
    0x2c8b363: jmp    rax
    0x2c8b365: xor    eax,eax
    0x2c8b367: ret
    */
    throw "TODO: reconstruct 0x2c8b330";
}
// XP2 pending 0x2c8b370
int GameCore::Exports::MapFeatureManager::GetNumEruptions() const {
    /* XP2 assembly
    0x2c8b370: mov    rax,rdi
    0x2c8b373: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b377: test   rdi,rdi
    0x2c8b37a: je     2c8b385
    0x2c8b37c: mov    rax,QWORD PTR [rdi]
    0x2c8b37f: jmp    QWORD PTR [rax+0xc0]
    0x2c8b385: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b389: test   rdi,rdi
    0x2c8b38c: je     2c8b397
    0x2c8b38e: mov    rax,QWORD PTR [rdi]
    0x2c8b391: jmp    QWORD PTR [rax+0xd8]
    0x2c8b397: xor    eax,eax
    0x2c8b399: ret
    */
    throw "TODO: reconstruct 0x2c8b370";
}
// XP2 pending 0x2c8b3a0
bool GameCore::Exports::MapFeatureManager::CanSufferEruption(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b3a0: mov    rax,rdi
    0x2c8b3a3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b3a7: test   rdi,rdi
    0x2c8b3aa: je     2c8b3b8
    0x2c8b3ac: mov    rax,QWORD PTR [rdi]
    0x2c8b3af: mov    rax,QWORD PTR [rax+0xc8]
    0x2c8b3b6: jmp    rax
    0x2c8b3b8: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b3bc: test   rdi,rdi
    0x2c8b3bf: je     2c8b3cd
    0x2c8b3c1: mov    rax,QWORD PTR [rdi]
    0x2c8b3c4: mov    rax,QWORD PTR [rax+0xe0]
    0x2c8b3cb: jmp    rax
    0x2c8b3cd: xor    eax,eax
    0x2c8b3cf: ret
    */
    throw "TODO: reconstruct 0x2c8b3a0";
}
// XP2 pending 0x2c8b3d0
bool GameCore::Exports::MapFeatureManager::IsActive(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b3d0: mov    rax,rdi
    0x2c8b3d3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b3d7: test   rdi,rdi
    0x2c8b3da: je     2c8b3e8
    0x2c8b3dc: mov    rax,QWORD PTR [rdi]
    0x2c8b3df: mov    rax,QWORD PTR [rax+0xd0]
    0x2c8b3e6: jmp    rax
    0x2c8b3e8: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b3ec: test   rdi,rdi
    0x2c8b3ef: je     2c8b3fd
    0x2c8b3f1: mov    rax,QWORD PTR [rdi]
    0x2c8b3f4: mov    rax,QWORD PTR [rax+0xe8]
    0x2c8b3fb: jmp    rax
    0x2c8b3fd: xor    eax,eax
    0x2c8b3ff: ret
    */
    throw "TODO: reconstruct 0x2c8b3d0";
}
// XP2 pending 0x2c8b400
bool GameCore::Exports::MapFeatureManager::IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    /* XP2 assembly
    0x2c8b400: mov    rax,rdi
    0x2c8b403: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b407: test   rdi,rdi
    0x2c8b40a: je     2c8b418
    0x2c8b40c: mov    rax,QWORD PTR [rdi]
    0x2c8b40f: mov    rax,QWORD PTR [rax+0xd8]
    0x2c8b416: jmp    rax
    0x2c8b418: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b41c: test   rdi,rdi
    0x2c8b41f: je     2c8b42d
    0x2c8b421: mov    rax,QWORD PTR [rdi]
    0x2c8b424: mov    rax,QWORD PTR [rax+0xf0]
    0x2c8b42b: jmp    rax
    0x2c8b42d: xor    eax,eax
    0x2c8b42f: ret
    */
    throw "TODO: reconstruct 0x2c8b400";
}
// XP2 pending 0x2c8b430
bool GameCore::Exports::MapFeatureManager::IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    /* XP2 assembly
    0x2c8b430: mov    rax,rdi
    0x2c8b433: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b437: test   rdi,rdi
    0x2c8b43a: je     2c8b448
    0x2c8b43c: mov    rax,QWORD PTR [rdi]
    0x2c8b43f: mov    rax,QWORD PTR [rax+0xe0]
    0x2c8b446: jmp    rax
    0x2c8b448: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b44c: test   rdi,rdi
    0x2c8b44f: je     2c8b45d
    0x2c8b451: mov    rax,QWORD PTR [rdi]
    0x2c8b454: mov    rax,QWORD PTR [rax+0xf8]
    0x2c8b45b: jmp    rax
    0x2c8b45d: xor    eax,eax
    0x2c8b45f: ret
    */
    throw "TODO: reconstruct 0x2c8b430";
}
// XP2 pending 0x2c8b460
GameCore::FixedPoint GameCore::Exports::MapFeatureManager::GetVolcanicPeriod(int iPlotIndex, int minSeverity) const {
    /* XP2 assembly
    0x2c8b460: push   rbx
    0x2c8b461: mov    rax,rsi
    0x2c8b464: mov    rbx,rdi
    0x2c8b467: mov    rsi,QWORD PTR [rax+0x8]
    0x2c8b46b: test   rsi,rsi
    0x2c8b46e: je     2c8b47e
    0x2c8b470: mov    rax,QWORD PTR [rsi]
    0x2c8b473: mov    rdi,rbx
    0x2c8b476: call   QWORD PTR [rax+0xe8]
    0x2c8b47c: jmp    2c8b49f
    0x2c8b47e: mov    rsi,QWORD PTR [rax+0x10]
    0x2c8b482: test   rsi,rsi
    0x2c8b485: je     2c8b495
    0x2c8b487: mov    rax,QWORD PTR [rsi]
    0x2c8b48a: mov    rdi,rbx
    0x2c8b48d: call   QWORD PTR [rax+0x100]
    0x2c8b493: jmp    2c8b49f
    0x2c8b495: xor    esi,esi
    0x2c8b497: mov    rdi,rbx
    0x2c8b49a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8b49f: mov    rax,rbx
    0x2c8b4a2: pop    rbx
    0x2c8b4a3: ret
    */
    throw "TODO: reconstruct 0x2c8b460";
}
// XP2 pending 0x2c8b0a0
void GameCore::Exports::MapFeatureManager::Destroy() {
    /* XP2 assembly
    0x2c8b0a0: jmp    1eae980 <GameCore::Exports::MapFeatureManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8b0a0";
}
// XP2 pending 0x2c8b4d0
unsigned int GameCore::Exports::MapFeatureManager::IncrementReference() {
    /* XP2 assembly
    0x2c8b4d0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8b4d3: add    eax,0x1
    0x2c8b4d6: mov    DWORD PTR [rdi+0x18],eax
    0x2c8b4d9: ret
    */
    throw "TODO: reconstruct 0x2c8b4d0";
}
// XP2 pending 0x2c8b4e0
unsigned int GameCore::Exports::MapFeatureManager::DecrementReference() {
    /* XP2 assembly
    0x2c8b4e0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8b4e3: cmp    eax,0x1
    0x2c8b4e6: jne    2c8b4f5
    0x2c8b4e8: push   rax
    0x2c8b4e9: call   1ee2ba0 <GameCore::Exports::MapFeatureManager::operator delete(void*)@plt>
    0x2c8b4ee: xor    eax,eax
    0x2c8b4f0: add    rsp,0x8
    0x2c8b4f4: ret
    0x2c8b4f5: add    eax,0xffffffff
    0x2c8b4f8: mov    DWORD PTR [rdi+0x18],eax
    0x2c8b4fb: ret
    */
    throw "TODO: reconstruct 0x2c8b4e0";
}
// XP2 pending 0x2c8af90
void GameCore::Exports::MapFeatureManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c8af90: push   rax
    0x2c8af91: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8af96: pop    rax
    0x2c8af97: ret
    0x2c8af98: mov    rdi,rax
    0x2c8af9b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8af90";
}
// XP2 pending 0x2c8afa0
void * GameCore::Exports::MapFeatureManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8afa0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8afa0";
}
#endif // XP2 scaffold
