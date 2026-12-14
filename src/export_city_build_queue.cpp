
#if 0 // XP2 scaffold
// GameCore::Exports::CityBuildQueue
// XP2 pending 0x2c7a570
GameCore::Exports::CityBuildQueue::CityBuildQueue(GameCore::City::BuildQueue * pkBuildQueue) {
    /* XP2 assembly
    0x2c7a570: push   r14
    0x2c7a572: push   rbx
    0x2c7a573: push   rax
    0x2c7a574: mov    r14,rsi
    0x2c7a577: mov    rbx,rdi
    0x2c7a57a: call   1e9fdf0 <GameCore::Interfaces::ICityBuildQueue1::ICityBuildQueue1()@plt>
    0x2c7a57f: mov    rax,QWORD PTR [rip+0xe9c2b2]        # 3b16838 <vtable for GameCore::Exports::CityBuildQueue+0x2b968>
    0x2c7a586: add    rax,0x10
    0x2c7a58a: mov    QWORD PTR [rbx],rax
    0x2c7a58d: mov    QWORD PTR [rbx+0x8],r14
    0x2c7a591: mov    QWORD PTR [rbx+0x10],0x0
    0x2c7a599: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7a5a0: add    rsp,0x8
    0x2c7a5a4: pop    rbx
    0x2c7a5a5: pop    r14
    0x2c7a5a7: ret
    */
    throw "TODO: reconstruct 0x2c7a570";
}
// XP2 pending 0x2c7a5b0
GameCore::Exports::CityBuildQueue::CityBuildQueue(const GameCore::Cache::City::BuildQueue * pkBuildQueue) {
    /* XP2 assembly
    0x2c7a5b0: push   r14
    0x2c7a5b2: push   rbx
    0x2c7a5b3: push   rax
    0x2c7a5b4: mov    r14,rsi
    0x2c7a5b7: mov    rbx,rdi
    0x2c7a5ba: call   1e9fdf0 <GameCore::Interfaces::ICityBuildQueue1::ICityBuildQueue1()@plt>
    0x2c7a5bf: mov    rax,QWORD PTR [rip+0xe9c272]        # 3b16838 <vtable for GameCore::Exports::CityBuildQueue+0x2b968>
    0x2c7a5c6: add    rax,0x10
    0x2c7a5ca: mov    QWORD PTR [rbx],rax
    0x2c7a5cd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7a5d5: mov    QWORD PTR [rbx+0x10],r14
    0x2c7a5d9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c7a5e0: add    rsp,0x8
    0x2c7a5e4: pop    rbx
    0x2c7a5e5: pop    r14
    0x2c7a5e7: ret
    */
    throw "TODO: reconstruct 0x2c7a5b0";
}
// XP2 pending 0x2c7a5f0
GameCore::Exports::CityBuildQueue::~CityBuildQueue() {
    /* XP2 assembly
    0x2c7a5f0: ret
    */
    throw "TODO: reconstruct 0x2c7a5f0";
}
// XP2 pending 0x2c7a600
void * GameCore::Exports::CityBuildQueue::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7a600: push   r15
    0x2c7a602: push   r14
    0x2c7a604: push   rbx
    0x2c7a605: mov    r15,rdx
    0x2c7a608: mov    rbx,rsi
    0x2c7a60b: mov    r14,rdi
    0x2c7a60e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7a613: mov    rcx,rdx
    0x2c7a616: mov    rdi,rbx
    0x2c7a619: mov    rsi,r15
    0x2c7a61c: mov    rdx,rax
    0x2c7a61f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7a624: test   al,al
    0x2c7a626: jne    2c7a642
    0x2c7a628: call   1e5a280 <GameCore::Interfaces::ICityBuildQueue1::GetInterfaceId()@plt>
    0x2c7a62d: mov    rcx,rdx
    0x2c7a630: mov    rdi,rbx
    0x2c7a633: mov    rsi,r15
    0x2c7a636: mov    rdx,rax
    0x2c7a639: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7a63e: test   al,al
    0x2c7a640: je     2c7a64c
    0x2c7a642: mov    rdi,r14
    0x2c7a645: call   1e20220 <GameCore::Exports::CityBuildQueue::IncrementReference()@plt>
    0x2c7a64a: jmp    2c7a64f
    0x2c7a64c: xor    r14d,r14d
    0x2c7a64f: mov    rax,r14
    0x2c7a652: pop    rbx
    0x2c7a653: pop    r14
    0x2c7a655: pop    r15
    0x2c7a657: ret
    */
    throw "TODO: reconstruct 0x2c7a600";
}
// XP2 pending 0x2c7a670
bool GameCore::Exports::CityBuildQueue::CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2c7a670: push   rbp
    0x2c7a671: push   r15
    0x2c7a673: push   r14
    0x2c7a675: push   rbx
    0x2c7a676: push   rax
    0x2c7a677: mov    r14,r8
    0x2c7a67a: mov    rbx,rcx
    0x2c7a67d: mov    ebp,edx
    0x2c7a67f: mov    DWORD PTR [rsp],esi
    0x2c7a682: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a686: test   rax,rax
    0x2c7a689: je     2c7a6a7
    0x2c7a68b: movzx  edx,bpl
    0x2c7a68f: mov    rdi,rax
    0x2c7a692: mov    rcx,rbx
    0x2c7a695: mov    r8,r14
    0x2c7a698: add    rsp,0x8
    0x2c7a69c: pop    rbx
    0x2c7a69d: pop    r14
    0x2c7a69f: pop    r15
    0x2c7a6a1: pop    rbp
    0x2c7a6a2: jmp    1ecc9a0 <GameCore::City::BuildQueue::CanProduce(GameCore::HashID, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x2c7a6a7: mov    r15,QWORD PTR [rdi+0x10]
    0x2c7a6ab: mov    rdi,rsp
    0x2c7a6ae: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c7a6b3: movzx  edx,bpl
    0x2c7a6b7: mov    rdi,r15
    0x2c7a6ba: mov    esi,eax
    0x2c7a6bc: mov    rcx,rbx
    0x2c7a6bf: mov    r8,r14
    0x2c7a6c2: call   1eddee0 <GameCore::Cache::City::BuildQueue::CanProduce(unsigned int, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x2c7a6c7: add    rsp,0x8
    0x2c7a6cb: pop    rbx
    0x2c7a6cc: pop    r14
    0x2c7a6ce: pop    r15
    0x2c7a6d0: pop    rbp
    0x2c7a6d1: ret
    */
    throw "TODO: reconstruct 0x2c7a670";
}
// XP2 pending 0x2c7a6e0
int GameCore::Exports::CityBuildQueue::GetProductionYield() const {
    /* XP2 assembly
    0x2c7a6e0: push   rbx
    0x2c7a6e1: sub    rsp,0x10
    0x2c7a6e5: mov    rsi,QWORD PTR [rdi+0x8]
    0x2c7a6e9: test   rsi,rsi
    0x2c7a6ec: je     2c7a709
    0x2c7a6ee: lea    rbx,[rsp+0x8]
    0x2c7a6f3: mov    rdi,rbx
    0x2c7a6f6: call   1e2b360 <GameCore::City::BuildQueue::GetProductionYield() const@plt>
    0x2c7a6fb: mov    rdi,rbx
    0x2c7a6fe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c7a703: add    rsp,0x10
    0x2c7a707: pop    rbx
    0x2c7a708: ret
    0x2c7a709: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a70d: add    rsp,0x10
    0x2c7a711: pop    rbx
    0x2c7a712: jmp    1e65d90 <GameCore::Cache::City::BuildQueue::GetProductionYield() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a6e0";
}
// XP2 pending 0x2c7a720
int GameCore::Exports::CityBuildQueue::GetTurnsLeft() const {
    /* XP2 assembly
    0x2c7a720: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a724: test   rax,rax
    0x2c7a727: je     2c7a731
    0x2c7a729: mov    rdi,rax
    0x2c7a72c: jmp    1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x2c7a731: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a735: jmp    1ed2880 <GameCore::Cache::City::BuildQueue::GetTurnsLeft() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a720";
}
// XP2 pending 0x2c7a740
int GameCore::Exports::CityBuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2c7a740: mov    rax,rdi
    0x2c7a743: mov    rdi,QWORD PTR [rax+0x8]
    0x2c7a747: test   rdi,rdi
    0x2c7a74a: je     2c7a753
    0x2c7a74c: xor    edx,edx
    0x2c7a74e: jmp    1f6aa40 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::HashID, unsigned int) const@plt>
    0x2c7a753: mov    rdi,QWORD PTR [rax+0x10]
    0x2c7a757: jmp    1e1e320 <GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a740";
}
// XP2 pending 0x2c7a760
bool GameCore::Exports::CityBuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2c7a760: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a764: test   rax,rax
    0x2c7a767: je     2c7a771
    0x2c7a769: mov    rdi,rax
    0x2c7a76c: jmp    1e2d0e0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::HashID) const@plt>
    0x2c7a771: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a775: jmp    1e0d9c0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::HashID) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a760";
}
// XP2 pending 0x2c7a9e0
bool GameCore::Exports::CityBuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2c7a9e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a9e4: test   rax,rax
    0x2c7a9e7: je     2c7a9f1
    0x2c7a9e9: mov    rdi,rax
    0x2c7a9ec: jmp    1efd630 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::HashID) const@plt>
    0x2c7a9f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a9f5: jmp    1ec9090 <GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::HashID) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a9e0";
}
// XP2 pending 0x2c7aa00
bool GameCore::Exports::CityBuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7aa00: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aa04: test   rax,rax
    0x2c7aa07: je     2c7aa11
    0x2c7aa09: mov    rdi,rax
    0x2c7aa0c: jmp    1e45980 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::BuildingTypes) const@plt>
    0x2c7aa11: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aa15: jmp    1e0b940 <GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aa00";
}
// XP2 pending 0x2c7aa20
bool GameCore::Exports::CityBuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2c7aa20: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aa24: test   rax,rax
    0x2c7aa27: je     2c7aa31
    0x2c7aa29: mov    rdi,rax
    0x2c7aa2c: jmp    1e5b6c0 <GameCore::City::BuildQueue::HasBeenPlaced(GameCore::DistrictTypes) const@plt>
    0x2c7aa31: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aa35: jmp    1f0a360 <GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::DistrictTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aa20";
}
// XP2 pending 0x2c7aa40
int GameCore::Exports::CityBuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2c7aa40: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aa44: test   rax,rax
    0x2c7aa47: je     2c7aa51
    0x2c7aa49: mov    rdi,rax
    0x2c7aa4c: jmp    1e2faa0 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x2c7aa51: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aa55: jmp    1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aa40";
}
// XP2 pending 0x2c7aa60
int GameCore::Exports::CityBuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7aa60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aa64: test   rax,rax
    0x2c7aa67: je     2c7aa71
    0x2c7aa69: mov    rdi,rax
    0x2c7aa6c: jmp    1e40a10 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x2c7aa71: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aa75: jmp    1e26d50 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aa60";
}
// XP2 pending 0x2c7aa80
int GameCore::Exports::CityBuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2c7aa80: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aa84: test   rax,rax
    0x2c7aa87: je     2c7aa91
    0x2c7aa89: mov    rdi,rax
    0x2c7aa8c: jmp    1e0af20 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::DistrictTypes) const@plt>
    0x2c7aa91: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aa95: jmp    1e15270 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::DistrictTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aa80";
}
// XP2 pending 0x2c7a780
bool GameCore::Exports::CityBuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x2c7a780: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a784: test   rax,rax
    0x2c7a787: je     2c7a791
    0x2c7a789: mov    rdi,rax
    0x2c7a78c: jmp    1f6e7b0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x2c7a791: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a795: jmp    1eba1a0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a780";
}
// XP2 pending 0x2c7a7a0
bool GameCore::Exports::CityBuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7a7a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a7a4: test   rax,rax
    0x2c7a7a7: je     2c7a7b1
    0x2c7a7a9: mov    rdi,rax
    0x2c7a7ac: jmp    1e68120 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x2c7a7b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a7b5: jmp    1e31800 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a7a0";
}
// XP2 pending 0x2c7a7c0
bool GameCore::Exports::CityBuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2c7a7c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a7c4: test   rax,rax
    0x2c7a7c7: je     2c7a7d1
    0x2c7a7c9: mov    rdi,rax
    0x2c7a7cc: jmp    1f27f30 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x2c7a7d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a7d5: jmp    1ea0590 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a7c0";
}
// XP2 pending 0x2c7a7e0
bool GameCore::Exports::CityBuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x2c7a7e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a7e4: test   rax,rax
    0x2c7a7e7: je     2c7a7f1
    0x2c7a7e9: mov    rdi,rax
    0x2c7a7ec: jmp    1f85a50 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::ProjectTypes) const@plt>
    0x2c7a7f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a7f5: jmp    1e3c6d0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::ProjectTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a7e0";
}
// XP2 pending 0x2c7a800
int GameCore::Exports::CityBuildQueue::GetPercentComplete(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2c7a800: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a804: test   rax,rax
    0x2c7a807: je     2c7a811
    0x2c7a809: mov    rdi,rax
    0x2c7a80c: jmp    1edfb30 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::HashID) const@plt>
    0x2c7a811: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a815: jmp    1efe370 <GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::HashID) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a800";
}
// XP2 pending 0x2c7a820
int GameCore::Exports::CityBuildQueue::GetPercentComplete(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x2c7a820: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a824: test   rax,rax
    0x2c7a827: je     2c7a831
    0x2c7a829: mov    rdi,rax
    0x2c7a82c: jmp    1ecc8c0 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::UnitTypes) const@plt>
    0x2c7a831: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a835: jmp    1f31850 <GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::UnitTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a820";
}
// XP2 pending 0x2c7a840
int GameCore::Exports::CityBuildQueue::GetPercentComplete(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7a840: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a844: test   rax,rax
    0x2c7a847: je     2c7a851
    0x2c7a849: mov    rdi,rax
    0x2c7a84c: jmp    1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x2c7a851: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a855: jmp    1faec00 <GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a840";
}
// XP2 pending 0x2c7a860
int GameCore::Exports::CityBuildQueue::GetPercentComplete(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2c7a860: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a864: test   rax,rax
    0x2c7a867: je     2c7a871
    0x2c7a869: mov    rdi,rax
    0x2c7a86c: jmp    1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x2c7a871: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a875: jmp    1ebc8d0 <GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a860";
}
// XP2 pending 0x2c7a880
int GameCore::Exports::CityBuildQueue::GetPercentComplete(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x2c7a880: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a884: test   rax,rax
    0x2c7a887: je     2c7a891
    0x2c7a889: mov    rdi,rax
    0x2c7a88c: jmp    1e18240 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::ProjectTypes) const@plt>
    0x2c7a891: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a895: jmp    1ec5410 <GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::ProjectTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a880";
}
// XP2 pending 0x2c7a8a0
int GameCore::Exports::CityBuildQueue::GetProgress(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2c7a8a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a8a4: test   rax,rax
    0x2c7a8a7: je     2c7a8b1
    0x2c7a8a9: mov    rdi,rax
    0x2c7a8ac: jmp    1e0f980 <GameCore::City::BuildQueue::GetProgress(GameCore::HashID) const@plt>
    0x2c7a8b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a8b5: jmp    1f224c0 <GameCore::Cache::City::BuildQueue::GetProductionProgress(GameCore::HashID) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a8a0";
}
// XP2 pending 0x2c7a8c0
int GameCore::Exports::CityBuildQueue::GetProgress(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x2c7a8c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a8c4: test   rax,rax
    0x2c7a8c7: je     2c7a8d1
    0x2c7a8c9: mov    rdi,rax
    0x2c7a8cc: jmp    1e98480 <GameCore::City::BuildQueue::GetProgress(GameCore::UnitTypes) const@plt>
    0x2c7a8d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a8d5: jmp    1ec0d00 <GameCore::Cache::City::BuildQueue::GetUnitProgress(GameCore::UnitTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a8c0";
}
// XP2 pending 0x2c7a8e0
int GameCore::Exports::CityBuildQueue::GetProgress(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2c7a8e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a8e4: test   rax,rax
    0x2c7a8e7: je     2c7a8f1
    0x2c7a8e9: mov    rdi,rax
    0x2c7a8ec: jmp    1ec2b10 <GameCore::City::BuildQueue::GetProgress(GameCore::BuildingTypes) const@plt>
    0x2c7a8f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a8f5: jmp    1ef0560 <GameCore::Cache::City::BuildQueue::GetBuildingProgress(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a8e0";
}
// XP2 pending 0x2c7a900
int GameCore::Exports::CityBuildQueue::GetProgress(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2c7a900: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a904: test   rax,rax
    0x2c7a907: je     2c7a911
    0x2c7a909: mov    rdi,rax
    0x2c7a90c: jmp    1e80870 <GameCore::City::BuildQueue::GetProgress(GameCore::DistrictTypes) const@plt>
    0x2c7a911: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a915: jmp    1f62100 <GameCore::Cache::City::BuildQueue::GetDistrictProgress(GameCore::DistrictTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a900";
}
// XP2 pending 0x2c7a920
int GameCore::Exports::CityBuildQueue::GetProgress(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x2c7a920: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a924: test   rax,rax
    0x2c7a927: je     2c7a931
    0x2c7a929: mov    rdi,rax
    0x2c7a92c: jmp    1f1b860 <GameCore::City::BuildQueue::GetProgress(GameCore::ProjectTypes) const@plt>
    0x2c7a931: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a935: jmp    1e6c5a0 <GameCore::Cache::City::BuildQueue::GetProjectProgress(GameCore::ProjectTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c7a920";
}
// XP2 pending 0x2c7a940
uint GameCore::Exports::CityBuildQueue::GetCurrentProductionTypeHash() const {
    /* XP2 assembly
    0x2c7a940: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a944: test   rax,rax
    0x2c7a947: je     2c7a951
    0x2c7a949: mov    rdi,rax
    0x2c7a94c: jmp    1fae700 <GameCore::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    0x2c7a951: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a955: jmp    1e84f20 <GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a940";
}
// XP2 pending 0x2c7a960
GameCore::BuildingTypes GameCore::Exports::CityBuildQueue::GetCurrentProductionBuilding() const {
    /* XP2 assembly
    0x2c7a960: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a964: test   rax,rax
    0x2c7a967: je     2c7a971
    0x2c7a969: mov    rdi,rax
    0x2c7a96c: jmp    1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x2c7a971: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a975: jmp    1f4c3e0 <GameCore::Cache::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a960";
}
// XP2 pending 0x2c7a980
GameCore::DistrictTypes GameCore::Exports::CityBuildQueue::GetCurrentProductionDistrict() const {
    /* XP2 assembly
    0x2c7a980: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a984: test   rax,rax
    0x2c7a987: je     2c7a991
    0x2c7a989: mov    rdi,rax
    0x2c7a98c: jmp    1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x2c7a991: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a995: jmp    1f80200 <GameCore::Cache::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a980";
}
// XP2 pending 0x2c7a9a0
GameCore::UnitTypes GameCore::Exports::CityBuildQueue::GetCurrentProductionUnit() const {
    /* XP2 assembly
    0x2c7a9a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a9a4: test   rax,rax
    0x2c7a9a7: je     2c7a9b1
    0x2c7a9a9: mov    rdi,rax
    0x2c7a9ac: jmp    1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x2c7a9b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a9b5: jmp    1e841a0 <GameCore::Cache::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a9a0";
}
// XP2 pending 0x2c7a9c0
GameCore::ProjectTypes GameCore::Exports::CityBuildQueue::GetCurrentProductionProject() const {
    /* XP2 assembly
    0x2c7a9c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7a9c4: test   rax,rax
    0x2c7a9c7: je     2c7a9d1
    0x2c7a9c9: mov    rdi,rax
    0x2c7a9cc: jmp    1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x2c7a9d1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7a9d5: jmp    1e07e50 <GameCore::Cache::City::BuildQueue::GetCurrentProductionProject() const@plt>
    */
    throw "TODO: reconstruct 0x2c7a9c0";
}
// XP2 pending 0x2c7aaa0
void GameCore::Exports::CityBuildQueue::FillCache(GameCore::CityBuildQueue::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7aaa0: ret
    */
    throw "TODO: reconstruct 0x2c7aaa0";
}
// XP2 pending 0x2c7aab0
void GameCore::Exports::CityBuildQueue::FillCache(GameCore::CityBuildQueue::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7aab0: ret
    */
    throw "TODO: reconstruct 0x2c7aab0";
}
// XP2 pending 0x2c7aac0
uint GameCore::Exports::CityBuildQueue::GetConstructionLocationListSize() const {
    /* XP2 assembly
    0x2c7aac0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aac4: test   rax,rax
    0x2c7aac7: je     2c7aad1
    0x2c7aac9: mov    rdi,rax
    0x2c7aacc: jmp    1e2a8a0 <GameCore::City::BuildQueue::GetConstructionLocationListSize() const@plt>
    0x2c7aad1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aad5: jmp    1f96bc0 <GameCore::Cache::City::BuildQueue::GetConstructionLocationListSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c7aac0";
}
// XP2 pending 0x2c7aae0
uint GameCore::Exports::CityBuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7aae0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aae4: test   rax,rax
    0x2c7aae7: je     2c7aaf1
    0x2c7aae9: mov    rdi,rax
    0x2c7aaec: jmp    1ec6d20 <GameCore::City::BuildQueue::GetConstructionLocationList(short*, unsigned int) const@plt>
    0x2c7aaf1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7aaf5: jmp    1f39220 <GameCore::Cache::City::BuildQueue::GetConstructionLocationList(short*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aae0";
}
// XP2 pending 0x2c7ab00
uint GameCore::Exports::CityBuildQueue::GetUnitListSize() const {
    /* XP2 assembly
    0x2c7ab00: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ab04: test   rax,rax
    0x2c7ab07: je     2c7ab11
    0x2c7ab09: mov    rdi,rax
    0x2c7ab0c: jmp    1f9d580 <GameCore::City::BuildQueue::GetUnitListSize() const@plt>
    0x2c7ab11: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ab15: jmp    1e7fd50 <GameCore::Cache::City::BuildQueue::GetUnitListSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c7ab00";
}
// XP2 pending 0x2c7ab20
void GameCore::Exports::CityBuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ab20: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ab24: test   rax,rax
    0x2c7ab27: je     2c7ab31
    0x2c7ab29: mov    rdi,rax
    0x2c7ab2c: jmp    1e97e30 <GameCore::City::BuildQueue::GetUnitsProgress(int*, unsigned int) const@plt>
    0x2c7ab31: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ab35: jmp    1ed78d0 <GameCore::Cache::City::BuildQueue::GetUnitsProgress(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7ab20";
}
// XP2 pending 0x2c7ab40
void GameCore::Exports::CityBuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ab40: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ab44: test   rax,rax
    0x2c7ab47: je     2c7ab51
    0x2c7ab49: mov    rdi,rax
    0x2c7ab4c: jmp    1ef5290 <GameCore::City::BuildQueue::GetUnitsCost(int*, unsigned int) const@plt>
    0x2c7ab51: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ab55: jmp    1e60360 <GameCore::Cache::City::BuildQueue::GetUnitsCost(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7ab40";
}
// XP2 pending 0x2c7ab60
uint GameCore::Exports::CityBuildQueue::GetBuildingListSize() const {
    /* XP2 assembly
    0x2c7ab60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ab64: test   rax,rax
    0x2c7ab67: je     2c7ab71
    0x2c7ab69: mov    rdi,rax
    0x2c7ab6c: jmp    1e67d70 <GameCore::City::BuildQueue::GetBuildingListSize() const@plt>
    0x2c7ab71: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ab75: jmp    1e0a040 <GameCore::Cache::City::BuildQueue::GetBuildingListSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c7ab60";
}
// XP2 pending 0x2c7ab80
void GameCore::Exports::CityBuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ab80: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ab84: test   rax,rax
    0x2c7ab87: je     2c7ab91
    0x2c7ab89: mov    rdi,rax
    0x2c7ab8c: jmp    1f9bf10 <GameCore::City::BuildQueue::GetBuildingsProgress(int*, unsigned int) const@plt>
    0x2c7ab91: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ab95: jmp    1f38160 <GameCore::Cache::City::BuildQueue::GetBuildingsProgress(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7ab80";
}
// XP2 pending 0x2c7aba0
void GameCore::Exports::CityBuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7aba0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7aba4: test   rax,rax
    0x2c7aba7: je     2c7abb1
    0x2c7aba9: mov    rdi,rax
    0x2c7abac: jmp    1efd890 <GameCore::City::BuildQueue::GetBuildingsCost(int*, unsigned int) const@plt>
    0x2c7abb1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7abb5: jmp    1f5da90 <GameCore::Cache::City::BuildQueue::GetBuildingsCost(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7aba0";
}
// XP2 pending 0x2c7abc0
uint GameCore::Exports::CityBuildQueue::GetDistrictListSize() const {
    /* XP2 assembly
    0x2c7abc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7abc4: test   rax,rax
    0x2c7abc7: je     2c7abd1
    0x2c7abc9: mov    rdi,rax
    0x2c7abcc: jmp    1f6c6b0 <GameCore::City::BuildQueue::GetDistrictListSize() const@plt>
    0x2c7abd1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7abd5: jmp    1f84c30 <GameCore::Cache::City::BuildQueue::GetDistrictListSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c7abc0";
}
// XP2 pending 0x2c7abe0
void GameCore::Exports::CityBuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7abe0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7abe4: test   rax,rax
    0x2c7abe7: je     2c7abf1
    0x2c7abe9: mov    rdi,rax
    0x2c7abec: jmp    1e1d1c0 <GameCore::City::BuildQueue::GetDistrictsProgress(int*, unsigned int) const@plt>
    0x2c7abf1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7abf5: jmp    1ec31d0 <GameCore::Cache::City::BuildQueue::GetDistrictsProgress(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7abe0";
}
// XP2 pending 0x2c7ac00
void GameCore::Exports::CityBuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ac00: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ac04: test   rax,rax
    0x2c7ac07: je     2c7ac11
    0x2c7ac09: mov    rdi,rax
    0x2c7ac0c: jmp    1f38870 <GameCore::City::BuildQueue::GetDistrictsCost(int*, unsigned int) const@plt>
    0x2c7ac11: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ac15: jmp    1e9fd20 <GameCore::Cache::City::BuildQueue::GetDistrictsCost(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7ac00";
}
// XP2 pending 0x2c7ac20
uint GameCore::Exports::CityBuildQueue::GetProjectListSize() const {
    /* XP2 assembly
    0x2c7ac20: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ac24: test   rax,rax
    0x2c7ac27: je     2c7ac31
    0x2c7ac29: mov    rdi,rax
    0x2c7ac2c: jmp    1e673a0 <GameCore::City::BuildQueue::GetProjectListSize() const@plt>
    0x2c7ac31: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ac35: jmp    1ef4f60 <GameCore::Cache::City::BuildQueue::GetProjectListSize() const@plt>
    */
    throw "TODO: reconstruct 0x2c7ac20";
}
// XP2 pending 0x2c7ac40
void GameCore::Exports::CityBuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ac40: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ac44: test   rax,rax
    0x2c7ac47: je     2c7ac51
    0x2c7ac49: mov    rdi,rax
    0x2c7ac4c: jmp    1e2c120 <GameCore::City::BuildQueue::GetProjectsProgress(int*, unsigned int) const@plt>
    0x2c7ac51: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ac55: jmp    1e7df10 <GameCore::Cache::City::BuildQueue::GetProjectsProgress(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7ac40";
}
// XP2 pending 0x2c7ac60
void GameCore::Exports::CityBuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c7ac60: mov    rax,QWORD PTR [rdi+0x8]
    0x2c7ac64: test   rax,rax
    0x2c7ac67: je     2c7ac71
    0x2c7ac69: mov    rdi,rax
    0x2c7ac6c: jmp    1eccb30 <GameCore::City::BuildQueue::GetProjectsCost(int*, unsigned int) const@plt>
    0x2c7ac71: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c7ac75: jmp    1f81780 <GameCore::Cache::City::BuildQueue::GetProjectsCost(int*, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c7ac60";
}
// XP2 pending 0x2c7a660
void GameCore::Exports::CityBuildQueue::Destroy() {
    /* XP2 assembly
    0x2c7a660: jmp    1f88060 <GameCore::Exports::CityBuildQueue::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7a660";
}
// XP2 pending 0x2c7acc0
unsigned int GameCore::Exports::CityBuildQueue::IncrementReference() {
    /* XP2 assembly
    0x2c7acc0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7acc3: add    eax,0x1
    0x2c7acc6: mov    DWORD PTR [rdi+0x18],eax
    0x2c7acc9: ret
    */
    throw "TODO: reconstruct 0x2c7acc0";
}
// XP2 pending 0x2c7acd0
unsigned int GameCore::Exports::CityBuildQueue::DecrementReference() {
    /* XP2 assembly
    0x2c7acd0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7acd3: cmp    eax,0x1
    0x2c7acd6: jne    2c7ace5
    0x2c7acd8: push   rax
    0x2c7acd9: call   1e7aca0 <GameCore::Exports::CityBuildQueue::operator delete(void*)@plt>
    0x2c7acde: xor    eax,eax
    0x2c7ace0: add    rsp,0x8
    0x2c7ace4: ret
    0x2c7ace5: add    eax,0xffffffff
    0x2c7ace8: mov    DWORD PTR [rdi+0x18],eax
    0x2c7aceb: ret
    */
    throw "TODO: reconstruct 0x2c7acd0";
}
// XP2 pending 0x2c7a550
void GameCore::Exports::CityBuildQueue::operator delete(void * p) {
    /* XP2 assembly
    0x2c7a550: push   rax
    0x2c7a551: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7a556: pop    rax
    0x2c7a557: ret
    0x2c7a558: mov    rdi,rax
    0x2c7a55b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7a550";
}
// XP2 pending 0x2c7a560
void * GameCore::Exports::CityBuildQueue::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7a560: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7a560";
}
#endif // XP2 scaffold
