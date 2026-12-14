
#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>
// XP2 pending 0x2279d80
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d80: xorps  xmm0,xmm0
    0x2279d83: movups XMMWORD PTR [rdi],xmm0
    0x2279d86: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d8e: ret
    */
    throw "TODO: reconstruct 0x2279d80";
}
// XP2 pending 0x2279e60
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279e60: jmp    1f59ff0 <std::__1::__vector_base<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2279e60";
}
// XP2 pending 0x228aef0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> && rhs) {
    /* XP2 assembly
    0x228aef0: push   rbx
    0x228aef1: mov    rbx,rdi
    0x228aef4: cmp    rbx,rsi
    0x228aef7: je     228af01
    0x228aef9: mov    rdi,rbx
    0x228aefc: call   1e746b0 <std::__1::vector<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228af01: mov    rax,rbx
    0x228af04: pop    rbx
    0x228af05: ret
    */
    throw "TODO: reconstruct 0x228aef0";
}
// XP2 pending 0x228ac60
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::push_back(const GameCore::Definition::StartBiasTerrain * ref) {
    /* XP2 assembly
    0x228ac60: push   rax
    0x228ac61: mov    QWORD PTR [rsp],rsi
    0x228ac65: mov    rax,QWORD PTR [rdi+0x8]
    0x228ac69: cmp    rax,QWORD PTR [rdi+0x10]
    0x228ac6d: jae    228ac7d
    0x228ac6f: mov    rcx,QWORD PTR [rsp]
    0x228ac73: mov    QWORD PTR [rax],rcx
    0x228ac76: add    QWORD PTR [rdi+0x8],0x8
    0x228ac7b: pop    rax
    0x228ac7c: ret
    0x228ac7d: mov    rsi,rsp
    0x228ac80: call   1e8b3f0 <void std::__1::vector<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasTerrain const*>(GameCore::Definition::StartBiasTerrain const*&&)@plt>
    0x228ac85: pop    rax
    0x228ac86: ret
    */
    throw "TODO: reconstruct 0x228ac60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>
// XP2 pending 0x227b7b0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7b0: xorps  xmm0,xmm0
    0x227b7b3: movups XMMWORD PTR [rdi],xmm0
    0x227b7b6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7be: ret
    */
    throw "TODO: reconstruct 0x227b7b0";
}
// XP2 pending 0x227b910
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b910: jmp    1e2edf0 <std::__1::__vector_base<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x227b910";
}
// XP2 pending 0x2291d40
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> && rhs) {
    /* XP2 assembly
    0x2291d40: push   rbx
    0x2291d41: mov    rbx,rdi
    0x2291d44: cmp    rbx,rsi
    0x2291d47: je     2291d51
    0x2291d49: mov    rdi,rbx
    0x2291d4c: call   1eaf810 <std::__1::vector<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2291d51: mov    rax,rbx
    0x2291d54: pop    rbx
    0x2291d55: ret
    */
    throw "TODO: reconstruct 0x2291d40";
}
// XP2 pending 0x2291ab0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::push_back(const GameCore::Definition::StartEra * ref) {
    /* XP2 assembly
    0x2291ab0: push   rax
    0x2291ab1: mov    QWORD PTR [rsp],rsi
    0x2291ab5: mov    rax,QWORD PTR [rdi+0x8]
    0x2291ab9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2291abd: jae    2291acd
    0x2291abf: mov    rcx,QWORD PTR [rsp]
    0x2291ac3: mov    QWORD PTR [rax],rcx
    0x2291ac6: add    QWORD PTR [rdi+0x8],0x8
    0x2291acb: pop    rax
    0x2291acc: ret
    0x2291acd: mov    rsi,rsp
    0x2291ad0: call   1e05d70 <void std::__1::vector<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >::__emplace_back_slow_path<GameCore::Definition::StartEra const*>(GameCore::Definition::StartEra const*&&)@plt>
    0x2291ad5: pop    rax
    0x2291ad6: ret
    */
    throw "TODO: reconstruct 0x2291ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>
