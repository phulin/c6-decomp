#include "GameCore/Definition/civilization_level.hpp"

namespace GameCore::Definition {

// XP2 pending 0x1fe2310
bool CivilizationLevel::IsCanBuildWonders() const {
    /* XP2 assembly
    0x1fe2310: mov    al,BYTE PTR [rdi+0x28]
    0x1fe2313: and    al,0x8
    0x1fe2315: shr    al,0x3
    0x1fe2318: ret
    */
    ::xp2::unimplemented(0x1fe2310);
}

// XP2 pending 0x2096e30
const GameCore::Definition::DiplomaticStartStateReferenceCollection & CivilizationLevel::GetDiplomaticStartCollection() const {
    /* XP2 assembly
    0x2096e30: lea    rax,[rdi+0x30]
    0x2096e34: ret
    */
    ::xp2::unimplemented(0x2096e30);
}

// XP2 pending 0x2097220
uint32_t CivilizationLevel::GetCivilizationLevelTypeHash() const {
    /* XP2 assembly
    0x2097220: mov    eax,DWORD PTR [rdi+0x18]
    0x2097223: ret
    */
    ::xp2::unimplemented(0x2097220);
}

// XP2 pending 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    /* XP2 assembly
    0x21eff10: push   r14
    0x21eff12: push   rbx
    0x21eff13: push   rax
    0x21eff14: mov    rbx,rsi
    0x21eff17: mov    r14,rdi
    0x21eff1a: lea    rdi,[r14+0x20]
    0x21eff1e: test   rbx,rbx
    0x21eff21: je     21eff35
    0x21eff23: mov    rsi,rbx
    0x21eff26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eff2b: mov    rdi,rbx
    0x21eff2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eff33: jmp    21eff3c
    0x21eff35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eff3a: xor    eax,eax
    0x21eff3c: mov    DWORD PTR [r14+0x18],eax
    0x21eff40: add    rsp,0x8
    0x21eff44: pop    rbx
    0x21eff45: pop    r14
    0x21eff47: ret
    */
    ::xp2::unimplemented(0x21eff10);
}

// XP2 pending 0x222a540
void CivilizationLevel::Construct() {
    /* XP2 assembly
    0x222a540: push   r14
    0x222a542: push   rbx
    0x222a543: push   rax
    0x222a544: mov    rbx,rdi
    0x222a547: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a54c: mov    rax,QWORD PTR [rip+0x18e548d]        # 3b0f9e0 <vtable for GameCore::Definition::CivilizationLevel+0xeb878>
    0x222a553: add    rax,0x10
    0x222a557: mov    QWORD PTR [rbx],rax
    0x222a55a: lea    rdi,[rbx+0x20]
    0x222a55e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a563: add    rbx,0x30
    0x222a567: mov    rdi,rbx
    0x222a56a: add    rsp,0x8
    0x222a56e: pop    rbx
    0x222a56f: pop    r14
    0x222a571: jmp    1ee6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::DefinitionReferenceCollection()@plt>
    0x222a576: mov    r14,rax
    0x222a579: mov    rdi,rbx
    0x222a57c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a581: mov    rdi,r14
    0x222a584: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222a540);
}

// XP2 pending 0x222a590
void CivilizationLevel::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222a590: mov    DWORD PTR [rdi+0x10],esi
    0x222a593: ret
    */
    ::xp2::unimplemented(0x222a590);
}

// XP2 pending 0x222a5a0
void CivilizationLevel::SetIsCanAnnexTilesWithCulture(bool canAnnexTilesWithCulture) {
    /* XP2 assembly
    0x222a5a0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5a4: and    eax,0xfffe
    0x222a5a9: or     eax,esi
    0x222a5ab: mov    WORD PTR [rdi+0x28],ax
    0x222a5af: ret
    */
    ::xp2::unimplemented(0x222a5a0);
}

// XP2 pending 0x222a5b0
void CivilizationLevel::SetIsCanAnnexTilesWithGold(bool canAnnexTilesWithGold) {
    /* XP2 assembly
    0x222a5b0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5b4: and    eax,0xfffd
    0x222a5b9: lea    eax,[rax+rsi*2]
    0x222a5bc: mov    WORD PTR [rdi+0x28],ax
    0x222a5c0: ret
    */
    ::xp2::unimplemented(0x222a5b0);
}

// XP2 pending 0x222a5d0
void CivilizationLevel::SetIsCanAnnexTilesWithReceivedInfluence(bool canAnnexTilesWithReceivedInfluence) {
    /* XP2 assembly
    0x222a5d0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5d4: and    eax,0xfffb
    0x222a5d9: lea    eax,[rax+rsi*4]
    0x222a5dc: mov    WORD PTR [rdi+0x28],ax
    0x222a5e0: ret
    */
    ::xp2::unimplemented(0x222a5d0);
}

// XP2 pending 0x222a5f0
void CivilizationLevel::SetIsCanBuildWonders(bool canBuildWonders) {
    /* XP2 assembly
    0x222a5f0: movzx  eax,WORD PTR [rdi+0x28]
    0x222a5f4: and    eax,0xfff7
    0x222a5f9: lea    eax,[rax+rsi*8]
    0x222a5fc: mov    WORD PTR [rdi+0x28],ax
    0x222a600: ret
    */
    ::xp2::unimplemented(0x222a5f0);
}

// XP2 pending 0x222a610
void CivilizationLevel::SetIsCanEarnGreatPeople(bool canEarnGreatPeople) {
    /* XP2 assembly
    0x222a610: movzx  eax,WORD PTR [rdi+0x28]
    0x222a614: shl    esi,0x4
    0x222a617: and    eax,0xffef
    0x222a61c: or     eax,esi
    0x222a61e: mov    WORD PTR [rdi+0x28],ax
    0x222a622: ret
    */
    ::xp2::unimplemented(0x222a610);
}

