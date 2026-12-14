#include "xp2/GameCore/WorldBuilder/Mod/Manager.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d465a0
const GameCore::WorldBuilder::Mod::LocalizationStringTable & Manager::GetLocalizationStrings() const {
    /* XP2 assembly
    0x2d465a0: lea    rax,[rdi+0x78]
    0x2d465a4: ret
    */
    xp2::unimplemented(0x2d465a0);
}

// XP2 pending 0x2d67ca0
Manager::Manager() {
    /* XP2 assembly
    0x2d67ca0: push   r15
    0x2d67ca2: push   r14
    0x2d67ca4: push   rbx
    0x2d67ca5: mov    rbx,rdi
    0x2d67ca8: call   1f63720 <GameCore::WorldBuilder::Mod::MetaData::MetaData()@plt>
    0x2d67cad: lea    r14,[rbx+0x48]
    0x2d67cb1: mov    rdi,r14
    0x2d67cb4: call   1fa3d10 <GameCore::WorldBuilder::Mod::MapSettings::MapSettings()@plt>
    0x2d67cb9: lea    rdi,[rbx+0x68]
    0x2d67cbd: call   1e44130 <GameCore::WorldBuilder::Mod::WorldBuilderSettings::WorldBuilderSettings()@plt>
    0x2d67cc2: add    rbx,0x78
    0x2d67cc6: mov    rdi,rbx
    0x2d67cc9: pop    rbx
    0x2d67cca: pop    r14
    0x2d67ccc: pop    r15
    0x2d67cce: jmp    1ef00c0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::LocalizationStringTable()@plt>
    0x2d67cd3: mov    r15,rax
    0x2d67cd6: mov    rdi,r14
    0x2d67cd9: call   1e35e30 <GameCore::WorldBuilder::Mod::MapSettings::~MapSettings()@plt>
    0x2d67cde: jmp    2d67ce3
    0x2d67ce0: mov    r15,rax
    0x2d67ce3: mov    rdi,rbx
    0x2d67ce6: call   1e12a30 <GameCore::WorldBuilder::Mod::MetaData::~MetaData()@plt>
    0x2d67ceb: mov    rdi,r15
    0x2d67cee: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d67ca0);
}

// XP2 pending 0x2d67d00
Manager::~Manager() {
    /* XP2 assembly
    0x2d67d00: push   rbx
    0x2d67d01: mov    rbx,rdi
    0x2d67d04: lea    rdi,[rbx+0x78]
    0x2d67d08: call   1e15360 <GameCore::WorldBuilder::Mod::LocalizationStringTable::~LocalizationStringTable()@plt>
    0x2d67d0d: lea    rdi,[rbx+0x68]
    0x2d67d11: call   1dff9a0 <GameCore::WorldBuilder::Mod::WorldBuilderSettings::~WorldBuilderSettings()@plt>
    0x2d67d16: lea    rdi,[rbx+0x48]
    0x2d67d1a: call   1e35e30 <GameCore::WorldBuilder::Mod::MapSettings::~MapSettings()@plt>
    0x2d67d1f: mov    rdi,rbx
    0x2d67d22: pop    rbx
    0x2d67d23: jmp    1e12a30 <GameCore::WorldBuilder::Mod::MetaData::~MetaData()@plt>
    */
    xp2::unimplemented(0x2d67d00);
}

