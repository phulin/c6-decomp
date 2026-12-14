#include "xp2/GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d465c0
const String::BasicU8 & LocalizationLanguageTable::GetLocale() const {
    /* XP2 assembly
    0x2d465c0: mov    rax,rdi
    0x2d465c3: ret
    */
    xp2::unimplemented(0x2d465c0);
}

// XP2 pending 0x2d465d0
const GameCore::WorldBuilder::Mod::LocalizationPairs & LocalizationLanguageTable::GetStrings() const {
    /* XP2 assembly
    0x2d465d0: lea    rax,[rdi+0x8]
    0x2d465d4: ret
    */
    xp2::unimplemented(0x2d465d0);
}

// XP2 pending 0x2d67910
LocalizationLanguageTable::LocalizationLanguageTable() {
    /* XP2 assembly
    0x2d67910: push   rbx
    0x2d67911: mov    rbx,rdi
    0x2d67914: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d67919: add    rbx,0x8
    0x2d6791d: mov    rdi,rbx
    0x2d67920: pop    rbx
    0x2d67921: jmp    1fa5f40 <GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs()@plt>
    */
    xp2::unimplemented(0x2d67910);
}

// XP2 pending 0x2d67930
bool LocalizationLanguageTable::SetLocale(const char * szLocale) {
    /* XP2 assembly
    0x2d67930: jmp    2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    */
    xp2::unimplemented(0x2d67930);
}

// XP2 pending 0x2d67940
bool LocalizationLanguageTable::Add(const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d67940: add    rdi,0x8
    0x2d67944: jmp    1ec3380 <GameCore::WorldBuilder::Mod::LocalizationPairs::Add(char const*, char const*)@plt>
    */
    xp2::unimplemented(0x2d67940);
}

// XP2 pending 0x2d67950
bool LocalizationLanguageTable::SetByIndex(int iIndex, const char * pszID, const char * pszString) {
    /* XP2 assembly
    0x2d67950: add    rdi,0x8
    0x2d67954: jmp    1f106f0 <GameCore::WorldBuilder::Mod::LocalizationPairs::SetByIndex(int, char const*, char const*)@plt>
    */
    xp2::unimplemented(0x2d67950);
}

// XP2 pending 0x2d67960
bool LocalizationLanguageTable::Remove(const char * pszID) {
    /* XP2 assembly
    0x2d67960: add    rdi,0x8
    0x2d67964: jmp    1f921c0 <GameCore::WorldBuilder::Mod::LocalizationPairs::Remove(char const*)@plt>
    */
    xp2::unimplemented(0x2d67960);
}

// XP2 pending 0x2d67970
const char * LocalizationLanguageTable::Find(const char * pszID) const {
    /* XP2 assembly
    0x2d67970: add    rdi,0x8
    0x2d67974: jmp    1f0c160 <GameCore::WorldBuilder::Mod::LocalizationPairs::Find(char const*) const@plt>
    */
    xp2::unimplemented(0x2d67970);
}

// XP2 pending 0x2d68300
LocalizationLanguageTable::~LocalizationLanguageTable() {
    /* XP2 assembly
    0x2d68300: push   rbx
    0x2d68301: mov    rbx,rdi
    0x2d68304: lea    rdi,[rbx+0x8]
    0x2d68308: call   1ea6ae0 <GameCore::WorldBuilder::Mod::LocalizationPairs::~LocalizationPairs()@plt>
    0x2d6830d: mov    rdi,rbx
    0x2d68310: pop    rbx
    0x2d68311: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d68300);
}

// XP2 pending 0x2d68550
LocalizationLanguageTable::LocalizationLanguageTable(GameCore::WorldBuilder::Mod::LocalizationLanguageTable &&) {
    /* XP2 assembly
    0x2d68550: push   r14
    0x2d68552: push   rbx
    0x2d68553: push   rax
    0x2d68554: mov    r14,rsi
    0x2d68557: mov    rbx,rdi
    0x2d6855a: call   1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2d6855f: add    rbx,0x8
    0x2d68563: add    r14,0x8
    0x2d68567: mov    rdi,rbx
    0x2d6856a: mov    rsi,r14
    0x2d6856d: add    rsp,0x8
    0x2d68571: pop    rbx
    0x2d68572: pop    r14
    0x2d68574: jmp    1dff840 <GameCore::WorldBuilder::Mod::LocalizationPairs::LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs&&)@plt>
    */
    xp2::unimplemented(0x2d68550);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
