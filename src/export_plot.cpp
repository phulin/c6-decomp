
#if 0 // XP2 scaffold
// GameCore::Exports::Plot
// XP2 pending 0x2c91f80
GameCore::Exports::Plot::Plot(GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2c91f80: push   r14
    0x2c91f82: push   rbx
    0x2c91f83: push   rax
    0x2c91f84: mov    r14,rsi
    0x2c91f87: mov    rbx,rdi
    0x2c91f8a: call   1e0cb80 <GameCore::Interfaces::IPlot1::IPlot1()@plt>
    0x2c91f8f: mov    rax,QWORD PTR [rip+0xe8a1aa]        # 3b1c140 <vtable for GameCore::Exports::Plot+0x2c0e0>
    0x2c91f96: add    rax,0x10
    0x2c91f9a: mov    QWORD PTR [rbx],rax
    0x2c91f9d: mov    QWORD PTR [rbx+0x8],r14
    0x2c91fa1: mov    QWORD PTR [rbx+0x10],0x0
    0x2c91fa9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c91fb0: add    rsp,0x8
    0x2c91fb4: pop    rbx
    0x2c91fb5: pop    r14
    0x2c91fb7: ret
    */
    throw "TODO: reconstruct 0x2c91f80";
}
// XP2 pending 0x2c91fc0
GameCore::Exports::Plot::Plot(const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2c91fc0: push   r14
    0x2c91fc2: push   rbx
    0x2c91fc3: push   rax
    0x2c91fc4: mov    r14,rsi
    0x2c91fc7: mov    rbx,rdi
    0x2c91fca: call   1e0cb80 <GameCore::Interfaces::IPlot1::IPlot1()@plt>
    0x2c91fcf: mov    rax,QWORD PTR [rip+0xe8a16a]        # 3b1c140 <vtable for GameCore::Exports::Plot+0x2c0e0>
    0x2c91fd6: add    rax,0x10
    0x2c91fda: mov    QWORD PTR [rbx],rax
    0x2c91fdd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c91fe5: mov    QWORD PTR [rbx+0x10],r14
    0x2c91fe9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c91ff0: add    rsp,0x8
    0x2c91ff4: pop    rbx
    0x2c91ff5: pop    r14
    0x2c91ff7: ret
    */
    throw "TODO: reconstruct 0x2c91fc0";
}
// XP2 pending 0x2c92000
GameCore::Exports::Plot::~Plot() {
    /* XP2 assembly
    0x2c92000: ret
    */
    throw "TODO: reconstruct 0x2c92000";
}
// XP2 pending 0x2c92010
void * GameCore::Exports::Plot::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c92010: push   r15
    0x2c92012: push   r14
    0x2c92014: push   rbx
    0x2c92015: mov    r15,rdx
    0x2c92018: mov    rbx,rsi
    0x2c9201b: mov    r14,rdi
    0x2c9201e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c92023: mov    rcx,rdx
    0x2c92026: mov    rdi,rbx
    0x2c92029: mov    rsi,r15
    0x2c9202c: mov    rdx,rax
    0x2c9202f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92034: test   al,al
    0x2c92036: jne    2c92052
    0x2c92038: call   1f3b910 <GameCore::Interfaces::IPlot1::GetInterfaceId()@plt>
    0x2c9203d: mov    rcx,rdx
    0x2c92040: mov    rdi,rbx
    0x2c92043: mov    rsi,r15
    0x2c92046: mov    rdx,rax
    0x2c92049: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9204e: test   al,al
    0x2c92050: je     2c9205c
    0x2c92052: mov    rdi,r14
    0x2c92055: call   1f986d0 <GameCore::Exports::Plot::IncrementReference()@plt>
    0x2c9205a: jmp    2c9205f
    0x2c9205c: xor    r14d,r14d
    0x2c9205f: mov    rax,r14
    0x2c92062: pop    rbx
    0x2c92063: pop    r14
    0x2c92065: pop    r15
    0x2c92067: ret
    */
    throw "TODO: reconstruct 0x2c92010";
}
// XP2 pending 0x2c920c0
GameCore::PlotCoord GameCore::Exports::Plot::GetLocation() const {
    /* XP2 assembly
    0x2c920c0: push   rbp
    0x2c920c1: push   r14
    0x2c920c3: push   rbx
    0x2c920c4: mov    rbx,rsi
    0x2c920c7: mov    r14,rdi
    0x2c920ca: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c920ce: test   rdi,rdi
    0x2c920d1: je     2c920e0
    0x2c920d3: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2c920d8: mov    ebp,eax
    0x2c920da: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c920de: jmp    2c920ef
    0x2c920e0: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c920e4: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2c920e9: mov    ebp,eax
    0x2c920eb: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c920ef: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2c920f4: mov    rdi,r14
    0x2c920f7: mov    esi,ebp
    0x2c920f9: mov    edx,eax
    0x2c920fb: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2c92100: mov    rax,r14
    0x2c92103: pop    rbx
    0x2c92104: pop    r14
    0x2c92106: pop    rbp
    0x2c92107: ret
    */
    throw "TODO: reconstruct 0x2c920c0";
}
// XP2 pending 0x2c92110
int GameCore::Exports::Plot::GetIndex() const {
    /* XP2 assembly
    0x2c92110: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92114: test   rax,rax
    0x2c92117: je     2c92121
    0x2c92119: mov    rdi,rax
    0x2c9211c: jmp    1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2c92121: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92125: jmp    1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    */
    throw "TODO: reconstruct 0x2c92110";
}
// XP2 pending 0x2c92130
GameCore::PlayerTypes GameCore::Exports::Plot::GetOwner() const {
    /* XP2 assembly
    0x2c92130: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92134: test   rax,rax
    0x2c92137: je     2c92141
    0x2c92139: mov    rdi,rax
    0x2c9213c: jmp    1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2c92141: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92145: jmp    1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    */
    throw "TODO: reconstruct 0x2c92130";
}
// XP2 pending 0x2c92080
GameCore::FixedPoint GameCore::Exports::Plot::GetYield(GameCore::YieldTypes eYieldType) const {
    /* XP2 assembly
    0x2c92080: push   rbx
    0x2c92081: mov    eax,edx
    0x2c92083: mov    rbx,rdi
    0x2c92086: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c9208a: test   rdi,rdi
    0x2c9208d: je     2c9209f
    0x2c9208f: mov    edx,0xffffffff
    0x2c92094: xor    ecx,ecx
    0x2c92096: mov    esi,eax
    0x2c92098: call   1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2c9209d: jmp    2c920aa
    0x2c9209f: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c920a3: mov    esi,eax
    0x2c920a5: call   1eea1f0 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2c920aa: mov    rdi,rbx
    0x2c920ad: mov    esi,eax
    0x2c920af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c920b4: mov    rax,rbx
    0x2c920b7: pop    rbx
    0x2c920b8: ret
    */
    throw "TODO: reconstruct 0x2c92080";
}
// XP2 pending 0x2c92150
int GameCore::Exports::Plot::GetAppeal() const {
    /* XP2 assembly
    0x2c92150: mov    rax,rdi
    0x2c92153: mov    rdi,QWORD PTR [rax+0x8]
    0x2c92157: test   rdi,rdi
    0x2c9215a: je     2c92162
    0x2c9215c: mov    rax,QWORD PTR [rdi]
    0x2c9215f: jmp    QWORD PTR [rax+0x30]
    0x2c92162: mov    rdi,QWORD PTR [rax+0x10]
    0x2c92166: mov    rax,QWORD PTR [rdi]
    0x2c92169: jmp    QWORD PTR [rax+0x30]
    */
    throw "TODO: reconstruct 0x2c92150";
}
// XP2 pending 0x2c92170
GameCore::ResourceTypes GameCore::Exports::Plot::GetResourceType() const {
    /* XP2 assembly
    0x2c92170: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92174: test   rax,rax
    0x2c92177: je     2c92181
    0x2c92179: mov    rdi,rax
    0x2c9217c: jmp    1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2c92181: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92185: jmp    1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    */
    throw "TODO: reconstruct 0x2c92170";
}
// XP2 pending 0x2c92190
GameCore::FeatureTypes GameCore::Exports::Plot::GetFeatureType() const {
    /* XP2 assembly
    0x2c92190: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92194: test   rax,rax
    0x2c92197: je     2c921a1
    0x2c92199: mov    rdi,rax
    0x2c9219c: jmp    1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2c921a1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c921a5: jmp    1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    */
    throw "TODO: reconstruct 0x2c92190";
}
// XP2 pending 0x2c921b0
GameCore::TerrainTypes GameCore::Exports::Plot::GetTerrainType() const {
    /* XP2 assembly
    0x2c921b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c921b4: test   rax,rax
    0x2c921b7: je     2c921c1
    0x2c921b9: mov    rdi,rax
    0x2c921bc: jmp    1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c921c1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c921c5: jmp    1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    */
    throw "TODO: reconstruct 0x2c921b0";
}
// XP2 pending 0x2c921d0
const GameCore::Interfaces::IFeatureLayout1 * GameCore::Exports::Plot::GetFeatureLayout() const {
    /* XP2 assembly
    0x2c921d0: push   r15
    0x2c921d2: push   r14
    0x2c921d4: push   rbx
    0x2c921d5: mov    rax,rdi
    0x2c921d8: mov    rdi,QWORD PTR [rax+0x8]
    0x2c921dc: test   rdi,rdi
    0x2c921df: je     2c92208
    0x2c921e1: call   1e9b3d0 <GameCore::Map::Plot::Instance::GetFeatureLayout() const@plt>
    0x2c921e6: mov    rbx,rax
    0x2c921e9: test   rbx,rbx
    0x2c921ec: je     2c92238
    0x2c921ee: mov    edi,0x18
    0x2c921f3: call   1f90420 <GameCore::Exports::FeatureLayout::operator new(unsigned long)@plt>
    0x2c921f8: mov    r15,rax
    0x2c921fb: mov    rdi,r15
    0x2c921fe: mov    rsi,rbx
    0x2c92201: call   1f6b420 <GameCore::Exports::FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout*)@plt>
    0x2c92206: jmp    2c9223b
    0x2c92208: mov    rdi,QWORD PTR [rax+0x10]
    0x2c9220c: test   rdi,rdi
    0x2c9220f: je     2c92238
    0x2c92211: call   1e9b3d0 <GameCore::Map::Plot::Instance::GetFeatureLayout() const@plt>
    0x2c92216: mov    rbx,rax
    0x2c92219: test   rbx,rbx
    0x2c9221c: je     2c92238
    0x2c9221e: mov    edi,0x18
    0x2c92223: call   1f90420 <GameCore::Exports::FeatureLayout::operator new(unsigned long)@plt>
    0x2c92228: mov    r15,rax
    0x2c9222b: mov    rdi,r15
    0x2c9222e: mov    rsi,rbx
    0x2c92231: call   1f6b420 <GameCore::Exports::FeatureLayout::FeatureLayout(GameCore::Map::FeatureLayout*)@plt>
    0x2c92236: jmp    2c9223b
    0x2c92238: xor    r15d,r15d
    0x2c9223b: mov    rax,r15
    0x2c9223e: pop    rbx
    0x2c9223f: pop    r14
    0x2c92241: pop    r15
    0x2c92243: ret
    0x2c92244: jmp    2c92246
    0x2c92246: mov    r14,rax
    0x2c92249: mov    rdi,r15
    0x2c9224c: call   1fb0bf0 <GameCore::Exports::FeatureLayout::operator delete(void*)@plt>
    0x2c92251: mov    rdi,r14
    0x2c92254: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c921d0";
}
// XP2 pending 0x2c92260
const GameCore::Interfaces::IMapFeature1 * GameCore::Exports::Plot::GetFeature() const {
    /* XP2 assembly
    0x2c92260: push   r15
    0x2c92262: push   r14
    0x2c92264: push   rbx
    0x2c92265: sub    rsp,0x10
    0x2c92269: mov    rbx,rdi
    0x2c9226c: mov    r14,QWORD PTR [rbx+0x8]
    0x2c92270: mov    edi,0x18
    0x2c92275: call   1f12610 <GameCore::Exports::MapFeature::operator new(unsigned long)@plt>
    0x2c9227a: mov    r15,rax
    0x2c9227d: cmp    r14,0x0
    0x2c92281: je     2c92299
    0x2c92283: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c92287: call   1ec1df0 <GameCore::Map::Plot::Instance::EditFeature()@plt>
    0x2c9228c: mov    rdi,r15
    0x2c9228f: mov    rsi,rax
    0x2c92292: call   1fa6bc0 <GameCore::Exports::MapFeature::MapFeature(GameCore::Map::Feature::Instance)@plt>
    0x2c92297: jmp    2c922b4
    0x2c92299: mov    rsi,QWORD PTR [rbx+0x10]
    0x2c9229d: lea    rdi,[rsp+0x8]
    0x2c922a2: call   1f777e0 <GameCore::Map::Feature::Instance::Instance(GameCore::Map::Plot::Instance*)@plt>
    0x2c922a7: mov    rsi,QWORD PTR [rsp+0x8]
    0x2c922ac: mov    rdi,r15
    0x2c922af: call   1fa6bc0 <GameCore::Exports::MapFeature::MapFeature(GameCore::Map::Feature::Instance)@plt>
    0x2c922b4: mov    rax,r15
    0x2c922b7: add    rsp,0x10
    0x2c922bb: pop    rbx
    0x2c922bc: pop    r14
    0x2c922be: pop    r15
    0x2c922c0: ret
    0x2c922c1: jmp    2c922c3
    0x2c922c3: mov    r14,rax
    0x2c922c6: mov    rdi,r15
    0x2c922c9: call   1f8d2a0 <GameCore::Exports::MapFeature::operator delete(void*)@plt>
    0x2c922ce: mov    rdi,r14
    0x2c922d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c92260";
}
// XP2 pending 0x2c922e0
const GameCore::Interfaces::IMapImprovement1 * GameCore::Exports::Plot::GetImprovement() const {
    /* XP2 assembly
    0x2c922e0: push   r15
    0x2c922e2: push   r14
    0x2c922e4: push   rbx
    0x2c922e5: sub    rsp,0x10
    0x2c922e9: mov    rbx,rdi
    0x2c922ec: mov    r14,QWORD PTR [rbx+0x8]
    0x2c922f0: mov    edi,0x18
    0x2c922f5: call   1f25650 <GameCore::Exports::MapImprovement::operator new(unsigned long)@plt>
    0x2c922fa: mov    r15,rax
    0x2c922fd: cmp    r14,0x0
    0x2c92301: je     2c92319
    0x2c92303: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c92307: call   1f4fb70 <GameCore::Map::Plot::Instance::EditImprovement()@plt>
    0x2c9230c: mov    rdi,r15
    0x2c9230f: mov    rsi,rax
    0x2c92312: call   1f21fd0 <GameCore::Exports::MapImprovement::MapImprovement(GameCore::Map::Improvement::Instance)@plt>
    0x2c92317: jmp    2c92334
    0x2c92319: mov    rsi,QWORD PTR [rbx+0x10]
    0x2c9231d: lea    rdi,[rsp+0x8]
    0x2c92322: call   1e85e90 <GameCore::Map::Improvement::Instance::Instance(GameCore::Map::Plot::Instance*)@plt>
    0x2c92327: mov    rsi,QWORD PTR [rsp+0x8]
    0x2c9232c: mov    rdi,r15
    0x2c9232f: call   1f21fd0 <GameCore::Exports::MapImprovement::MapImprovement(GameCore::Map::Improvement::Instance)@plt>
    0x2c92334: mov    rax,r15
    0x2c92337: add    rsp,0x10
    0x2c9233b: pop    rbx
    0x2c9233c: pop    r14
    0x2c9233e: pop    r15
    0x2c92340: ret
    0x2c92341: jmp    2c92343
    0x2c92343: mov    r14,rax
    0x2c92346: mov    rdi,r15
    0x2c92349: call   1f724f0 <GameCore::Exports::MapImprovement::operator delete(void*)@plt>
    0x2c9234e: mov    rdi,r14
    0x2c92351: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c922e0";
}
// XP2 pending 0x2c92360
GameCore::ImprovementTypes GameCore::Exports::Plot::GetImprovementType() const {
    /* XP2 assembly
    0x2c92360: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92364: test   rax,rax
    0x2c92367: je     2c92371
    0x2c92369: mov    rdi,rax
    0x2c9236c: jmp    1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2c92371: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92375: jmp    1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    */
    throw "TODO: reconstruct 0x2c92360";
}
// XP2 pending 0x2c92380
GameCore::PlayerTypes GameCore::Exports::Plot::GetImprovementOwner() const {
    /* XP2 assembly
    0x2c92380: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92384: test   rax,rax
    0x2c92387: je     2c92391
    0x2c92389: mov    rdi,rax
    0x2c9238c: jmp    1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2c92391: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92395: jmp    1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    */
    throw "TODO: reconstruct 0x2c92380";
}
// XP2 pending 0x2c923a0
bool GameCore::Exports::Plot::IsWater() const {
    /* XP2 assembly
    0x2c923a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c923a4: test   rax,rax
    0x2c923a7: je     2c923b1
    0x2c923a9: mov    rdi,rax
    0x2c923ac: jmp    1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2c923b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c923b5: jmp    1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    */
    throw "TODO: reconstruct 0x2c923a0";
}
// XP2 pending 0x2c923c0
bool GameCore::Exports::Plot::IsMountain() const {
    /* XP2 assembly
    0x2c923c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c923c4: test   rax,rax
    0x2c923c7: je     2c923d1
    0x2c923c9: mov    rdi,rax
    0x2c923cc: jmp    1fb8f60 <GameCore::Map::Plot::Instance::IsMountain() const@plt>
    0x2c923d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c923d5: jmp    1fb8f60 <GameCore::Map::Plot::Instance::IsMountain() const@plt>
    */
    throw "TODO: reconstruct 0x2c923c0";
}
// XP2 pending 0x2c923e0
bool GameCore::Exports::Plot::IsCanyon() const {
    /* XP2 assembly
    0x2c923e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c923e4: test   rax,rax
    0x2c923e7: je     2c923f1
    0x2c923e9: mov    rdi,rax
    0x2c923ec: jmp    1fb8ec0 <GameCore::Map::Plot::Instance::IsCanyon() const@plt>
    0x2c923f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c923f5: jmp    1fb8ec0 <GameCore::Map::Plot::Instance::IsCanyon() const@plt>
    */
    throw "TODO: reconstruct 0x2c923e0";
}
// XP2 pending 0x2c92400
bool GameCore::Exports::Plot::IsImpassable() const {
    /* XP2 assembly
    0x2c92400: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92404: test   rax,rax
    0x2c92407: je     2c92411
    0x2c92409: mov    rdi,rax
    0x2c9240c: jmp    1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x2c92411: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92415: jmp    1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    */
    throw "TODO: reconstruct 0x2c92400";
}
// XP2 pending 0x2c92420
bool GameCore::Exports::Plot::IsLake() const {
    /* XP2 assembly
    0x2c92420: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92424: test   rax,rax
    0x2c92427: je     2c92431
    0x2c92429: mov    rdi,rax
    0x2c9242c: jmp    1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x2c92431: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92435: jmp    1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    */
    throw "TODO: reconstruct 0x2c92420";
}
// XP2 pending 0x2c92440
bool GameCore::Exports::Plot::IsRiver() const {
    /* XP2 assembly
    0x2c92440: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92444: test   rax,rax
    0x2c92447: je     2c92451
    0x2c92449: mov    rdi,rax
    0x2c9244c: jmp    1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2c92451: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92455: jmp    1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    */
    throw "TODO: reconstruct 0x2c92440";
}
// XP2 pending 0x2c92460
bool GameCore::Exports::Plot::IsNWOfCliff() const {
    /* XP2 assembly
    0x2c92460: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92464: test   rax,rax
    0x2c92467: je     2c92471
    0x2c92469: mov    rdi,rax
    0x2c9246c: jmp    1fb8d20 <GameCore::Map::Plot::Instance::IsNWOfCliff() const@plt>
    0x2c92471: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92475: jmp    1fb8d20 <GameCore::Map::Plot::Instance::IsNWOfCliff() const@plt>
    */
    throw "TODO: reconstruct 0x2c92460";
}
// XP2 pending 0x2c92480
bool GameCore::Exports::Plot::IsWOfCliff() const {
    /* XP2 assembly
    0x2c92480: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92484: test   rax,rax
    0x2c92487: je     2c92491
    0x2c92489: mov    rdi,rax
    0x2c9248c: jmp    1fb8eb0 <GameCore::Map::Plot::Instance::IsWOfCliff() const@plt>
    0x2c92491: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92495: jmp    1fb8eb0 <GameCore::Map::Plot::Instance::IsWOfCliff() const@plt>
    */
    throw "TODO: reconstruct 0x2c92480";
}
// XP2 pending 0x2c924a0
bool GameCore::Exports::Plot::IsNEOfCliff() const {
    /* XP2 assembly
    0x2c924a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c924a4: test   rax,rax
    0x2c924a7: je     2c924b1
    0x2c924a9: mov    rdi,rax
    0x2c924ac: jmp    1fb8d28 <GameCore::Map::Plot::Instance::IsNEOfCliff() const@plt>
    0x2c924b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c924b5: jmp    1fb8d28 <GameCore::Map::Plot::Instance::IsNEOfCliff() const@plt>
    */
    throw "TODO: reconstruct 0x2c924a0";
}
// XP2 pending 0x2c924c0
int GameCore::Exports::Plot::GetWorkerCount() const {
    /* XP2 assembly
    0x2c924c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c924c4: test   rax,rax
    0x2c924c7: je     2c924d1
    0x2c924c9: mov    rdi,rax
    0x2c924cc: jmp    1fb87d8 <GameCore::Map::Plot::Instance::GetWorkerCount() const@plt>
    0x2c924d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c924d5: jmp    1e2a0c0 <GameCore::Cache::Map::Plot::Instance::GetWorkerCount() const@plt>
    */
    throw "TODO: reconstruct 0x2c924c0";
}
// XP2 pending 0x2c924e0
bool GameCore::Exports::Plot::IsImprovementPillaged() const {
    /* XP2 assembly
    0x2c924e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c924e4: test   rax,rax
    0x2c924e7: je     2c924f1
    0x2c924e9: mov    rdi,rax
    0x2c924ec: jmp    1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x2c924f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c924f5: jmp    1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    */
    throw "TODO: reconstruct 0x2c924e0";
}
// XP2 pending 0x2c92500
bool GameCore::Exports::Plot::HasSpecialImprovement() const {
    /* XP2 assembly
    0x2c92500: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92504: test   rax,rax
    0x2c92507: je     2c92511
    0x2c92509: mov    rdi,rax
    0x2c9250c: jmp    1e8fb10 <GameCore::Map::Plot::Instance::HasSpecialImprovement() const@plt>
    0x2c92511: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92515: jmp    1e8fb10 <GameCore::Map::Plot::Instance::HasSpecialImprovement() const@plt>
    */
    throw "TODO: reconstruct 0x2c92500";
}
// XP2 pending 0x2c92520
bool GameCore::Exports::Plot::HasValidImprovement() const {
    /* XP2 assembly
    0x2c92520: push   rbp
    0x2c92521: push   r14
    0x2c92523: push   rbx
    0x2c92524: mov    rbp,rdi
    0x2c92527: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c9252b: test   rdi,rdi
    0x2c9252e: je     2c92557
    0x2c92530: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2c92535: mov    ebx,eax
    0x2c92537: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c9253b: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x2c92540: mov    r14d,eax
    0x2c92543: mov    rdi,QWORD PTR [rbp+0x8]
    0x2c92547: mov    rax,QWORD PTR [rdi]
    0x2c9254a: call   QWORD PTR [rax+0x38]
    0x2c9254d: mov    rdi,rax
    0x2c92550: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2c92555: jmp    2c92577
    0x2c92557: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c9255b: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2c92560: mov    ebx,eax
    0x2c92562: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c92566: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x2c9256b: mov    r14d,eax
    0x2c9256e: mov    rdi,QWORD PTR [rbp+0x10]
    0x2c92572: call   1e97590 <GameCore::Map::Plot::Instance::GetDistrictType() const@plt>
    0x2c92577: mov    ebp,eax
    0x2c92579: cmp    ebx,0xffffffff
    0x2c9257c: je     2c925ab
    0x2c9257e: test   r14b,r14b
    0x2c92581: jne    2c925ab
    0x2c92583: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2c92588: mov    rdi,rax
    0x2c9258b: mov    esi,ebx
    0x2c9258d: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2c92592: test   rax,rax
    0x2c92595: je     2c925ab
    0x2c92597: mov    rdi,rax
    0x2c9259a: call   1f11860 <GameCore::Definition::Improvement::IsBarbarianCamp() const@plt>
    0x2c9259f: xor    al,0x1
    0x2c925a1: cmp    ebp,0xffffffff
    0x2c925a4: sete   cl
    0x2c925a7: and    al,cl
    0x2c925a9: jmp    2c925ad
    0x2c925ab: xor    eax,eax
    0x2c925ad: pop    rbx
    0x2c925ae: pop    r14
    0x2c925b0: pop    rbp
    0x2c925b1: ret
    */
    throw "TODO: reconstruct 0x2c92520";
}
// XP2 pending 0x2c925c0
bool GameCore::Exports::Plot::IsForcedWorkedState() const {
    /* XP2 assembly
    0x2c925c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c925c4: test   rax,rax
    0x2c925c7: je     2c925d1
    0x2c925c9: mov    rdi,rax
    0x2c925cc: jmp    1f61070 <GameCore::Map::Plot::Instance::IsForcedWorkedState() const@plt>
    0x2c925d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c925d5: jmp    1f19870 <GameCore::Cache::Map::Plot::Instance::IsForcedWorkedState() const@plt>
    */
    throw "TODO: reconstruct 0x2c925c0";
}
// XP2 pending 0x2c925e0
bool GameCore::Exports::Plot::IsRoute() const {
    /* XP2 assembly
    0x2c925e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c925e4: test   rax,rax
    0x2c925e7: je     2c925f1
    0x2c925e9: mov    rdi,rax
    0x2c925ec: jmp    1fb9738 <GameCore::Map::Plot::Instance::IsRoute() const@plt>
    0x2c925f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c925f5: jmp    1fb9738 <GameCore::Map::Plot::Instance::IsRoute() const@plt>
    */
    throw "TODO: reconstruct 0x2c925e0";
}
// XP2 pending 0x2c92600
GameCore::RouteTypes GameCore::Exports::Plot::GetRouteType() const {
    /* XP2 assembly
    0x2c92600: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92604: test   rax,rax
    0x2c92607: je     2c92611
    0x2c92609: mov    rdi,rax
    0x2c9260c: jmp    1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x2c92611: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92615: jmp    1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    */
    throw "TODO: reconstruct 0x2c92600";
}
// XP2 pending 0x2c92620
bool GameCore::Exports::Plot::IsRoutePillaged() const {
    /* XP2 assembly
    0x2c92620: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92624: test   rax,rax
    0x2c92627: je     2c92631
    0x2c92629: mov    rdi,rax
    0x2c9262c: jmp    1fb88a8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const@plt>
    0x2c92631: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92635: jmp    1fb88a8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const@plt>
    */
    throw "TODO: reconstruct 0x2c92620";
}
// XP2 pending 0x2c92640
bool GameCore::Exports::Plot::IsNEOfRiver() const {
    /* XP2 assembly
    0x2c92640: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92644: test   rax,rax
    0x2c92647: je     2c92651
    0x2c92649: mov    rdi,rax
    0x2c9264c: jmp    1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2c92651: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92655: jmp    1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    */
    throw "TODO: reconstruct 0x2c92640";
}
// XP2 pending 0x2c92660
bool GameCore::Exports::Plot::IsWOfRiver() const {
    /* XP2 assembly
    0x2c92660: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92664: test   rax,rax
    0x2c92667: je     2c92671
    0x2c92669: mov    rdi,rax
    0x2c9266c: jmp    1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2c92671: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92675: jmp    1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    */
    throw "TODO: reconstruct 0x2c92660";
}
// XP2 pending 0x2c92680
bool GameCore::Exports::Plot::IsNWOfRiver() const {
    /* XP2 assembly
    0x2c92680: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92684: test   rax,rax
    0x2c92687: je     2c92691
    0x2c92689: mov    rdi,rax
    0x2c9268c: jmp    1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2c92691: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92695: jmp    1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    */
    throw "TODO: reconstruct 0x2c92680";
}
// XP2 pending 0x2c926a0
GameCore::FlowDirectionTypes GameCore::Exports::Plot::GetRiverEFlowDirection() const {
    /* XP2 assembly
    0x2c926a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c926a4: test   rax,rax
    0x2c926a7: je     2c926b1
    0x2c926a9: mov    rdi,rax
    0x2c926ac: jmp    1fb9200 <GameCore::Map::Plot::Instance::GetRiverEFlowDirection() const@plt>
    0x2c926b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c926b5: jmp    1fb9200 <GameCore::Map::Plot::Instance::GetRiverEFlowDirection() const@plt>
    */
    throw "TODO: reconstruct 0x2c926a0";
}
// XP2 pending 0x2c926c0
GameCore::FlowDirectionTypes GameCore::Exports::Plot::GetRiverSEFlowDirection() const {
    /* XP2 assembly
    0x2c926c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c926c4: test   rax,rax
    0x2c926c7: je     2c926d1
    0x2c926c9: mov    rdi,rax
    0x2c926cc: jmp    1fb9038 <GameCore::Map::Plot::Instance::GetRiverSEFlowDirection() const@plt>
    0x2c926d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c926d5: jmp    1fb9038 <GameCore::Map::Plot::Instance::GetRiverSEFlowDirection() const@plt>
    */
    throw "TODO: reconstruct 0x2c926c0";
}
// XP2 pending 0x2c926e0
GameCore::FlowDirectionTypes GameCore::Exports::Plot::GetRiverSWFlowDirection() const {
    /* XP2 assembly
    0x2c926e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c926e4: test   rax,rax
    0x2c926e7: je     2c926f1
    0x2c926e9: mov    rdi,rax
    0x2c926ec: jmp    1fb92b8 <GameCore::Map::Plot::Instance::GetRiverSWFlowDirection() const@plt>
    0x2c926f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c926f5: jmp    1fb92b8 <GameCore::Map::Plot::Instance::GetRiverSWFlowDirection() const@plt>
    */
    throw "TODO: reconstruct 0x2c926e0";
}
// XP2 pending 0x2c92700
bool GameCore::Exports::Plot::IsRiverCrossing(GameCore::DirectionTypes eIndex) const {
    /* XP2 assembly
    0x2c92700: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92704: test   rax,rax
    0x2c92707: je     2c92711
    0x2c92709: mov    rdi,rax
    0x2c9270c: jmp    1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2c92711: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92715: jmp    1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c92700";
}
// XP2 pending 0x2c92720
int GameCore::Exports::Plot::GetRiverCrossingCount() const {
    /* XP2 assembly
    0x2c92720: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92724: test   rax,rax
    0x2c92727: je     2c92731
    0x2c92729: mov    rdi,rax
    0x2c9272c: jmp    1fb8970 <GameCore::Map::Plot::Instance::GetRiverCrossingCount() const@plt>
    0x2c92731: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92735: jmp    1fb8970 <GameCore::Map::Plot::Instance::GetRiverCrossingCount() const@plt>
    */
    throw "TODO: reconstruct 0x2c92720";
}
// XP2 pending 0x2c92740
GameCore::ContinentTypes GameCore::Exports::Plot::GetContinentType() const {
    /* XP2 assembly
    0x2c92740: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92744: test   rax,rax
    0x2c92747: je     2c92751
    0x2c92749: mov    rdi,rax
    0x2c9274c: jmp    1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2c92751: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92755: jmp    1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    */
    throw "TODO: reconstruct 0x2c92740";
}
// XP2 pending 0x2c92760
bool GameCore::Exports::Plot::IsCity() const {
    /* XP2 assembly
    0x2c92760: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92764: test   rax,rax
    0x2c92767: je     2c92771
    0x2c92769: mov    rdi,rax
    0x2c9276c: jmp    1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x2c92771: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92775: jmp    1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    */
    throw "TODO: reconstruct 0x2c92760";
}
// XP2 pending 0x2c92780
bool GameCore::Exports::Plot::IsDistrict() const {
    /* XP2 assembly
    0x2c92780: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92784: test   rax,rax
    0x2c92787: je     2c92791
    0x2c92789: mov    rdi,rax
    0x2c9278c: jmp    1e14340 <GameCore::Map::Plot::Instance::IsDistrict() const@plt>
    0x2c92791: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92795: jmp    1e14340 <GameCore::Map::Plot::Instance::IsDistrict() const@plt>
    */
    throw "TODO: reconstruct 0x2c92780";
}
// XP2 pending 0x2c927a0
GameCore::Player::CityID GameCore::Exports::Plot::GetCityID() const {
    /* XP2 assembly
    0x2c927a0: push   rbx
    0x2c927a1: mov    rbx,rdi
    0x2c927a4: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c927a8: test   rdi,rdi
    0x2c927ab: jne    2c927b1
    0x2c927ad: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c927b1: mov    rax,QWORD PTR [rdi]
    0x2c927b4: call   QWORD PTR [rax+0x38]
    0x2c927b7: mov    rdi,rbx
    0x2c927ba: mov    rsi,rax
    0x2c927bd: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2c927c2: mov    rax,rbx
    0x2c927c5: pop    rbx
    0x2c927c6: ret
    */
    throw "TODO: reconstruct 0x2c927a0";
}
// XP2 pending 0x2c927d0
GameCore::Player::DistrictID GameCore::Exports::Plot::GetDistrictID() const {
    /* XP2 assembly
    0x2c927d0: push   rbx
    0x2c927d1: mov    rbx,rdi
    0x2c927d4: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c927d8: test   rdi,rdi
    0x2c927db: jne    2c927e1
    0x2c927dd: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c927e1: mov    rax,QWORD PTR [rdi]
    0x2c927e4: call   QWORD PTR [rax+0x38]
    0x2c927e7: mov    rdi,rbx
    0x2c927ea: mov    rsi,rax
    0x2c927ed: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x2c927f2: mov    rax,rbx
    0x2c927f5: pop    rbx
    0x2c927f6: ret
    */
    throw "TODO: reconstruct 0x2c927d0";
}
// XP2 pending 0x2c92800
bool GameCore::Exports::Plot::IsUnit() const {
    /* XP2 assembly
    0x2c92800: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92804: test   rax,rax
    0x2c92807: je     2c92811
    0x2c92809: mov    rdi,rax
    0x2c9280c: jmp    1fb9690 <GameCore::Map::Plot::Instance::IsUnit() const@plt>
    0x2c92811: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92815: jmp    1fb9690 <GameCore::Map::Plot::Instance::IsUnit() const@plt>
    */
    throw "TODO: reconstruct 0x2c92800";
}
// XP2 pending 0x2c92820
int GameCore::Exports::Plot::GetUnitCount() const {
    /* XP2 assembly
    0x2c92820: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92824: test   rax,rax
    0x2c92827: je     2c92831
    0x2c92829: mov    rdi,rax
    0x2c9282c: jmp    1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x2c92831: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92835: jmp    1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    */
    throw "TODO: reconstruct 0x2c92820";
}
// XP2 pending 0x2c92840
void GameCore::Exports::Plot::FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const {
    /* XP2 assembly
    0x2c92840: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92844: test   rax,rax
    0x2c92847: je     2c92851
    0x2c92849: mov    rdi,rax
    0x2c9284c: jmp    1ef28d0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::TerrainVis1*)@plt>
    0x2c92851: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92855: jmp    1e90ea0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Reflection::TerrainVis1*) const@plt>
    */
    throw "TODO: reconstruct 0x2c92840";
}
// XP2 pending 0x2c92860
void GameCore::Exports::Plot::FillCache(GameCore::Map::Plot::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c92860: mov    rax,QWORD PTR [rdi+0x8]
    0x2c92864: test   rax,rax
    0x2c92867: je     2c92871
    0x2c92869: mov    rdi,rax
    0x2c9286c: jmp    1f5b4c0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Constants1*)@plt>
    0x2c92871: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92875: jmp    1f9bab0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Reflection::Constants1*) const@plt>
    */
    throw "TODO: reconstruct 0x2c92860";
}
// XP2 pending 0x2c92880
void GameCore::Exports::Plot::FillCache(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c92880: mov    rax,rdi
    0x2c92883: mov    rdi,QWORD PTR [rax+0x8]
    0x2c92887: test   rdi,rdi
    0x2c9288a: je     2c92893
    0x2c9288c: xor    edx,edx
    0x2c9288e: jmp    1f69660 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::Variants1*, bool)@plt>
    0x2c92893: mov    rdi,QWORD PTR [rax+0x10]
    0x2c92897: xor    edx,edx
    0x2c92899: jmp    1f8b9b0 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Reflection::Variants1*, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c92880";
}
// XP2 pending 0x2c928a0
void GameCore::Exports::Plot::FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c928a0: mov    rax,rdi
    0x2c928a3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c928a7: test   rdi,rdi
    0x2c928aa: je     2c928b3
    0x2c928ac: xor    edx,edx
    0x2c928ae: jmp    1e4d360 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Reflection::CityAttributes1*, bool)@plt>
    0x2c928b3: mov    rdi,QWORD PTR [rax+0x10]
    0x2c928b7: xor    edx,edx
    0x2c928b9: jmp    1e09e50 <GameCore::Cache::Map::Plot::Instance::Fill(GameCore::Map::Plot::Reflection::CityAttributes1*, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2c928a0";
}
// XP2 pending 0x2c928d0
const GameCore::Interfaces::IPlot1::PropertyMap & GameCore::Exports::Plot::GetDynamicProperties() const {
    /* XP2 assembly
    0x2c928d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c928d4: test   rdi,rdi
    0x2c928d7: je     2c928df
    0x2c928d9: mov    rax,QWORD PTR [rdi]
    0x2c928dc: jmp    QWORD PTR [rax+0x50]
    0x2c928df: lea    rax,[rip+0xf7458a]        # 3c06e70 <GameCore::Exports::ms_kEmptyMap>
    0x2c928e6: ret
    */
    throw "TODO: reconstruct 0x2c928d0";
}
// XP2 pending 0x2c928f0
const GameCore::Interfaces::IPlot1::PropertyMap & GameCore::Exports::Plot::GetDynamicProperties(GameCore::Map::Properties::Types eType) const {
    /* XP2 assembly
    0x2c928f0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c928f4: test   rdi,rdi
    0x2c928f7: je     2c92902
    0x2c928f9: mov    rax,QWORD PTR [rdi]
    0x2c928fc: mov    rax,QWORD PTR [rax+0x58]
    0x2c92900: jmp    rax
    0x2c92902: lea    rax,[rip+0xf74567]        # 3c06e70 <GameCore::Exports::ms_kEmptyMap>
    0x2c92909: ret
    */
    throw "TODO: reconstruct 0x2c928f0";
}
// XP2 pending 0x2c92910
const GameCore::Interfaces::IPlot1::PropertyMap & GameCore::Exports::Plot::GetCachedProperties() const {
    /* XP2 assembly
    0x2c92910: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92914: test   rdi,rdi
    0x2c92917: je     2c9291e
    0x2c92919: jmp    1ef8f30 <GameCore::Cache::Map::Plot::Instance::GetCachedProperties() const@plt>
    0x2c9291e: lea    rax,[rip+0xf7454b]        # 3c06e70 <GameCore::Exports::ms_kEmptyMap>
    0x2c92925: ret
    */
    throw "TODO: reconstruct 0x2c92910";
}
// XP2 pending 0x2c92930
const GameCore::Interfaces::IPlot1::PropertyMap & GameCore::Exports::Plot::GetCachedProperties(uint hKey) const {
    /* XP2 assembly
    0x2c92930: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92934: test   rdi,rdi
    0x2c92937: je     2c9293e
    0x2c92939: jmp    1e53d40 <GameCore::Cache::Map::Plot::Instance::GetCachedProperties(unsigned int) const@plt>
    0x2c9293e: lea    rax,[rip+0xf7452b]        # 3c06e70 <GameCore::Exports::ms_kEmptyMap>
    0x2c92945: ret
    */
    throw "TODO: reconstruct 0x2c92930";
}
// XP2 pending 0x2c92950
void GameCore::Exports::Plot::SetCachedProperties(uint hKey, const GameCore::Interfaces::IPlot1::PropertyMap & kMap) {
    /* XP2 assembly
    0x2c92950: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92954: test   rdi,rdi
    0x2c92957: je     2c9295e
    0x2c92959: jmp    1ecca60 <GameCore::Cache::Map::Plot::Instance::SetCachedProperties(unsigned int, Data::VariantContainer const&)@plt>
    0x2c9295e: ret
    */
    throw "TODO: reconstruct 0x2c92950";
}
// XP2 pending 0x2c92960
void GameCore::Exports::Plot::ClearCachedProperties(uint hKey) {
    /* XP2 assembly
    0x2c92960: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c92964: test   rdi,rdi
    0x2c92967: je     2c9296e
    0x2c92969: jmp    1f65900 <GameCore::Cache::Map::Plot::Instance::ClearCachedProperties(unsigned int)@plt>
    0x2c9296e: ret
    */
    throw "TODO: reconstruct 0x2c92960";
}
// XP2 pending 0x2c928c0
void GameCore::Exports::Plot::Push(lua_State * L) const {
    /* XP2 assembly
    0x2c928c0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c928c4: mov    rdi,rsi
    0x2c928c7: mov    rsi,rax
    0x2c928ca: jmp    1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2c928c0";
}
// XP2 pending 0x2c92070
void GameCore::Exports::Plot::Destroy() {
    /* XP2 assembly
    0x2c92070: jmp    1efa5b0 <GameCore::Exports::Plot::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c92070";
}
// XP2 pending 0x2c929b0
unsigned int GameCore::Exports::Plot::IncrementReference() {
    /* XP2 assembly
    0x2c929b0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c929b3: add    eax,0x1
    0x2c929b6: mov    DWORD PTR [rdi+0x18],eax
    0x2c929b9: ret
    */
    throw "TODO: reconstruct 0x2c929b0";
}
// XP2 pending 0x2c929c0
unsigned int GameCore::Exports::Plot::DecrementReference() {
    /* XP2 assembly
    0x2c929c0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c929c3: cmp    eax,0x1
    0x2c929c6: jne    2c929d5
    0x2c929c8: push   rax
    0x2c929c9: call   1f25c40 <GameCore::Exports::Plot::operator delete(void*)@plt>
    0x2c929ce: xor    eax,eax
    0x2c929d0: add    rsp,0x8
    0x2c929d4: ret
    0x2c929d5: add    eax,0xffffffff
    0x2c929d8: mov    DWORD PTR [rdi+0x18],eax
    0x2c929db: ret
    */
    throw "TODO: reconstruct 0x2c929c0";
}
// XP2 pending 0x2c91f60
void GameCore::Exports::Plot::operator delete(void * p) {
    /* XP2 assembly
    0x2c91f60: push   rax
    0x2c91f61: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c91f66: pop    rax
    0x2c91f67: ret
    0x2c91f68: mov    rdi,rax
    0x2c91f6b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c91f60";
}
// XP2 pending 0x2c91f70
void * GameCore::Exports::Plot::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c91f70: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c91f70";
}
#endif // XP2 scaffold