// XP2 pending 0x2d67d30
void Manager::Initialize() {
    /* XP2 assembly
    0x2d67d30: push   r15
    0x2d67d32: push   r14
    0x2d67d34: push   r12
    0x2d67d36: push   rbx
    0x2d67d37: sub    rsp,0x308
    0x2d67d3e: mov    r15,rdi
    0x2d67d41: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d67d46: mov    rdi,rax
    0x2d67d49: call   1e4b280 <GameCore::WorldBuilder::Manager::GetID() const@plt>
    0x2d67d4e: movups xmm0,XMMWORD PTR [rax]
    0x2d67d51: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d67d56: lea    rdi,[rsp+0x10]
    0x2d67d5b: call   1f0b8a0 <Platform::IsEmptyGUID(Types::guid_t const&)@plt>
    0x2d67d60: test   al,al
    0x2d67d62: je     2d67d6e
    0x2d67d64: lea    rdi,[rsp+0x10]
    0x2d67d69: call   1e07600 <Platform::CreateGUID(Types::guid_t&)@plt>
    0x2d67d6e: lea    rsi,[rsp+0x10]
    0x2d67d73: mov    rdi,r15
    0x2d67d76: call   1e189e0 <GameCore::WorldBuilder::Mod::MetaData::SetID(Types::guid_t const&)@plt>
    0x2d67d7b: mov    esi,0x1
    0x2d67d80: mov    rdi,r15
    0x2d67d83: call   1e14e00 <GameCore::WorldBuilder::Mod::MetaData::SetVersion(unsigned int)@plt>
    0x2d67d88: lea    r14,[r15+0x48]
    0x2d67d8c: lea    rsi,[rip+0x1ad4b9]        # 2f1524c <typeinfo name for GameCore::Cache::PlayerImprovements::EventStream::Manager+0xac>
    0x2d67d93: mov    rdi,r14
    0x2d67d96: call   1f017c0 <GameCore::WorldBuilder::Mod::MapSettings::SetID(char const*)@plt>
    0x2d67d9b: xor    esi,esi
    0x2d67d9d: mov    rdi,r14
    0x2d67da0: call   1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67da5: lea    rdi,[r15+0x68]
    0x2d67da9: lea    rsi,[rip+0x2237e2]        # 2f8b592 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x42>
    0x2d67db0: call   1f32410 <GameCore::WorldBuilder::Mod::WorldBuilderSettings::SetID(char const*)@plt>
    0x2d67db5: lea    rbx,[rsp+0xa8]
    0x2d67dbd: mov    rdi,rbx
    0x2d67dc0: call   1f4eed0 <String::Buffer<64u, (String::Encoding)0>::Buffer()@plt>
    0x2d67dc5: lea    rdi,[rsp+0x8]
    0x2d67dca: mov    rsi,rbx
    0x2d67dcd: call   1e726f0 <String::Buffer<64u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2d67dd2: lea    rdi,[rsp+0x8]
    0x2d67dd7: call   1f252f0 <String::Buffer<64u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2d67ddc: mov    rbx,rax
    0x2d67ddf: lea    rdi,[rsp+0xa8]
    0x2d67de7: call   1ec2ee0 <String::Buffer<64u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2d67dec: lea    rdx,[rsp+0x10]
    0x2d67df1: xor    ecx,ecx
    0x2d67df3: mov    rdi,rbx
    0x2d67df6: mov    esi,eax
    0x2d67df8: call   1f0b080 <Platform::GUIDToString(char*, unsigned int, Types::guid_t const&, bool)@plt>
    0x2d67dfd: lea    rdi,[rsp+0x8]
    0x2d67e02: call   1f09f30 <String::Buffer<64u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d67e07: lea    rdi,[rsp+0xf8]
    0x2d67e0f: call   1f31aa0 <String::Buffer<512u, (String::Encoding)0>::Buffer()@plt>
    0x2d67e14: lea    rdi,[rsp+0xa8]
    0x2d67e1c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67e21: mov    rcx,rax
    0x2d67e24: lea    rsi,[rip+0x223774]        # 2f8b59f <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x4f>
    0x2d67e2b: lea    rdi,[rsp+0xf8]
    0x2d67e33: xor    eax,eax
    0x2d67e35: mov    rdx,rcx
    0x2d67e38: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d67e3d: lea    rdi,[rsp+0xf8]
    0x2d67e45: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67e4a: mov    rdi,r15
    0x2d67e4d: mov    rsi,rax
    0x2d67e50: call   1e2b390 <GameCore::WorldBuilder::Mod::MetaData::SetTitle(char const*)@plt>
    0x2d67e55: lea    rsi,[rip+0x223754]        # 2f8b5b0 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x60>
    0x2d67e5c: lea    rdi,[rsp+0x28]
    0x2d67e61: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d67e66: lea    rdi,[rsp+0x28]
    0x2d67e6b: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d67e70: test   al,al
    0x2d67e72: jne    2d67eb0
    0x2d67e74: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d67e79: mov    rdi,rax
    0x2d67e7c: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d67e81: mov    r12,rax
    0x2d67e84: lea    rdi,[rsp+0xf8]
    0x2d67e8c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67e91: mov    rbx,rax
    0x2d67e94: lea    rdi,[rsp+0x28]
    0x2d67e99: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d67e9e: lea    rdi,[r15+0x78]
    0x2d67ea2: mov    rsi,r12
    0x2d67ea5: mov    rdx,rbx
    0x2d67ea8: mov    rcx,rax
    0x2d67eab: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d67eb0: lea    rdi,[rsp+0x28]
    0x2d67eb5: call   1e2f960 <Localization::String::~String()@plt>
    0x2d67eba: lea    rdi,[rsp+0xa8]
    0x2d67ec2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67ec7: mov    rcx,rax
    0x2d67eca: lea    rsi,[rip+0x223702]        # 2f8b5d3 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x83>
    0x2d67ed1: lea    rdi,[rsp+0xf8]
    0x2d67ed9: xor    eax,eax
    0x2d67edb: mov    rdx,rcx
    0x2d67ede: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d67ee3: lea    rdi,[rsp+0xf8]
    0x2d67eeb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67ef0: mov    rdi,r15
    0x2d67ef3: mov    rsi,rax
    0x2d67ef6: call   1f81170 <GameCore::WorldBuilder::Mod::MetaData::SetDescription(char const*)@plt>
    0x2d67efb: lea    rsi,[rip+0x2236e8]        # 2f8b5ea <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x9a>
    0x2d67f02: lea    rdi,[rsp+0x28]
    0x2d67f07: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d67f0c: lea    rdi,[rsp+0x28]
    0x2d67f11: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d67f16: test   al,al
    0x2d67f18: jne    2d67f56
    0x2d67f1a: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d67f1f: mov    rdi,rax
    0x2d67f22: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d67f27: mov    r12,rax
    0x2d67f2a: lea    rdi,[rsp+0xf8]
    0x2d67f32: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67f37: mov    rbx,rax
    0x2d67f3a: lea    rdi,[rsp+0x28]
    0x2d67f3f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d67f44: lea    rdi,[r15+0x78]
    0x2d67f48: mov    rsi,r12
    0x2d67f4b: mov    rdx,rbx
    0x2d67f4e: mov    rcx,rax
    0x2d67f51: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d67f56: lea    rdi,[rsp+0x28]
    0x2d67f5b: call   1e2f960 <Localization::String::~String()@plt>
    0x2d67f60: lea    rdi,[rsp+0xa8]
    0x2d67f68: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67f6d: mov    rcx,rax
    0x2d67f70: lea    rsi,[rip+0x22369c]        # 2f8b613 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0xc3>
    0x2d67f77: lea    rdi,[rsp+0xf8]
    0x2d67f7f: xor    eax,eax
    0x2d67f81: mov    rdx,rcx
    0x2d67f84: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d67f89: lea    rdi,[rsp+0xf8]
    0x2d67f91: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67f96: mov    rdi,r14
    0x2d67f99: mov    rsi,rax
    0x2d67f9c: call   1f976c0 <GameCore::WorldBuilder::Mod::MapSettings::SetName(char const*)@plt>
    0x2d67fa1: lea    rsi,[rip+0x22367b]        # 2f8b623 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0xd3>
    0x2d67fa8: lea    rdi,[rsp+0x28]
    0x2d67fad: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d67fb2: lea    rdi,[rsp+0x28]
    0x2d67fb7: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d67fbc: test   al,al
    0x2d67fbe: jne    2d67ffc
    0x2d67fc0: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d67fc5: mov    rdi,rax
    0x2d67fc8: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d67fcd: mov    r12,rax
    0x2d67fd0: lea    rdi,[rsp+0xf8]
    0x2d67fd8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d67fdd: mov    rbx,rax
    0x2d67fe0: lea    rdi,[rsp+0x28]
    0x2d67fe5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d67fea: lea    rdi,[r15+0x78]
    0x2d67fee: mov    rsi,r12
    0x2d67ff1: mov    rdx,rbx
    0x2d67ff4: mov    rcx,rax
    0x2d67ff7: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d67ffc: lea    rdi,[rsp+0x28]
    0x2d68001: call   1e2f960 <Localization::String::~String()@plt>
    0x2d68006: lea    rdi,[rsp+0xa8]
    0x2d6800e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d68013: mov    rcx,rax
    0x2d68016: lea    rsi,[rip+0x223628]        # 2f8b645 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0xf5>
    0x2d6801d: lea    rdi,[rsp+0xf8]
    0x2d68025: xor    eax,eax
    0x2d68027: mov    rdx,rcx
    0x2d6802a: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2d6802f: lea    rdi,[rsp+0xf8]
    0x2d68037: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d6803c: mov    rdi,r14
    0x2d6803f: mov    rsi,rax
    0x2d68042: call   1e87f70 <GameCore::WorldBuilder::Mod::MapSettings::SetDescription(char const*)@plt>
    0x2d68047: lea    rsi,[rip+0x22360e]        # 2f8b65c <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x10c>
    0x2d6804e: lea    rdi,[rsp+0x28]
    0x2d68053: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d68058: lea    rdi,[rsp+0x28]
    0x2d6805d: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2d68062: test   al,al
    0x2d68064: jne    2d680a5
    0x2d68066: call   1f07940 <Localization::GetCurrentLanguage()@plt>
    0x2d6806b: mov    rdi,rax
    0x2d6806e: call   1e13ff0 <Localization::Language::GetType() const@plt>
    0x2d68073: mov    r14,rax
    0x2d68076: lea    rdi,[rsp+0xf8]
    0x2d6807e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d68083: mov    rbx,rax
    0x2d68086: lea    rdi,[rsp+0x28]
    0x2d6808b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d68090: add    r15,0x78
    0x2d68094: mov    rdi,r15
    0x2d68097: mov    rsi,r14
    0x2d6809a: mov    rdx,rbx
    0x2d6809d: mov    rcx,rax
    0x2d680a0: call   1fb7eb0 <GameCore::WorldBuilder::Mod::LocalizationStringTable::Add(char const*, char const*, char const*)@plt>
    0x2d680a5: lea    rdi,[rsp+0x28]
    0x2d680aa: call   1e2f960 <Localization::String::~String()@plt>
    0x2d680af: lea    rdi,[rsp+0xf8]
    0x2d680b7: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d680bc: lea    rdi,[rsp+0xa8]
    0x2d680c4: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d680c9: add    rsp,0x308
    0x2d680d0: pop    rbx
    0x2d680d1: pop    r12
    0x2d680d3: pop    r14
    0x2d680d5: pop    r15
    0x2d680d7: ret
    0x2d680d8: jmp    2d6810e
    0x2d680da: jmp    2d6810e
    0x2d680dc: jmp    2d6810e
    0x2d680de: jmp    2d6810e
    0x2d680e0: mov    rbx,rax
    0x2d680e3: jmp    2d6811e
    0x2d680e5: mov    rbx,rax
    0x2d680e8: lea    rdi,[rsp+0x8]
    0x2d680ed: call   1f09f30 <String::Buffer<64u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2d680f2: jmp    2d6811e
    0x2d680f4: mov    rbx,rax
    0x2d680f7: jmp    2d6811e
    0x2d680f9: jmp    2d680ff
    0x2d680fb: jmp    2d680ff
    0x2d680fd: jmp    2d680ff
    0x2d680ff: mov    rbx,rax
    0x2d68102: lea    rdi,[rsp+0x28]
    0x2d68107: call   1e2f960 <Localization::String::~String()@plt>
    0x2d6810c: jmp    2d68111
    0x2d6810e: mov    rbx,rax
    0x2d68111: lea    rdi,[rsp+0xf8]
    0x2d68119: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d6811e: lea    rdi,[rsp+0xa8]
    0x2d68126: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2d6812b: mov    rdi,rbx
    0x2d6812e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d67d30);
}

// XP2 pending 0x2d68140
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2d68140: ret
    */
    xp2::unimplemented(0x2d68140);
}

