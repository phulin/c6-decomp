#include "xp2/GameCore/Combat/Member.hpp"

namespace xp2::GameCore::Combat {

// XP2 pending 0x2168350
Member::~Member() {
    /* XP2 assembly
    0x2168350: add    rdi,0x30
    0x2168354: jmp    1f0d9e0 <eastl::ListBase<GameCore::Combat::Member::PreviewText, eastl::allocator>::~ListBase()@plt>
    */
    xp2::unimplemented(0x2168350);
}

// XP2 pending 0x26acd50
void Member::AddPreviewText(xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const xp2::Type<"Localization::String"> & str) {
    /* XP2 assembly
    0x26acd50: push   rbp
    0x26acd51: push   r15
    0x26acd53: push   r14
    0x26acd55: push   rbx
    0x26acd56: sub    rsp,0x28
    0x26acd5a: mov    r14,rdx
    0x26acd5d: mov    ebp,esi
    0x26acd5f: mov    rbx,rdi
    0x26acd62: mov    rdi,r14
    0x26acd65: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x26acd6a: test   al,al
    0x26acd6c: jne    26acdce
    0x26acd6e: mov    rdi,rbx
    0x26acd71: mov    esi,ebp
    0x26acd73: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x26acd78: test   rax,rax
    0x26acd7b: je     26acd96
    0x26acd7d: add    rax,0x8
    0x26acd81: mov    rdi,rax
    0x26acd84: mov    rsi,r14
    0x26acd87: add    rsp,0x28
    0x26acd8b: pop    rbx
    0x26acd8c: pop    r14
    0x26acd8e: pop    r15
    0x26acd90: pop    rbp
    0x26acd91: jmp    1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x26acd96: add    rbx,0x30
    0x26acd9a: mov    r15,rsp
    0x26acd9d: mov    rdi,r15
    0x26acda0: mov    esi,ebp
    0x26acda2: call   1ea3980 <GameCore::Combat::Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x26acda7: mov    rdi,rbx
    0x26acdaa: mov    rsi,r15
    0x26acdad: call   1dfe5a0 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::push_back(GameCore::Combat::Member::PreviewText const&)@plt>
    0x26acdb2: mov    rdi,rsp
    0x26acdb5: call   1f9d540 <GameCore::Combat::Member::PreviewText::~PreviewText()@plt>
    0x26acdba: mov    rdi,rbx
    0x26acdbd: call   1e94410 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::back()@plt>
    0x26acdc2: lea    rdi,[rax+0x8]
    0x26acdc6: mov    rsi,r14
    0x26acdc9: call   1ef7130 <eastl::vector<Localization::String, eastl::allocator>::push_back(Localization::String const&)@plt>
    0x26acdce: add    rsp,0x28
    0x26acdd2: pop    rbx
    0x26acdd3: pop    r14
    0x26acdd5: pop    r15
    0x26acdd7: pop    rbp
    0x26acdd8: ret
    0x26acdd9: mov    rbx,rax
    0x26acddc: mov    rdi,rsp
    0x26acddf: call   1f9d540 <GameCore::Combat::Member::PreviewText::~PreviewText()@plt>
    0x26acde4: mov    rdi,rbx
    0x26acde7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26acd50);
}

// XP2 pending 0x26acdf0
xp2::Type<"GameCore::Combat::Member::PreviewText"> * Member::FindPreviewText(xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType) {
    /* XP2 assembly
    0x26acdf0: push   rbp
    0x26acdf1: push   r15
    0x26acdf3: push   r14
    0x26acdf5: push   rbx
    0x26acdf6: sub    rsp,0x18
    0x26acdfa: mov    ebp,esi
    0x26acdfc: mov    rbx,rdi
    0x26acdff: add    rbx,0x30
    0x26ace03: lea    r14,[rsp+0x10]
    0x26ace08: mov    rdi,r14
    0x26ace0b: mov    rsi,rbx
    0x26ace0e: call   1efaf60 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::begin()@plt>
    0x26ace13: lea    r15,[rsp+0x8]
    0x26ace18: mov    rdi,r15
    0x26ace1b: mov    rsi,rbx
    0x26ace1e: call   1e38180 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::end()@plt>
    0x26ace23: mov    rdi,r14
    0x26ace26: mov    rsi,r15
    0x26ace29: call   1e3d4c0 <bool eastl::operator!=<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>(eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&, eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&)@plt>
    0x26ace2e: test   al,al
    0x26ace30: je     26ace63
    0x26ace32: lea    rbx,[rsp+0x10]
    0x26ace37: lea    r14,[rsp+0x8]
    0x26ace3c: nop    DWORD PTR [rax+0x0]
    0x26ace40: mov    rdi,rbx
    0x26ace43: call   1f87670 <eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>::operator*() const@plt>
    0x26ace48: cmp    DWORD PTR [rax],ebp
    0x26ace4a: je     26ace65
    0x26ace4c: mov    rdi,rbx
    0x26ace4f: call   1f660f0 <eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>::operator++()@plt>
    0x26ace54: mov    rdi,rbx
    0x26ace57: mov    rsi,r14
    0x26ace5a: call   1e3d4c0 <bool eastl::operator!=<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&>(eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&, eastl::ListIterator<GameCore::Combat::Member::PreviewText, GameCore::Combat::Member::PreviewText*, GameCore::Combat::Member::PreviewText&> const&)@plt>
    0x26ace5f: test   al,al
    0x26ace61: jne    26ace40
    0x26ace63: xor    eax,eax
    0x26ace65: add    rsp,0x18
    0x26ace69: pop    rbx
    0x26ace6a: pop    r14
    0x26ace6c: pop    r15
    0x26ace6e: pop    rbp
    0x26ace6f: ret
    */
    xp2::unimplemented(0x26acdf0);
}

// XP2 pending 0x28e27b0
void Member::Clear() {
    /* XP2 assembly
    0x28e27b0: push   rbx
    0x28e27b1: mov    rbx,rdi
    0x28e27b4: call   1ec5f80 <GameCore::Player::ComponentID::Reset()@plt>
    0x28e27b9: mov    DWORD PTR [rbx+0x1a],0x0
    0x28e27c0: xorps  xmm0,xmm0
    0x28e27c3: movups XMMWORD PTR [rbx+0x8],xmm0
    0x28e27c7: mov    QWORD PTR [rbx+0x28],0xffffffffffffffff
    0x28e27cf: lea    rdi,[rbx+0x20]
    0x28e27d3: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x28e27d8: mov    WORD PTR [rbx+0x18],0x0
    0x28e27de: pop    rbx
    0x28e27df: ret
    */
    xp2::unimplemented(0x28e27b0);
}

// XP2 pending 0x28e27e0
void Member::Write(xp2::Type<"Data::TypedVariantMap"> & kTo) {
    /* XP2 assembly
    0x28e27e0: push   r15
    0x28e27e2: push   r14
    0x28e27e4: push   r12
    0x28e27e6: push   rbx
    0x28e27e7: push   rax
    0x28e27e8: mov    r15,rsi
    0x28e27eb: mov    r14,rdi
    0x28e27ee: mov    esi,0x57c6ed30
    0x28e27f3: mov    ecx,0x400
    0x28e27f8: mov    r8d,0x1000000
    0x28e27fe: mov    rdi,r15
    0x28e2801: mov    rdx,r14
    0x28e2804: call   1e4fe60 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Player::ComponentID>(unsigned int, GameCore::Player::ComponentID const&, Data::VariantValueType, unsigned int)@plt>
    0x28e2809: mov    rax,QWORD PTR [r15]
    0x28e280c: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2813: mov    rdi,r14
    0x28e2816: call   1f1d0b0 <GameCore::Combat::Member::GetDamageTo() const@plt>
    0x28e281b: mov    esi,0x730c22a7
    0x28e2820: mov    rdi,r15
    0x28e2823: mov    edx,eax
    0x28e2825: call   rbx
    0x28e2827: mov    rax,QWORD PTR [r15]
    0x28e282a: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2831: mov    rdi,r14
    0x28e2834: call   1e65ec0 <GameCore::Combat::Member::GetDamageFrom() const@plt>
    0x28e2839: mov    esi,0xa544d916
    0x28e283e: mov    rdi,r15
    0x28e2841: mov    edx,eax
    0x28e2843: call   rbx
    0x28e2845: mov    rax,QWORD PTR [r15]
    0x28e2848: mov    rbx,QWORD PTR [rax+0x90]
    0x28e284f: mov    rdi,r14
    0x28e2852: call   1ed5830 <GameCore::Combat::Member::GetFinalDamageTo() const@plt>
    0x28e2857: mov    esi,0xc6d9cb06
    0x28e285c: mov    rdi,r15
    0x28e285f: mov    edx,eax
    0x28e2861: call   rbx
    0x28e2863: mov    rax,QWORD PTR [r15]
    0x28e2866: mov    rbx,QWORD PTR [rax+0x90]
    0x28e286d: mov    rdi,r14
    0x28e2870: call   1fa22a0 <GameCore::Combat::Member::GetDefenseDamageTo() const@plt>
    0x28e2875: mov    esi,0x6d8dcc3e
    0x28e287a: mov    rdi,r15
    0x28e287d: mov    edx,eax
    0x28e287f: call   rbx
    0x28e2881: mov    rax,QWORD PTR [r15]
    0x28e2884: mov    rbx,QWORD PTR [rax+0x90]
    0x28e288b: mov    rdi,r14
    0x28e288e: call   1f2a210 <GameCore::Combat::Member::GetFinalDefenseDamageTo() const@plt>
    0x28e2893: mov    esi,0x786c210
    0x28e2898: mov    rdi,r15
    0x28e289b: mov    edx,eax
    0x28e289d: call   rbx
    0x28e289f: mov    rax,QWORD PTR [r15]
    0x28e28a2: mov    rbx,QWORD PTR [rax+0x90]
    0x28e28a9: mov    rdi,r14
    0x28e28ac: call   1ecf890 <GameCore::Combat::Member::GetCombatStrength() const@plt>
    0x28e28b1: mov    esi,0xb223c62d
    0x28e28b6: mov    rdi,r15
    0x28e28b9: mov    edx,eax
    0x28e28bb: call   rbx
    0x28e28bd: mov    rax,QWORD PTR [r15]
    0x28e28c0: mov    rbx,QWORD PTR [rax+0x90]
    0x28e28c7: mov    rdi,r14
    0x28e28ca: call   1fb5af0 <GameCore::Combat::Member::GetStrengthModifier() const@plt>
    0x28e28cf: mov    esi,0x4292e3cf
    0x28e28d4: mov    rdi,r15
    0x28e28d7: mov    edx,eax
    0x28e28d9: call   rbx
    0x28e28db: mov    rax,QWORD PTR [r15]
    0x28e28de: mov    rbx,QWORD PTR [rax+0x90]
    0x28e28e5: mov    rdi,r14
    0x28e28e8: call   1edb840 <GameCore::Combat::Member::GetMaxHitPoints() const@plt>
    0x28e28ed: mov    esi,0xd385cd83
    0x28e28f2: mov    rdi,r15
    0x28e28f5: mov    edx,eax
    0x28e28f7: call   rbx
    0x28e28f9: mov    rax,QWORD PTR [r15]
    0x28e28fc: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2903: mov    rdi,r14
    0x28e2906: call   1f18670 <GameCore::Combat::Member::GetMaxDefenseHitPoints() const@plt>
    0x28e290b: mov    esi,0xb4b611cf
    0x28e2910: mov    rdi,r15
    0x28e2913: mov    edx,eax
    0x28e2915: call   rbx
    0x28e2917: mov    rax,QWORD PTR [r15]
    0x28e291a: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2921: mov    rdi,r14
    0x28e2924: call   1f0d1d0 <GameCore::Combat::Member::GetExperience() const@plt>
    0x28e2929: mov    esi,0xaf6eeeff
    0x28e292e: mov    rdi,r15
    0x28e2931: mov    edx,eax
    0x28e2933: call   rbx
    0x28e2935: mov    rdi,r14
    0x28e2938: call   1ebd640 <GameCore::Combat::Member::GetLocation() const@plt>
    0x28e293d: mov    esi,0x95f2cf6e
    0x28e2942: mov    ecx,0xd
    0x28e2947: mov    r8d,0x1000000
    0x28e294d: mov    rdi,r15
    0x28e2950: mov    rdx,rax
    0x28e2953: call   1f72030 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::PlotCoord>(unsigned int, GameCore::PlotCoord const&, Data::VariantValueType, unsigned int)@plt>
    0x28e2958: mov    rax,QWORD PTR [r15]
    0x28e295b: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2962: mov    rdi,r14
    0x28e2965: call   1f800f0 <GameCore::Combat::Member::GetCombatSubType() const@plt>
    0x28e296a: mov    esi,0xe13c019
    0x28e296f: mov    rdi,r15
    0x28e2972: mov    edx,eax
    0x28e2974: call   rbx
    0x28e2976: mov    rax,QWORD PTR [r15]
    0x28e2979: mov    rbx,QWORD PTR [rax+0x90]
    0x28e2980: mov    rdi,r14
    0x28e2983: call   1f76090 <GameCore::Combat::Member::GetEra() const@plt>
    0x28e2988: mov    esi,0x32d7cbf4
    0x28e298d: mov    rdi,r15
    0x28e2990: mov    edx,eax
    0x28e2992: call   rbx
    0x28e2994: xor    esi,esi
    0x28e2996: mov    rdi,r14
    0x28e2999: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e299e: mov    r12,rax
    0x28e29a1: test   r12,r12
    0x28e29a4: je     28e29e9
    0x28e29a6: add    r12,0x8
    0x28e29aa: mov    rdi,r12
    0x28e29ad: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e29b2: mov    rbx,rax
    0x28e29b5: mov    rdi,r12
    0x28e29b8: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e29bd: mov    r12,rax
    0x28e29c0: cmp    rbx,r12
    0x28e29c3: je     28e29e9
    0x28e29c5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28e29d0: mov    esi,0x240b41bc
    0x28e29d5: mov    rdi,r15
    0x28e29d8: mov    rdx,rbx
    0x28e29db: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e29e0: sub    rbx,0xffffffffffffff80
    0x28e29e4: cmp    r12,rbx
    0x28e29e7: jne    28e29d0
    0x28e29e9: mov    esi,0x3
    0x28e29ee: mov    rdi,r14
    0x28e29f1: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e29f6: mov    r12,rax
    0x28e29f9: test   r12,r12
    0x28e29fc: je     28e2a39
    0x28e29fe: add    r12,0x8
    0x28e2a02: mov    rdi,r12
    0x28e2a05: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2a0a: mov    rbx,rax
    0x28e2a0d: mov    rdi,r12
    0x28e2a10: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2a15: mov    r12,rax
    0x28e2a18: cmp    rbx,r12
    0x28e2a1b: je     28e2a39
    0x28e2a1d: nop    DWORD PTR [rax]
    0x28e2a20: mov    esi,0x3e03e415
    0x28e2a25: mov    rdi,r15
    0x28e2a28: mov    rdx,rbx
    0x28e2a2b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2a30: sub    rbx,0xffffffffffffff80
    0x28e2a34: cmp    r12,rbx
    0x28e2a37: jne    28e2a20
    0x28e2a39: mov    esi,0x1
    0x28e2a3e: mov    rdi,r14
    0x28e2a41: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2a46: mov    r12,rax
    0x28e2a49: test   r12,r12
    0x28e2a4c: je     28e2a89
    0x28e2a4e: add    r12,0x8
    0x28e2a52: mov    rdi,r12
    0x28e2a55: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2a5a: mov    rbx,rax
    0x28e2a5d: mov    rdi,r12
    0x28e2a60: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2a65: mov    r12,rax
    0x28e2a68: cmp    rbx,r12
    0x28e2a6b: je     28e2a89
    0x28e2a6d: nop    DWORD PTR [rax]
    0x28e2a70: mov    esi,0x3c8e1717
    0x28e2a75: mov    rdi,r15
    0x28e2a78: mov    rdx,rbx
    0x28e2a7b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2a80: sub    rbx,0xffffffffffffff80
    0x28e2a84: cmp    r12,rbx
    0x28e2a87: jne    28e2a70
    0x28e2a89: mov    esi,0x4
    0x28e2a8e: mov    rdi,r14
    0x28e2a91: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2a96: mov    r12,rax
    0x28e2a99: test   r12,r12
    0x28e2a9c: je     28e2ad9
    0x28e2a9e: add    r12,0x8
    0x28e2aa2: mov    rdi,r12
    0x28e2aa5: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2aaa: mov    rbx,rax
    0x28e2aad: mov    rdi,r12
    0x28e2ab0: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2ab5: mov    r12,rax
    0x28e2ab8: cmp    rbx,r12
    0x28e2abb: je     28e2ad9
    0x28e2abd: nop    DWORD PTR [rax]
    0x28e2ac0: mov    esi,0xb064dc49
    0x28e2ac5: mov    rdi,r15
    0x28e2ac8: mov    rdx,rbx
    0x28e2acb: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2ad0: sub    rbx,0xffffffffffffff80
    0x28e2ad4: cmp    r12,rbx
    0x28e2ad7: jne    28e2ac0
    0x28e2ad9: mov    esi,0x7
    0x28e2ade: mov    rdi,r14
    0x28e2ae1: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2ae6: mov    r12,rax
    0x28e2ae9: test   r12,r12
    0x28e2aec: je     28e2b29
    0x28e2aee: add    r12,0x8
    0x28e2af2: mov    rdi,r12
    0x28e2af5: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2afa: mov    rbx,rax
    0x28e2afd: mov    rdi,r12
    0x28e2b00: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2b05: mov    r12,rax
    0x28e2b08: cmp    rbx,r12
    0x28e2b0b: je     28e2b29
    0x28e2b0d: nop    DWORD PTR [rax]
    0x28e2b10: mov    esi,0xb3ac66b4
    0x28e2b15: mov    rdi,r15
    0x28e2b18: mov    rdx,rbx
    0x28e2b1b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2b20: sub    rbx,0xffffffffffffff80
    0x28e2b24: cmp    r12,rbx
    0x28e2b27: jne    28e2b10
    0x28e2b29: mov    esi,0x8
    0x28e2b2e: mov    rdi,r14
    0x28e2b31: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2b36: mov    r12,rax
    0x28e2b39: test   r12,r12
    0x28e2b3c: je     28e2b79
    0x28e2b3e: add    r12,0x8
    0x28e2b42: mov    rdi,r12
    0x28e2b45: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2b4a: mov    rbx,rax
    0x28e2b4d: mov    rdi,r12
    0x28e2b50: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2b55: mov    r12,rax
    0x28e2b58: cmp    rbx,r12
    0x28e2b5b: je     28e2b79
    0x28e2b5d: nop    DWORD PTR [rax]
    0x28e2b60: mov    esi,0x41370dd6
    0x28e2b65: mov    rdi,r15
    0x28e2b68: mov    rdx,rbx
    0x28e2b6b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2b70: sub    rbx,0xffffffffffffff80
    0x28e2b74: cmp    r12,rbx
    0x28e2b77: jne    28e2b60
    0x28e2b79: mov    esi,0x5
    0x28e2b7e: mov    rdi,r14
    0x28e2b81: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2b86: mov    r12,rax
    0x28e2b89: test   r12,r12
    0x28e2b8c: je     28e2bc9
    0x28e2b8e: add    r12,0x8
    0x28e2b92: mov    rdi,r12
    0x28e2b95: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2b9a: mov    rbx,rax
    0x28e2b9d: mov    rdi,r12
    0x28e2ba0: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2ba5: mov    r12,rax
    0x28e2ba8: cmp    rbx,r12
    0x28e2bab: je     28e2bc9
    0x28e2bad: nop    DWORD PTR [rax]
    0x28e2bb0: mov    esi,0xdf5078d4
    0x28e2bb5: mov    rdi,r15
    0x28e2bb8: mov    rdx,rbx
    0x28e2bbb: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2bc0: sub    rbx,0xffffffffffffff80
    0x28e2bc4: cmp    r12,rbx
    0x28e2bc7: jne    28e2bb0
    0x28e2bc9: mov    esi,0x2
    0x28e2bce: mov    rdi,r14
    0x28e2bd1: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2bd6: mov    r12,rax
    0x28e2bd9: test   r12,r12
    0x28e2bdc: je     28e2c19
    0x28e2bde: add    r12,0x8
    0x28e2be2: mov    rdi,r12
    0x28e2be5: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2bea: mov    rbx,rax
    0x28e2bed: mov    rdi,r12
    0x28e2bf0: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2bf5: mov    r12,rax
    0x28e2bf8: cmp    rbx,r12
    0x28e2bfb: je     28e2c19
    0x28e2bfd: nop    DWORD PTR [rax]
    0x28e2c00: mov    esi,0x6839883c
    0x28e2c05: mov    rdi,r15
    0x28e2c08: mov    rdx,rbx
    0x28e2c0b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2c10: sub    rbx,0xffffffffffffff80
    0x28e2c14: cmp    r12,rbx
    0x28e2c17: jne    28e2c00
    0x28e2c19: mov    esi,0x6
    0x28e2c1e: mov    rdi,r14
    0x28e2c21: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2c26: mov    r12,rax
    0x28e2c29: test   r12,r12
    0x28e2c2c: je     28e2c69
    0x28e2c2e: add    r12,0x8
    0x28e2c32: mov    rdi,r12
    0x28e2c35: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2c3a: mov    rbx,rax
    0x28e2c3d: mov    rdi,r12
    0x28e2c40: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2c45: mov    r12,rax
    0x28e2c48: cmp    rbx,r12
    0x28e2c4b: je     28e2c69
    0x28e2c4d: nop    DWORD PTR [rax]
    0x28e2c50: mov    esi,0xac8b21a7
    0x28e2c55: mov    rdi,r15
    0x28e2c58: mov    rdx,rbx
    0x28e2c5b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2c60: sub    rbx,0xffffffffffffff80
    0x28e2c64: cmp    r12,rbx
    0x28e2c67: jne    28e2c50
    0x28e2c69: mov    esi,0x9
    0x28e2c6e: mov    rdi,r14
    0x28e2c71: call   1e6c100 <GameCore::Combat::Member::FindPreviewText(GameCore::Combat::Member::PreviewTextType)@plt>
    0x28e2c76: mov    r14,rax
    0x28e2c79: test   r14,r14
    0x28e2c7c: je     28e2cb9
    0x28e2c7e: add    r14,0x8
    0x28e2c82: mov    rdi,r14
    0x28e2c85: call   1eee9a0 <eastl::vector<Localization::String, eastl::allocator>::begin()@plt>
    0x28e2c8a: mov    rbx,rax
    0x28e2c8d: mov    rdi,r14
    0x28e2c90: call   1e28460 <eastl::vector<Localization::String, eastl::allocator>::end()@plt>
    0x28e2c95: mov    r14,rax
    0x28e2c98: cmp    rbx,r14
    0x28e2c9b: je     28e2cb9
    0x28e2c9d: nop    DWORD PTR [rax]
    0x28e2ca0: mov    esi,0x46421e43
    0x28e2ca5: mov    rdi,r15
    0x28e2ca8: mov    rdx,rbx
    0x28e2cab: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x28e2cb0: sub    rbx,0xffffffffffffff80
    0x28e2cb4: cmp    r14,rbx
    0x28e2cb7: jne    28e2ca0
    0x28e2cb9: add    rsp,0x8
    0x28e2cbd: pop    rbx
    0x28e2cbe: pop    r12
    0x28e2cc0: pop    r14
    0x28e2cc2: pop    r15
    0x28e2cc4: ret
    */
    xp2::unimplemented(0x28e27e0);
}

// XP2 pending 0x28e2cd0
bool Member::Read(const xp2::Type<"Data::TypedVariantMap"> & kFrom) {
    /* XP2 assembly
    0x28e2cd0: push   r14
    0x28e2cd2: push   rbx
    0x28e2cd3: push   rax
    0x28e2cd4: mov    rbx,rsi
    0x28e2cd7: mov    r14,rdi
    0x28e2cda: mov    rax,QWORD PTR [rbx]
    0x28e2cdd: mov    esi,0x57c6ed30
    0x28e2ce2: mov    rdi,rbx
    0x28e2ce5: call   QWORD PTR [rax+0x70]
    0x28e2ce8: mov    rdi,rax
    0x28e2ceb: call   1f59790 <GameCore::Player::ComponentID const* Data::TypedVariant::GetAs<GameCore::Player::ComponentID>() const@plt>
    0x28e2cf0: mov    rdi,r14
    0x28e2cf3: mov    rsi,rax
    0x28e2cf6: call   1ee5d40 <GameCore::Combat::Member::SetID(GameCore::Player::ComponentID const*)@plt>
    0x28e2cfb: mov    rax,QWORD PTR [rbx]
    0x28e2cfe: mov    esi,0x730c22a7
    0x28e2d03: mov    rdi,rbx
    0x28e2d06: call   QWORD PTR [rax+0x70]
    0x28e2d09: mov    rdi,rax
    0x28e2d0c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d11: mov    rdi,r14
    0x28e2d14: mov    esi,eax
    0x28e2d16: call   1e55670 <GameCore::Combat::Member::SetDamageTo(int)@plt>
    0x28e2d1b: mov    rax,QWORD PTR [rbx]
    0x28e2d1e: mov    esi,0xa544d916
    0x28e2d23: mov    rdi,rbx
    0x28e2d26: call   QWORD PTR [rax+0x70]
    0x28e2d29: mov    rdi,rax
    0x28e2d2c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d31: mov    rdi,r14
    0x28e2d34: mov    esi,eax
    0x28e2d36: call   1f1b0d0 <GameCore::Combat::Member::SetDamageFrom(int)@plt>
    0x28e2d3b: mov    rax,QWORD PTR [rbx]
    0x28e2d3e: mov    esi,0xc6d9cb06
    0x28e2d43: mov    rdi,rbx
    0x28e2d46: call   QWORD PTR [rax+0x70]
    0x28e2d49: mov    rdi,rax
    0x28e2d4c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d51: mov    rdi,r14
    0x28e2d54: mov    esi,eax
    0x28e2d56: call   1f8efb0 <GameCore::Combat::Member::SetFinalDamageTo(int)@plt>
    0x28e2d5b: mov    rax,QWORD PTR [rbx]
    0x28e2d5e: mov    esi,0x6d8dcc3e
    0x28e2d63: mov    rdi,rbx
    0x28e2d66: call   QWORD PTR [rax+0x70]
    0x28e2d69: mov    rdi,rax
    0x28e2d6c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d71: mov    rdi,r14
    0x28e2d74: mov    esi,eax
    0x28e2d76: call   1f61a80 <GameCore::Combat::Member::SetDefenseDamageTo(int)@plt>
    0x28e2d7b: mov    rax,QWORD PTR [rbx]
    0x28e2d7e: mov    esi,0x786c210
    0x28e2d83: mov    rdi,rbx
    0x28e2d86: call   QWORD PTR [rax+0x70]
    0x28e2d89: mov    rdi,rax
    0x28e2d8c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2d91: mov    rdi,r14
    0x28e2d94: mov    esi,eax
    0x28e2d96: call   1e63960 <GameCore::Combat::Member::SetFinalDefenseDamageTo(int)@plt>
    0x28e2d9b: mov    rax,QWORD PTR [rbx]
    0x28e2d9e: mov    esi,0xb223c62d
    0x28e2da3: mov    rdi,rbx
    0x28e2da6: call   QWORD PTR [rax+0x70]
    0x28e2da9: mov    rdi,rax
    0x28e2dac: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2db1: mov    rdi,r14
    0x28e2db4: mov    esi,eax
    0x28e2db6: call   1e47190 <GameCore::Combat::Member::SetCombatStrength(int)@plt>
    0x28e2dbb: mov    rax,QWORD PTR [rbx]
    0x28e2dbe: mov    esi,0x4292e3cf
    0x28e2dc3: mov    rdi,rbx
    0x28e2dc6: call   QWORD PTR [rax+0x70]
    0x28e2dc9: mov    rdi,rax
    0x28e2dcc: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2dd1: mov    rdi,r14
    0x28e2dd4: mov    esi,eax
    0x28e2dd6: call   1ebd700 <GameCore::Combat::Member::SetStrengthModifier(int)@plt>
    0x28e2ddb: mov    rax,QWORD PTR [rbx]
    0x28e2dde: mov    esi,0xd385cd83
    0x28e2de3: mov    rdi,rbx
    0x28e2de6: call   QWORD PTR [rax+0x70]
    0x28e2de9: mov    rdi,rax
    0x28e2dec: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2df1: mov    rdi,r14
    0x28e2df4: mov    esi,eax
    0x28e2df6: call   1e0f360 <GameCore::Combat::Member::SetMaxHitPoints(int)@plt>
    0x28e2dfb: mov    rax,QWORD PTR [rbx]
    0x28e2dfe: mov    esi,0xb4b611cf
    0x28e2e03: mov    rdi,rbx
    0x28e2e06: call   QWORD PTR [rax+0x70]
    0x28e2e09: mov    rdi,rax
    0x28e2e0c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e11: mov    rdi,r14
    0x28e2e14: mov    esi,eax
    0x28e2e16: call   1f84480 <GameCore::Combat::Member::SetMaxDefenseHitPoints(int)@plt>
    0x28e2e1b: mov    rax,QWORD PTR [rbx]
    0x28e2e1e: mov    esi,0xaf6eeeff
    0x28e2e23: mov    rdi,rbx
    0x28e2e26: call   QWORD PTR [rax+0x70]
    0x28e2e29: mov    rdi,rax
    0x28e2e2c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e31: mov    rdi,r14
    0x28e2e34: mov    esi,eax
    0x28e2e36: call   1e9af70 <GameCore::Combat::Member::SetExperience(int)@plt>
    0x28e2e3b: mov    rax,QWORD PTR [rbx]
    0x28e2e3e: mov    esi,0x95f2cf6e
    0x28e2e43: mov    rdi,rbx
    0x28e2e46: call   QWORD PTR [rax+0x70]
    0x28e2e49: mov    rdi,rax
    0x28e2e4c: call   1e92830 <GameCore::PlotCoord const* Data::TypedVariant::GetAs<GameCore::PlotCoord>() const@plt>
    0x28e2e51: mov    rdi,r14
    0x28e2e54: mov    rsi,rax
    0x28e2e57: call   1f38c90 <GameCore::Combat::Member::SetLocation(GameCore::PlotCoord const*)@plt>
    0x28e2e5c: mov    rax,QWORD PTR [rbx]
    0x28e2e5f: mov    esi,0xe13c019
    0x28e2e64: mov    rdi,rbx
    0x28e2e67: call   QWORD PTR [rax+0x70]
    0x28e2e6a: mov    rdi,rax
    0x28e2e6d: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e72: mov    rdi,r14
    0x28e2e75: mov    esi,eax
    0x28e2e77: call   1f36e30 <GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes)@plt>
    0x28e2e7c: mov    rax,QWORD PTR [rbx]
    0x28e2e7f: mov    esi,0x32d7cbf4
    0x28e2e84: mov    rdi,rbx
    0x28e2e87: call   QWORD PTR [rax+0x70]
    0x28e2e8a: mov    rdi,rax
    0x28e2e8d: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28e2e92: mov    rdi,r14
    0x28e2e95: mov    esi,eax
    0x28e2e97: call   1e87750 <GameCore::Combat::Member::SetEra(GameCore::EraTypes)@plt>
    0x28e2e9c: mov    al,0x1
    0x28e2e9e: add    rsp,0x8
    0x28e2ea2: pop    rbx
    0x28e2ea3: pop    r14
    0x28e2ea5: ret
    */
    xp2::unimplemented(0x28e2cd0);
}

// XP2 pending 0x28e3d10
void Member::SetID(const GameCore::Player::ComponentID * pid) {
    /* XP2 assembly
    0x28e3d10: push   rax
    0x28e3d11: test   rsi,rsi
    0x28e3d14: je     28e3d1b
    0x28e3d16: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x28e3d1b: pop    rax
    0x28e3d1c: ret
    */
    xp2::unimplemented(0x28e3d10);
}

// XP2 pending 0x28e3d20
void Member::SetLocation(const GameCore::PlotCoord * pkLocation) {
    /* XP2 assembly
    0x28e3d20: test   rsi,rsi
    0x28e3d23: je     28e3d2c
    0x28e3d25: mov    rax,QWORD PTR [rsi]
    0x28e3d28: mov    QWORD PTR [rdi+0x20],rax
    0x28e3d2c: ret
    */
    xp2::unimplemented(0x28e3d20);
}

// XP2 pending 0x28e3da0
GameCore::Combat::Member & Member::operator=(const GameCore::Combat::Member &) {
    /* XP2 assembly
    0x28e3da0: push   r14
    0x28e3da2: push   rbx
    0x28e3da3: push   rax
    0x28e3da4: mov    rbx,rsi
    0x28e3da7: mov    r14,rdi
    0x28e3daa: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x28e3daf: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x28e3db3: movups xmm1,XMMWORD PTR [rbx+0x18]
    0x28e3db7: movups XMMWORD PTR [r14+0x8],xmm0
    0x28e3dbc: movups XMMWORD PTR [r14+0x18],xmm1
    0x28e3dc1: mov    rax,QWORD PTR [rbx+0x28]
    0x28e3dc5: mov    QWORD PTR [r14+0x28],rax
    0x28e3dc9: lea    rdi,[r14+0x30]
    0x28e3dcd: add    rbx,0x30
    0x28e3dd1: mov    rsi,rbx
    0x28e3dd4: call   1ed2fa0 <eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>::operator=(eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator> const&)@plt>
    0x28e3dd9: mov    rax,r14
    0x28e3ddc: add    rsp,0x8
    0x28e3de0: pop    rbx
    0x28e3de1: pop    r14
    0x28e3de3: ret
    */
    xp2::unimplemented(0x28e3da0);
}

// XP2 pending 0x21683e0
Member::PreviewText::~PreviewText() {
    /* XP2 assembly
    0x21683e0: add    rdi,0x8
    0x21683e4: jmp    1e87c30 <eastl::vector<Localization::String, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x21683e0);
}

// XP2 pending 0x26aceb0
Member::PreviewText::PreviewText(xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eTypeIn) {
    /* XP2 assembly
    0x26aceb0: mov    DWORD PTR [rdi],esi
    0x26aceb2: add    rdi,0x8
    0x26aceb6: jmp    1e2cbe0 <eastl::vector<Localization::String, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x26aceb0);
}

// XP2 pending 0x26ad350
Member::PreviewText::PreviewText(const Member::PreviewText &) {
    /* XP2 assembly
    0x26ad350: mov    eax,DWORD PTR [rsi]
    0x26ad352: mov    DWORD PTR [rdi],eax
    0x26ad354: add    rdi,0x8
    0x26ad358: add    rsi,0x8
    0x26ad35c: jmp    1e0d500 <eastl::vector<Localization::String, eastl::allocator>::vector(eastl::vector<Localization::String, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x26ad350);
}

// XP2 pending 0x28e40a0
Member::PreviewText & Member::PreviewText::operator=(const Member::PreviewText &) {
    /* XP2 assembly
    0x28e40a0: push   rbx
    0x28e40a1: mov    rbx,rdi
    0x28e40a4: mov    eax,DWORD PTR [rsi]
    0x28e40a6: mov    DWORD PTR [rbx],eax
    0x28e40a8: lea    rdi,[rbx+0x8]
    0x28e40ac: add    rsi,0x8
    0x28e40b0: call   1f21fc0 <eastl::vector<Localization::String, eastl::allocator>::operator=(eastl::vector<Localization::String, eastl::allocator> const&)@plt>
    0x28e40b5: mov    rax,rbx
    0x28e40b8: pop    rbx
    0x28e40b9: ret
    */
    xp2::unimplemented(0x28e40a0);
}

} // namespace xp2::GameCore::Combat
