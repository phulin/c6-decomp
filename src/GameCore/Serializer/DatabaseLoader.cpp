#include "GameCore/Serializer/DatabaseLoader.hpp"

namespace GameCore::Serializer {

// XP2 pending 0x2d32300
DatabaseLoader::DatabaseLoader(Database::IDatabaseConnection1 & connection, Platform::Allocator & textAllocator) : m_Connection(connection), m_QueryCache(connection), m_XMLSerializer(connection, true), m_TextReader(textAllocator) {
    /* XP2 assembly
    0x2d32300: push   r15
    0x2d32302: push   r14
    0x2d32304: push   r13
    0x2d32306: push   r12
    0x2d32308: push   rbx
    0x2d32309: mov    r15,rdx
    0x2d3230c: mov    r13,rsi
    0x2d3230f: mov    rbx,rdi
    0x2d32312: mov    QWORD PTR [rbx],r13
    0x2d32315: lea    r14,[rbx+0x8]
    0x2d32319: mov    rdi,r14
    0x2d3231c: call   1e06080 <Database::QueryCache::QueryCache(Database::IDatabaseConnection1&)@plt>
    0x2d32321: lea    r12,[rbx+0x58]
    0x2d32325: mov    edx,0x1
    0x2d3232a: mov    rdi,r12
    0x2d3232d: mov    rsi,r13
    0x2d32330: call   1ea5680 <Database::XMLSerializer::XMLSerializer(Database::IDatabaseConnection1&, bool)@plt>
    0x2d32335: add    rbx,0x2f0
    0x2d3233c: mov    rdi,rbx
    0x2d3233f: mov    rsi,r15
    0x2d32342: call   1f1d680 <GameCore::UTF8TextReader::UTF8TextReader(Platform::Allocator&)@plt>
    0x2d32347: pop    rbx
    0x2d32348: pop    r12
    0x2d3234a: pop    r13
    0x2d3234c: pop    r14
    0x2d3234e: pop    r15
    0x2d32350: ret
    0x2d32351: mov    rbx,rax
    0x2d32354: mov    rdi,r12
    0x2d32357: call   1fa7880 <Database::XMLSerializer::~XMLSerializer()@plt>
    0x2d3235c: jmp    2d32361
    0x2d3235e: mov    rbx,rax
    0x2d32361: mov    rdi,r14
    0x2d32364: call   1e9da10 <Database::QueryCache::~QueryCache()@plt>
    0x2d32369: mov    rdi,rbx
    0x2d3236c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d32300);
}

// XP2 pending 0x2d32380
bool DatabaseLoader::LoadDatabaseFile(const ::Types::IOPath * path) {
    /* XP2 assembly
    0x2d32380: push   r15
    0x2d32382: push   r14
    0x2d32384: push   rbx
    0x2d32385: sub    rsp,0x430
    0x2d3238c: mov    r15,rsi
    0x2d3238f: mov    r14,rdi
    0x2d32392: lea    rbx,[rsp+0x10]
    0x2d32397: mov    rdi,rbx
    0x2d3239a: call   1f6c300 <String::Buffer<260u, (String::Encoding)4>::Buffer()@plt>
    0x2d3239f: lea    rdi,[rsp+0x8]
    0x2d323a4: mov    rsi,rbx
    0x2d323a7: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d323ac: lea    rdi,[rsp+0x8]
    0x2d323b1: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d323b6: mov    rbx,rax
    0x2d323b9: lea    rdi,[rsp+0x10]
    0x2d323be: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d323c3: mov    rdi,r15
    0x2d323c6: mov    rsi,rbx
    0x2d323c9: mov    rdx,rax
    0x2d323cc: call   1e34a60 <Path::GetFileExtension(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d323d1: lea    rdi,[rsp+0x8]
    0x2d323d6: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d323db: lea    rsi,[rip+0x254f66]        # 2f87348 <typeinfo name for Database::IDatabaseScalerFunction+0x28>
    0x2d323e2: lea    rdi,[rsp+0x10]
    0x2d323e7: call   1e9ec10 <String::Base<(String::Encoding)4>::CompareNoCase(wchar_t const*) const@plt>
    0x2d323ec: test   eax,eax
    0x2d323ee: je     2d32409
    0x2d323f0: lea    rsi,[rip+0x254f65]        # 2f8735c <typeinfo name for Database::IDatabaseScalerFunction+0x3c>
    0x2d323f7: lea    rdi,[rsp+0x10]
    0x2d323fc: call   1e9ec10 <String::Base<(String::Encoding)4>::CompareNoCase(wchar_t const*) const@plt>
    0x2d32401: test   eax,eax
    0x2d32403: je     2d32418
    0x2d32405: xor    ebx,ebx
    0x2d32407: jmp    2d32425
    0x2d32409: mov    rdi,r14
    0x2d3240c: mov    rsi,r15
    0x2d3240f: call   1e71780 <GameCore::Serializer::DatabaseLoader::LoadDatabaseXML(wchar_t const*)@plt>
    0x2d32414: mov    ebx,eax
    0x2d32416: jmp    2d32425
    0x2d32418: mov    rdi,r14
    0x2d3241b: mov    rsi,r15
    0x2d3241e: call   1e50890 <GameCore::Serializer::DatabaseLoader::LoadDatabaseSQL(wchar_t const*)@plt>
    0x2d32423: mov    ebx,eax
    0x2d32425: lea    rdi,[rsp+0x10]
    0x2d3242a: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d3242f: mov    eax,ebx
    0x2d32431: add    rsp,0x430
    0x2d32438: pop    rbx
    0x2d32439: pop    r14
    0x2d3243b: pop    r15
    0x2d3243d: ret
    0x2d3243e: mov    rbx,rax
    0x2d32441: lea    rdi,[rsp+0x8]
    0x2d32446: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d3244b: jmp    2d32450
    0x2d3244d: mov    rbx,rax
    0x2d32450: lea    rdi,[rsp+0x10]
    0x2d32455: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d3245a: mov    rdi,rbx
    0x2d3245d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d32380);
}

// XP2 pending 0x2d32470
bool DatabaseLoader::LoadDatabaseXML(const ::Types::IOPath * path) {
    /* XP2 assembly
    0x2d32470: push   r15
    0x2d32472: push   r14
    0x2d32474: push   r12
    0x2d32476: push   rbx
    0x2d32477: sub    rsp,0x538
    0x2d3247e: mov    rbx,rsi
    0x2d32481: mov    r15,rdi
    0x2d32484: lea    r14,[r15+0x2f0]
    0x2d3248b: mov    rdi,r14
    0x2d3248e: call   1e3b7f0 <GameCore::UTF8TextReader::Open(wchar_t const*)@plt>
    0x2d32493: test   al,al
    0x2d32495: je     2d32550
    0x2d3249b: lea    r12,[rsp+0x118]
    0x2d324a3: mov    rdi,r12
    0x2d324a6: call   1f6c300 <String::Buffer<260u, (String::Encoding)4>::Buffer()@plt>
    0x2d324ab: mov    rdi,rsp
    0x2d324ae: mov    rsi,r12
    0x2d324b1: call   1e6f380 <String::Buffer<260u, (String::Encoding)4>::GetBufferWriter()@plt>
    0x2d324b6: mov    rdi,rsp
    0x2d324b9: call   1e54ce0 <String::Buffer<260u, (String::Encoding)4>::Writer::operator wchar_t*()@plt>
    0x2d324be: mov    r12,rax
    0x2d324c1: lea    rdi,[rsp+0x118]
    0x2d324c9: call   1e18060 <String::Buffer<260u, (String::Encoding)4>::GetBufferSize() const@plt>
    0x2d324ce: mov    rdi,rbx
    0x2d324d1: mov    rsi,r12
    0x2d324d4: mov    rdx,rax
    0x2d324d7: call   1e6c7c0 <Path::GetFileName(wchar_t const*, wchar_t*, unsigned long)@plt>
    0x2d324dc: mov    rdi,rsp
    0x2d324df: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d324e4: lea    rdi,[rsp+0x8]
    0x2d324e9: call   1eec480 <String::Buffer<260u, (String::Encoding)1>::Buffer()@plt>
    0x2d324ee: lea    rdi,[rsp+0x8]
    0x2d324f3: lea    rsi,[rsp+0x118]
    0x2d324fb: call   1ebfa20 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)1>::TranslateFrom<(String::Encoding)4, 260u>(String::Buffer<260u, (String::Encoding)4> const&)@plt>
    0x2d32500: lea    rdi,[rsp+0x8]
    0x2d32505: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2d3250a: mov    rbx,rax
    0x2d3250d: mov    rdi,r14
    0x2d32510: call   1f96710 <GameCore::UTF8TextReader::GetText()@plt>
    0x2d32515: lea    rdi,[r15+0x58]
    0x2d32519: add    r15,0x8
    0x2d3251d: mov    rcx,0xffffffffffffffff
    0x2d32524: mov    rsi,rbx
    0x2d32527: mov    rdx,rax
    0x2d3252a: mov    r8,r15
    0x2d3252d: call   1e7b190 <Database::XMLSerializer::LoadFromMemory(char const*, char*, unsigned long, Database::QueryCache&)@plt>
    0x2d32532: test   eax,eax
    0x2d32534: sete   bl
    0x2d32537: lea    rdi,[rsp+0x8]
    0x2d3253c: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2d32541: lea    rdi,[rsp+0x118]
    0x2d32549: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d3254e: jmp    2d32552
    0x2d32550: xor    ebx,ebx
    0x2d32552: mov    eax,ebx
    0x2d32554: add    rsp,0x538
    0x2d3255b: pop    rbx
    0x2d3255c: pop    r12
    0x2d3255e: pop    r14
    0x2d32560: pop    r15
    0x2d32562: ret
    0x2d32563: mov    rbx,rax
    0x2d32566: jmp    2d32587
    0x2d32568: mov    rbx,rax
    0x2d3256b: mov    rdi,rsp
    0x2d3256e: call   1eca920 <String::Buffer<260u, (String::Encoding)4>::Writer::~Writer()@plt>
    0x2d32573: jmp    2d32587
    0x2d32575: mov    rbx,rax
    0x2d32578: jmp    2d32587
    0x2d3257a: mov    rbx,rax
    0x2d3257d: lea    rdi,[rsp+0x8]
    0x2d32582: call   1e37e90 <String::Base<(String::Encoding)1>::~Base()@plt>
    0x2d32587: lea    rdi,[rsp+0x118]
    0x2d3258f: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2d32594: mov    rdi,rbx
    0x2d32597: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d32470);
}

// XP2 pending 0x2d325a0
bool DatabaseLoader::LoadDatabaseSQL(const ::Types::IOPath * path) {
    /* XP2 assembly
    0x2d325a0: push   r15
    0x2d325a2: push   r14
    0x2d325a4: push   rbx
    0x2d325a5: mov    rbx,rdi
    0x2d325a8: lea    r14,[rbx+0x2f0]
    0x2d325af: mov    rdi,r14
    0x2d325b2: call   1e3b7f0 <GameCore::UTF8TextReader::Open(wchar_t const*)@plt>
    0x2d325b7: test   al,al
    0x2d325b9: je     2d325e2
    0x2d325bb: mov    rbx,QWORD PTR [rbx]
    0x2d325be: mov    rax,QWORD PTR [rbx]
    0x2d325c1: mov    r15,QWORD PTR [rax+0x28]
    0x2d325c5: mov    rdi,r14
    0x2d325c8: call   1f96710 <GameCore::UTF8TextReader::GetText()@plt>
    0x2d325cd: mov    edx,0xffffffff
    0x2d325d2: mov    rdi,rbx
    0x2d325d5: mov    rsi,rax
    0x2d325d8: mov    rax,r15
    0x2d325db: pop    rbx
    0x2d325dc: pop    r14
    0x2d325de: pop    r15
    0x2d325e0: jmp    rax
    0x2d325e2: xor    eax,eax
    0x2d325e4: pop    rbx
    0x2d325e5: pop    r14
    0x2d325e7: pop    r15
    0x2d325e9: ret
    */
    xp2::unimplemented(0x2d325a0);
}

// XP2 pending 0x2d736d0
DatabaseLoader::~DatabaseLoader() {
    /* XP2 assembly
    0x2d736d0: push   rbx
    0x2d736d1: mov    rbx,rdi
    0x2d736d4: lea    rdi,[rbx+0x2f0]
    0x2d736db: call   1e10d70 <GameCore::UTF8TextReader::~UTF8TextReader()@plt>
    0x2d736e0: lea    rdi,[rbx+0x58]
    0x2d736e4: call   1fa7880 <Database::XMLSerializer::~XMLSerializer()@plt>
    0x2d736e9: add    rbx,0x8
    0x2d736ed: mov    rdi,rbx
    0x2d736f0: pop    rbx
    0x2d736f1: jmp    1e9da10 <Database::QueryCache::~QueryCache()@plt>
    */
    xp2::unimplemented(0x2d736d0);
}

} // namespace GameCore::Serializer