// XP2 pending 0x227b7a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7a0: xorps  xmm0,xmm0
    0x227b7a3: movups XMMWORD PTR [rdi],xmm0
    0x227b7a6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7ae: ret
    */
    throw "TODO: reconstruct 0x227b7a0";
}
// XP2 pending 0x227b920
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b920: jmp    1f47200 <std::__1::__vector_base<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x227b920";
}
// XP2 pending 0x2291990
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> && rhs) {
    /* XP2 assembly
    0x2291990: push   rbx
    0x2291991: mov    rbx,rdi
    0x2291994: cmp    rbx,rsi
    0x2291997: je     22919a1
    0x2291999: mov    rdi,rbx
    0x229199c: call   1efdfb0 <std::__1::vector<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22919a1: mov    rax,rbx
    0x22919a4: pop    rbx
    0x22919a5: ret
    */
    throw "TODO: reconstruct 0x2291990";
}
// XP2 pending 0x2291700
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::push_back(const GameCore::Definition::StartingBoostedCivic * ref) {
    /* XP2 assembly
    0x2291700: push   rax
    0x2291701: mov    QWORD PTR [rsp],rsi
    0x2291705: mov    rax,QWORD PTR [rdi+0x8]
    0x2291709: cmp    rax,QWORD PTR [rdi+0x10]
    0x229170d: jae    229171d
    0x229170f: mov    rcx,QWORD PTR [rsp]
    0x2291713: mov    QWORD PTR [rax],rcx
    0x2291716: add    QWORD PTR [rdi+0x8],0x8
    0x229171b: pop    rax
    0x229171c: ret
    0x229171d: mov    rsi,rsp
    0x2291720: call   1e0fda0 <void std::__1::vector<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedCivic const*>(GameCore::Definition::StartingBoostedCivic const*&&)@plt>
    0x2291725: pop    rax
    0x2291726: ret
    */
    throw "TODO: reconstruct 0x2291700";
}
// XP2 pending 0x2b2c520
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::begin() const {
    /* XP2 assembly
    0x2b2c520: mov    rax,QWORD PTR [rdi]
    0x2b2c523: ret
    */
    throw "TODO: reconstruct 0x2b2c520";
}
// XP2 pending 0x2b2c530
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::end() const {
    /* XP2 assembly
    0x2b2c530: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c534: ret
    */
    throw "TODO: reconstruct 0x2b2c530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>
// XP2 pending 0x227b7d0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7d0: xorps  xmm0,xmm0
    0x227b7d3: movups XMMWORD PTR [rdi],xmm0
    0x227b7d6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7de: ret
    */
    throw "TODO: reconstruct 0x227b7d0";
}
// XP2 pending 0x227b8f0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b8f0: jmp    1e0b820 <std::__1::__vector_base<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x227b8f0";
}
// XP2 pending 0x2292440
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> && rhs) {
    /* XP2 assembly
    0x2292440: push   rbx
    0x2292441: mov    rbx,rdi
    0x2292444: cmp    rbx,rsi
    0x2292447: je     2292451
    0x2292449: mov    rdi,rbx
    0x229244c: call   1e16260 <std::__1::vector<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2292451: mov    rax,rbx
    0x2292454: pop    rbx
    0x2292455: ret
    */
    throw "TODO: reconstruct 0x2292440";
}
// XP2 pending 0x22921b0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::push_back(const GameCore::Definition::StartingBoostedTechnology * ref) {
    /* XP2 assembly
    0x22921b0: push   rax
    0x22921b1: mov    QWORD PTR [rsp],rsi
    0x22921b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22921b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22921bd: jae    22921cd
    0x22921bf: mov    rcx,QWORD PTR [rsp]
    0x22921c3: mov    QWORD PTR [rax],rcx
    0x22921c6: add    QWORD PTR [rdi+0x8],0x8
    0x22921cb: pop    rax
    0x22921cc: ret
    0x22921cd: mov    rsi,rsp
    0x22921d0: call   1f0e3a0 <void std::__1::vector<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedTechnology const*>(GameCore::Definition::StartingBoostedTechnology const*&&)@plt>
    0x22921d5: pop    rax
    0x22921d6: ret
    */
    throw "TODO: reconstruct 0x22921b0";
}
// XP2 pending 0x2b2c560
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::begin() const {
    /* XP2 assembly
    0x2b2c560: mov    rax,QWORD PTR [rdi]
    0x2b2c563: ret
    */
    throw "TODO: reconstruct 0x2b2c560";
}
// XP2 pending 0x2b2c570
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::end() const {
    /* XP2 assembly
    0x2b2c570: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c574: ret
    */
    throw "TODO: reconstruct 0x2b2c570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>
// XP2 pending 0x2278f10
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f10: xorps  xmm0,xmm0
    0x2278f13: movups XMMWORD PTR [rdi],xmm0
    0x2278f16: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f1e: ret
    */
    throw "TODO: reconstruct 0x2278f10";
}
// XP2 pending 0x2279190
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279190: jmp    1f33980 <std::__1::__vector_base<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2279190";
}
// XP2 pending 0x2286260
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> && rhs) {
    /* XP2 assembly
    0x2286260: push   rbx
    0x2286261: mov    rbx,rdi
    0x2286264: cmp    rbx,rsi
    0x2286267: je     2286271
    0x2286269: mov    rdi,rbx
    0x228626c: call   1f19f60 <std::__1::vector<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2286271: mov    rax,rbx
    0x2286274: pop    rbx
    0x2286275: ret
    */
    throw "TODO: reconstruct 0x2286260";
}
// XP2 pending 0x2285fd0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::push_back(const GameCore::Definition::StartingBuilding * ref) {
    /* XP2 assembly
    0x2285fd0: push   rax
    0x2285fd1: mov    QWORD PTR [rsp],rsi
    0x2285fd5: mov    rax,QWORD PTR [rdi+0x8]
    0x2285fd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2285fdd: jae    2285fed
    0x2285fdf: mov    rcx,QWORD PTR [rsp]
    0x2285fe3: mov    QWORD PTR [rax],rcx
    0x2285fe6: add    QWORD PTR [rdi+0x8],0x8
    0x2285feb: pop    rax
    0x2285fec: ret
    0x2285fed: mov    rsi,rsp
    0x2285ff0: call   1ea3680 <void std::__1::vector<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >::__emplace_back_slow_path<GameCore::Definition::StartingBuilding const*>(GameCore::Definition::StartingBuilding const*&&)@plt>
    0x2285ff5: pop    rax
    0x2285ff6: ret
    */
    throw "TODO: reconstruct 0x2285fd0";
}
// XP2 pending 0x2b2c650
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::begin() const {
    /* XP2 assembly
    0x2b2c650: mov    rax,QWORD PTR [rdi]
    0x2b2c653: ret
    */
    throw "TODO: reconstruct 0x2b2c650";
}
// XP2 pending 0x2b2c660
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::end() const {
    /* XP2 assembly
    0x2b2c660: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c664: ret
    */
    throw "TODO: reconstruct 0x2b2c660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>
// XP2 pending 0x2279ae0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279ae0: jmp    1e3fe40 <std::__1::__vector_base<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2279ae0";
}
// XP2 pending 0x2289530
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> && rhs) {
    /* XP2 assembly
    0x2289530: push   rbx
    0x2289531: mov    rbx,rdi
    0x2289534: cmp    rbx,rsi
    0x2289537: je     2289541
    0x2289539: mov    rdi,rbx
    0x228953c: call   1e01710 <std::__1::vector<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2289541: mov    rax,rbx
    0x2289544: pop    rbx
    0x2289545: ret
    */
    throw "TODO: reconstruct 0x2289530";
}
// XP2 pending 0x22892a0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::push_back(const GameCore::Definition::StartingCivic * ref) {
    /* XP2 assembly
    0x22892a0: push   rax
    0x22892a1: mov    QWORD PTR [rsp],rsi
    0x22892a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22892a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22892ad: jae    22892bd
    0x22892af: mov    rcx,QWORD PTR [rsp]
    0x22892b3: mov    QWORD PTR [rax],rcx
    0x22892b6: add    QWORD PTR [rdi+0x8],0x8
    0x22892bb: pop    rax
    0x22892bc: ret
    0x22892bd: mov    rsi,rsp
    0x22892c0: call   1f81a20 <void std::__1::vector<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >::__emplace_back_slow_path<GameCore::Definition::StartingCivic const*>(GameCore::Definition::StartingCivic const*&&)@plt>
    0x22892c5: pop    rax
    0x22892c6: ret
    */
    throw "TODO: reconstruct 0x22892a0";
}
// XP2 pending 0x2b2c4d0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::begin() const {
    /* XP2 assembly
    0x2b2c4d0: mov    rax,QWORD PTR [rdi]
    0x2b2c4d3: ret
    */
    throw "TODO: reconstruct 0x2b2c4d0";
}
// XP2 pending 0x2b2c4e0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::end() const {
    /* XP2 assembly
    0x2b2c4e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c4e4: ret
    */
    throw "TODO: reconstruct 0x2b2c4e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>
