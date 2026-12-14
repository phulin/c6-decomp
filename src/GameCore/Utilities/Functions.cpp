#include "Database/Interfaces.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::Utilities {

namespace {
using GameCore::AI::Operation::OperationsListReader;

int readOperationList(OperationList& list, const char* listName, int (*readBase)(OperationList&, const char*)) {
    const unsigned capacity = list.capacity();
    auto* db = Context::Globals::GetGameplayDatabase();
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    Query count(db->Query(OperationsListReader::GetListSizeQuery(), -1));
    if (count) {
        count->Bind(1, listName, false);
        count->Step();
        list.reserve(static_cast<int>(capacity + count->GetInt(0)));
    }
    Query base(db->Query(OperationsListReader::GetBaseListQuery(), -1));
    if (base) {
        base->Bind(1, listName, false);
        base->Step();
        if (const char* parent = base->GetText(0)) readBase(list, parent);
    }
    if (!list.capacity()) return 0;

    Query values(db->Query(OperationsListReader::GetValueQuery(), -1));
    if (values) {
        values->Bind(1, listName, false);
        while (values->Step()) OperationsListReader::Apply(values.get(), list);
    }
    return static_cast<int>(list.size());
}
} // namespace

// Linux XP2 RVA 0x2165f30
template<> int LoadSortedList<OperationList, OperationsListReader>(OperationList& list, const char* listName) {
    return readOperationList(list, listName, LoadSortedList<OperationList, OperationsListReader>);
}

// Linux XP2 RVA 0x2166120
template<> int ModifySortedList<OperationList, OperationsListReader>(OperationList& list, const char* listName) {
    return readOperationList(list, listName, ModifySortedList<OperationList, OperationsListReader>);
}

// Linux XP2 RVA 0x2d577c0
Hash MakeHash(const char* name) {
    return GetLazyHasher().CalcString(name, UINT32_MAX);
}

// XP2 pending 0x2d577e0
unsigned int MakeHash(const char16_t* pszString) {
    /* XP2 assembly
    0x2d577e0: push   rbx
    0x2d577e1: mov    rbx,rdi
    0x2d577e4: call   1ee7dc0 <GameCore::Utilities::GetLazyHasher()@plt>
    0x2d577e9: mov    edx,0xffffffff
    0x2d577ee: mov    rdi,rax
    0x2d577f1: mov    rsi,rbx
    0x2d577f4: pop    rbx
    0x2d577f5: jmp    1e10960 <Crypto::CRC::CalcString(unsigned short const*, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d577e0);
}

// XP2 pending 0x2d57800
unsigned int MakeHash(const wchar_t * pszString) {
    /* XP2 assembly
    0x2d57800: push   rbx
    0x2d57801: mov    rbx,rdi
    0x2d57804: call   1ee7dc0 <GameCore::Utilities::GetLazyHasher()@plt>
    0x2d57809: mov    edx,0xffffffff
    0x2d5780e: mov    rdi,rax
    0x2d57811: mov    rsi,rbx
    0x2d57814: pop    rbx
    0x2d57815: jmp    1ebcc70 <Crypto::CRC::CalcString(unsigned int const*, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d57800);
}

// XP2 pending 0x2d57860
unsigned int MakeChecksum(const void * pvData, unsigned int uiSize) {
    /* XP2 assembly
    0x2d57860: push   rbp
    0x2d57861: push   rbx
    0x2d57862: push   rax
    0x2d57863: mov    ebp,esi
    0x2d57865: mov    rbx,rdi
    0x2d57868: call   1ee7dc0 <GameCore::Utilities::GetLazyHasher()@plt>
    0x2d5786d: mov    ecx,0xffffffff
    0x2d57872: mov    rdi,rax
    0x2d57875: mov    rsi,rbx
    0x2d57878: mov    edx,ebp
    0x2d5787a: add    rsp,0x8
    0x2d5787e: pop    rbx
    0x2d5787f: pop    rbp
    0x2d57880: jmp    1f5a170 <Crypto::CRC::Calc(void const*, int, unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d57860);
}

// XP2 pending 0x2d578d0
float Range(float fNum, float fLow, float fHigh) {
    /* XP2 assembly
    0x2d578d0: minss  xmm2,xmm0
    0x2d578d4: cmpltss xmm0,xmm1
    0x2d578d9: movaps xmm3,xmm0
    0x2d578dc: andnps xmm3,xmm2
    0x2d578df: andps  xmm0,xmm1
    0x2d578e2: orps   xmm0,xmm3
    0x2d578e5: ret
    */
    xp2::unimplemented(0x2d578d0);
}

