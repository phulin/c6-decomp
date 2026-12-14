#include "xp2/GameCore/Configuration/Map/Instance.hpp"

namespace xp2::GameCore::Configuration::Map {

// XP2 pending 0x28ea3e0
bool Instance::IsRandomMapScript() const {
    /* XP2 assembly
    0x28ea3e0: push   rax
    0x28ea3e1: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea3e5: mov    rax,QWORD PTR [rdi]
    0x28ea3e8: mov    rcx,QWORD PTR [rip+0x1224c51]        # 3b0f040 <GameCore::Configuration::Map::Key_IsRandomMapScript-0xf4c40>
    0x28ea3ef: mov    esi,DWORD PTR [rcx]
    0x28ea3f1: call   QWORD PTR [rax+0x70]
    0x28ea3f4: mov    rdi,rax
    0x28ea3f7: pop    rax
    0x28ea3f8: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    */
    xp2::unimplemented(0x28ea3e0);
}

// XP2 pending 0x28ea460
bool Instance::GetScript(xp2::Type<"char16"> * pszBuffer, unsigned int uiBufferLength) const {
    /* XP2 assembly
    0x28ea460: push   rbp
    0x28ea461: push   r15
    0x28ea463: push   r14
    0x28ea465: push   rbx
    0x28ea466: sub    rsp,0x218
    0x28ea46d: mov    ebp,edx
    0x28ea46f: mov    r14,rsi
    0x28ea472: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea476: mov    rax,QWORD PTR [rdi]
    0x28ea479: mov    rcx,QWORD PTR [rip+0x1235510]        # 3b1f990 <GameCore::Configuration::Map::Key_MapScript-0xe42f4>
    0x28ea480: mov    esi,DWORD PTR [rcx]
    0x28ea482: call   QWORD PTR [rax+0x70]
    0x28ea485: mov    rbx,rax
    0x28ea488: mov    rdi,rbx
    0x28ea48b: call   1e50600 <Data::TypedVariant::operator char16_t const*() const@plt>
    0x28ea490: test   rax,rax
    0x28ea493: je     28ea4a6
    0x28ea495: mov    esi,ebp
    0x28ea497: mov    rdi,r14
    0x28ea49a: mov    rdx,rax
    0x28ea49d: call   1f06040 <int Platform::Details::impl_strcpy_s<char16_t>(char16_t*, unsigned long, char16_t const*)@plt>
    0x28ea4a2: mov    al,0x1
    0x28ea4a4: jmp    28ea4ef
    0x28ea4a6: mov    rdi,rbx
    0x28ea4a9: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28ea4ae: mov    rbx,rax
    0x28ea4b1: test   rbx,rbx
    0x28ea4b4: je     28ea4ed
    0x28ea4b6: mov    r15,rsp
    0x28ea4b9: mov    rdi,r15
    0x28ea4bc: call   1e88b40 <String::Buffer<260u, (String::Encoding)2>::Buffer()@plt>
    0x28ea4c1: mov    rdi,r15
    0x28ea4c4: mov    rsi,rbx
    0x28ea4c7: call   1e133f0 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)2>::TranslateFrom<(String::Encoding)1>(String::EncodingTraits<(String::Encoding)1>::CharacterType const*)@plt>
    0x28ea4cc: mov    rdi,rsp
    0x28ea4cf: call   1f09a90 <String::Base<(String::Encoding)2>::c_str() const@plt>
    0x28ea4d4: mov    esi,ebp
    0x28ea4d6: mov    rdi,r14
    0x28ea4d9: mov    rdx,rax
    0x28ea4dc: call   1f06040 <int Platform::Details::impl_strcpy_s<char16_t>(char16_t*, unsigned long, char16_t const*)@plt>
    0x28ea4e1: mov    rdi,rsp
    0x28ea4e4: call   1fa3b20 <String::Base<(String::Encoding)2>::~Base()@plt>
    0x28ea4e9: mov    al,0x1
    0x28ea4eb: jmp    28ea4ef
    0x28ea4ed: xor    eax,eax
    0x28ea4ef: add    rsp,0x218
    0x28ea4f6: pop    rbx
    0x28ea4f7: pop    r14
    0x28ea4f9: pop    r15
    0x28ea4fb: pop    rbp
    0x28ea4fc: ret
    0x28ea4fd: mov    rbx,rax
    0x28ea500: mov    rdi,rsp
    0x28ea503: call   1fa3b20 <String::Base<(String::Encoding)2>::~Base()@plt>
    0x28ea508: mov    rdi,rbx
    0x28ea50b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28ea460);
}

// XP2 pending 0x28ea600
bool Instance::GetScript(char * pszBuffer, unsigned int uiBufferLength) const {
    /* XP2 assembly
    0x28ea600: push   rbp
    0x28ea601: push   r15
    0x28ea603: push   r14
    0x28ea605: push   rbx
    0x28ea606: sub    rsp,0x118
    0x28ea60d: mov    ebp,edx
    0x28ea60f: mov    r14,rsi
    0x28ea612: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea616: mov    rax,QWORD PTR [rdi]
    0x28ea619: mov    rcx,QWORD PTR [rip+0x1235370]        # 3b1f990 <GameCore::Configuration::Map::Key_MapScript-0xe42f4>
    0x28ea620: mov    esi,DWORD PTR [rcx]
    0x28ea622: call   QWORD PTR [rax+0x70]
    0x28ea625: mov    rbx,rax
    0x28ea628: mov    rdi,rbx
    0x28ea62b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28ea630: test   rax,rax
    0x28ea633: je     28ea646
    0x28ea635: mov    esi,ebp
    0x28ea637: mov    rdi,r14
    0x28ea63a: mov    rdx,rax
    0x28ea63d: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x28ea642: mov    al,0x1
    0x28ea644: jmp    28ea695
    0x28ea646: mov    rdi,rbx
    0x28ea649: call   1e50600 <Data::TypedVariant::operator char16_t const*() const@plt>
    0x28ea64e: mov    rbx,rax
    0x28ea651: test   rbx,rbx
    0x28ea654: je     28ea693
    0x28ea656: lea    r15,[rsp+0x8]
    0x28ea65b: mov    rdi,r15
    0x28ea65e: call   1eec480 <String::Buffer<260u, (String::Encoding)1>::Buffer()@plt>
    0x28ea663: mov    rdi,r15
    0x28ea666: mov    rsi,rbx
    0x28ea669: call   1f11fb0 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)1>::TranslateFrom<(String::Encoding)2>(String::EncodingTraits<(String::Encoding)2>::CharacterType const*)@plt>
    0x28ea66e: lea    rdi,[rsp+0x8]
    0x28ea673: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x28ea678: mov    esi,ebp
    0x28ea67a: mov    rdi,r14
    0x28ea67d: mov    rdx,rax
    0x28ea680: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x28ea685: lea    rdi,[rsp+0x8]
    0x28ea68a: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x28ea68f: mov    al,0x1
    0x28ea691: jmp    28ea695
    0x28ea693: xor    eax,eax
    0x28ea695: add    rsp,0x118
    0x28ea69c: pop    rbx
    0x28ea69d: pop    r14
    0x28ea69f: pop    r15
    0x28ea6a1: pop    rbp
    0x28ea6a2: ret
    0x28ea6a3: mov    rbx,rax
    0x28ea6a6: lea    rdi,[rsp+0x8]
    0x28ea6ab: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x28ea6b0: mov    rdi,rbx
    0x28ea6b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28ea600);
}

// XP2 pending 0x28ea6c0
void Instance::SetScript(const xp2::Type<"char16"> * pszBuffer) {
    /* XP2 assembly
    0x28ea6c0: mov    rax,rsi
    0x28ea6c3: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea6c7: mov    rcx,QWORD PTR [rdi]
    0x28ea6ca: mov    rcx,QWORD PTR [rcx+0xc0]
    0x28ea6d1: mov    rdx,QWORD PTR [rip+0x12352b8]        # 3b1f990 <GameCore::Configuration::Map::Key_MapScript-0xe42f4>
    0x28ea6d8: mov    esi,DWORD PTR [rdx]
    0x28ea6da: mov    rdx,rax
    0x28ea6dd: jmp    rcx
    */
    xp2::unimplemented(0x28ea6c0);
}

// XP2 pending 0x28ea700
bool Instance::GetMapImportFilename(char * pszBuffer, unsigned int uiBufferLength) const {
    /* XP2 assembly
    0x28ea700: push   rbp
    0x28ea701: push   r15
    0x28ea703: push   r14
    0x28ea705: push   rbx
    0x28ea706: sub    rsp,0x118
    0x28ea70d: mov    ebp,edx
    0x28ea70f: mov    r14,rsi
    0x28ea712: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea716: mov    rax,QWORD PTR [rdi]
    0x28ea719: mov    rcx,QWORD PTR [rip+0x1232170]        # 3b1c890 <GameCore::Configuration::Map::Key_MapImportFilename-0xe73f8>
    0x28ea720: mov    esi,DWORD PTR [rcx]
    0x28ea722: call   QWORD PTR [rax+0x70]
    0x28ea725: mov    rbx,rax
    0x28ea728: mov    rdi,rbx
    0x28ea72b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28ea730: test   rax,rax
    0x28ea733: je     28ea746
    0x28ea735: mov    esi,ebp
    0x28ea737: mov    rdi,r14
    0x28ea73a: mov    rdx,rax
    0x28ea73d: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x28ea742: mov    al,0x1
    0x28ea744: jmp    28ea795
    0x28ea746: mov    rdi,rbx
    0x28ea749: call   1e50600 <Data::TypedVariant::operator char16_t const*() const@plt>
    0x28ea74e: mov    rbx,rax
    0x28ea751: test   rbx,rbx
    0x28ea754: je     28ea793
    0x28ea756: lea    r15,[rsp+0x8]
    0x28ea75b: mov    rdi,r15
    0x28ea75e: call   1eec480 <String::Buffer<260u, (String::Encoding)1>::Buffer()@plt>
    0x28ea763: mov    rdi,r15
    0x28ea766: mov    rsi,rbx
    0x28ea769: call   1f11fb0 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)1>::TranslateFrom<(String::Encoding)2>(String::EncodingTraits<(String::Encoding)2>::CharacterType const*)@plt>
    0x28ea76e: lea    rdi,[rsp+0x8]
    0x28ea773: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x28ea778: mov    esi,ebp
    0x28ea77a: mov    rdi,r14
    0x28ea77d: mov    rdx,rax
    0x28ea780: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x28ea785: lea    rdi,[rsp+0x8]
    0x28ea78a: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x28ea78f: mov    al,0x1
    0x28ea791: jmp    28ea795
    0x28ea793: xor    eax,eax
    0x28ea795: add    rsp,0x118
    0x28ea79c: pop    rbx
    0x28ea79d: pop    r14
    0x28ea79f: pop    r15
    0x28ea7a1: pop    rbp
    0x28ea7a2: ret
    0x28ea7a3: mov    rbx,rax
    0x28ea7a6: lea    rdi,[rsp+0x8]
    0x28ea7ab: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x28ea7b0: mov    rdi,rbx
    0x28ea7b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28ea700);
}

// XP2 pending 0x28ea7c0
void Instance::SetMapImportFilename(const xp2::Type<"char16"> * pszBuffer) {
    /* XP2 assembly
    0x28ea7c0: mov    rax,rsi
    0x28ea7c3: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea7c7: mov    rcx,QWORD PTR [rdi]
    0x28ea7ca: mov    rcx,QWORD PTR [rcx+0xc0]
    0x28ea7d1: mov    rdx,QWORD PTR [rip+0x12320b8]        # 3b1c890 <GameCore::Configuration::Map::Key_MapImportFilename-0xe73f8>
    0x28ea7d8: mov    esi,DWORD PTR [rdx]
    0x28ea7da: mov    rdx,rax
    0x28ea7dd: jmp    rcx
    */
    xp2::unimplemented(0x28ea7c0);
}

// XP2 pending 0x28ea820
bool Instance::IsRandomMapSize() const {
    /* XP2 assembly
    0x28ea820: push   rax
    0x28ea821: mov    rdi,QWORD PTR [rdi+0x8]
    0x28ea825: mov    rax,QWORD PTR [rdi]
    0x28ea828: mov    rcx,QWORD PTR [rip+0x12291c1]        # 3b139f0 <GameCore::Configuration::Map::Key_IsRandomMapSize-0xf02a0>
    0x28ea82f: mov    esi,DWORD PTR [rcx]
    0x28ea831: call   QWORD PTR [rax+0x70]
    0x28ea834: mov    rdi,rax
    0x28ea837: pop    rax
    0x28ea838: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    */
    xp2::unimplemented(0x28ea820);
}

} // namespace xp2::GameCore::Configuration::Map