// XP2 pending 0x227b7c0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7c0: xorps  xmm0,xmm0
    0x227b7c3: movups XMMWORD PTR [rdi],xmm0
    0x227b7c6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7ce: ret
    */
    throw "TODO: reconstruct 0x227b7c0";
}
// XP2 pending 0x227b900
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b900: jmp    1ec1ec0 <std::__1::__vector_base<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x227b900";
}
// XP2 pending 0x22920c0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> && rhs) {
    /* XP2 assembly
    0x22920c0: push   rbx
    0x22920c1: mov    rbx,rdi
    0x22920c4: cmp    rbx,rsi
    0x22920c7: je     22920d1
    0x22920c9: mov    rdi,rbx
    0x22920cc: call   1e53580 <std::__1::vector<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22920d1: mov    rax,rbx
    0x22920d4: pop    rbx
    0x22920d5: ret
    */
    throw "TODO: reconstruct 0x22920c0";
}
// XP2 pending 0x2291e30
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::push_back(const GameCore::Definition::StartingGovernment * ref) {
    /* XP2 assembly
    0x2291e30: push   rax
    0x2291e31: mov    QWORD PTR [rsp],rsi
    0x2291e35: mov    rax,QWORD PTR [rdi+0x8]
    0x2291e39: cmp    rax,QWORD PTR [rdi+0x10]
    0x2291e3d: jae    2291e4d
    0x2291e3f: mov    rcx,QWORD PTR [rsp]
    0x2291e43: mov    QWORD PTR [rax],rcx
    0x2291e46: add    QWORD PTR [rdi+0x8],0x8
    0x2291e4b: pop    rax
    0x2291e4c: ret
    0x2291e4d: mov    rsi,rsp
    0x2291e50: call   1ed0740 <void std::__1::vector<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >::__emplace_back_slow_path<GameCore::Definition::StartingGovernment const*>(GameCore::Definition::StartingGovernment const*&&)@plt>
    0x2291e55: pop    rax
    0x2291e56: ret
    */
    throw "TODO: reconstruct 0x2291e30";
}
// XP2 pending 0x2b2c480
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::begin() const {
    /* XP2 assembly
    0x2b2c480: mov    rax,QWORD PTR [rdi]
    0x2b2c483: ret
    */
    throw "TODO: reconstruct 0x2b2c480";
}
// XP2 pending 0x2b2c490
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::end() const {
    /* XP2 assembly
    0x2b2c490: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c494: ret
    */
    throw "TODO: reconstruct 0x2b2c490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>
// XP2 pending 0x22807d0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22807d0: xorps  xmm0,xmm0
    0x22807d3: movups XMMWORD PTR [rdi],xmm0
    0x22807d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22807de: ret
    */
    throw "TODO: reconstruct 0x22807d0";
}
// XP2 pending 0x2280890
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280890: jmp    1fa9f20 <std::__1::__vector_base<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2280890";
}
// XP2 pending 0x2321620
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> && rhs) {
    /* XP2 assembly
    0x2321620: push   rbx
    0x2321621: mov    rbx,rdi
    0x2321624: cmp    rbx,rsi
    0x2321627: je     2321631
    0x2321629: mov    rdi,rbx
    0x232162c: call   1e4b5c0 <std::__1::vector<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >::__move_assign(std::__1::vector<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2321631: mov    rax,rbx
    0x2321634: pop    rbx
    0x2321635: ret
    */
    throw "TODO: reconstruct 0x2321620";
}
// XP2 pending 0x2321390
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::push_back(const GameCore::Definition::StrategyCondition * ref) {
    /* XP2 assembly
    0x2321390: push   rax
    0x2321391: mov    QWORD PTR [rsp],rsi
    0x2321395: mov    rax,QWORD PTR [rdi+0x8]
    0x2321399: cmp    rax,QWORD PTR [rdi+0x10]
    0x232139d: jae    23213ad
    0x232139f: mov    rcx,QWORD PTR [rsp]
    0x23213a3: mov    QWORD PTR [rax],rcx
    0x23213a6: add    QWORD PTR [rdi+0x8],0x8
    0x23213ab: pop    rax
    0x23213ac: ret
    0x23213ad: mov    rsi,rsp
    0x23213b0: call   1f19d00 <void std::__1::vector<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >::__emplace_back_slow_path<GameCore::Definition::StrategyCondition const*>(GameCore::Definition::StrategyCondition const*&&)@plt>
    0x23213b5: pop    rax
    0x23213b6: ret
    */
    throw "TODO: reconstruct 0x2321390";
}
// XP2 pending 0x21dd490
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::begin() const {
    /* XP2 assembly
    0x21dd490: mov    rax,QWORD PTR [rdi]
    0x21dd493: ret
    */
    throw "TODO: reconstruct 0x21dd490";
}
// XP2 pending 0x21dd4a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::end() const {
    /* XP2 assembly
    0x21dd4a0: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd4a4: ret
    */
    throw "TODO: reconstruct 0x21dd4a0";
}
// XP2 pending 0x21dd480
uint32 GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::GetCount() const {
    /* XP2 assembly
    0x21dd480: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd484: sub    rax,QWORD PTR [rdi]
    0x21dd487: shr    rax,0x3
    0x21dd48b: ret
    */
    throw "TODO: reconstruct 0x21dd480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>
// XP2 pending 0x22807e0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22807e0: xorps  xmm0,xmm0
    0x22807e3: movups XMMWORD PTR [rdi],xmm0
    0x22807e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22807ee: ret
    */
    throw "TODO: reconstruct 0x22807e0";
}
// XP2 pending 0x2280880
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280880: jmp    1e8af20 <std::__1::__vector_base<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2280880";
}
// XP2 pending 0x23219a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> && rhs) {
    /* XP2 assembly
    0x23219a0: push   rbx
    0x23219a1: mov    rbx,rdi
    0x23219a4: cmp    rbx,rsi
    0x23219a7: je     23219b1
    0x23219a9: mov    rdi,rbx
    0x23219ac: call   1ef38b0 <std::__1::vector<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >::__move_assign(std::__1::vector<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23219b1: mov    rax,rbx
    0x23219b4: pop    rbx
    0x23219b5: ret
    */
    throw "TODO: reconstruct 0x23219a0";
}
// XP2 pending 0x2321710
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::push_back(const GameCore::Definition::Strategy_Priority * ref) {
    /* XP2 assembly
    0x2321710: push   rax
    0x2321711: mov    QWORD PTR [rsp],rsi
    0x2321715: mov    rax,QWORD PTR [rdi+0x8]
    0x2321719: cmp    rax,QWORD PTR [rdi+0x10]
    0x232171d: jae    232172d
    0x232171f: mov    rcx,QWORD PTR [rsp]
    0x2321723: mov    QWORD PTR [rax],rcx
    0x2321726: add    QWORD PTR [rdi+0x8],0x8
    0x232172b: pop    rax
    0x232172c: ret
    0x232172d: mov    rsi,rsp
    0x2321730: call   1ee1c90 <void std::__1::vector<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_Priority const*>(GameCore::Definition::Strategy_Priority const*&&)@plt>
    0x2321735: pop    rax
    0x2321736: ret
    */
    throw "TODO: reconstruct 0x2321710";
}
// XP2 pending 0x21dd5b0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::begin() const {
    /* XP2 assembly
    0x21dd5b0: mov    rax,QWORD PTR [rdi]
    0x21dd5b3: ret
    */
    throw "TODO: reconstruct 0x21dd5b0";
}
// XP2 pending 0x21dd5c0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::end() const {
    /* XP2 assembly
    0x21dd5c0: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd5c4: ret
    */
    throw "TODO: reconstruct 0x21dd5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>
