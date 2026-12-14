#include "xp2/GameCore/IndexSerializer/functions.hpp"

namespace xp2::GameCore::IndexSerializer {

// XP2 pending 0x2194880
void YieldTypes_ReadArray(xp2::Serialization::IStream & readFrom, xp2::Type<"GameCore::YieldIndexList<int>"> & writeTo, bool needsize, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2194880: push   rbp
    0x2194881: push   r15
    0x2194883: push   r14
    0x2194885: push   rbx
    0x2194886: push   rax
    0x2194887: mov    ebp,edx
    0x2194889: mov    r14,rsi
    0x219488c: mov    r15,rdi
    0x219488f: call   1e70de0 <GameCore::IndexSerializer::GetVersion()@plt>
    0x2194894: mov    ebx,eax
    0x2194896: mov    rdi,r14
    0x2194899: call   1e52000 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset()@plt>
    0x219489e: test   ebx,ebx
    0x21948a0: jle    21948b2
    0x21948a2: mov    rdi,r15
    0x21948a5: mov    rsi,r14
    0x21948a8: call   1f58a10 <Serialization::IStream& Serialization::operator>><int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(Serialization::IStream&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&)@plt>
    0x21948ad: jmp    21949a2
    0x21948b2: test   bpl,bpl
    0x21948b5: je     21948c4
    0x21948b7: lea    rsi,[rsp+0x4]
    0x21948bc: mov    rdi,r15
    0x21948bf: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x21948c4: mov    rsi,rsp
    0x21948c7: mov    rdi,r15
    0x21948ca: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x21948cf: mov    rax,QWORD PTR [rip+0x1981eda]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21948d6: mov    esi,DWORD PTR [rax]
    0x21948d8: test   esi,esi
    0x21948da: js     21948e9
    0x21948dc: mov    ebx,DWORD PTR [rsp]
    0x21948df: mov    rdi,r14
    0x21948e2: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21948e7: mov    DWORD PTR [rax],ebx
    0x21948e9: mov    rsi,rsp
    0x21948ec: mov    rdi,r15
    0x21948ef: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x21948f4: mov    rax,QWORD PTR [rip+0x1977f5d]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21948fb: mov    esi,DWORD PTR [rax]
    0x21948fd: test   esi,esi
    0x21948ff: js     219490e
    0x2194901: mov    ebx,DWORD PTR [rsp]
    0x2194904: mov    rdi,r14
    0x2194907: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x219490c: mov    DWORD PTR [rax],ebx
    0x219490e: mov    rsi,rsp
    0x2194911: mov    rdi,r15
    0x2194914: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2194919: mov    rax,QWORD PTR [rip+0x19780e0]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2194920: mov    esi,DWORD PTR [rax]
    0x2194922: test   esi,esi
    0x2194924: js     2194933
    0x2194926: mov    ebx,DWORD PTR [rsp]
    0x2194929: mov    rdi,r14
    0x219492c: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2194931: mov    DWORD PTR [rax],ebx
    0x2194933: mov    rsi,rsp
    0x2194936: mov    rdi,r15
    0x2194939: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x219493e: mov    rax,QWORD PTR [rip+0x197f103]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x2194945: mov    esi,DWORD PTR [rax]
    0x2194947: test   esi,esi
    0x2194949: js     2194958
    0x219494b: mov    ebx,DWORD PTR [rsp]
    0x219494e: mov    rdi,r14
    0x2194951: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2194956: mov    DWORD PTR [rax],ebx
    0x2194958: mov    rsi,rsp
    0x219495b: mov    rdi,r15
    0x219495e: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2194963: mov    rax,QWORD PTR [rip+0x1988586]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x219496a: mov    esi,DWORD PTR [rax]
    0x219496c: test   esi,esi
    0x219496e: js     219497d
    0x2194970: mov    ebx,DWORD PTR [rsp]
    0x2194973: mov    rdi,r14
    0x2194976: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x219497b: mov    DWORD PTR [rax],ebx
    0x219497d: mov    rsi,rsp
    0x2194980: mov    rdi,r15
    0x2194983: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2194988: mov    rax,QWORD PTR [rip+0x197b0e9]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x219498f: mov    esi,DWORD PTR [rax]
    0x2194991: test   esi,esi
    0x2194993: js     21949a2
    0x2194995: mov    ebx,DWORD PTR [rsp]
    0x2194998: mov    rdi,r14
    0x219499b: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21949a0: mov    DWORD PTR [rax],ebx
    0x21949a2: add    rsp,0x8
    0x21949a6: pop    rbx
    0x21949a7: pop    r14
    0x21949a9: pop    r15
    0x21949ab: pop    rbp
    0x21949ac: ret
    */
    xp2::unimplemented(0x2194880);
}

// XP2 pending 0x289a040
void YieldTypes_ReadArray(xp2::Serialization::IStream & readFrom, xp2::Type<"GameCore::YieldIndexList<FixedPointT<8> >"> & writeTo, bool needsize, xp2::Specialization<"FixedPointT<8> ">) {
    /* XP2 assembly
    0x289a040: push   rbp
    0x289a041: push   r15
    0x289a043: push   r14
    0x289a045: push   rbx
    0x289a046: push   rax
    0x289a047: mov    ebp,edx
    0x289a049: mov    r14,rsi
    0x289a04c: mov    r15,rdi
    0x289a04f: call   1e70de0 <GameCore::IndexSerializer::GetVersion()@plt>
    0x289a054: mov    ebx,eax
    0x289a056: mov    rdi,r14
    0x289a059: call   1fab0d0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset()@plt>
    0x289a05e: test   ebx,ebx
    0x289a060: jle    289a072
    0x289a062: mov    rdi,r15
    0x289a065: mov    rsi,r14
    0x289a068: call   1f65990 <Serialization::IStream& Serialization::operator>><FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(Serialization::IStream&, GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&)@plt>
    0x289a06d: jmp    289a191
    0x289a072: test   bpl,bpl
    0x289a075: je     289a084
    0x289a077: lea    rsi,[rsp+0x4]
    0x289a07c: mov    rdi,r15
    0x289a07f: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x289a084: mov    rbx,rsp
    0x289a087: mov    rdi,rbx
    0x289a08a: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x289a08f: mov    rdi,r15
    0x289a092: mov    rsi,rbx
    0x289a095: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x289a09a: mov    rax,QWORD PTR [rip+0x127c70f]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x289a0a1: mov    esi,DWORD PTR [rax]
    0x289a0a3: test   esi,esi
    0x289a0a5: js     289a0ba
    0x289a0a7: mov    rdi,r14
    0x289a0aa: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x289a0af: mov    rsi,rsp
    0x289a0b2: mov    rdi,rax
    0x289a0b5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289a0ba: mov    rsi,rsp
    0x289a0bd: mov    rdi,r15
    0x289a0c0: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x289a0c5: mov    rax,QWORD PTR [rip+0x127278c]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x289a0cc: mov    esi,DWORD PTR [rax]
    0x289a0ce: test   esi,esi
    0x289a0d0: js     289a0e5
    0x289a0d2: mov    rdi,r14
    0x289a0d5: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x289a0da: mov    rsi,rsp
    0x289a0dd: mov    rdi,rax
    0x289a0e0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289a0e5: mov    rsi,rsp
    0x289a0e8: mov    rdi,r15
    0x289a0eb: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x289a0f0: mov    rax,QWORD PTR [rip+0x1272909]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x289a0f7: mov    esi,DWORD PTR [rax]
    0x289a0f9: test   esi,esi
    0x289a0fb: js     289a110
    0x289a0fd: mov    rdi,r14
    0x289a100: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x289a105: mov    rsi,rsp
    0x289a108: mov    rdi,rax
    0x289a10b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289a110: mov    rsi,rsp
    0x289a113: mov    rdi,r15
    0x289a116: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x289a11b: mov    rax,QWORD PTR [rip+0x1279926]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x289a122: mov    esi,DWORD PTR [rax]
    0x289a124: test   esi,esi
    0x289a126: js     289a13b
    0x289a128: mov    rdi,r14
    0x289a12b: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x289a130: mov    rsi,rsp
    0x289a133: mov    rdi,rax
    0x289a136: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289a13b: mov    rsi,rsp
    0x289a13e: mov    rdi,r15
    0x289a141: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x289a146: mov    rax,QWORD PTR [rip+0x1282da3]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x289a14d: mov    esi,DWORD PTR [rax]
    0x289a14f: test   esi,esi
    0x289a151: js     289a166
    0x289a153: mov    rdi,r14
    0x289a156: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x289a15b: mov    rsi,rsp
    0x289a15e: mov    rdi,rax
    0x289a161: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289a166: mov    rsi,rsp
    0x289a169: mov    rdi,r15
    0x289a16c: call   1f6fc00 <Serialization::operator>>(Serialization::IStream&, FixedPointT<8u>&)@plt>
    0x289a171: mov    rax,QWORD PTR [rip+0x1275900]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x289a178: mov    esi,DWORD PTR [rax]
    0x289a17a: test   esi,esi
    0x289a17c: js     289a191
    0x289a17e: mov    rdi,r14
    0x289a181: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x289a186: mov    rsi,rsp
    0x289a189: mov    rdi,rax
    0x289a18c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289a191: add    rsp,0x8
    0x289a195: pop    rbx
    0x289a196: pop    r14
    0x289a198: pop    r15
    0x289a19a: pop    rbp
    0x289a19b: ret
    */
    xp2::unimplemented(0x289a040);
}

} // namespace xp2::GameCore::IndexSerializer
