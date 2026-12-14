
#if 0 // XP2 scaffold
// GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >
// XP2 pending 0x2ddab90
GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::SparsePlotData() {
    /* XP2 assembly
    0x2ddab90: push   r15
    0x2ddab92: push   r14
    0x2ddab94: push   rbx
    0x2ddab95: mov    rbx,rdi
    0x2ddab98: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ddab9d: lea    r14,[rbx+0x18]
    0x2ddaba1: mov    rdi,r14
    0x2ddaba4: call   1eb3b00 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ddaba9: lea    rdi,[rbx+0x30]
    0x2ddabad: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x2ddabb2: pop    rbx
    0x2ddabb3: pop    r14
    0x2ddabb5: pop    r15
    0x2ddabb7: ret
    0x2ddabb8: mov    r15,rax
    0x2ddabbb: mov    rdi,r14
    0x2ddabbe: call   1edb220 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ddabc3: jmp    2ddabc8
    0x2ddabc5: mov    r15,rax
    0x2ddabc8: mov    rdi,rbx
    0x2ddabcb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ddabd0: mov    rdi,r15
    0x2ddabd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ddab90";
}
// XP2 pending 0x2ddba90
GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::~SparsePlotData() {
    /* XP2 assembly
    0x2ddba90: push   rbx
    0x2ddba91: mov    rbx,rdi
    0x2ddba94: lea    rdi,[rbx+0x30]
    0x2ddba98: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2ddba9d: lea    rdi,[rbx+0x18]
    0x2ddbaa1: call   1edb220 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ddbaa6: mov    rdi,rbx
    0x2ddbaa9: pop    rbx
    0x2ddbaaa: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2ddba90";
}
// XP2 pending 0x2ddbcb0
GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::operator=(GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > &&) {
    /* XP2 assembly
    0x2ddbcb0: push   r14
    0x2ddbcb2: push   rbx
    0x2ddbcb3: push   rax
    0x2ddbcb4: mov    rbx,rsi
    0x2ddbcb7: mov    r14,rdi
    0x2ddbcba: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2ddbcbf: lea    rdi,[r14+0x18]
    0x2ddbcc3: lea    rsi,[rbx+0x18]
    0x2ddbcc7: call   1f1d7b0 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2ddbccc: lea    rdi,[r14+0x30]
    0x2ddbcd0: add    rbx,0x30
    0x2ddbcd4: mov    rsi,rbx
    0x2ddbcd7: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2ddbcdc: mov    rax,r14
    0x2ddbcdf: add    rsp,0x8
    0x2ddbce3: pop    rbx
    0x2ddbce4: pop    r14
    0x2ddbce6: ret
    */
    throw "TODO: reconstruct 0x2ddbcb0";
}
// XP2 pending 0x2de1f20
GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::operator=(const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > &) {
    /* XP2 assembly
    0x2de1f20: push   r14
    0x2de1f22: push   rbx
    0x2de1f23: push   rax
    0x2de1f24: mov    rbx,rsi
    0x2de1f27: mov    r14,rdi
    0x2de1f2a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2de1f2f: lea    rdi,[r14+0x18]
    0x2de1f33: lea    rsi,[rbx+0x18]
    0x2de1f37: call   1f550b0 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2de1f3c: lea    rdi,[r14+0x30]
    0x2de1f40: add    rbx,0x30
    0x2de1f44: mov    rsi,rbx
    0x2de1f47: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2de1f4c: mov    rax,r14
    0x2de1f4f: add    rsp,0x8
    0x2de1f53: pop    rbx
    0x2de1f54: pop    r14
    0x2de1f56: ret
    */
    throw "TODO: reconstruct 0x2de1f20";
}
// XP2 pending 0x2ddbca0
AutoVariableString GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::toString() const {
    /* XP2 assembly
    0x2ddbca0: push   rbx
    0x2ddbca1: mov    rbx,rdi
    0x2ddbca4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ddbca9: mov    rax,rbx
    0x2ddbcac: pop    rbx
    0x2ddbcad: ret
    */
    throw "TODO: reconstruct 0x2ddbca0";
}
// XP2 pending 0x2dd8cd0
void GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::Initialize(int numEntries, const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & emptyData) {
    /* XP2 assembly
    0x2dd8cd0: push   r14
    0x2dd8cd2: push   rbx
    0x2dd8cd3: push   rax
    0x2dd8cd4: mov    r14,rdx
    0x2dd8cd7: mov    rbx,rdi
    0x2dd8cda: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2dd8ce2: lea    rdx,[rsp+0x4]
    0x2dd8ce7: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2dd8cec: add    rbx,0x30
    0x2dd8cf0: mov    rdi,rbx
    0x2dd8cf3: mov    rsi,r14
    0x2dd8cf6: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2dd8cfb: add    rsp,0x8
    0x2dd8cff: pop    rbx
    0x2dd8d00: pop    r14
    0x2dd8d02: ret
    */
    throw "TODO: reconstruct 0x2dd8cd0";
}
// XP2 pending 0x2dd8f10
GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::operator[](int index) {
    /* XP2 assembly
    0x2dd8f10: push   rbp
    0x2dd8f11: push   r15
    0x2dd8f13: push   r14
    0x2dd8f15: push   rbx
    0x2dd8f16: push   rax
    0x2dd8f17: mov    ebp,esi
    0x2dd8f19: mov    rbx,rdi
    0x2dd8f1c: test   ebp,ebp
    0x2dd8f1e: js     2dd8f63
    0x2dd8f20: mov    rdi,rbx
    0x2dd8f23: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2dd8f28: cmp    eax,ebp
    0x2dd8f2a: jle    2dd8f63
    0x2dd8f2c: movsxd r15,ebp
    0x2dd8f2f: mov    rdi,rbx
    0x2dd8f32: mov    rsi,r15
    0x2dd8f35: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2dd8f3a: lea    r14,[rbx+0x18]
    0x2dd8f3e: cmp    DWORD PTR [rax],0xffffffff
    0x2dd8f41: je     2dd8f75
    0x2dd8f43: mov    rdi,rbx
    0x2dd8f46: mov    rsi,r15
    0x2dd8f49: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2dd8f4e: movsxd rsi,DWORD PTR [rax]
    0x2dd8f51: mov    rdi,r14
    0x2dd8f54: add    rsp,0x8
    0x2dd8f58: pop    rbx
    0x2dd8f59: pop    r14
    0x2dd8f5b: pop    r15
    0x2dd8f5d: pop    rbp
    0x2dd8f5e: jmp    1e4b930 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2dd8f63: add    rbx,0x30
    0x2dd8f67: mov    rax,rbx
    0x2dd8f6a: add    rsp,0x8
    0x2dd8f6e: pop    rbx
    0x2dd8f6f: pop    r14
    0x2dd8f71: pop    r15
    0x2dd8f73: pop    rbp
    0x2dd8f74: ret
    0x2dd8f75: mov    rdi,r14
    0x2dd8f78: call   1e03190 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2dd8f7d: mov    ebp,eax
    0x2dd8f7f: mov    rdi,rbx
    0x2dd8f82: mov    rsi,r15
    0x2dd8f85: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2dd8f8a: mov    DWORD PTR [rax],ebp
    0x2dd8f8c: add    rbx,0x30
    0x2dd8f90: mov    rdi,r14
    0x2dd8f93: mov    rsi,rbx
    0x2dd8f96: call   1f90490 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2dd8f9b: mov    rdi,r14
    0x2dd8f9e: add    rsp,0x8
    0x2dd8fa2: pop    rbx
    0x2dd8fa3: pop    r14
    0x2dd8fa5: pop    r15
    0x2dd8fa7: pop    rbp
    0x2dd8fa8: jmp    1e52b50 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    */
    throw "TODO: reconstruct 0x2dd8f10";
}
// XP2 pending 0x2dd91f0
const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::operator[](int index) const {
    /* XP2 assembly
    0x2dd91f0: push   rbp
    0x2dd91f1: push   r14
    0x2dd91f3: push   rbx
    0x2dd91f4: mov    ebp,esi
    0x2dd91f6: mov    rbx,rdi
    0x2dd91f9: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2dd91fe: test   eax,eax
    0x2dd9200: je     2dd9243
    0x2dd9202: test   ebp,ebp
    0x2dd9204: js     2dd9243
    0x2dd9206: mov    rdi,rbx
    0x2dd9209: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2dd920e: cmp    eax,ebp
    0x2dd9210: jle    2dd9243
    0x2dd9212: movsxd rbp,ebp
    0x2dd9215: mov    rdi,rbx
    0x2dd9218: mov    rsi,rbp
    0x2dd921b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2dd9220: cmp    DWORD PTR [rax],0xffffffff
    0x2dd9223: je     2dd9243
    0x2dd9225: lea    r14,[rbx+0x18]
    0x2dd9229: mov    rdi,rbx
    0x2dd922c: mov    rsi,rbp
    0x2dd922f: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2dd9234: movsxd rsi,DWORD PTR [rax]
    0x2dd9237: mov    rdi,r14
    0x2dd923a: pop    rbx
    0x2dd923b: pop    r14
    0x2dd923d: pop    rbp
    0x2dd923e: jmp    1fa70e0 <Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2dd9243: add    rbx,0x30
    0x2dd9247: mov    rax,rbx
    0x2dd924a: pop    rbx
    0x2dd924b: pop    r14
    0x2dd924d: pop    rbp
    0x2dd924e: ret
    */
    throw "TODO: reconstruct 0x2dd91f0";
}
// XP2 pending 0x2ddbac0
void GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kReadFrom) {
    /* XP2 assembly
    0x2ddbac0: push   r14
    0x2ddbac2: push   rbx
    0x2ddbac3: push   rax
    0x2ddbac4: mov    rbx,rsi
    0x2ddbac7: mov    r14,rdi
    0x2ddbaca: mov    DWORD PTR [rsp+0x4],0x4
    0x2ddbad2: lea    rsi,[rsp+0x4]
    0x2ddbad7: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2ddbadc: lea    rsi,[rbx+0x30]
    0x2ddbae0: mov    rdi,r14
    0x2ddbae3: call   1f591a0 <Serialization::OStream& Serialization::operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(Serialization::OStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2ddbae8: mov    rdi,r14
    0x2ddbaeb: mov    rsi,rbx
    0x2ddbaee: call   1f3c500 <Serialization::OStream& Serialization::operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddbaf3: add    rbx,0x18
    0x2ddbaf7: mov    rdi,r14
    0x2ddbafa: mov    rsi,rbx
    0x2ddbafd: call   1f87300 <Serialization::OStream& Serialization::operator<< <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddbb02: add    rsp,0x8
    0x2ddbb06: pop    rbx
    0x2ddbb07: pop    r14
    0x2ddbb09: ret
    */
    throw "TODO: reconstruct 0x2ddbac0";
}
// XP2 pending 0x2ddb7c0
void GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > & kWriteTo) {
    /* XP2 assembly
    0x2ddb7c0: push   r14
    0x2ddb7c2: push   rbx
    0x2ddb7c3: push   rax
    0x2ddb7c4: mov    rbx,rsi
    0x2ddb7c7: mov    r14,rdi
    0x2ddb7ca: lea    rsi,[rsp+0x4]
    0x2ddb7cf: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2ddb7d4: lea    rsi,[rbx+0x30]
    0x2ddb7d8: mov    rdi,r14
    0x2ddb7db: call   1f58a10 <Serialization::IStream& Serialization::operator>><int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&)@plt>
    0x2ddb7e0: mov    rdi,r14
    0x2ddb7e3: mov    rsi,rbx
    0x2ddb7e6: call   1ec6c70 <Serialization::IStream& Serialization::operator>><int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddb7eb: add    rbx,0x18
    0x2ddb7ef: mov    rdi,r14
    0x2ddb7f2: mov    rsi,rbx
    0x2ddb7f5: call   1e1ad20 <Serialization::IStream& Serialization::operator>><GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddb7fa: add    rsp,0x8
    0x2ddb7fe: pop    rbx
    0x2ddb7ff: pop    r14
    0x2ddb801: ret
    */
    throw "TODO: reconstruct 0x2ddb7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >
// XP2 pending 0x2ddecd0
GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::SparsePlotData() {
    /* XP2 assembly
    0x2ddecd0: push   r15
    0x2ddecd2: push   r14
    0x2ddecd4: push   rbx
    0x2ddecd5: mov    rbx,rdi
    0x2ddecd8: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ddecdd: lea    r14,[rbx+0x18]
    0x2ddece1: mov    rdi,r14
    0x2ddece4: call   1f9c6d0 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ddece9: lea    rdi,[rbx+0x30]
    0x2ddeced: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2ddecf2: pop    rbx
    0x2ddecf3: pop    r14
    0x2ddecf5: pop    r15
    0x2ddecf7: ret
    0x2ddecf8: mov    r15,rax
    0x2ddecfb: mov    rdi,r14
    0x2ddecfe: call   1e12b60 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2dded03: jmp    2dded08
    0x2dded05: mov    r15,rax
    0x2dded08: mov    rdi,rbx
    0x2dded0b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2dded10: mov    rdi,r15
    0x2dded13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ddecd0";
}
// XP2 pending 0x2ddfbd0
GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::~SparsePlotData() {
    /* XP2 assembly
    0x2ddfbd0: push   rbx
    0x2ddfbd1: mov    rbx,rdi
    0x2ddfbd4: lea    rdi,[rbx+0x30]
    0x2ddfbd8: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ddfbdd: lea    rdi,[rbx+0x18]
    0x2ddfbe1: call   1e12b60 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ddfbe6: mov    rdi,rbx
    0x2ddfbe9: pop    rbx
    0x2ddfbea: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2ddfbd0";
}
// XP2 pending 0x2ddfdf0
GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::operator=(GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > &&) {
    /* XP2 assembly
    0x2ddfdf0: push   r14
    0x2ddfdf2: push   rbx
    0x2ddfdf3: push   rax
    0x2ddfdf4: mov    rbx,rsi
    0x2ddfdf7: mov    r14,rdi
    0x2ddfdfa: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2ddfdff: lea    rdi,[r14+0x18]
    0x2ddfe03: lea    rsi,[rbx+0x18]
    0x2ddfe07: call   1f2fd00 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2ddfe0c: lea    rdi,[r14+0x30]
    0x2ddfe10: add    rbx,0x30
    0x2ddfe14: mov    rsi,rbx
    0x2ddfe17: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2ddfe1c: mov    rax,r14
    0x2ddfe1f: add    rsp,0x8
    0x2ddfe23: pop    rbx
    0x2ddfe24: pop    r14
    0x2ddfe26: ret
    */
    throw "TODO: reconstruct 0x2ddfdf0";
}
// XP2 pending 0x2de27c0
GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::operator=(const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > &) {
    /* XP2 assembly
    0x2de27c0: push   r14
    0x2de27c2: push   rbx
    0x2de27c3: push   rax
    0x2de27c4: mov    rbx,rsi
    0x2de27c7: mov    r14,rdi
    0x2de27ca: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2de27cf: lea    rdi,[r14+0x18]
    0x2de27d3: lea    rsi,[rbx+0x18]
    0x2de27d7: call   1e93600 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2de27dc: lea    rdi,[r14+0x30]
    0x2de27e0: add    rbx,0x30
    0x2de27e4: mov    rsi,rbx
    0x2de27e7: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2de27ec: mov    rax,r14
    0x2de27ef: add    rsp,0x8
    0x2de27f3: pop    rbx
    0x2de27f4: pop    r14
    0x2de27f6: ret
    */
    throw "TODO: reconstruct 0x2de27c0";
}
// XP2 pending 0x2ddfde0
AutoVariableString GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::toString() const {
    /* XP2 assembly
    0x2ddfde0: push   rbx
    0x2ddfde1: mov    rbx,rdi
    0x2ddfde4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ddfde9: mov    rax,rbx
    0x2ddfdec: pop    rbx
    0x2ddfded: ret
    */
    throw "TODO: reconstruct 0x2ddfde0";
}
// XP2 pending 0x2dd8d50
void GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Initialize(int numEntries, const eastl::vector<int, eastl::allocator> & emptyData) {
    /* XP2 assembly
    0x2dd8d50: push   r14
    0x2dd8d52: push   rbx
    0x2dd8d53: push   rax
    0x2dd8d54: mov    r14,rdx
    0x2dd8d57: mov    rbx,rdi
    0x2dd8d5a: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2dd8d62: lea    rdx,[rsp+0x4]
    0x2dd8d67: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2dd8d6c: add    rbx,0x30
    0x2dd8d70: mov    rdi,rbx
    0x2dd8d73: mov    rsi,r14
    0x2dd8d76: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2dd8d7b: add    rsp,0x8
    0x2dd8d7f: pop    rbx
    0x2dd8d80: pop    r14
    0x2dd8d82: ret
    */
    throw "TODO: reconstruct 0x2dd8d50";
}
// XP2 pending 0x2de9b50
void GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Clear() {
    /* XP2 assembly
    0x2de9b50: push   rbx
    0x2de9b51: mov    rbx,rdi
    0x2de9b54: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2de9b59: add    rbx,0x18
    0x2de9b5d: mov    rdi,rbx
    0x2de9b60: pop    rbx
    0x2de9b61: jmp    1eeccf0 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2de9b50";
}
// XP2 pending 0x2de9f70
bool GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::IsEmpty() const {
    /* XP2 assembly
    0x2de9f70: push   rax
    0x2de9f71: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2de9f76: test   eax,eax
    0x2de9f78: sete   al
    0x2de9f7b: pop    rcx
    0x2de9f7c: ret
    */
    throw "TODO: reconstruct 0x2de9f70";
}
// XP2 pending 0x2de9c50
uint GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Size() const {
    /* XP2 assembly
    0x2de9c50: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2de9c50";
}
// XP2 pending 0x2de9f80
bool GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::IsAllocated(int index) const {
    /* XP2 assembly
    0x2de9f80: push   rbp
    0x2de9f81: push   rbx
    0x2de9f82: push   rax
    0x2de9f83: mov    ebp,esi
    0x2de9f85: mov    rbx,rdi
    0x2de9f88: test   ebp,ebp
    0x2de9f8a: js     2de9fab
    0x2de9f8c: mov    rdi,rbx
    0x2de9f8f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2de9f94: cmp    eax,ebp
    0x2de9f96: jle    2de9fab
    0x2de9f98: movsxd rsi,ebp
    0x2de9f9b: mov    rdi,rbx
    0x2de9f9e: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2de9fa3: cmp    DWORD PTR [rax],0xffffffff
    0x2de9fa6: setne  al
    0x2de9fa9: jmp    2de9fad
    0x2de9fab: xor    eax,eax
    0x2de9fad: add    rsp,0x8
    0x2de9fb1: pop    rbx
    0x2de9fb2: pop    rbp
    0x2de9fb3: ret
    */
    throw "TODO: reconstruct 0x2de9f80";
}
// XP2 pending 0x2de9fc0
eastl::vector<int, eastl::allocator> & GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::operator[](int index) {
    /* XP2 assembly
    0x2de9fc0: push   rbp
    0x2de9fc1: push   r15
    0x2de9fc3: push   r14
    0x2de9fc5: push   rbx
    0x2de9fc6: push   rax
    0x2de9fc7: mov    ebp,esi
    0x2de9fc9: mov    rbx,rdi
    0x2de9fcc: test   ebp,ebp
    0x2de9fce: js     2dea013
    0x2de9fd0: mov    rdi,rbx
    0x2de9fd3: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2de9fd8: cmp    eax,ebp
    0x2de9fda: jle    2dea013
    0x2de9fdc: movsxd r15,ebp
    0x2de9fdf: mov    rdi,rbx
    0x2de9fe2: mov    rsi,r15
    0x2de9fe5: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2de9fea: lea    r14,[rbx+0x18]
    0x2de9fee: cmp    DWORD PTR [rax],0xffffffff
    0x2de9ff1: je     2dea025
    0x2de9ff3: mov    rdi,rbx
    0x2de9ff6: mov    rsi,r15
    0x2de9ff9: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2de9ffe: movsxd rsi,DWORD PTR [rax]
    0x2dea001: mov    rdi,r14
    0x2dea004: add    rsp,0x8
    0x2dea008: pop    rbx
    0x2dea009: pop    r14
    0x2dea00b: pop    r15
    0x2dea00d: pop    rbp
    0x2dea00e: jmp    1ea2570 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2dea013: add    rbx,0x30
    0x2dea017: mov    rax,rbx
    0x2dea01a: add    rsp,0x8
    0x2dea01e: pop    rbx
    0x2dea01f: pop    r14
    0x2dea021: pop    r15
    0x2dea023: pop    rbp
    0x2dea024: ret
    0x2dea025: mov    rdi,r14
    0x2dea028: call   1ea0830 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2dea02d: mov    ebp,eax
    0x2dea02f: mov    rdi,rbx
    0x2dea032: mov    rsi,r15
    0x2dea035: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2dea03a: mov    DWORD PTR [rax],ebp
    0x2dea03c: add    rbx,0x30
    0x2dea040: mov    rdi,r14
    0x2dea043: mov    rsi,rbx
    0x2dea046: call   1e2de80 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::push_back(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2dea04b: mov    rdi,r14
    0x2dea04e: add    rsp,0x8
    0x2dea052: pop    rbx
    0x2dea053: pop    r14
    0x2dea055: pop    r15
    0x2dea057: pop    rbp
    0x2dea058: jmp    1e1b310 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    */
    throw "TODO: reconstruct 0x2de9fc0";
}
// XP2 pending 0x2de9c60
const eastl::vector<int, eastl::allocator> & GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::operator[](int index) const {
    /* XP2 assembly
    0x2de9c60: push   rbp
    0x2de9c61: push   r14
    0x2de9c63: push   rbx
    0x2de9c64: mov    ebp,esi
    0x2de9c66: mov    rbx,rdi
    0x2de9c69: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2de9c6e: test   eax,eax
    0x2de9c70: je     2de9cb3
    0x2de9c72: test   ebp,ebp
    0x2de9c74: js     2de9cb3
    0x2de9c76: mov    rdi,rbx
    0x2de9c79: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2de9c7e: cmp    eax,ebp
    0x2de9c80: jle    2de9cb3
    0x2de9c82: movsxd rbp,ebp
    0x2de9c85: mov    rdi,rbx
    0x2de9c88: mov    rsi,rbp
    0x2de9c8b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2de9c90: cmp    DWORD PTR [rax],0xffffffff
    0x2de9c93: je     2de9cb3
    0x2de9c95: lea    r14,[rbx+0x18]
    0x2de9c99: mov    rdi,rbx
    0x2de9c9c: mov    rsi,rbp
    0x2de9c9f: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2de9ca4: movsxd rsi,DWORD PTR [rax]
    0x2de9ca7: mov    rdi,r14
    0x2de9caa: pop    rbx
    0x2de9cab: pop    r14
    0x2de9cad: pop    rbp
    0x2de9cae: jmp    1f90d80 <Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2de9cb3: add    rbx,0x30
    0x2de9cb7: mov    rax,rbx
    0x2de9cba: pop    rbx
    0x2de9cbb: pop    r14
    0x2de9cbd: pop    rbp
    0x2de9cbe: ret
    */
    throw "TODO: reconstruct 0x2de9c60";
}
// XP2 pending 0x2ddfc00
void GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Serialize(Serialization::OStream & kSaveTo, const GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kReadFrom) {
    /* XP2 assembly
    0x2ddfc00: push   r14
    0x2ddfc02: push   rbx
    0x2ddfc03: push   rax
    0x2ddfc04: mov    rbx,rsi
    0x2ddfc07: mov    r14,rdi
    0x2ddfc0a: mov    DWORD PTR [rsp+0x4],0x4
    0x2ddfc12: lea    rsi,[rsp+0x4]
    0x2ddfc17: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2ddfc1c: lea    rsi,[rbx+0x30]
    0x2ddfc20: mov    rdi,r14
    0x2ddfc23: call   1f66240 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2ddfc28: mov    rdi,r14
    0x2ddfc2b: mov    rsi,rbx
    0x2ddfc2e: call   1f3c500 <Serialization::OStream& Serialization::operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddfc33: add    rbx,0x18
    0x2ddfc37: mov    rdi,r14
    0x2ddfc3a: mov    rsi,rbx
    0x2ddfc3d: call   1f60b70 <Serialization::OStream& Serialization::operator<< <eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2ddfc42: add    rsp,0x8
    0x2ddfc46: pop    rbx
    0x2ddfc47: pop    r14
    0x2ddfc49: ret
    */
    throw "TODO: reconstruct 0x2ddfc00";
}
// XP2 pending 0x2ddf900
void GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Deserialize(Serialization::IStream & kLoadFrom, GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> > & kWriteTo) {
    /* XP2 assembly
    0x2ddf900: push   r14
    0x2ddf902: push   rbx
    0x2ddf903: push   rax
    0x2ddf904: mov    rbx,rsi
    0x2ddf907: mov    r14,rdi
    0x2ddf90a: lea    rsi,[rsp+0x4]
    0x2ddf90f: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2ddf914: lea    rsi,[rbx+0x30]
    0x2ddf918: mov    rdi,r14
    0x2ddf91b: call   1ea6ee0 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, eastl::vector<int, eastl::allocator>&)@plt>
    0x2ddf920: mov    rdi,r14
    0x2ddf923: mov    rsi,rbx
    0x2ddf926: call   1ec6c70 <Serialization::IStream& Serialization::operator>><int, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddf92b: add    rbx,0x18
    0x2ddf92f: mov    rdi,r14
    0x2ddf932: mov    rsi,rbx
    0x2ddf935: call   1f7e0a0 <Serialization::IStream& Serialization::operator>><eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<eastl::vector<int, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2ddf93a: add    rsp,0x8
    0x2ddf93e: pop    rbx
    0x2ddf93f: pop    r14
    0x2ddf941: ret
    */
    throw "TODO: reconstruct 0x2ddf900";
}
#endif // XP2 scaffold