// XP2 pending 0x22807f0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22807f0: xorps  xmm0,xmm0
    0x22807f3: movups XMMWORD PTR [rdi],xmm0
    0x22807f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22807fe: ret
    */
    throw "TODO: reconstruct 0x22807f0";
}
// XP2 pending 0x2280870
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280870: jmp    1efe7f0 <std::__1::__vector_base<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2280870";
}
// XP2 pending 0x2321db0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> && rhs) {
    /* XP2 assembly
    0x2321db0: push   rbx
    0x2321db1: mov    rbx,rdi
    0x2321db4: cmp    rbx,rsi
    0x2321db7: je     2321dc1
    0x2321db9: mov    rdi,rbx
    0x2321dbc: call   1e78410 <std::__1::vector<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >::__move_assign(std::__1::vector<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2321dc1: mov    rax,rbx
    0x2321dc4: pop    rbx
    0x2321dc5: ret
    */
    throw "TODO: reconstruct 0x2321db0";
}
// XP2 pending 0x2321b20
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::push_back(const GameCore::Definition::Strategy_YieldPriority * ref) {
    /* XP2 assembly
    0x2321b20: push   rax
    0x2321b21: mov    QWORD PTR [rsp],rsi
    0x2321b25: mov    rax,QWORD PTR [rdi+0x8]
    0x2321b29: cmp    rax,QWORD PTR [rdi+0x10]
    0x2321b2d: jae    2321b3d
    0x2321b2f: mov    rcx,QWORD PTR [rsp]
    0x2321b33: mov    QWORD PTR [rax],rcx
    0x2321b36: add    QWORD PTR [rdi+0x8],0x8
    0x2321b3b: pop    rax
    0x2321b3c: ret
    0x2321b3d: mov    rsi,rsp
    0x2321b40: call   1e84d50 <void std::__1::vector<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_YieldPriority const*>(GameCore::Definition::Strategy_YieldPriority const*&&)@plt>
    0x2321b45: pop    rax
    0x2321b46: ret
    */
    throw "TODO: reconstruct 0x2321b20";
}
// XP2 pending 0x21dd550
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::begin() const {
    /* XP2 assembly
    0x21dd550: mov    rax,QWORD PTR [rdi]
    0x21dd553: ret
    */
    throw "TODO: reconstruct 0x21dd550";
}
// XP2 pending 0x21dd560
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::end() const {
    /* XP2 assembly
    0x21dd560: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd564: ret
    */
    throw "TODO: reconstruct 0x21dd560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>
// XP2 pending 0x227b7e0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7e0: xorps  xmm0,xmm0
    0x227b7e3: movups XMMWORD PTR [rdi],xmm0
    0x227b7e6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7ee: ret
    */
    throw "TODO: reconstruct 0x227b7e0";
}
// XP2 pending 0x227b8e0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b8e0: jmp    1ee7710 <std::__1::__vector_base<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x227b8e0";
}
// XP2 pending 0x2292760
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> && rhs) {
    /* XP2 assembly
    0x2292760: push   rbx
    0x2292761: mov    rbx,rdi
    0x2292764: cmp    rbx,rsi
    0x2292767: je     2292771
    0x2292769: mov    rdi,rbx
    0x229276c: call   1e327a0 <std::__1::vector<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >::__move_assign(std::__1::vector<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2292771: mov    rax,rbx
    0x2292774: pop    rbx
    0x2292775: ret
    */
    throw "TODO: reconstruct 0x2292760";
}
// XP2 pending 0x22924e0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::push_back(const GameCore::Definition::Technology * ref) {
    /* XP2 assembly
    0x22924e0: push   rax
    0x22924e1: mov    QWORD PTR [rsp],rsi
    0x22924e5: mov    rax,QWORD PTR [rdi+0x8]
    0x22924e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22924ed: jae    22924fd
    0x22924ef: mov    rcx,QWORD PTR [rsp]
    0x22924f3: mov    QWORD PTR [rax],rcx
    0x22924f6: add    QWORD PTR [rdi+0x8],0x8
    0x22924fb: pop    rax
    0x22924fc: ret
    0x22924fd: mov    rsi,rsp
    0x2292500: call   1f30560 <void std::__1::vector<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >::__emplace_back_slow_path<GameCore::Definition::Technology const*>(GameCore::Definition::Technology const*&&)@plt>
    0x2292505: pop    rax
    0x2292506: ret
    */
    throw "TODO: reconstruct 0x22924e0";
}
// XP2 pending 0x20dfce0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::begin() const {
    /* XP2 assembly
    0x20dfce0: mov    rax,QWORD PTR [rdi]
    0x20dfce3: ret
    */
    throw "TODO: reconstruct 0x20dfce0";
}
// XP2 pending 0x20dfcf0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::end() const {
    /* XP2 assembly
    0x20dfcf0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfcf4: ret
    */
    throw "TODO: reconstruct 0x20dfcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>
