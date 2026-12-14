
#if 0 // XP2 scaffold
// GameCore::Exports::City
// XP2 pending 0x2c799e0
GameCore::Exports::City::City(GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2c799e0: push   r14
    0x2c799e2: push   rbx
    0x2c799e3: push   rax
    0x2c799e4: mov    r14,rsi
    0x2c799e7: mov    rbx,rdi
    0x2c799ea: call   1ea2710 <GameCore::Interfaces::ICity1::ICity1()@plt>
    0x2c799ef: mov    rax,QWORD PTR [rip+0xea34c2]        # 3b1ceb8 <vtable for GameCore::Exports::City+0x32268>
    0x2c799f6: add    rax,0x10
    0x2c799fa: mov    QWORD PTR [rbx],rax
    0x2c799fd: mov    QWORD PTR [rbx+0x8],r14
    0x2c79a01: mov    QWORD PTR [rbx+0x10],0x0
    0x2c79a09: mov    DWORD PTR [rbx+0x18],0x1
    0x2c79a10: add    rsp,0x8
    0x2c79a14: pop    rbx
    0x2c79a15: pop    r14
    0x2c79a17: ret
    */
    throw "TODO: reconstruct 0x2c799e0";
}
// XP2 pending 0x2c79a20
GameCore::Exports::City::City(const GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x2c79a20: push   r14
    0x2c79a22: push   rbx
    0x2c79a23: push   rax
    0x2c79a24: mov    r14,rsi
    0x2c79a27: mov    rbx,rdi
    0x2c79a2a: call   1ea2710 <GameCore::Interfaces::ICity1::ICity1()@plt>
    0x2c79a2f: mov    rax,QWORD PTR [rip+0xea3482]        # 3b1ceb8 <vtable for GameCore::Exports::City+0x32268>
    0x2c79a36: add    rax,0x10
    0x2c79a3a: mov    QWORD PTR [rbx],rax
    0x2c79a3d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c79a45: mov    QWORD PTR [rbx+0x10],r14
    0x2c79a49: mov    DWORD PTR [rbx+0x18],0x1
    0x2c79a50: add    rsp,0x8
    0x2c79a54: pop    rbx
    0x2c79a55: pop    r14
    0x2c79a57: ret
    */
    throw "TODO: reconstruct 0x2c79a20";
}
// XP2 pending 0x2c79a60
GameCore::Exports::City::~City() {
    /* XP2 assembly
    0x2c79a60: ret
    */
    throw "TODO: reconstruct 0x2c79a60";
}
// XP2 pending 0x2c79a70
void * GameCore::Exports::City::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c79a70: push   r15
    0x2c79a72: push   r14
    0x2c79a74: push   rbx
    0x2c79a75: mov    r15,rdx
    0x2c79a78: mov    rbx,rsi
    0x2c79a7b: mov    r14,rdi
    0x2c79a7e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c79a83: mov    rcx,rdx
    0x2c79a86: mov    rdi,rbx
    0x2c79a89: mov    rsi,r15
    0x2c79a8c: mov    rdx,rax
    0x2c79a8f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c79a94: test   al,al
    0x2c79a96: jne    2c79ab2
    0x2c79a98: call   1e355c0 <GameCore::Interfaces::ICity1::GetInterfaceId()@plt>
    0x2c79a9d: mov    rcx,rdx
    0x2c79aa0: mov    rdi,rbx
    0x2c79aa3: mov    rsi,r15
    0x2c79aa6: mov    rdx,rax
    0x2c79aa9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c79aae: test   al,al
    0x2c79ab0: je     2c79abc
    0x2c79ab2: mov    rdi,r14
    0x2c79ab5: call   1e05230 <GameCore::Exports::City::IncrementReference()@plt>
    0x2c79aba: jmp    2c79abf
    0x2c79abc: xor    r14d,r14d
    0x2c79abf: mov    rax,r14
    0x2c79ac2: pop    rbx
    0x2c79ac3: pop    r14
    0x2c79ac5: pop    r15
    0x2c79ac7: ret
    */
    throw "TODO: reconstruct 0x2c79a70";
}
// XP2 pending 0x2c79ae0
uint GameCore::Exports::City::GetID() const {
    /* XP2 assembly
    0x2c79ae0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c79ae4: test   rax,rax
    0x2c79ae7: je     2c79af1
    0x2c79ae9: mov    rdi,rax
    0x2c79aec: jmp    1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2c79af1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c79af5: jmp    1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x2c79ae0";
}
// XP2 pending 0x2c79b00
GameCore::Player::CityID GameCore::Exports::City::GetComponentID() const {
    /* XP2 assembly
    0x2c79b00: push   rbx
    0x2c79b01: mov    rbx,rdi
    0x2c79b04: mov    rax,QWORD PTR [rsi+0x8]
    0x2c79b08: test   rax,rax
    0x2c79b0b: je     2c79b1a
    0x2c79b0d: mov    rdi,rbx
    0x2c79b10: mov    rsi,rax
    0x2c79b13: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2c79b18: jmp    2c79b26
    0x2c79b1a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c79b1e: mov    rdi,rbx
    0x2c79b21: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2c79b26: mov    rax,rbx
    0x2c79b29: pop    rbx
    0x2c79b2a: ret
    */
    throw "TODO: reconstruct 0x2c79b00";
}
// XP2 pending 0x2c79b30
GameCore::PlayerTypes GameCore::Exports::City::GetOwner() const {
    /* XP2 assembly
    0x2c79b30: mov    rax,QWORD PTR [rdi+0x8]
    0x2c79b34: test   rax,rax
    0x2c79b37: je     2c79b41
    0x2c79b39: mov    rdi,rax
    0x2c79b3c: jmp    1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2c79b41: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c79b45: jmp    1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    */
    throw "TODO: reconstruct 0x2c79b30";
}
// XP2 pending 0x2c79b50
GameCore::PlayerTypes GameCore::Exports::City::GetOriginalOwner() const {
    /* XP2 assembly
    0x2c79b50: mov    rax,QWORD PTR [rdi+0x8]
    0x2c79b54: test   rax,rax
    0x2c79b57: je     2c79b61
    0x2c79b59: mov    rdi,rax
    0x2c79b5c: jmp    1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2c79b61: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c79b65: jmp    1fb8950 <GameCore::Cache::City::Instance::GetOriginalOwner() const@plt>
    */
    throw "TODO: reconstruct 0x2c79b50";
}
// XP2 pending 0x2c79b70
GameCore::PlotCoord GameCore::Exports::City::GetLocation() const {
    /* XP2 assembly
    0x2c79b70: push   rbx
    0x2c79b71: mov    rbx,rdi
    0x2c79b74: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c79b78: test   rdi,rdi
    0x2c79b7b: je     2c79b8f
    0x2c79b7d: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2c79b82: mov    rdi,rbx
    0x2c79b85: mov    rsi,rax
    0x2c79b88: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c79b8d: jmp    2c79b9b
    0x2c79b8f: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c79b93: mov    rdi,rbx
    0x2c79b96: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x2c79b9b: mov    rax,rbx
    0x2c79b9e: pop    rbx
    0x2c79b9f: ret
    */
    throw "TODO: reconstruct 0x2c79b70";
}
// XP2 pending 0x2c79ba0
bool GameCore::Exports::City::IsOccupied() const {
    /* XP2 assembly
    0x2c79ba0: mov    rax,rdi
    0x2c79ba3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c79ba7: test   rdi,rdi
    0x2c79baa: je     2c79bb3
    0x2c79bac: xor    esi,esi
    0x2c79bae: jmp    1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x2c79bb3: mov    rdi,QWORD PTR [rax+0x10]
    0x2c79bb7: jmp    1fb8a30 <GameCore::Cache::City::Instance::IsOccupied() const@plt>
    */
    throw "TODO: reconstruct 0x2c79ba0";
}
// XP2 pending 0x2c79bc0
bool GameCore::Exports::City::IsCapital() const {
    /* XP2 assembly
    0x2c79bc0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c79bc4: test   rax,rax
    0x2c79bc7: je     2c79bd1
    0x2c79bc9: mov    rdi,rax
    0x2c79bcc: jmp    1ef4ec0 <GameCore::City::Instance::IsCapital() const@plt>
    0x2c79bd1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c79bd5: jmp    1fb8838 <GameCore::Cache::City::Instance::IsCapital() const@plt>
    */
    throw "TODO: reconstruct 0x2c79bc0";
}
// XP2 pending 0x2c79be0
int GameCore::Exports::City::GetPopulation() const {
    /* XP2 assembly
    0x2c79be0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c79be4: test   rax,rax
    0x2c79be7: je     2c79bf1
    0x2c79be9: mov    rdi,rax
    0x2c79bec: jmp    1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2c79bf1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c79bf5: jmp    1fb91c0 <GameCore::Cache::City::Instance::GetPopulation() const@plt>
    */
    throw "TODO: reconstruct 0x2c79be0";
}
// XP2 pending 0x2c79c00
GameCore::FixedPoint GameCore::Exports::City::GetYield(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x2c79c00: push   rbx
    0x2c79c01: mov    rbx,rdi
    0x2c79c04: mov    rax,QWORD PTR [rsi+0x8]
    0x2c79c08: test   rax,rax
    0x2c79c0b: je     2c79c1a
    0x2c79c0d: mov    rdi,rbx
    0x2c79c10: mov    rsi,rax
    0x2c79c13: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2c79c18: jmp    2c79c26
    0x2c79c1a: mov    rsi,QWORD PTR [rsi+0x10]
    0x2c79c1e: mov    rdi,rbx
    0x2c79c21: call   1e951a0 <GameCore::Cache::City::Instance::GetYield(unsigned int) const@plt>
    0x2c79c26: mov    rax,rbx
    0x2c79c29: pop    rbx
    0x2c79c2a: ret
    */
    throw "TODO: reconstruct 0x2c79c00";
}
// XP2 pending 0x2c79c30
const char * GameCore::Exports::City::GetName() const {
    /* XP2 assembly
    0x2c79c30: mov    rax,rdi
    0x2c79c33: mov    rdi,QWORD PTR [rax+0x8]
    0x2c79c37: test   rdi,rdi
    0x2c79c3a: je     2c79c42
    0x2c79c3c: mov    rax,QWORD PTR [rdi]
    0x2c79c3f: jmp    QWORD PTR [rax+0x30]
    0x2c79c42: mov    rdi,QWORD PTR [rax+0x10]
    0x2c79c46: jmp    1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    */
    throw "TODO: reconstruct 0x2c79c30";
}
// XP2 pending 0x2c7a450
void GameCore::Exports::City::FillCache(GameCore::City::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x2c7a450: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7a454: jmp    1e6e6a0 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::City::Reflection::Constants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c7a450";
}
// XP2 pending 0x2c7a460
void GameCore::Exports::City::FillCache(GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x2c7a460: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7a464: xor    edx,edx
    0x2c7a466: jmp    1e73850 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::City::Reflection::Variants1*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2c7a460";
}
// XP2 pending 0x2c79c50
const GameCore::Interfaces::ICityCitizens1 * GameCore::Exports::City::GetCitizens() const {
    /* XP2 assembly
    0x2c79c50: push   r15
    0x2c79c52: push   r14
    0x2c79c54: push   rbx
    0x2c79c55: mov    rbx,rdi
    0x2c79c58: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79c5c: mov    edi,0x20
    0x2c79c61: call   1f76f40 <GameCore::Exports::CityCitizens::operator new(unsigned long)@plt>
    0x2c79c66: mov    r15,rax
    0x2c79c69: cmp    r14,0x0
    0x2c79c6d: je     2c79c82
    0x2c79c6f: mov    esi,0xc30
    0x2c79c74: add    rsi,QWORD PTR [rbx+0x8]
    0x2c79c78: mov    rdi,r15
    0x2c79c7b: call   1e23650 <GameCore::Exports::CityCitizens::CityCitizens(GameCore::City::Citizens*)@plt>
    0x2c79c80: jmp    2c79c96
    0x2c79c82: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79c86: call   1e6dd80 <GameCore::Cache::City::Instance::GetCitizens() const@plt>
    0x2c79c8b: mov    rdi,r15
    0x2c79c8e: mov    rsi,rax
    0x2c79c91: call   1e1ea10 <GameCore::Exports::CityCitizens::CityCitizens(GameCore::Cache::City::Citizens const*)@plt>
    0x2c79c96: mov    rax,r15
    0x2c79c99: pop    rbx
    0x2c79c9a: pop    r14
    0x2c79c9c: pop    r15
    0x2c79c9e: ret
    0x2c79c9f: jmp    2c79ca1
    0x2c79ca1: mov    r14,rax
    0x2c79ca4: mov    rdi,r15
    0x2c79ca7: call   1e64530 <GameCore::Exports::CityCitizens::operator delete(void*)@plt>
    0x2c79cac: mov    rdi,r14
    0x2c79caf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79c50";
}
// XP2 pending 0x2c79cc0
GameCore::Interfaces::ICityCitizens1 * GameCore::Exports::City::EditCitizens() {
    /* XP2 assembly
    0x2c79cc0: push   r15
    0x2c79cc2: push   r14
    0x2c79cc4: push   rbx
    0x2c79cc5: mov    rbx,rdi
    0x2c79cc8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79ccc: mov    edi,0x20
    0x2c79cd1: call   1f76f40 <GameCore::Exports::CityCitizens::operator new(unsigned long)@plt>
    0x2c79cd6: mov    r15,rax
    0x2c79cd9: cmp    r14,0x0
    0x2c79cdd: je     2c79cf5
    0x2c79cdf: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c79ce3: call   1e05240 <GameCore::City::Instance::EditCitizens()@plt>
    0x2c79ce8: mov    rdi,r15
    0x2c79ceb: mov    rsi,rax
    0x2c79cee: call   1e23650 <GameCore::Exports::CityCitizens::CityCitizens(GameCore::City::Citizens*)@plt>
    0x2c79cf3: jmp    2c79d09
    0x2c79cf5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79cf9: call   1e6dd80 <GameCore::Cache::City::Instance::GetCitizens() const@plt>
    0x2c79cfe: mov    rdi,r15
    0x2c79d01: mov    rsi,rax
    0x2c79d04: call   1e1ea10 <GameCore::Exports::CityCitizens::CityCitizens(GameCore::Cache::City::Citizens const*)@plt>
    0x2c79d09: mov    rax,r15
    0x2c79d0c: pop    rbx
    0x2c79d0d: pop    r14
    0x2c79d0f: pop    r15
    0x2c79d11: ret
    0x2c79d12: jmp    2c79d14
    0x2c79d14: mov    r14,rax
    0x2c79d17: mov    rdi,r15
    0x2c79d1a: call   1e64530 <GameCore::Exports::CityCitizens::operator delete(void*)@plt>
    0x2c79d1f: mov    rdi,r14
    0x2c79d22: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79cc0";
}
// XP2 pending 0x2c79d30
const GameCore::Interfaces::ICityDistricts1 * GameCore::Exports::City::GetDistricts() const {
    /* XP2 assembly
    0x2c79d30: push   r15
    0x2c79d32: push   r14
    0x2c79d34: push   rbx
    0x2c79d35: mov    rbx,rdi
    0x2c79d38: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79d3c: mov    edi,0x20
    0x2c79d41: call   1f15ca0 <GameCore::Exports::CityDistricts::operator new(unsigned long)@plt>
    0x2c79d46: mov    r15,rax
    0x2c79d49: cmp    r14,0x0
    0x2c79d4d: je     2c79d62
    0x2c79d4f: mov    esi,0xb60
    0x2c79d54: add    rsi,QWORD PTR [rbx+0x8]
    0x2c79d58: mov    rdi,r15
    0x2c79d5b: call   1e9fe00 <GameCore::Exports::CityDistricts::CityDistricts(GameCore::City::Districts*)@plt>
    0x2c79d60: jmp    2c79d76
    0x2c79d62: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79d66: call   1e199e0 <GameCore::Cache::City::Instance::GetDistricts() const@plt>
    0x2c79d6b: mov    rdi,r15
    0x2c79d6e: mov    rsi,rax
    0x2c79d71: call   1e1fc40 <GameCore::Exports::CityDistricts::CityDistricts(GameCore::Cache::City::Districts const*)@plt>
    0x2c79d76: mov    rax,r15
    0x2c79d79: pop    rbx
    0x2c79d7a: pop    r14
    0x2c79d7c: pop    r15
    0x2c79d7e: ret
    0x2c79d7f: jmp    2c79d81
    0x2c79d81: mov    r14,rax
    0x2c79d84: mov    rdi,r15
    0x2c79d87: call   1e37dc0 <GameCore::Exports::CityDistricts::operator delete(void*)@plt>
    0x2c79d8c: mov    rdi,r14
    0x2c79d8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79d30";
}
// XP2 pending 0x2c79da0
GameCore::Interfaces::ICityDistricts1 * GameCore::Exports::City::EditDistricts() {
    /* XP2 assembly
    0x2c79da0: push   r15
    0x2c79da2: push   r14
    0x2c79da4: push   rbx
    0x2c79da5: mov    rbx,rdi
    0x2c79da8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79dac: mov    edi,0x20
    0x2c79db1: call   1f15ca0 <GameCore::Exports::CityDistricts::operator new(unsigned long)@plt>
    0x2c79db6: mov    r15,rax
    0x2c79db9: cmp    r14,0x0
    0x2c79dbd: je     2c79dd5
    0x2c79dbf: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c79dc3: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2c79dc8: mov    rdi,r15
    0x2c79dcb: mov    rsi,rax
    0x2c79dce: call   1e9fe00 <GameCore::Exports::CityDistricts::CityDistricts(GameCore::City::Districts*)@plt>
    0x2c79dd3: jmp    2c79de9
    0x2c79dd5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79dd9: call   1e199e0 <GameCore::Cache::City::Instance::GetDistricts() const@plt>
    0x2c79dde: mov    rdi,r15
    0x2c79de1: mov    rsi,rax
    0x2c79de4: call   1e1fc40 <GameCore::Exports::CityDistricts::CityDistricts(GameCore::Cache::City::Districts const*)@plt>
    0x2c79de9: mov    rax,r15
    0x2c79dec: pop    rbx
    0x2c79ded: pop    r14
    0x2c79def: pop    r15
    0x2c79df1: ret
    0x2c79df2: jmp    2c79df4
    0x2c79df4: mov    r14,rax
    0x2c79df7: mov    rdi,r15
    0x2c79dfa: call   1e37dc0 <GameCore::Exports::CityDistricts::operator delete(void*)@plt>
    0x2c79dff: mov    rdi,r14
    0x2c79e02: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79da0";
}
// XP2 pending 0x2c79e10
const GameCore::Interfaces::ICityBuildings1 * GameCore::Exports::City::GetBuildings() const {
    /* XP2 assembly
    0x2c79e10: push   r15
    0x2c79e12: push   r14
    0x2c79e14: push   rbx
    0x2c79e15: mov    rbx,rdi
    0x2c79e18: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79e1c: mov    edi,0x20
    0x2c79e21: call   1e9bed0 <GameCore::Exports::CityBuildings::operator new(unsigned long)@plt>
    0x2c79e26: mov    r15,rax
    0x2c79e29: cmp    r14,0x0
    0x2c79e2d: je     2c79e42
    0x2c79e2f: mov    esi,0xcb8
    0x2c79e34: add    rsi,QWORD PTR [rbx+0x8]
    0x2c79e38: mov    rdi,r15
    0x2c79e3b: call   1f9d570 <GameCore::Exports::CityBuildings::CityBuildings(GameCore::City::Buildings*)@plt>
    0x2c79e40: jmp    2c79e56
    0x2c79e42: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79e46: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x2c79e4b: mov    rdi,r15
    0x2c79e4e: mov    rsi,rax
    0x2c79e51: call   1f1edb0 <GameCore::Exports::CityBuildings::CityBuildings(GameCore::Cache::City::Buildings const*)@plt>
    0x2c79e56: mov    rax,r15
    0x2c79e59: pop    rbx
    0x2c79e5a: pop    r14
    0x2c79e5c: pop    r15
    0x2c79e5e: ret
    0x2c79e5f: jmp    2c79e61
    0x2c79e61: mov    r14,rax
    0x2c79e64: mov    rdi,r15
    0x2c79e67: call   1eec3c0 <GameCore::Exports::CityBuildings::operator delete(void*)@plt>
    0x2c79e6c: mov    rdi,r14
    0x2c79e6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79e10";
}
// XP2 pending 0x2c79e80
GameCore::Interfaces::ICityBuildings1 * GameCore::Exports::City::EditBuildings() {
    /* XP2 assembly
    0x2c79e80: push   r15
    0x2c79e82: push   r14
    0x2c79e84: push   rbx
    0x2c79e85: mov    rbx,rdi
    0x2c79e88: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79e8c: mov    edi,0x20
    0x2c79e91: call   1e9bed0 <GameCore::Exports::CityBuildings::operator new(unsigned long)@plt>
    0x2c79e96: mov    r15,rax
    0x2c79e99: cmp    r14,0x0
    0x2c79e9d: je     2c79eb5
    0x2c79e9f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c79ea3: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2c79ea8: mov    rdi,r15
    0x2c79eab: mov    rsi,rax
    0x2c79eae: call   1f9d570 <GameCore::Exports::CityBuildings::CityBuildings(GameCore::City::Buildings*)@plt>
    0x2c79eb3: jmp    2c79ec9
    0x2c79eb5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79eb9: call   1f15690 <GameCore::Cache::City::Instance::GetBuildings() const@plt>
    0x2c79ebe: mov    rdi,r15
    0x2c79ec1: mov    rsi,rax
    0x2c79ec4: call   1f1edb0 <GameCore::Exports::CityBuildings::CityBuildings(GameCore::Cache::City::Buildings const*)@plt>
    0x2c79ec9: mov    rax,r15
    0x2c79ecc: pop    rbx
    0x2c79ecd: pop    r14
    0x2c79ecf: pop    r15
    0x2c79ed1: ret
    0x2c79ed2: jmp    2c79ed4
    0x2c79ed4: mov    r14,rax
    0x2c79ed7: mov    rdi,r15
    0x2c79eda: call   1eec3c0 <GameCore::Exports::CityBuildings::operator delete(void*)@plt>
    0x2c79edf: mov    rdi,r14
    0x2c79ee2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79e80";
}
// XP2 pending 0x2c79ef0
const GameCore::Interfaces::ICityBuildQueue1 * GameCore::Exports::City::GetBuildQueue() const {
    /* XP2 assembly
    0x2c79ef0: push   r15
    0x2c79ef2: push   r14
    0x2c79ef4: push   rbx
    0x2c79ef5: mov    rbx,rdi
    0x2c79ef8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79efc: mov    edi,0x20
    0x2c79f01: call   1e8e470 <GameCore::Exports::CityBuildQueue::operator new(unsigned long)@plt>
    0x2c79f06: mov    r15,rax
    0x2c79f09: cmp    r14,0x0
    0x2c79f0d: je     2c79f22
    0x2c79f0f: mov    esi,0x10d8
    0x2c79f14: add    rsi,QWORD PTR [rbx+0x8]
    0x2c79f18: mov    rdi,r15
    0x2c79f1b: call   1e70650 <GameCore::Exports::CityBuildQueue::CityBuildQueue(GameCore::City::BuildQueue*)@plt>
    0x2c79f20: jmp    2c79f36
    0x2c79f22: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79f26: call   1e4cbd0 <GameCore::Cache::City::Instance::GetBuildQueue() const@plt>
    0x2c79f2b: mov    rdi,r15
    0x2c79f2e: mov    rsi,rax
    0x2c79f31: call   1f3f0c0 <GameCore::Exports::CityBuildQueue::CityBuildQueue(GameCore::Cache::City::BuildQueue const*)@plt>
    0x2c79f36: mov    rax,r15
    0x2c79f39: pop    rbx
    0x2c79f3a: pop    r14
    0x2c79f3c: pop    r15
    0x2c79f3e: ret
    0x2c79f3f: jmp    2c79f41
    0x2c79f41: mov    r14,rax
    0x2c79f44: mov    rdi,r15
    0x2c79f47: call   1e7aca0 <GameCore::Exports::CityBuildQueue::operator delete(void*)@plt>
    0x2c79f4c: mov    rdi,r14
    0x2c79f4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79ef0";
}
// XP2 pending 0x2c79f60
GameCore::Interfaces::ICityBuildQueue1 * GameCore::Exports::City::EditBuildQueue() {
    /* XP2 assembly
    0x2c79f60: push   r15
    0x2c79f62: push   r14
    0x2c79f64: push   rbx
    0x2c79f65: mov    rbx,rdi
    0x2c79f68: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79f6c: mov    edi,0x20
    0x2c79f71: call   1e8e470 <GameCore::Exports::CityBuildQueue::operator new(unsigned long)@plt>
    0x2c79f76: mov    r15,rax
    0x2c79f79: cmp    r14,0x0
    0x2c79f7d: je     2c79f95
    0x2c79f7f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c79f83: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2c79f88: mov    rdi,r15
    0x2c79f8b: mov    rsi,rax
    0x2c79f8e: call   1e70650 <GameCore::Exports::CityBuildQueue::CityBuildQueue(GameCore::City::BuildQueue*)@plt>
    0x2c79f93: jmp    2c79fa9
    0x2c79f95: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c79f99: call   1e4cbd0 <GameCore::Cache::City::Instance::GetBuildQueue() const@plt>
    0x2c79f9e: mov    rdi,r15
    0x2c79fa1: mov    rsi,rax
    0x2c79fa4: call   1f3f0c0 <GameCore::Exports::CityBuildQueue::CityBuildQueue(GameCore::Cache::City::BuildQueue const*)@plt>
    0x2c79fa9: mov    rax,r15
    0x2c79fac: pop    rbx
    0x2c79fad: pop    r14
    0x2c79faf: pop    r15
    0x2c79fb1: ret
    0x2c79fb2: jmp    2c79fb4
    0x2c79fb4: mov    r14,rax
    0x2c79fb7: mov    rdi,r15
    0x2c79fba: call   1e7aca0 <GameCore::Exports::CityBuildQueue::operator delete(void*)@plt>
    0x2c79fbf: mov    rdi,r14
    0x2c79fc2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79f60";
}
// XP2 pending 0x2c79fd0
const GameCore::Interfaces::ICityGrowth1 * GameCore::Exports::City::GetGrowth() const {
    /* XP2 assembly
    0x2c79fd0: push   r15
    0x2c79fd2: push   r14
    0x2c79fd4: push   rbx
    0x2c79fd5: mov    rbx,rdi
    0x2c79fd8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c79fdc: mov    edi,0x20
    0x2c79fe1: call   1f5cb10 <GameCore::Exports::CityGrowth::operator new(unsigned long)@plt>
    0x2c79fe6: mov    r15,rax
    0x2c79fe9: cmp    r14,0x0
    0x2c79fed: je     2c7a002
    0x2c79fef: mov    esi,0x978
    0x2c79ff4: add    rsi,QWORD PTR [rbx+0x8]
    0x2c79ff8: mov    rdi,r15
    0x2c79ffb: call   1f6dd70 <GameCore::Exports::CityGrowth::CityGrowth(GameCore::City::Growth*)@plt>
    0x2c7a000: jmp    2c7a016
    0x2c7a002: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a006: call   1e54e50 <GameCore::Cache::City::Instance::GetGrowth() const@plt>
    0x2c7a00b: mov    rdi,r15
    0x2c7a00e: mov    rsi,rax
    0x2c7a011: call   1e50860 <GameCore::Exports::CityGrowth::CityGrowth(GameCore::Cache::City::Growth const*)@plt>
    0x2c7a016: mov    rax,r15
    0x2c7a019: pop    rbx
    0x2c7a01a: pop    r14
    0x2c7a01c: pop    r15
    0x2c7a01e: ret
    0x2c7a01f: jmp    2c7a021
    0x2c7a021: mov    r14,rax
    0x2c7a024: mov    rdi,r15
    0x2c7a027: call   1f292c0 <GameCore::Exports::CityGrowth::operator delete(void*)@plt>
    0x2c7a02c: mov    rdi,r14
    0x2c7a02f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c79fd0";
}
// XP2 pending 0x2c7a040
GameCore::Interfaces::ICityGrowth1 * GameCore::Exports::City::EditGrowth() {
    /* XP2 assembly
    0x2c7a040: push   r15
    0x2c7a042: push   r14
    0x2c7a044: push   rbx
    0x2c7a045: mov    rbx,rdi
    0x2c7a048: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a04c: mov    edi,0x20
    0x2c7a051: call   1f5cb10 <GameCore::Exports::CityGrowth::operator new(unsigned long)@plt>
    0x2c7a056: mov    r15,rax
    0x2c7a059: cmp    r14,0x0
    0x2c7a05d: je     2c7a075
    0x2c7a05f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a063: call   1faab00 <GameCore::City::Instance::EditGrowth()@plt>
    0x2c7a068: mov    rdi,r15
    0x2c7a06b: mov    rsi,rax
    0x2c7a06e: call   1f6dd70 <GameCore::Exports::CityGrowth::CityGrowth(GameCore::City::Growth*)@plt>
    0x2c7a073: jmp    2c7a089
    0x2c7a075: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a079: call   1e54e50 <GameCore::Cache::City::Instance::GetGrowth() const@plt>
    0x2c7a07e: mov    rdi,r15
    0x2c7a081: mov    rsi,rax
    0x2c7a084: call   1e50860 <GameCore::Exports::CityGrowth::CityGrowth(GameCore::Cache::City::Growth const*)@plt>
    0x2c7a089: mov    rax,r15
    0x2c7a08c: pop    rbx
    0x2c7a08d: pop    r14
    0x2c7a08f: pop    r15
    0x2c7a091: ret
    0x2c7a092: jmp    2c7a094
    0x2c7a094: mov    r14,rax
    0x2c7a097: mov    rdi,r15
    0x2c7a09a: call   1f292c0 <GameCore::Exports::CityGrowth::operator delete(void*)@plt>
    0x2c7a09f: mov    rdi,r14
    0x2c7a0a2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a040";
}
// XP2 pending 0x2c7a0b0
const GameCore::Interfaces::ICityCulture1 * GameCore::Exports::City::GetCulture() const {
    /* XP2 assembly
    0x2c7a0b0: push   r15
    0x2c7a0b2: push   r14
    0x2c7a0b4: push   rbx
    0x2c7a0b5: mov    rbx,rdi
    0x2c7a0b8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a0bc: mov    edi,0x20
    0x2c7a0c1: call   1f563b0 <GameCore::Exports::CityCulture::operator new(unsigned long)@plt>
    0x2c7a0c6: mov    r15,rax
    0x2c7a0c9: cmp    r14,0x0
    0x2c7a0cd: je     2c7a0e2
    0x2c7a0cf: mov    esi,0xb98
    0x2c7a0d4: add    rsi,QWORD PTR [rbx+0x8]
    0x2c7a0d8: mov    rdi,r15
    0x2c7a0db: call   1e4e480 <GameCore::Exports::CityCulture::CityCulture(GameCore::City::Culture*)@plt>
    0x2c7a0e0: jmp    2c7a0f6
    0x2c7a0e2: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a0e6: call   1e56350 <GameCore::Cache::City::Instance::GetCulture() const@plt>
    0x2c7a0eb: mov    rdi,r15
    0x2c7a0ee: mov    rsi,rax
    0x2c7a0f1: call   1ee2a00 <GameCore::Exports::CityCulture::CityCulture(GameCore::Cache::City::Culture const*)@plt>
    0x2c7a0f6: mov    rax,r15
    0x2c7a0f9: pop    rbx
    0x2c7a0fa: pop    r14
    0x2c7a0fc: pop    r15
    0x2c7a0fe: ret
    0x2c7a0ff: jmp    2c7a101
    0x2c7a101: mov    r14,rax
    0x2c7a104: mov    rdi,r15
    0x2c7a107: call   1f136f0 <GameCore::Exports::CityCulture::operator delete(void*)@plt>
    0x2c7a10c: mov    rdi,r14
    0x2c7a10f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a0b0";
}
// XP2 pending 0x2c7a120
GameCore::Interfaces::ICityCulture1 * GameCore::Exports::City::EditCulture() {
    /* XP2 assembly
    0x2c7a120: push   r15
    0x2c7a122: push   r14
    0x2c7a124: push   rbx
    0x2c7a125: mov    rbx,rdi
    0x2c7a128: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a12c: mov    edi,0x20
    0x2c7a131: call   1f563b0 <GameCore::Exports::CityCulture::operator new(unsigned long)@plt>
    0x2c7a136: mov    r15,rax
    0x2c7a139: cmp    r14,0x0
    0x2c7a13d: je     2c7a155
    0x2c7a13f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a143: call   1f65910 <GameCore::City::Instance::EditCulture()@plt>
    0x2c7a148: mov    rdi,r15
    0x2c7a14b: mov    rsi,rax
    0x2c7a14e: call   1e4e480 <GameCore::Exports::CityCulture::CityCulture(GameCore::City::Culture*)@plt>
    0x2c7a153: jmp    2c7a169
    0x2c7a155: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a159: call   1e56350 <GameCore::Cache::City::Instance::GetCulture() const@plt>
    0x2c7a15e: mov    rdi,r15
    0x2c7a161: mov    rsi,rax
    0x2c7a164: call   1ee2a00 <GameCore::Exports::CityCulture::CityCulture(GameCore::Cache::City::Culture const*)@plt>
    0x2c7a169: mov    rax,r15
    0x2c7a16c: pop    rbx
    0x2c7a16d: pop    r14
    0x2c7a16f: pop    r15
    0x2c7a171: ret
    0x2c7a172: jmp    2c7a174
    0x2c7a174: mov    r14,rax
    0x2c7a177: mov    rdi,r15
    0x2c7a17a: call   1f136f0 <GameCore::Exports::CityCulture::operator delete(void*)@plt>
    0x2c7a17f: mov    rdi,r14
    0x2c7a182: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a120";
}
// XP2 pending 0x2c7a190
const GameCore::Interfaces::ICityGold1 * GameCore::Exports::City::GetGold() const {
    /* XP2 assembly
    0x2c7a190: push   r15
    0x2c7a192: push   r14
    0x2c7a194: push   rbx
    0x2c7a195: mov    rbx,rdi
    0x2c7a198: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a19c: mov    edi,0x20
    0x2c7a1a1: call   1f2e100 <GameCore::Exports::CityGold::operator new(unsigned long)@plt>
    0x2c7a1a6: mov    r15,rax
    0x2c7a1a9: cmp    r14,0x0
    0x2c7a1ad: je     2c7a1c2
    0x2c7a1af: mov    esi,0x8c0
    0x2c7a1b4: add    rsi,QWORD PTR [rbx+0x8]
    0x2c7a1b8: mov    rdi,r15
    0x2c7a1bb: call   1e5d0c0 <GameCore::Exports::CityGold::CityGold(GameCore::City::Gold*)@plt>
    0x2c7a1c0: jmp    2c7a1d6
    0x2c7a1c2: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a1c6: call   1f37200 <GameCore::Cache::City::Instance::GetGold() const@plt>
    0x2c7a1cb: mov    rdi,r15
    0x2c7a1ce: mov    rsi,rax
    0x2c7a1d1: call   1f771b0 <GameCore::Exports::CityGold::CityGold(GameCore::Cache::City::Gold const*)@plt>
    0x2c7a1d6: mov    rax,r15
    0x2c7a1d9: pop    rbx
    0x2c7a1da: pop    r14
    0x2c7a1dc: pop    r15
    0x2c7a1de: ret
    0x2c7a1df: jmp    2c7a1e1
    0x2c7a1e1: mov    r14,rax
    0x2c7a1e4: mov    rdi,r15
    0x2c7a1e7: call   1f14500 <GameCore::Exports::CityGold::operator delete(void*)@plt>
    0x2c7a1ec: mov    rdi,r14
    0x2c7a1ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a190";
}
// XP2 pending 0x2c7a200
GameCore::Interfaces::ICityGold1 * GameCore::Exports::City::EditGold() {
    /* XP2 assembly
    0x2c7a200: push   r15
    0x2c7a202: push   r14
    0x2c7a204: push   rbx
    0x2c7a205: mov    rbx,rdi
    0x2c7a208: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a20c: mov    edi,0x20
    0x2c7a211: call   1f2e100 <GameCore::Exports::CityGold::operator new(unsigned long)@plt>
    0x2c7a216: mov    r15,rax
    0x2c7a219: cmp    r14,0x0
    0x2c7a21d: je     2c7a235
    0x2c7a21f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a223: call   1e30f90 <GameCore::City::Instance::EditGold()@plt>
    0x2c7a228: mov    rdi,r15
    0x2c7a22b: mov    rsi,rax
    0x2c7a22e: call   1e5d0c0 <GameCore::Exports::CityGold::CityGold(GameCore::City::Gold*)@plt>
    0x2c7a233: jmp    2c7a249
    0x2c7a235: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a239: call   1f37200 <GameCore::Cache::City::Instance::GetGold() const@plt>
    0x2c7a23e: mov    rdi,r15
    0x2c7a241: mov    rsi,rax
    0x2c7a244: call   1f771b0 <GameCore::Exports::CityGold::CityGold(GameCore::Cache::City::Gold const*)@plt>
    0x2c7a249: mov    rax,r15
    0x2c7a24c: pop    rbx
    0x2c7a24d: pop    r14
    0x2c7a24f: pop    r15
    0x2c7a251: ret
    0x2c7a252: jmp    2c7a254
    0x2c7a254: mov    r14,rax
    0x2c7a257: mov    rdi,r15
    0x2c7a25a: call   1f14500 <GameCore::Exports::CityGold::operator delete(void*)@plt>
    0x2c7a25f: mov    rdi,r14
    0x2c7a262: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a200";
}
// XP2 pending 0x2c7a270
const GameCore::Interfaces::ICityReligion1 * GameCore::Exports::City::GetReligion() const {
    /* XP2 assembly
    0x2c7a270: push   r15
    0x2c7a272: push   r14
    0x2c7a274: push   rbx
    0x2c7a275: mov    rbx,rdi
    0x2c7a278: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a27c: mov    edi,0x20
    0x2c7a281: call   1f0f5a0 <GameCore::Exports::CityReligion::operator new(unsigned long)@plt>
    0x2c7a286: mov    r15,rax
    0x2c7a289: cmp    r14,0x0
    0x2c7a28d: je     2c7a2a5
    0x2c7a28f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a293: call   1e59c80 <GameCore::City::Instance::EditReligion()@plt>
    0x2c7a298: mov    rdi,r15
    0x2c7a29b: mov    rsi,rax
    0x2c7a29e: call   1e9a290 <GameCore::Exports::CityReligion::CityReligion(GameCore::City::Religion*)@plt>
    0x2c7a2a3: jmp    2c7a2b9
    0x2c7a2a5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a2a9: call   1fb50f0 <GameCore::Cache::City::Instance::GetReligion() const@plt>
    0x2c7a2ae: mov    rdi,r15
    0x2c7a2b1: mov    rsi,rax
    0x2c7a2b4: call   1e62ac0 <GameCore::Exports::CityReligion::CityReligion(GameCore::Cache::City::Religion const*)@plt>
    0x2c7a2b9: mov    rax,r15
    0x2c7a2bc: pop    rbx
    0x2c7a2bd: pop    r14
    0x2c7a2bf: pop    r15
    0x2c7a2c1: ret
    0x2c7a2c2: jmp    2c7a2c4
    0x2c7a2c4: mov    r14,rax
    0x2c7a2c7: mov    rdi,r15
    0x2c7a2ca: call   1f38d60 <GameCore::Exports::CityReligion::operator delete(void*)@plt>
    0x2c7a2cf: mov    rdi,r14
    0x2c7a2d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a270";
}
// XP2 pending 0x2c7a2e0
GameCore::Interfaces::ICityReligion1 * GameCore::Exports::City::EditReligion() {
    /* XP2 assembly
    0x2c7a2e0: push   r15
    0x2c7a2e2: push   r14
    0x2c7a2e4: push   rbx
    0x2c7a2e5: mov    rbx,rdi
    0x2c7a2e8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a2ec: mov    edi,0x20
    0x2c7a2f1: call   1f0f5a0 <GameCore::Exports::CityReligion::operator new(unsigned long)@plt>
    0x2c7a2f6: mov    r15,rax
    0x2c7a2f9: cmp    r14,0x0
    0x2c7a2fd: je     2c7a315
    0x2c7a2ff: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a303: call   1e59c80 <GameCore::City::Instance::EditReligion()@plt>
    0x2c7a308: mov    rdi,r15
    0x2c7a30b: mov    rsi,rax
    0x2c7a30e: call   1e9a290 <GameCore::Exports::CityReligion::CityReligion(GameCore::City::Religion*)@plt>
    0x2c7a313: jmp    2c7a329
    0x2c7a315: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a319: call   1fb50f0 <GameCore::Cache::City::Instance::GetReligion() const@plt>
    0x2c7a31e: mov    rdi,r15
    0x2c7a321: mov    rsi,rax
    0x2c7a324: call   1e62ac0 <GameCore::Exports::CityReligion::CityReligion(GameCore::Cache::City::Religion const*)@plt>
    0x2c7a329: mov    rax,r15
    0x2c7a32c: pop    rbx
    0x2c7a32d: pop    r14
    0x2c7a32f: pop    r15
    0x2c7a331: ret
    0x2c7a332: jmp    2c7a334
    0x2c7a334: mov    r14,rax
    0x2c7a337: mov    rdi,r15
    0x2c7a33a: call   1f38d60 <GameCore::Exports::CityReligion::operator delete(void*)@plt>
    0x2c7a33f: mov    rdi,r14
    0x2c7a342: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a2e0";
}
// XP2 pending 0x2c7a350
const GameCore::Interfaces::ICityPower1 * GameCore::Exports::City::GetPower() const {
    /* XP2 assembly
    0x2c7a350: push   r15
    0x2c7a352: push   r14
    0x2c7a354: push   rbx
    0x2c7a355: mov    rbx,rdi
    0x2c7a358: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a35c: mov    edi,0x20
    0x2c7a361: call   1f64790 <GameCore::Exports::CityPower::operator new(unsigned long)@plt>
    0x2c7a366: mov    r15,rax
    0x2c7a369: cmp    r14,0x0
    0x2c7a36d: je     2c7a385
    0x2c7a36f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a373: call   1e57af0 <GameCore::City::Instance::EditPower()@plt>
    0x2c7a378: mov    rdi,r15
    0x2c7a37b: mov    rsi,rax
    0x2c7a37e: call   1e2e750 <GameCore::Exports::CityPower::CityPower(GameCore::City::Power*)@plt>
    0x2c7a383: jmp    2c7a399
    0x2c7a385: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a389: call   1e82fb0 <GameCore::Cache::City::Instance::GetPower()@plt>
    0x2c7a38e: mov    rdi,r15
    0x2c7a391: mov    rsi,rax
    0x2c7a394: call   1e78050 <GameCore::Exports::CityPower::CityPower(GameCore::Cache::City::Power const*)@plt>
    0x2c7a399: mov    rax,r15
    0x2c7a39c: pop    rbx
    0x2c7a39d: pop    r14
    0x2c7a39f: pop    r15
    0x2c7a3a1: ret
    0x2c7a3a2: jmp    2c7a3a4
    0x2c7a3a4: mov    r14,rax
    0x2c7a3a7: mov    rdi,r15
    0x2c7a3aa: call   1e231f0 <GameCore::Exports::CityPower::operator delete(void*)@plt>
    0x2c7a3af: mov    rdi,r14
    0x2c7a3b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a350";
}
// XP2 pending 0x2c7a3c0
GameCore::Interfaces::ICityPower1 * GameCore::Exports::City::EditPower() {
    /* XP2 assembly
    0x2c7a3c0: push   r15
    0x2c7a3c2: push   r14
    0x2c7a3c4: push   rbx
    0x2c7a3c5: mov    rbx,rdi
    0x2c7a3c8: mov    r14,QWORD PTR [rbx+0x8]
    0x2c7a3cc: mov    edi,0x20
    0x2c7a3d1: call   1f64790 <GameCore::Exports::CityPower::operator new(unsigned long)@plt>
    0x2c7a3d6: mov    r15,rax
    0x2c7a3d9: cmp    r14,0x0
    0x2c7a3dd: je     2c7a3f5
    0x2c7a3df: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7a3e3: call   1e57af0 <GameCore::City::Instance::EditPower()@plt>
    0x2c7a3e8: mov    rdi,r15
    0x2c7a3eb: mov    rsi,rax
    0x2c7a3ee: call   1e2e750 <GameCore::Exports::CityPower::CityPower(GameCore::City::Power*)@plt>
    0x2c7a3f3: jmp    2c7a409
    0x2c7a3f5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c7a3f9: call   1e82fb0 <GameCore::Cache::City::Instance::GetPower()@plt>
    0x2c7a3fe: mov    rdi,r15
    0x2c7a401: mov    rsi,rax
    0x2c7a404: call   1e78050 <GameCore::Exports::CityPower::CityPower(GameCore::Cache::City::Power const*)@plt>
    0x2c7a409: mov    rax,r15
    0x2c7a40c: pop    rbx
    0x2c7a40d: pop    r14
    0x2c7a40f: pop    r15
    0x2c7a411: ret
    0x2c7a412: jmp    2c7a414
    0x2c7a414: mov    r14,rax
    0x2c7a417: mov    rdi,r15
    0x2c7a41a: call   1e231f0 <GameCore::Exports::CityPower::operator delete(void*)@plt>
    0x2c7a41f: mov    rdi,r14
    0x2c7a422: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7a3c0";
}
// XP2 pending 0x2c7a430
const Data::TypedVariantMap & GameCore::Exports::City::GetProperties() const {
    /* XP2 assembly
    0x2c7a430: push   rax
    0x2c7a431: mov    rax,rdi
    0x2c7a434: mov    rdi,QWORD PTR [rax+0x8]
    0x2c7a438: test   rdi,rdi
    0x2c7a43b: je     2c7a444
    0x2c7a43d: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x2c7a442: pop    rcx
    0x2c7a443: ret
    0x2c7a444: mov    rdi,QWORD PTR [rax+0x10]
    0x2c7a448: call   1f7b3b0 <GameCore::Cache::City::Instance::GetProperties() const@plt>
    0x2c7a44d: pop    rcx
    0x2c7a44e: ret
    */
    throw "TODO: reconstruct 0x2c7a430";
}
// XP2 pending 0x2c7a470
void GameCore::Exports::City::Push(lua_State * L) const {
    /* XP2 assembly
    0x2c7a470: mov    rax,QWORD PTR [rdi+0x10]
    0x2c7a474: mov    rdi,rsi
    0x2c7a477: mov    rsi,rax
    0x2c7a47a: jmp    1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    */
    throw "TODO: reconstruct 0x2c7a470";
}
// XP2 pending 0x2c79ad0
void GameCore::Exports::City::Destroy() {
    /* XP2 assembly
    0x2c79ad0: jmp    1e529c0 <GameCore::Exports::City::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c79ad0";
}
// XP2 pending 0x2c7a4c0
unsigned int GameCore::Exports::City::IncrementReference() {
    /* XP2 assembly
    0x2c7a4c0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7a4c3: add    eax,0x1
    0x2c7a4c6: mov    DWORD PTR [rdi+0x18],eax
    0x2c7a4c9: ret
    */
    throw "TODO: reconstruct 0x2c7a4c0";
}
// XP2 pending 0x2c7a4d0
unsigned int GameCore::Exports::City::DecrementReference() {
    /* XP2 assembly
    0x2c7a4d0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c7a4d3: cmp    eax,0x1
    0x2c7a4d6: jne    2c7a4e5
    0x2c7a4d8: push   rax
    0x2c7a4d9: call   1e340d0 <GameCore::Exports::City::operator delete(void*)@plt>
    0x2c7a4de: xor    eax,eax
    0x2c7a4e0: add    rsp,0x8
    0x2c7a4e4: ret
    0x2c7a4e5: add    eax,0xffffffff
    0x2c7a4e8: mov    DWORD PTR [rdi+0x18],eax
    0x2c7a4eb: ret
    */
    throw "TODO: reconstruct 0x2c7a4d0";
}
// XP2 pending 0x2c799c0
void GameCore::Exports::City::operator delete(void * p) {
    /* XP2 assembly
    0x2c799c0: push   rax
    0x2c799c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c799c6: pop    rax
    0x2c799c7: ret
    0x2c799c8: mov    rdi,rax
    0x2c799cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c799c0";
}
// XP2 pending 0x2c799d0
void * GameCore::Exports::City::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c799d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c799d0";
}
#endif // XP2 scaffold
