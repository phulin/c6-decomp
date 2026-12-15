#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/IndexSerializer/Functions.hpp"

namespace GameCore::IndexSerializer {

// Linux XP2 RVA 0x2194880
template<> void YieldTypes_ReadArray<int>(::Serialization::IStream& readFrom, YieldIndexList<int>& writeTo, bool needsize) {
    (void)needsize;
    writeTo.Reset();
    Serialization::ReadIndexHashArray(readFrom.bytes, writeTo.edit().data(), Definitions::GetYieldDefinitions());
}

// XP2 pending 0x289a040
template<> void YieldTypes_ReadArray<FixedPointT<8>>(::Serialization::IStream& readFrom, YieldIndexList<FixedPointT<8>>& writeTo, bool needsize) {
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

} // namespace GameCore::IndexSerializer