// XP2 pending 0x2280b80
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280b80: jmp    1e241d0 <std::__1::__vector_base<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2280b80";
}
// XP2 pending 0x2322690
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> && rhs) {
    /* XP2 assembly
    0x2322690: push   rbx
    0x2322691: mov    rbx,rdi
    0x2322694: cmp    rbx,rsi
    0x2322697: je     23226a1
    0x2322699: mov    rdi,rbx
    0x232269c: call   1ec5320 <std::__1::vector<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >::__move_assign(std::__1::vector<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23226a1: mov    rax,rbx
    0x23226a4: pop    rbx
    0x23226a5: ret
    */
    throw "TODO: reconstruct 0x2322690";
}
// XP2 pending 0x2322400
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::push_back(const GameCore::Definition::TechnologyPrereq * ref) {
    /* XP2 assembly
    0x2322400: push   rax
    0x2322401: mov    QWORD PTR [rsp],rsi
    0x2322405: mov    rax,QWORD PTR [rdi+0x8]
    0x2322409: cmp    rax,QWORD PTR [rdi+0x10]
    0x232240d: jae    232241d
    0x232240f: mov    rcx,QWORD PTR [rsp]
    0x2322413: mov    QWORD PTR [rax],rcx
    0x2322416: add    QWORD PTR [rdi+0x8],0x8
    0x232241b: pop    rax
    0x232241c: ret
    0x232241d: mov    rsi,rsp
    0x2322420: call   1f94e70 <void std::__1::vector<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >::__emplace_back_slow_path<GameCore::Definition::TechnologyPrereq const*>(GameCore::Definition::TechnologyPrereq const*&&)@plt>
    0x2322425: pop    rax
    0x2322426: ret
    */
    throw "TODO: reconstruct 0x2322400";
}
// XP2 pending 0x252ad30
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::begin() const {
    /* XP2 assembly
    0x252ad30: mov    rax,QWORD PTR [rdi]
    0x252ad33: ret
    */
    throw "TODO: reconstruct 0x252ad30";
}
// XP2 pending 0x252ad40
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::end() const {
    /* XP2 assembly
    0x252ad40: mov    rax,QWORD PTR [rdi+0x8]
    0x252ad44: ret
    */
    throw "TODO: reconstruct 0x252ad40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>
// XP2 pending 0x2278f30
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f30: xorps  xmm0,xmm0
    0x2278f33: movups XMMWORD PTR [rdi],xmm0
    0x2278f36: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f3e: ret
    */
    throw "TODO: reconstruct 0x2278f30";
}
// XP2 pending 0x2279160
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279160: jmp    1f33d70 <std::__1::__vector_base<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2279160";
}
// XP2 pending 0x2286900
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> && rhs) {
    /* XP2 assembly
    0x2286900: push   rbx
    0x2286901: mov    rbx,rdi
    0x2286904: cmp    rbx,rsi
    0x2286907: je     2286911
    0x2286909: mov    rdi,rbx
    0x228690c: call   1f73270 <std::__1::vector<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2286911: mov    rax,rbx
    0x2286914: pop    rbx
    0x2286915: ret
    */
    throw "TODO: reconstruct 0x2286900";
}
// XP2 pending 0x2286680
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::push_back(const GameCore::Definition::Terrain * ref) {
    /* XP2 assembly
    0x2286680: push   rax
    0x2286681: mov    QWORD PTR [rsp],rsi
    0x2286685: mov    rax,QWORD PTR [rdi+0x8]
    0x2286689: cmp    rax,QWORD PTR [rdi+0x10]
    0x228668d: jae    228669d
    0x228668f: mov    rcx,QWORD PTR [rsp]
    0x2286693: mov    QWORD PTR [rax],rcx
    0x2286696: add    QWORD PTR [rdi+0x8],0x8
    0x228669b: pop    rax
    0x228669c: ret
    0x228669d: mov    rsi,rsp
    0x22866a0: call   1f1e990 <void std::__1::vector<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >::__emplace_back_slow_path<GameCore::Definition::Terrain const*>(GameCore::Definition::Terrain const*&&)@plt>
    0x22866a5: pop    rax
    0x22866a6: ret
    */
    throw "TODO: reconstruct 0x2286680";
}
// XP2 pending 0x2d19c50
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::begin() const {
    /* XP2 assembly
    0x2d19c50: mov    rax,QWORD PTR [rdi]
    0x2d19c53: ret
    */
    throw "TODO: reconstruct 0x2d19c50";
}
// XP2 pending 0x2d19c60
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::end() const {
    /* XP2 assembly
    0x2d19c60: mov    rax,QWORD PTR [rdi+0x8]
    0x2d19c64: ret
    */
    throw "TODO: reconstruct 0x2d19c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>
// XP2 pending 0x2280ce0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280ce0: xorps  xmm0,xmm0
    0x2280ce3: movups XMMWORD PTR [rdi],xmm0
    0x2280ce6: mov    QWORD PTR [rdi+0x10],0x0
    0x2280cee: ret
    */
    throw "TODO: reconstruct 0x2280ce0";
}
// XP2 pending 0x2280da0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280da0: jmp    1f62420 <std::__1::__vector_base<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2280da0";
}
// XP2 pending 0x2322ee0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> && rhs) {
    /* XP2 assembly
    0x2322ee0: push   rbx
    0x2322ee1: mov    rbx,rdi
    0x2322ee4: cmp    rbx,rsi
    0x2322ee7: je     2322ef1
    0x2322ee9: mov    rdi,rbx
    0x2322eec: call   1f1b4b0 <std::__1::vector<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >::__move_assign(std::__1::vector<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2322ef1: mov    rax,rbx
    0x2322ef4: pop    rbx
    0x2322ef5: ret
    */
    throw "TODO: reconstruct 0x2322ee0";
}
// XP2 pending 0x2322c50
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::push_back(const GameCore::Definition::TerrainClass * ref) {
    /* XP2 assembly
    0x2322c50: push   rax
    0x2322c51: mov    QWORD PTR [rsp],rsi
    0x2322c55: mov    rax,QWORD PTR [rdi+0x8]
    0x2322c59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2322c5d: jae    2322c6d
    0x2322c5f: mov    rcx,QWORD PTR [rsp]
    0x2322c63: mov    QWORD PTR [rax],rcx
    0x2322c66: add    QWORD PTR [rdi+0x8],0x8
    0x2322c6b: pop    rax
    0x2322c6c: ret
    0x2322c6d: mov    rsi,rsp
    0x2322c70: call   1f746d0 <void std::__1::vector<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >::__emplace_back_slow_path<GameCore::Definition::TerrainClass const*>(GameCore::Definition::TerrainClass const*&&)@plt>
    0x2322c75: pop    rax
    0x2322c76: ret
    */
    throw "TODO: reconstruct 0x2322c50";
}
// XP2 pending 0x2427280
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::begin() const {
    /* XP2 assembly
    0x2427280: mov    rax,QWORD PTR [rdi]
    0x2427283: ret
    */
    throw "TODO: reconstruct 0x2427280";
}
// XP2 pending 0x2427290
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::end() const {
    /* XP2 assembly
    0x2427290: mov    rax,QWORD PTR [rdi+0x8]
    0x2427294: ret
    */
    throw "TODO: reconstruct 0x2427290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>
// XP2 pending 0x2281e50
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281e50: xorps  xmm0,xmm0
    0x2281e53: movups XMMWORD PTR [rdi],xmm0
    0x2281e56: mov    QWORD PTR [rdi+0x10],0x0
    0x2281e5e: ret
    */
    throw "TODO: reconstruct 0x2281e50";
}
// XP2 pending 0x2281ee0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281ee0: jmp    1f3e9e0 <std::__1::__vector_base<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2281ee0";
}
// XP2 pending 0x2325b80
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> && rhs) {
    /* XP2 assembly
    0x2325b80: push   rbx
    0x2325b81: mov    rbx,rdi
    0x2325b84: cmp    rbx,rsi
    0x2325b87: je     2325b91
    0x2325b89: mov    rdi,rbx
    0x2325b8c: call   1e79ac0 <std::__1::vector<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2325b91: mov    rax,rbx
    0x2325b94: pop    rbx
    0x2325b95: ret
    */
    throw "TODO: reconstruct 0x2325b80";
}
// XP2 pending 0x2325900
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange>::push_back(const GameCore::Definition::Terrain_YieldChange * ref) {
    /* XP2 assembly
    0x2325900: push   rax
    0x2325901: mov    QWORD PTR [rsp],rsi
    0x2325905: mov    rax,QWORD PTR [rdi+0x8]
    0x2325909: cmp    rax,QWORD PTR [rdi+0x10]
    0x232590d: jae    232591d
    0x232590f: mov    rcx,QWORD PTR [rsp]
    0x2325913: mov    QWORD PTR [rax],rcx
    0x2325916: add    QWORD PTR [rdi+0x8],0x8
    0x232591b: pop    rax
    0x232591c: ret
    0x232591d: mov    rsi,rsp
    0x2325920: call   1e357c0 <void std::__1::vector<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Terrain_YieldChange const*>(GameCore::Definition::Terrain_YieldChange const*&&)@plt>
    0x2325925: pop    rax
    0x2325926: ret
    */
    throw "TODO: reconstruct 0x2325900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>
// XP2 pending 0x2278170
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278170: xorps  xmm0,xmm0
    0x2278173: movups XMMWORD PTR [rdi],xmm0
    0x2278176: mov    QWORD PTR [rdi+0x10],0x0
    0x227817e: ret
    */
    throw "TODO: reconstruct 0x2278170";
}
// XP2 pending 0x2278210
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278210: jmp    1e1e340 <std::__1::__vector_base<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2278210";
}
// XP2 pending 0x2282c50
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> && rhs) {
    /* XP2 assembly
    0x2282c50: push   rbx
    0x2282c51: mov    rbx,rdi
    0x2282c54: cmp    rbx,rsi
    0x2282c57: je     2282c61
    0x2282c59: mov    rdi,rbx
    0x2282c5c: call   1e2d680 <std::__1::vector<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >::__move_assign(std::__1::vector<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2282c61: mov    rax,rbx
    0x2282c64: pop    rbx
    0x2282c65: ret
    */
    throw "TODO: reconstruct 0x2282c50";
}
// XP2 pending 0x22829c0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::push_back(const GameCore::Definition::Trait * ref) {
    /* XP2 assembly
    0x22829c0: push   rax
    0x22829c1: mov    QWORD PTR [rsp],rsi
    0x22829c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22829c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22829cd: jae    22829dd
    0x22829cf: mov    rcx,QWORD PTR [rsp]
    0x22829d3: mov    QWORD PTR [rax],rcx
    0x22829d6: add    QWORD PTR [rdi+0x8],0x8
    0x22829db: pop    rax
    0x22829dc: ret
    0x22829dd: mov    rsi,rsp
    0x22829e0: call   1ef4080 <void std::__1::vector<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >::__emplace_back_slow_path<GameCore::Definition::Trait const*>(GameCore::Definition::Trait const*&&)@plt>
    0x22829e5: pop    rax
    0x22829e6: ret
    */
    throw "TODO: reconstruct 0x22829c0";
}
// XP2 pending 0x2915660
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::begin() const {
    /* XP2 assembly
    0x2915660: mov    rax,QWORD PTR [rdi]
    0x2915663: ret
    */
    throw "TODO: reconstruct 0x2915660";
}
// XP2 pending 0x2915670
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::end() const {
    /* XP2 assembly
    0x2915670: mov    rax,QWORD PTR [rdi+0x8]
    0x2915674: ret
    */
    throw "TODO: reconstruct 0x2915670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>
// XP2 pending 0x2280ed0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280ed0: xorps  xmm0,xmm0
    0x2280ed3: movups XMMWORD PTR [rdi],xmm0
    0x2280ed6: mov    QWORD PTR [rdi+0x10],0x0
    0x2280ede: ret
    */
    throw "TODO: reconstruct 0x2280ed0";
}
// XP2 pending 0x2280f40
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280f40: jmp    1fb8150 <std::__1::__vector_base<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2280f40";
}
// XP2 pending 0x23235f0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> && rhs) {
    /* XP2 assembly
    0x23235f0: push   rbx
    0x23235f1: mov    rbx,rdi
    0x23235f4: cmp    rbx,rsi
    0x23235f7: je     2323601
    0x23235f9: mov    rdi,rbx
    0x23235fc: call   1e74600 <std::__1::vector<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >::__move_assign(std::__1::vector<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323601: mov    rax,rbx
    0x2323604: pop    rbx
    0x2323605: ret
    */
    throw "TODO: reconstruct 0x23235f0";
}
// XP2 pending 0x2323360
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::push_back(const GameCore::Definition::TraitModifier * ref) {
    /* XP2 assembly
    0x2323360: push   rax
    0x2323361: mov    QWORD PTR [rsp],rsi
    0x2323365: mov    rax,QWORD PTR [rdi+0x8]
    0x2323369: cmp    rax,QWORD PTR [rdi+0x10]
    0x232336d: jae    232337d
    0x232336f: mov    rcx,QWORD PTR [rsp]
    0x2323373: mov    QWORD PTR [rax],rcx
    0x2323376: add    QWORD PTR [rdi+0x8],0x8
    0x232337b: pop    rax
    0x232337c: ret
    0x232337d: mov    rsi,rsp
    0x2323380: call   1ecf020 <void std::__1::vector<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >::__emplace_back_slow_path<GameCore::Definition::TraitModifier const*>(GameCore::Definition::TraitModifier const*&&)@plt>
    0x2323385: pop    rax
    0x2323386: ret
    */
    throw "TODO: reconstruct 0x2323360";
}
// XP2 pending 0x2915690
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::begin() const {
    /* XP2 assembly
    0x2915690: mov    rax,QWORD PTR [rdi]
    0x2915693: ret
    */
    throw "TODO: reconstruct 0x2915690";
}
// XP2 pending 0x29156a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::end() const {
    /* XP2 assembly
    0x29156a0: mov    rax,QWORD PTR [rdi+0x8]
    0x29156a4: ret
    */
    throw "TODO: reconstruct 0x29156a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>