// XP2 pending 0x2d57910
int ClampToPositveInt(int64_t iNum) {
    /* XP2 assembly
    0x2d57910: cmp    rdi,0x7fffffff
    0x2d57917: jle    2d5791f
    0x2d57919: mov    eax,0x7fffffff
    0x2d5791e: ret
    0x2d5791f: xor    eax,eax
    0x2d57921: test   rdi,rdi
    0x2d57924: cmovle edi,eax
    0x2d57927: mov    eax,edi
    0x2d57929: ret
    */
    xp2::unimplemented(0x2d57910);
}

// Linux XP2 RVA 0x2d57970
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor) {
    const std::int64_t value = iNum;
    return Simulation::Eras::ClampToInt(iDivisor ? value * 100 / iDivisor : value);
}

// XP2 pending 0x2d57b40
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, unsigned int uiParamType, unsigned int uiParamTypeAlias) {
    /* XP2 assembly
    0x2d57b40: push   rbp
    0x2d57b41: push   rbx
    0x2d57b42: push   rax
    0x2d57b43: mov    ebp,edx
    0x2d57b45: mov    rbx,rdi
    0x2d57b48: mov    rax,QWORD PTR [rbx]
    0x2d57b4b: call   QWORD PTR [rax+0x60]
    0x2d57b4e: test   rax,rax
    0x2d57b51: je     2d57b5a
    0x2d57b53: add    rsp,0x8
    0x2d57b57: pop    rbx
    0x2d57b58: pop    rbp
    0x2d57b59: ret
    0x2d57b5a: mov    rax,QWORD PTR [rbx]
    0x2d57b5d: mov    rax,QWORD PTR [rax+0x60]
    0x2d57b61: mov    rdi,rbx
    0x2d57b64: mov    esi,ebp
    0x2d57b66: add    rsp,0x8
    0x2d57b6a: pop    rbx
    0x2d57b6b: pop    rbp
    0x2d57b6c: jmp    rax
    */
    xp2::unimplemented(0x2d57b40);
}

// XP2 pending 0x2d57c60
void RegisterAlias(unsigned int uiParamType, unsigned int uiParamAlias) {
    /* XP2 assembly
    0x2d57c60: push   r15
    0x2d57c62: push   r14
    0x2d57c64: push   rbx
    0x2d57c65: sub    rsp,0x30
    0x2d57c69: mov    DWORD PTR [rsp+0x4],edi
    0x2d57c6d: mov    DWORD PTR [rsp],esi
    0x2d57c70: mov    r15,QWORD PTR [rip+0xdc95b1]        # 3b21228 <GameCore::Utilities::ms_KeyAliasMap-0xe6740>
    0x2d57c77: lea    r14,[rsp+0x8]
    0x2d57c7c: lea    rdx,[rsp+0x4]
    0x2d57c81: mov    rdi,r14
    0x2d57c84: mov    rsi,r15
    0x2d57c87: call   1f9ba40 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x2d57c8c: lea    rbx,[rsp+0x18]
    0x2d57c91: mov    rdi,rbx
    0x2d57c94: mov    rsi,r15
    0x2d57c97: call   1f6f450 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x2d57c9c: mov    rdi,r14
    0x2d57c9f: mov    rsi,rbx
    0x2d57ca2: call   1f0da80 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&)@plt>
    0x2d57ca7: test   al,al
    0x2d57ca9: je     2d57cf4
    0x2d57cab: lea    rdi,[rsp+0x8]
    0x2d57cb0: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57cb5: mov    r14,rax
    0x2d57cb8: add    r14,0x8
    0x2d57cbc: mov    rdi,r14
    0x2d57cbf: call   1e275e0 <eastl::vector<unsigned int, eastl::allocator>::begin()@plt>
    0x2d57cc4: mov    rbx,rax
    0x2d57cc7: mov    rdi,r14
    0x2d57cca: call   1ef15f0 <eastl::vector<unsigned int, eastl::allocator>::end()@plt>
    0x2d57ccf: cmp    rbx,rax
    0x2d57cd2: je     2d57ced
    0x2d57cd4: mov    ecx,DWORD PTR [rsp]
    0x2d57cd7: nop    WORD PTR [rax+rax*1+0x0]
    0x2d57ce0: cmp    DWORD PTR [rbx],ecx
    0x2d57ce2: je     2d57d21
    0x2d57ce4: add    rbx,0x4
    0x2d57ce8: cmp    rax,rbx
    0x2d57ceb: jne    2d57ce0
    0x2d57ced: lea    rdi,[rsp+0x8]
    0x2d57cf2: jmp    2d57d10
    0x2d57cf4: mov    rsi,QWORD PTR [rip+0xdc952d]        # 3b21228 <GameCore::Utilities::ms_KeyAliasMap-0xe6740>
    0x2d57cfb: lea    rbx,[rsp+0x18]
    0x2d57d00: lea    rdx,[rsp+0x4]
    0x2d57d05: mov    rdi,rbx
    0x2d57d08: call   1f9e330 <eastl::hash_map<unsigned int, eastl::vector<unsigned int, eastl::allocator>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::insert(unsigned int const&)@plt>
    0x2d57d0d: mov    rdi,rbx
    0x2d57d10: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57d15: lea    rdi,[rax+0x8]
    0x2d57d19: mov    rsi,rsp
    0x2d57d1c: call   1f83d20 <eastl::vector<unsigned int, eastl::allocator>::push_back(unsigned int const&)@plt>
    0x2d57d21: add    rsp,0x30
    0x2d57d25: pop    rbx
    0x2d57d26: pop    r14
    0x2d57d28: pop    r15
    0x2d57d2a: ret
    */
    xp2::unimplemented(0x2d57c60);
}