// XP2 pending 0x222a630
void CivilizationLevel::SetIsCanFoundCities(bool canFoundCities) {
    /* XP2 assembly
    0x222a630: movzx  eax,WORD PTR [rdi+0x28]
    0x222a634: shl    esi,0x5
    0x222a637: and    eax,0xffdf
    0x222a63c: or     eax,esi
    0x222a63e: mov    WORD PTR [rdi+0x28],ax
    0x222a642: ret
    */
    ::xp2::unimplemented(0x222a630);
}

// XP2 pending 0x222a650
void CivilizationLevel::SetIsCanGiveInfluence(bool canGiveInfluence) {
    /* XP2 assembly
    0x222a650: movzx  eax,WORD PTR [rdi+0x28]
    0x222a654: shl    esi,0x6
    0x222a657: and    eax,0xffbf
    0x222a65c: or     eax,esi
    0x222a65e: mov    WORD PTR [rdi+0x28],ax
    0x222a662: ret
    */
    ::xp2::unimplemented(0x222a650);
}

// XP2 pending 0x222a670
void CivilizationLevel::SetIsCanReceiveInfluence(bool canReceiveInfluence) {
    /* XP2 assembly
    0x222a670: movzx  eax,WORD PTR [rdi+0x28]
    0x222a674: shl    esi,0x7
    0x222a677: and    eax,0xff7f
    0x222a67c: or     eax,esi
    0x222a67e: mov    WORD PTR [rdi+0x28],ax
    0x222a682: ret
    */
    ::xp2::unimplemented(0x222a670);
}

// XP2 pending 0x222a690
void CivilizationLevel::SetIsIgnoresUnitStrategicResourceRequirements(bool ignoresUnitStrategicResourceRequirements) {
    /* XP2 assembly
    0x222a690: movzx  eax,WORD PTR [rdi+0x28]
    0x222a694: shl    esi,0x8
    0x222a697: and    eax,0xfeff
    0x222a69c: or     eax,esi
    0x222a69e: mov    WORD PTR [rdi+0x28],ax
    0x222a6a2: ret
    */
    ::xp2::unimplemented(0x222a690);
}

// XP2 pending 0x222a6b0
void CivilizationLevel::SetStartingTilesForCity(int32_t startingTilesForCity) {
    /* XP2 assembly
    0x222a6b0: mov    DWORD PTR [rdi+0x1c],esi
    0x222a6b3: ret
    */
    ::xp2::unimplemented(0x222a6b0);
}

// XP2 pending 0x227a070
// XP2 pending 0x227a0a0
void CivilizationLevel::Destruct() {
    /* XP2 assembly
    0x227a070: push   rbx
    0x227a071: mov    rbx,rdi
    0x227a074: mov    rax,QWORD PTR [rip+0x1895965]        # 3b0f9e0 <vtable for GameCore::Definition::CivilizationLevel+0xeb878>
    0x227a07b: add    rax,0x10
    0x227a07f: mov    QWORD PTR [rbx],rax
    0x227a082: lea    rdi,[rbx+0x30]
    0x227a086: call   1e2b8b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::~DefinitionReferenceCollection()@plt>
    0x227a08b: lea    rdi,[rbx+0x20]
    0x227a08f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a094: mov    rdi,rbx
    0x227a097: pop    rbx
    0x227a098: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a0a0: push   rbx
    0x227a0a1: mov    rbx,rdi
    0x227a0a4: call   1e9c410 <GameCore::Definition::CivilizationLevel::~CivilizationLevel()@plt>
    0x227a0a9: mov    rdi,rbx
    0x227a0ac: pop    rbx
    0x227a0ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a070);
}

// XP2 pending 0x228afe0
int32_t CivilizationLevel::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228afe0: mov    eax,DWORD PTR [rdi+0x10]
    0x228afe3: ret
    */
    ::xp2::unimplemented(0x228afe0);
}

// XP2 pending 0x228b2c0
void CivilizationLevel::SetDiplomaticStartCollection(GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    /* XP2 assembly
    0x228b2c0: add    rdi,0x30
    0x228b2c4: jmp    1f7d190 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>&&)@plt>
    */
    ::xp2::unimplemented(0x228b2c0);
}

// XP2 pending 0x22b8320
void CivilizationLevel::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b8320: mov    DWORD PTR [rdi+0x14],esi
    0x22b8323: ret
    */
    ::xp2::unimplemented(0x22b8320);
}

// XP2 pending 0x231b3d0
void CivilizationLevel::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b3d0: push   r14
    0x231b3d2: push   rbx
    0x231b3d3: push   rax
    0x231b3d4: mov    r14,rsi
    0x231b3d7: mov    rbx,rdi
    0x231b3da: call   1ec7b80 <GameCore::Definition::CivilizationLevel::GetTypeName() const@plt>
    0x231b3df: mov    rdi,rbx
    0x231b3e2: mov    rsi,r14
    0x231b3e5: mov    rdx,rax
    0x231b3e8: add    rsp,0x8
    0x231b3ec: pop    rbx
    0x231b3ed: pop    r14
    0x231b3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b3d0);
}

// XP2 pending 0x231b400
const char * CivilizationLevel::GetTypeName() const {
    /* XP2 assembly
    0x231b400: add    rdi,0x20
    0x231b404: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b400);
}

// XP2 pending 0x295ba50
uint32_t CivilizationLevel::GetCollectionIndex() const {
    /* XP2 assembly
    0x295ba50: mov    eax,DWORD PTR [rdi+0x14]
    0x295ba53: ret
    */
    ::xp2::unimplemented(0x295ba50);
}

} // namespace GameCore::Definition