// XP2 pending 0x2d68150
GameCore::WorldBuilder::Mod::MetaData & Manager::EditMetaData() {
    /* XP2 assembly
    0x2d68150: mov    rax,rdi
    0x2d68153: ret
    */
    xp2::unimplemented(0x2d68150);
}

// XP2 pending 0x2d68160
GameCore::WorldBuilder::Mod::MapSettings & Manager::EditMapSettings() {
    /* XP2 assembly
    0x2d68160: lea    rax,[rdi+0x48]
    0x2d68164: ret
    */
    xp2::unimplemented(0x2d68160);
}

// XP2 pending 0x2d68170
GameCore::WorldBuilder::Mod::WorldBuilderSettings & Manager::EditWorldBuilderSettings() {
    /* XP2 assembly
    0x2d68170: lea    rax,[rdi+0x68]
    0x2d68174: ret
    */
    xp2::unimplemented(0x2d68170);
}

// XP2 pending 0x2d68180
GameCore::WorldBuilder::Mod::LocalizationStringTable & Manager::EditLocalizationStrings() {
    /* XP2 assembly
    0x2d68180: lea    rax,[rdi+0x78]
    0x2d68184: ret
    */
    xp2::unimplemented(0x2d68180);
}

// XP2 pending 0x2d68190
GameCore::WorldBuilder::Mod::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2d68190: push   rax
    0x2d68191: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d68196: mov    rdi,rax
    0x2d68199: call   1f545e0 <GameCore::WorldBuilder::Manager::GetModManager()@plt>
    0x2d6819e: pop    rcx
    0x2d6819f: ret
    */
    xp2::unimplemented(0x2d68190);
}

// XP2 pending 0x2d69ff0
const GameCore::WorldBuilder::Mod::MetaData & Manager::GetMetaData() const {
    /* XP2 assembly
    0x2d69ff0: mov    rax,rdi
    0x2d69ff3: ret
    */
    xp2::unimplemented(0x2d69ff0);
}

// XP2 pending 0x2d6a000
const GameCore::WorldBuilder::Mod::MapSettings & Manager::GetMapSettings() const {
    /* XP2 assembly
    0x2d6a000: lea    rax,[rdi+0x48]
    0x2d6a004: ret
    */
    xp2::unimplemented(0x2d6a000);
}

// XP2 pending 0x2d6a010
const GameCore::WorldBuilder::Mod::WorldBuilderSettings & Manager::GetWorldBuilderSettings() const {
    /* XP2 assembly
    0x2d6a010: lea    rax,[rdi+0x68]
    0x2d6a014: ret
    */
    xp2::unimplemented(0x2d6a010);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