// XP2 pending 0x2d57d30
unsigned int GetAlias(unsigned int uiParamType) {
    /* XP2 assembly
    0x2d57d30: push   r15
    0x2d57d32: push   r14
    0x2d57d34: push   rbx
    0x2d57d35: sub    rsp,0x30
    0x2d57d39: mov    DWORD PTR [rsp+0xc],edi
    0x2d57d3d: mov    r15,QWORD PTR [rip+0xdc94e4]        # 3b21228 <GameCore::Utilities::ms_KeyAliasMap-0xe6740>
    0x2d57d44: lea    r14,[rsp+0x10]
    0x2d57d49: lea    rdx,[rsp+0xc]
    0x2d57d4e: mov    rdi,r14
    0x2d57d51: mov    rsi,r15
    0x2d57d54: call   1f9ba40 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x2d57d59: lea    rbx,[rsp+0x20]
    0x2d57d5e: mov    rdi,rbx
    0x2d57d61: mov    rsi,r15
    0x2d57d64: call   1f6f450 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x2d57d69: mov    rdi,r14
    0x2d57d6c: mov    rsi,rbx
    0x2d57d6f: call   1f0da80 <bool eastl::operator!=<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false> const&)@plt>
    0x2d57d74: xor    ebx,ebx
    0x2d57d76: test   al,al
    0x2d57d78: je     2d57da6
    0x2d57d7a: lea    rdi,[rsp+0x10]
    0x2d57d7f: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57d84: lea    rdi,[rax+0x8]
    0x2d57d88: call   1ee34e0 <eastl::vector<unsigned int, eastl::allocator>::size() const@plt>
    0x2d57d8d: test   eax,eax
    0x2d57d8f: je     2d57da6
    0x2d57d91: lea    rdi,[rsp+0x10]
    0x2d57d96: call   1e44660 <eastl::hashtable_iterator<eastl::pair<unsigned int const, eastl::vector<unsigned int, eastl::allocator> >, false, false>::operator*() const@plt>
    0x2d57d9b: lea    rdi,[rax+0x8]
    0x2d57d9f: call   1e8c920 <eastl::vector<unsigned int, eastl::allocator>::front()@plt>
    0x2d57da4: mov    ebx,DWORD PTR [rax]
    0x2d57da6: mov    eax,ebx
    0x2d57da8: add    rsp,0x30
    0x2d57dac: pop    rbx
    0x2d57dad: pop    r14
    0x2d57daf: pop    r15
    0x2d57db1: ret
    */
    xp2::unimplemented(0x2d57d30);
}

} // namespace GameCore::Utilities