// XP2 pending 0x2278b30
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278b30: xorps  xmm0,xmm0
    0x2278b33: movups XMMWORD PTR [rdi],xmm0
    0x2278b36: mov    QWORD PTR [rdi+0x10],0x0
    0x2278b3e: ret
    */
    throw "TODO: reconstruct 0x2278b30";
}
// XP2 pending 0x2278b90
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278b90: jmp    1e307a0 <std::__1::__vector_base<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2278b90";
}
// XP2 pending 0x2283fc0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> && rhs) {
    /* XP2 assembly
    0x2283fc0: push   rbx
    0x2283fc1: mov    rbx,rdi
    0x2283fc4: cmp    rbx,rsi
    0x2283fc7: je     2283fd1
    0x2283fc9: mov    rdi,rbx
    0x2283fcc: call   1e46650 <std::__1::vector<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >::__move_assign(std::__1::vector<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2283fd1: mov    rax,rbx
    0x2283fd4: pop    rbx
    0x2283fd5: ret
    */
    throw "TODO: reconstruct 0x2283fc0";
}
// XP2 pending 0x2283d40
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::push_back(const GameCore::Definition::TriggeredBehaviorTree * ref) {
    /* XP2 assembly
    0x2283d40: push   rax
    0x2283d41: mov    QWORD PTR [rsp],rsi
    0x2283d45: mov    rax,QWORD PTR [rdi+0x8]
    0x2283d49: cmp    rax,QWORD PTR [rdi+0x10]
    0x2283d4d: jae    2283d5d
    0x2283d4f: mov    rcx,QWORD PTR [rsp]
    0x2283d53: mov    QWORD PTR [rax],rcx
    0x2283d56: add    QWORD PTR [rdi+0x8],0x8
    0x2283d5b: pop    rax
    0x2283d5c: ret
    0x2283d5d: mov    rsi,rsp
    0x2283d60: call   1fa2580 <void std::__1::vector<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >::__emplace_back_slow_path<GameCore::Definition::TriggeredBehaviorTree const*>(GameCore::Definition::TriggeredBehaviorTree const*&&)@plt>
    0x2283d65: pop    rax
    0x2283d66: ret
    */
    throw "TODO: reconstruct 0x2283d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>
// XP2 pending 0x2281440
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281440: xorps  xmm0,xmm0
    0x2281443: movups XMMWORD PTR [rdi],xmm0
    0x2281446: mov    QWORD PTR [rdi+0x10],0x0
    0x228144e: ret
    */
    throw "TODO: reconstruct 0x2281440";
}
// XP2 pending 0x22814b0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22814b0: jmp    1f553a0 <std::__1::__vector_base<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22814b0";
}
// XP2 pending 0x2324c90
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> && rhs) {
    /* XP2 assembly
    0x2324c90: push   rbx
    0x2324c91: mov    rbx,rdi
    0x2324c94: cmp    rbx,rsi
    0x2324c97: je     2324ca1
    0x2324c99: mov    rdi,rbx
    0x2324c9c: call   1fa4010 <std::__1::vector<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2324ca1: mov    rax,rbx
    0x2324ca4: pop    rbx
    0x2324ca5: ret
    */
    throw "TODO: reconstruct 0x2324c90";
}
// XP2 pending 0x2324a00
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::push_back(const GameCore::Definition::UnitAbilityModifier * ref) {
    /* XP2 assembly
    0x2324a00: push   rax
    0x2324a01: mov    QWORD PTR [rsp],rsi
    0x2324a05: mov    rax,QWORD PTR [rdi+0x8]
    0x2324a09: cmp    rax,QWORD PTR [rdi+0x10]
    0x2324a0d: jae    2324a1d
    0x2324a0f: mov    rcx,QWORD PTR [rsp]
    0x2324a13: mov    QWORD PTR [rax],rcx
    0x2324a16: add    QWORD PTR [rdi+0x8],0x8
    0x2324a1b: pop    rax
    0x2324a1c: ret
    0x2324a1d: mov    rsi,rsp
    0x2324a20: call   1edf850 <void std::__1::vector<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >::__emplace_back_slow_path<GameCore::Definition::UnitAbilityModifier const*>(GameCore::Definition::UnitAbilityModifier const*&&)@plt>
    0x2324a25: pop    rax
    0x2324a26: ret
    */
    throw "TODO: reconstruct 0x2324a00";
}
// XP2 pending 0x20dfbd0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::begin() const {
    /* XP2 assembly
    0x20dfbd0: mov    rax,QWORD PTR [rdi]
    0x20dfbd3: ret
    */
    throw "TODO: reconstruct 0x20dfbd0";
}
// XP2 pending 0x20dfbe0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::end() const {
    /* XP2 assembly
    0x20dfbe0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfbe4: ret
    */
    throw "TODO: reconstruct 0x20dfbe0";
}
// XP2 pending 0x20dfbc0
uint32 GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::GetCount() const {
    /* XP2 assembly
    0x20dfbc0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfbc4: sub    rax,QWORD PTR [rdi]
    0x20dfbc7: shr    rax,0x3
    0x20dfbcb: ret
    */
    throw "TODO: reconstruct 0x20dfbc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>
// XP2 pending 0x2281190
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281190: xorps  xmm0,xmm0
    0x2281193: movups XMMWORD PTR [rdi],xmm0
    0x2281196: mov    QWORD PTR [rdi+0x10],0x0
    0x228119e: ret
    */
    throw "TODO: reconstruct 0x2281190";
}
// XP2 pending 0x22813b0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22813b0: jmp    1e9d490 <std::__1::__vector_base<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22813b0";
}
// XP2 pending 0x2323b50
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> && rhs) {
    /* XP2 assembly
    0x2323b50: push   rbx
    0x2323b51: mov    rbx,rdi
    0x2323b54: cmp    rbx,rsi
    0x2323b57: je     2323b61
    0x2323b59: mov    rdi,rbx
    0x2323b5c: call   1fa4ff0 <std::__1::vector<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323b61: mov    rax,rbx
    0x2323b64: pop    rbx
    0x2323b65: ret
    */
    throw "TODO: reconstruct 0x2323b50";
}
// XP2 pending 0x23238c0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::push_back(const GameCore::Definition::UnitAiInfo * ref) {
    /* XP2 assembly
    0x23238c0: push   rax
    0x23238c1: mov    QWORD PTR [rsp],rsi
    0x23238c5: mov    rax,QWORD PTR [rdi+0x8]
    0x23238c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23238cd: jae    23238dd
    0x23238cf: mov    rcx,QWORD PTR [rsp]
    0x23238d3: mov    QWORD PTR [rax],rcx
    0x23238d6: add    QWORD PTR [rdi+0x8],0x8
    0x23238db: pop    rax
    0x23238dc: ret
    0x23238dd: mov    rsi,rsp
    0x23238e0: call   1ea8e30 <void std::__1::vector<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >::__emplace_back_slow_path<GameCore::Definition::UnitAiInfo const*>(GameCore::Definition::UnitAiInfo const*&&)@plt>
    0x23238e5: pop    rax
    0x23238e6: ret
    */
    throw "TODO: reconstruct 0x23238c0";
}
// XP2 pending 0x2166990
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const {
    /* XP2 assembly
    0x2166990: mov    rax,QWORD PTR [rdi]
    0x2166993: ret
    */
    throw "TODO: reconstruct 0x2166990";
}
// XP2 pending 0x21669a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const {
    /* XP2 assembly
    0x21669a0: mov    rax,QWORD PTR [rdi+0x8]
    0x21669a4: ret
    */
    throw "TODO: reconstruct 0x21669a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>
