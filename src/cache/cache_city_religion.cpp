
#if 0 // XP2 scaffold
// GameCore::Cache::City::Religion
// XP2 pending 0x271b260
GameCore::Cache::City::Religion::~Religion() {
    /* XP2 assembly
    0x271b260: add    rdi,0x8
    0x271b264: jmp    1e435d0 <GameCore::Cache::City::Religion::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b260";
}
// XP2 pending 0x271f670
GameCore::Cache::City::Religion::Religion(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x271f670: mov    QWORD PTR [rdi],rsi
    0x271f673: add    rdi,0x8
    0x271f677: jmp    1f36db0 <GameCore::Cache::City::Religion::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x271f670";
}
// XP2 pending 0x271f680
void GameCore::Cache::City::Religion::Initialize(const GameCore::City::Religion * pkCityReligion, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x271f680: lea    rax,[rdi+0x8]
    0x271f684: mov    rdi,rsi
    0x271f687: mov    rsi,rax
    0x271f68a: jmp    1e4a850 <GameCore::Cache::City::Religion::Fill(GameCore::City::Religion const*, GameCore::Cache::City::Religion::Values&)@plt>
    */
    throw "TODO: reconstruct 0x271f680";
}
// XP2 pending 0x271f860
void GameCore::Cache::City::Religion::Update(const GameCore::City::Religion * pkCityReligion, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x271f860: push   r14
    0x271f862: push   rbx
    0x271f863: push   rax
    0x271f864: mov    r14,rsi
    0x271f867: mov    rbx,rdi
    0x271f86a: test   ecx,ecx
    0x271f86c: je     271f876
    0x271f86e: mov    rdi,r14
    0x271f871: call   1f275b0 <GameCore::Cache::City::Religion::Check(GameCore::City::Religion const*, GameCore::Cache::City::Religion::Values const&)@plt>
    0x271f876: add    rbx,0x8
    0x271f87a: mov    rdi,r14
    0x271f87d: mov    rsi,rbx
    0x271f880: add    rsp,0x8
    0x271f884: pop    rbx
    0x271f885: pop    r14
    0x271f887: jmp    1e4a850 <GameCore::Cache::City::Religion::Fill(GameCore::City::Religion const*, GameCore::Cache::City::Religion::Values&)@plt>
    */
    throw "TODO: reconstruct 0x271f860";
}
// XP2 pending 0x271f8e0
void GameCore::Cache::City::Religion::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x271f8e0: push   rax
    0x271f8e1: cmp    DWORD PTR [rsi+0x168],0x3
    0x271f8e8: jne    271f8fa
    0x271f8ea: add    rsi,0x170
    0x271f8f1: add    rdi,0x8
    0x271f8f5: call   1e91a30 <GameCore::Cache::City::Religion::Values::operator=(GameCore::Cache::City::Religion::Values const&)@plt>
    0x271f8fa: pop    rax
    0x271f8fb: ret
    */
    throw "TODO: reconstruct 0x271f8e0";
}
// XP2 pending 0x271f900
GameCore::Cache::City::Instance * GameCore::Cache::City::Religion::GetCity() const {
    /* XP2 assembly
    0x271f900: mov    rax,QWORD PTR [rdi]
    0x271f903: ret
    */
    throw "TODO: reconstruct 0x271f900";
}
// XP2 pending 0x271f910
GameCore::ReligionTypes GameCore::Cache::City::Religion::GetMajorityReligion() const {
    /* XP2 assembly
    0x271f910: mov    eax,DWORD PTR [rdi+0x8]
    0x271f913: ret
    */
    throw "TODO: reconstruct 0x271f910";
}
// XP2 pending 0x271f920
GameCore::BeliefTypes GameCore::Cache::City::Religion::GetActivePantheon() const {
    /* XP2 assembly
    0x271f920: mov    eax,DWORD PTR [rdi+0xc]
    0x271f923: ret
    */
    throw "TODO: reconstruct 0x271f920";
}
// XP2 pending 0x271f930
void GameCore::Cache::City::Religion::GetReligionsInCity(GameCore::Cache::City::Religion::ReligionInCityVector & kReligionsInCity) const {
    /* XP2 assembly
    0x271f930: lea    rax,[rdi+0x20]
    0x271f934: mov    rdi,rsi
    0x271f937: mov    rsi,rax
    0x271f93a: jmp    1f60c20 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::operator=(eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x271f930";
}
// XP2 pending 0x271f940
GameCore::FixedPoint GameCore::Cache::City::Religion::GetPressureFromCity() const {
    /* XP2 assembly
    0x271f940: push   rbx
    0x271f941: mov    rbx,rdi
    0x271f944: add    rsi,0x10
    0x271f948: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271f94d: mov    rax,rbx
    0x271f950: pop    rbx
    0x271f951: ret
    */
    throw "TODO: reconstruct 0x271f940";
}
// XP2 pending 0x271f960
GameCore::FixedPoint GameCore::Cache::City::Religion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x271f960: push   rbp
    0x271f961: push   r15
    0x271f963: push   r14
    0x271f965: push   rbx
    0x271f966: push   rax
    0x271f967: mov    r15d,edx
    0x271f96a: mov    rbp,rsi
    0x271f96d: mov    r14,rdi
    0x271f970: xorps  xmm0,xmm0
    0x271f973: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x271f978: add    rbp,0x40
    0x271f97c: mov    rdi,rbp
    0x271f97f: call   1eff010 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::begin() const@plt>
    0x271f984: mov    rbx,rax
    0x271f987: mov    rdi,rbp
    0x271f98a: call   1ec65d0 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::end() const@plt>
    0x271f98f: mov    rbp,rax
    0x271f992: cmp    rbx,rbp
    0x271f995: je     271f9bb
    0x271f997: sub    rbp,rbx
    0x271f99a: add    rbx,0xc
    0x271f99e: xchg   ax,ax
    0x271f9a0: cmp    DWORD PTR [rbx-0x4],r15d
    0x271f9a4: jne    271f9b1
    0x271f9a6: mov    rdi,r14
    0x271f9a9: mov    rsi,rbx
    0x271f9ac: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x271f9b1: add    rbx,0x18
    0x271f9b5: add    rbp,0xffffffffffffffe8
    0x271f9b9: jne    271f9a0
    0x271f9bb: mov    rax,r14
    0x271f9be: add    rsp,0x8
    0x271f9c2: pop    rbx
    0x271f9c3: pop    r14
    0x271f9c5: pop    r15
    0x271f9c7: pop    rbp
    0x271f9c8: ret
    */
    throw "TODO: reconstruct 0x271f960";
}
// XP2 pending 0x271f9d0
GameCore::FixedPoint GameCore::Cache::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    /* XP2 assembly
    0x271f9d0: push   rbp
    0x271f9d1: push   r15
    0x271f9d3: push   r14
    0x271f9d5: push   r12
    0x271f9d7: push   rbx
    0x271f9d8: mov    r12,rcx
    0x271f9db: mov    r15d,edx
    0x271f9de: mov    rbx,rsi
    0x271f9e1: mov    r14,rdi
    0x271f9e4: xorps  xmm0,xmm0
    0x271f9e7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x271f9ec: add    rbx,0x40
    0x271f9f0: mov    rdi,rbx
    0x271f9f3: call   1eff010 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::begin() const@plt>
    0x271f9f8: mov    rbp,rax
    0x271f9fb: mov    rdi,rbx
    0x271f9fe: call   1ec65d0 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::end() const@plt>
    0x271fa03: mov    rbx,rax
    0x271fa06: cmp    rbp,rbx
    0x271fa09: je     271fa3a
    0x271fa0b: nop    DWORD PTR [rax+rax*1+0x0]
    0x271fa10: mov    rdi,rbp
    0x271fa13: mov    rsi,r12
    0x271fa16: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x271fa1b: test   al,al
    0x271fa1d: je     271fa31
    0x271fa1f: cmp    DWORD PTR [rbp+0x8],r15d
    0x271fa23: jne    271fa31
    0x271fa25: lea    rsi,[rbp+0xc]
    0x271fa29: mov    rdi,r14
    0x271fa2c: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x271fa31: add    rbp,0x18
    0x271fa35: cmp    rbx,rbp
    0x271fa38: jne    271fa10
    0x271fa3a: mov    rax,r14
    0x271fa3d: pop    rbx
    0x271fa3e: pop    r12
    0x271fa40: pop    r14
    0x271fa42: pop    r15
    0x271fa44: pop    rbp
    0x271fa45: ret
    */
    throw "TODO: reconstruct 0x271f9d0";
}
// XP2 pending 0x271fa50
GameCore::ReligionTypes GameCore::Cache::City::Religion::GetNextReligion() const {
    /* XP2 assembly
    0x271fa50: mov    eax,DWORD PTR [rdi+0x14]
    0x271fa53: ret
    */
    throw "TODO: reconstruct 0x271fa50";
}
// XP2 pending 0x271fa60
int GameCore::Cache::City::Religion::GetTurnsToNextReligion() const {
    /* XP2 assembly
    0x271fa60: mov    eax,DWORD PTR [rdi+0x18]
    0x271fa63: ret
    */
    throw "TODO: reconstruct 0x271fa60";
}
// XP2 pending 0x271fa70
const GameCore::Cache::City::Religion::CityReligiousPressureVector & GameCore::Cache::City::Religion::GetReligiousPressureSources() const {
    /* XP2 assembly
    0x271fa70: lea    rax,[rdi+0x40]
    0x271fa74: ret
    */
    throw "TODO: reconstruct 0x271fa70";
}
// XP2 pending 0x271f690
void GameCore::Cache::City::Religion::Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues) {
    /* XP2 assembly
    0x271f690: push   rbp
    0x271f691: push   r15
    0x271f693: push   r14
    0x271f695: push   r13
    0x271f697: push   r12
    0x271f699: push   rbx
    0x271f69a: sub    rsp,0x48
    0x271f69e: mov    r15,rsi
    0x271f6a1: mov    rbp,rdi
    0x271f6a4: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x271f6a9: mov    DWORD PTR [r15],eax
    0x271f6ac: mov    rdi,rbp
    0x271f6af: call   1fb8bb8 <GameCore::City::Religion::GetActivePantheon() const@plt>
    0x271f6b4: mov    DWORD PTR [r15+0x4],eax
    0x271f6b8: mov    rbx,rsp
    0x271f6bb: mov    rdi,rbx
    0x271f6be: mov    rsi,rbp
    0x271f6c1: call   1ebc560 <GameCore::City::Religion::GetPressureFromCity() const@plt>
    0x271f6c6: lea    rdi,[r15+0x8]
    0x271f6ca: mov    rsi,rbx
    0x271f6cd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f6d2: mov    rdi,rbp
    0x271f6d5: call   1f69fd0 <GameCore::City::Religion::GetNextReligion() const@plt>
    0x271f6da: mov    DWORD PTR [r15+0xc],eax
    0x271f6de: mov    rdi,rbp
    0x271f6e1: call   1f7ff30 <GameCore::City::Religion::GetTurnsToNextReligion() const@plt>
    0x271f6e6: mov    DWORD PTR [r15+0x10],eax
    0x271f6ea: lea    r12,[r15+0x18]
    0x271f6ee: mov    rdi,r12
    0x271f6f1: call   1e6df80 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::clear()@plt>
    0x271f6f6: mov    QWORD PTR [rsp+0x20],rbp
    0x271f6fb: lea    rbx,[rbp+0x10]
    0x271f6ff: mov    rdi,rbx
    0x271f702: call   1e61660 <Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >::begin() const@plt>
    0x271f707: mov    rbp,rax
    0x271f70a: mov    rdi,rbx
    0x271f70d: call   1eaef10 <Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >::end() const@plt>
    0x271f712: mov    rbx,rax
    0x271f715: cmp    rbp,rbx
    0x271f718: je     271f765
    0x271f71a: lea    r13,[rsp+0x8]
    0x271f71f: mov    r14,rsp
    0x271f722: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x271f730: mov    rdi,r14
    0x271f733: call   1e2a2c0 <GameCore::CityReligion::Reflection::ReligionInCity1::ReligionInCity1()@plt>
    0x271f738: mov    eax,DWORD PTR [rbp+0x0]
    0x271f73b: mov    DWORD PTR [rsp],eax
    0x271f73e: mov    eax,DWORD PTR [rbp+0x4]
    0x271f741: mov    DWORD PTR [rsp+0x4],eax
    0x271f745: lea    rsi,[rbp+0x8]
    0x271f749: mov    rdi,r13
    0x271f74c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f751: mov    rdi,r12
    0x271f754: mov    rsi,r14
    0x271f757: call   1faf680 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::push_back(GameCore::CityReligion::Reflection::ReligionInCity1 const&)@plt>
    0x271f75c: add    rbp,0x14
    0x271f760: cmp    rbp,rbx
    0x271f763: jne    271f730
    0x271f765: add    r15,0x38
    0x271f769: mov    rdi,r15
    0x271f76c: call   1fa9d40 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::clear()@plt>
    0x271f771: mov    rbx,rsp
    0x271f774: mov    rdi,rbx
    0x271f777: call   1f9d670 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::vector()@plt>
    0x271f77c: mov    rdi,QWORD PTR [rsp+0x20]
    0x271f781: mov    rsi,rbx
    0x271f784: call   1f067c0 <GameCore::City::Religion::GetReligiousPressureBreakdown(eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>&) const@plt>
    0x271f789: mov    rbp,rsp
    0x271f78c: mov    rdi,rbp
    0x271f78f: call   1e05f60 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::begin()@plt>
    0x271f794: mov    rbx,rax
    0x271f797: mov    rdi,rbp
    0x271f79a: call   1f09c00 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::end()@plt>
    0x271f79f: mov    r14,rax
    0x271f7a2: cmp    rbx,r14
    0x271f7a5: je     271f823
    0x271f7a7: lea    rbp,[rsp+0x44]
    0x271f7ac: lea    r12,[rsp+0x30]
    0x271f7b1: lea    r13,[rsp+0x28]
    0x271f7b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x271f7c0: mov    rdi,r12
    0x271f7c3: call   1ebab90 <GameCore::CityReligion::Reflection::CityReligiousPressure::CityReligiousPressure()@plt>
    0x271f7c8: mov    rdi,r12
    0x271f7cb: mov    rsi,rbx
    0x271f7ce: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x271f7d3: mov    eax,DWORD PTR [rbx+0x8]
    0x271f7d6: mov    DWORD PTR [rsp+0x38],eax
    0x271f7da: mov    rdi,r13
    0x271f7dd: mov    rsi,rbx
    0x271f7e0: call   1ec0260 <GameCore::City::CityReligiousPressure::GetReligiousPressureTotal() const@plt>
    0x271f7e5: lea    rdi,[rsp+0x3c]
    0x271f7ea: mov    rsi,r13
    0x271f7ed: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f7f2: lea    rsi,[rbx+0xc]
    0x271f7f6: lea    rdi,[rsp+0x40]
    0x271f7fb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f800: add    rbx,0x10
    0x271f804: mov    rdi,rbp
    0x271f807: mov    rsi,rbx
    0x271f80a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271f80f: mov    rdi,r15
    0x271f812: mov    rsi,r12
    0x271f815: call   1f0c380 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::push_back(GameCore::CityReligion::Reflection::CityReligiousPressure const&)@plt>
    0x271f81a: add    rbx,0x8
    0x271f81e: cmp    rbx,r14
    0x271f821: jne    271f7c0
    0x271f823: mov    rdi,rsp
    0x271f826: call   1f0bd60 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::~vector()@plt>
    0x271f82b: add    rsp,0x48
    0x271f82f: pop    rbx
    0x271f830: pop    r12
    0x271f832: pop    r13
    0x271f834: pop    r14
    0x271f836: pop    r15
    0x271f838: pop    rbp
    0x271f839: ret
    0x271f83a: jmp    271f83e
    0x271f83c: jmp    271f83e
    0x271f83e: mov    rbx,rax
    0x271f841: mov    rdi,rsp
    0x271f844: call   1f0bd60 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::~vector()@plt>
    0x271f849: mov    rdi,rbx
    0x271f84c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x271f690";
}
// XP2 pending 0x271f890
void GameCore::Cache::City::Religion::Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues) {
    /* XP2 assembly
    0x271f890: push   r14
    0x271f892: push   rbx
    0x271f893: sub    rsp,0x58
    0x271f897: mov    rbx,rdi
    0x271f89a: mov    r14,rsp
    0x271f89d: mov    rdi,r14
    0x271f8a0: call   1f36db0 <GameCore::Cache::City::Religion::Values::Values()@plt>
    0x271f8a5: mov    rdi,rbx
    0x271f8a8: mov    rsi,r14
    0x271f8ab: call   1e4a850 <GameCore::Cache::City::Religion::Fill(GameCore::City::Religion const*, GameCore::Cache::City::Religion::Values&)@plt>
    0x271f8b0: mov    rdi,rsp
    0x271f8b3: call   1e435d0 <GameCore::Cache::City::Religion::Values::~Values()@plt>
    0x271f8b8: add    rsp,0x58
    0x271f8bc: pop    rbx
    0x271f8bd: pop    r14
    0x271f8bf: ret
    0x271f8c0: mov    rbx,rax
    0x271f8c3: mov    rdi,rsp
    0x271f8c6: call   1e435d0 <GameCore::Cache::City::Religion::Values::~Values()@plt>
    0x271f8cb: mov    rdi,rbx
    0x271f8ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x271f890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Religion::Values
// XP2 pending 0x27180e0
GameCore::Cache::City::Religion::Values::Values() {
    /* XP2 assembly
    0x27180e0: push   r14
    0x27180e2: push   rbx
    0x27180e3: push   rax
    0x27180e4: mov    rbx,rdi
    0x27180e7: call   1f339c0 <GameCore::CityReligion::Reflection::Variants1::Variants1()@plt>
    0x27180ec: lea    r14,[rbx+0x18]
    0x27180f0: mov    rdi,r14
    0x27180f3: call   1eb3b80 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::vector()@plt>
    0x27180f8: add    rbx,0x38
    0x27180fc: mov    rdi,rbx
    0x27180ff: call   1f5f350 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::vector()@plt>
    0x2718104: add    rsp,0x8
    0x2718108: pop    rbx
    0x2718109: pop    r14
    0x271810b: ret
    0x271810c: mov    rbx,rax
    0x271810f: mov    rdi,r14
    0x2718112: call   1e9ebd0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::~vector()@plt>
    0x2718117: mov    rdi,rbx
    0x271811a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27180e0";
}
// XP2 pending 0x27185c0
GameCore::Cache::City::Religion::Values::~Values() {
    /* XP2 assembly
    0x27185c0: push   rbx
    0x27185c1: mov    rbx,rdi
    0x27185c4: lea    rdi,[rbx+0x38]
    0x27185c8: call   1ea2ac0 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::~vector()@plt>
    0x27185cd: add    rbx,0x18
    0x27185d1: mov    rdi,rbx
    0x27185d4: pop    rbx
    0x27185d5: jmp    1e9ebd0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x27185c0";
}
// XP2 pending 0x271fa80
GameCore::Cache::City::Religion::Values & GameCore::Cache::City::Religion::Values::operator=(const GameCore::Cache::City::Religion::Values &) {
    /* XP2 assembly
    0x271fa80: push   r14
    0x271fa82: push   rbx
    0x271fa83: push   rax
    0x271fa84: mov    rbx,rsi
    0x271fa87: mov    r14,rdi
    0x271fa8a: call   1fa40b0 <GameCore::CityReligion::Reflection::Variants1::operator=(GameCore::CityReligion::Reflection::Variants1 const&)@plt>
    0x271fa8f: lea    rdi,[r14+0x18]
    0x271fa93: lea    rsi,[rbx+0x18]
    0x271fa97: call   1f60c20 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::operator=(eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator> const&)@plt>
    0x271fa9c: lea    rdi,[r14+0x38]
    0x271faa0: add    rbx,0x38
    0x271faa4: mov    rsi,rbx
    0x271faa7: call   1dffe00 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::operator=(eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator> const&)@plt>
    0x271faac: mov    rax,r14
    0x271faaf: add    rsp,0x8
    0x271fab3: pop    rbx
    0x271fab4: pop    r14
    0x271fab6: ret
    */
    throw "TODO: reconstruct 0x271fa80";
}
#endif // XP2 scaffold