// XP2 pending 0x22811b0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22811b0: xorps  xmm0,xmm0
    0x22811b3: movups XMMWORD PTR [rdi],xmm0
    0x22811b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22811be: ret
    */
    throw "TODO: reconstruct 0x22811b0";
}
// XP2 pending 0x22813a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22813a0: jmp    1f05a30 <std::__1::__vector_base<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22813a0";
}
// XP2 pending 0x2324280
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> && rhs) {
    /* XP2 assembly
    0x2324280: push   rbx
    0x2324281: mov    rbx,rdi
    0x2324284: cmp    rbx,rsi
    0x2324287: je     2324291
    0x2324289: mov    rdi,rbx
    0x232428c: call   1e1c8e0 <std::__1::vector<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2324291: mov    rax,rbx
    0x2324294: pop    rbx
    0x2324295: ret
    */
    throw "TODO: reconstruct 0x2324280";
}
// XP2 pending 0x2323ff0
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::push_back(const GameCore::Definition::UnitCapture * ref) {
    /* XP2 assembly
    0x2323ff0: push   rax
    0x2323ff1: mov    QWORD PTR [rsp],rsi
    0x2323ff5: mov    rax,QWORD PTR [rdi+0x8]
    0x2323ff9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2323ffd: jae    232400d
    0x2323fff: mov    rcx,QWORD PTR [rsp]
    0x2324003: mov    QWORD PTR [rax],rcx
    0x2324006: add    QWORD PTR [rdi+0x8],0x8
    0x232400b: pop    rax
    0x232400c: ret
    0x232400d: mov    rsi,rsp
    0x2324010: call   1f4b160 <void std::__1::vector<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >::__emplace_back_slow_path<GameCore::Definition::UnitCapture const*>(GameCore::Definition::UnitCapture const*&&)@plt>
    0x2324015: pop    rax
    0x2324016: ret
    */
    throw "TODO: reconstruct 0x2323ff0";
}
// XP2 pending 0x21d65c0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::begin() const {
    /* XP2 assembly
    0x21d65c0: mov    rax,QWORD PTR [rdi]
    0x21d65c3: ret
    */
    throw "TODO: reconstruct 0x21d65c0";
}
// XP2 pending 0x21d65d0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::end() const {
    /* XP2 assembly
    0x21d65d0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d65d4: ret
    */
    throw "TODO: reconstruct 0x21d65d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>
// XP2 pending 0x22818a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22818a0: xorps  xmm0,xmm0
    0x22818a3: movups XMMWORD PTR [rdi],xmm0
    0x22818a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22818ae: ret
    */
    throw "TODO: reconstruct 0x22818a0";
}
// XP2 pending 0x2281910
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281910: jmp    1f3ae90 <std::__1::__vector_base<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2281910";
}
// XP2 pending 0x2325580
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> && rhs) {
    /* XP2 assembly
    0x2325580: push   rbx
    0x2325581: mov    rbx,rdi
    0x2325584: cmp    rbx,rsi
    0x2325587: je     2325591
    0x2325589: mov    rdi,rbx
    0x232558c: call   1fa3550 <std::__1::vector<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2325591: mov    rax,rbx
    0x2325594: pop    rbx
    0x2325595: ret
    */
    throw "TODO: reconstruct 0x2325580";
}
// XP2 pending 0x2325300
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>::push_back(const GameCore::Definition::UnitPromotion * ref) {
    /* XP2 assembly
    0x2325300: push   rax
    0x2325301: mov    QWORD PTR [rsp],rsi
    0x2325305: mov    rax,QWORD PTR [rdi+0x8]
    0x2325309: cmp    rax,QWORD PTR [rdi+0x10]
    0x232530d: jae    232531d
    0x232530f: mov    rcx,QWORD PTR [rsp]
    0x2325313: mov    QWORD PTR [rax],rcx
    0x2325316: add    QWORD PTR [rdi+0x8],0x8
    0x232531b: pop    rax
    0x232531c: ret
    0x232531d: mov    rsi,rsp
    0x2325320: call   1ef4a30 <void std::__1::vector<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotion const*>(GameCore::Definition::UnitPromotion const*&&)@plt>
    0x2325325: pop    rax
    0x2325326: ret
    */
    throw "TODO: reconstruct 0x2325300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>
// XP2 pending 0x22817e0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22817e0: xorps  xmm0,xmm0
    0x22817e3: movups XMMWORD PTR [rdi],xmm0
    0x22817e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22817ee: ret
    */
    throw "TODO: reconstruct 0x22817e0";
}
// XP2 pending 0x2281870
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281870: jmp    1f2f3e0 <std::__1::__vector_base<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2281870";
}
// XP2 pending 0x23251e0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> && rhs) {
    /* XP2 assembly
    0x23251e0: push   rbx
    0x23251e1: mov    rbx,rdi
    0x23251e4: cmp    rbx,rsi
    0x23251e7: je     23251f1
    0x23251e9: mov    rdi,rbx
    0x23251ec: call   1f738a0 <std::__1::vector<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23251f1: mov    rax,rbx
    0x23251f4: pop    rbx
    0x23251f5: ret
    */
    throw "TODO: reconstruct 0x23251e0";
}
// XP2 pending 0x2324f50
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::push_back(const GameCore::Definition::UnitPromotionPrereq * ref) {
    /* XP2 assembly
    0x2324f50: push   rax
    0x2324f51: mov    QWORD PTR [rsp],rsi
    0x2324f55: mov    rax,QWORD PTR [rdi+0x8]
    0x2324f59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2324f5d: jae    2324f6d
    0x2324f5f: mov    rcx,QWORD PTR [rsp]
    0x2324f63: mov    QWORD PTR [rax],rcx
    0x2324f66: add    QWORD PTR [rdi+0x8],0x8
    0x2324f6b: pop    rax
    0x2324f6c: ret
    0x2324f6d: mov    rsi,rsp
    0x2324f70: call   1f6fb20 <void std::__1::vector<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotionPrereq const*>(GameCore::Definition::UnitPromotionPrereq const*&&)@plt>
    0x2324f75: pop    rax
    0x2324f76: ret
    */
    throw "TODO: reconstruct 0x2324f50";
}
// XP2 pending 0x2c190c0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::begin() const {
    /* XP2 assembly
    0x2c190c0: mov    rax,QWORD PTR [rdi]
    0x2c190c3: ret
    */
    throw "TODO: reconstruct 0x2c190c0";
}
// XP2 pending 0x2c190d0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::end() const {
    /* XP2 assembly
    0x2c190d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c190d4: ret
    */
    throw "TODO: reconstruct 0x2c190d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>
// XP2 pending 0x22811c0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22811c0: xorps  xmm0,xmm0
    0x22811c3: movups XMMWORD PTR [rdi],xmm0
    0x22811c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22811ce: ret
    */
    throw "TODO: reconstruct 0x22811c0";
}
// XP2 pending 0x2281390
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281390: jmp    1e8e280 <std::__1::__vector_base<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2281390";
}
// XP2 pending 0x2324810
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> && rhs) {
    /* XP2 assembly
    0x2324810: push   rbx
    0x2324811: mov    rbx,rdi
    0x2324814: cmp    rbx,rsi
    0x2324817: je     2324821
    0x2324819: mov    rdi,rbx
    0x232481c: call   1e7b2c0 <std::__1::vector<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2324821: mov    rax,rbx
    0x2324824: pop    rbx
    0x2324825: ret
    */
    throw "TODO: reconstruct 0x2324810";
}
// XP2 pending 0x2324580
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::push_back(const GameCore::Definition::UnitReplace * ref) {
    /* XP2 assembly
    0x2324580: push   rax
    0x2324581: mov    QWORD PTR [rsp],rsi
    0x2324585: mov    rax,QWORD PTR [rdi+0x8]
    0x2324589: cmp    rax,QWORD PTR [rdi+0x10]
    0x232458d: jae    232459d
    0x232458f: mov    rcx,QWORD PTR [rsp]
    0x2324593: mov    QWORD PTR [rax],rcx
    0x2324596: add    QWORD PTR [rdi+0x8],0x8
    0x232459b: pop    rax
    0x232459c: ret
    0x232459d: mov    rsi,rsp
    0x23245a0: call   1e5e630 <void std::__1::vector<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >::__emplace_back_slow_path<GameCore::Definition::UnitReplace const*>(GameCore::Definition::UnitReplace const*&&)@plt>
    0x23245a5: pop    rax
    0x23245a6: ret
    */
    throw "TODO: reconstruct 0x2324580";
}
// XP2 pending 0x26aeb60
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::begin() const {
    /* XP2 assembly
    0x26aeb60: mov    rax,QWORD PTR [rdi]
    0x26aeb63: ret
    */
    throw "TODO: reconstruct 0x26aeb60";
}
// XP2 pending 0x26aeb70
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::end() const {
    /* XP2 assembly
    0x26aeb70: mov    rax,QWORD PTR [rdi+0x8]
    0x26aeb74: ret
    */
    throw "TODO: reconstruct 0x26aeb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>
// XP2 pending 0x22811a0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22811a0: xorps  xmm0,xmm0
    0x22811a3: movups XMMWORD PTR [rdi],xmm0
    0x22811a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22811ae: ret
    */
    throw "TODO: reconstruct 0x22811a0";
}
// XP2 pending 0x2281380
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281380: jmp    1fa9560 <std::__1::__vector_base<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2281380";
}
// XP2 pending 0x2323ed0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> & GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> && rhs) {
    /* XP2 assembly
    0x2323ed0: push   rbx
    0x2323ed1: mov    rbx,rdi
    0x2323ed4: cmp    rbx,rsi
    0x2323ed7: je     2323ee1
    0x2323ed9: mov    rdi,rbx
    0x2323edc: call   1ea6a80 <std::__1::vector<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323ee1: mov    rax,rbx
    0x2323ee4: pop    rbx
    0x2323ee5: ret
    */
    throw "TODO: reconstruct 0x2323ed0";
}
// XP2 pending 0x2323c40
void GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::push_back(const GameCore::Definition::UnitUpgrade * ref) {
    /* XP2 assembly
    0x2323c40: push   rax
    0x2323c41: mov    QWORD PTR [rsp],rsi
    0x2323c45: mov    rax,QWORD PTR [rdi+0x8]
    0x2323c49: cmp    rax,QWORD PTR [rdi+0x10]
    0x2323c4d: jae    2323c5d
    0x2323c4f: mov    rcx,QWORD PTR [rsp]
    0x2323c53: mov    QWORD PTR [rax],rcx
    0x2323c56: add    QWORD PTR [rdi+0x8],0x8
    0x2323c5b: pop    rax
    0x2323c5c: ret
    0x2323c5d: mov    rsi,rsp
    0x2323c60: call   1e5e840 <void std::__1::vector<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >::__emplace_back_slow_path<GameCore::Definition::UnitUpgrade const*>(GameCore::Definition::UnitUpgrade const*&&)@plt>
    0x2323c65: pop    rax
    0x2323c66: ret
    */
    throw "TODO: reconstruct 0x2323c40";
}
// XP2 pending 0x21d55f0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::begin() const {
    /* XP2 assembly
    0x21d55f0: mov    rax,QWORD PTR [rdi]
    0x21d55f3: ret
    */
    throw "TODO: reconstruct 0x21d55f0";
}
// XP2 pending 0x21d5600
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::const_iterator GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::end() const {
    /* XP2 assembly
    0x21d5600: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5604: ret
    */
    throw "TODO: reconstruct 0x21d5600";
}
#endif // XP2 scaffold
