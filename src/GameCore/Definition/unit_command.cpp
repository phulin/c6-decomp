#include "GameCore/Definition/unit_command.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c8f0
void UnitCommand::SetCategoryInUI(const char* categoryInUI) {
    if (categoryInUI) m_CategoryInUI = categoryInUI;
    else m_CategoryInUI.reset();
}

// Linux XP2 RVA 0x221c950
void UnitCommand::SetCommandType(const char* commandType) {
    m_CommandType = commandType ? commandType : "";
    m_CommandTypeHash = commandType ? c6::initialization::MakeHash(commandType) : 0;
}

// Linux XP2 RVA 0x221c990
void UnitCommand::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221c9b0
void UnitCommand::SetDisabledHelp(const char* disabledHelp) {
    if (disabledHelp) m_DisabledHelp = disabledHelp;
    else m_DisabledHelp.reset();
}

// Linux XP2 RVA 0x221ca10
void UnitCommand::SetHelp(const char* help) {
    if (help) m_Help = help;
    else m_Help.reset();
}

// Linux XP2 RVA 0x221ca70
void UnitCommand::SetHotkeyId(const char* hotkeyId) {
    if (hotkeyId) m_HotkeyId = hotkeyId;
    else m_HotkeyId.reset();
}

// Linux XP2 RVA 0x221cad0
void UnitCommand::SetIcon(const char* icon) {
    m_Icon = icon ? icon : "";
}

// Linux XP2 RVA 0x221caf0
void UnitCommand::SetInterfaceMode(const char* interfaceMode) {
    if (interfaceMode) m_InterfaceMode = interfaceMode;
    else m_InterfaceMode.reset();
}

// Linux XP2 RVA 0x221cb50
void UnitCommand::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x221cbc0
void UnitCommand::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x221cc30
void UnitCommand::SetSound(const char* sound) {
    if (sound) m_Sound = sound;
    else m_Sound.reset();
}

// XP2 pending 0x22757f0
void UnitCommand::Construct() {
    /* XP2 assembly
    0x22757f0: push   rbp
    0x22757f1: push   r15
    0x22757f3: push   r14
    0x22757f5: push   r13
    0x22757f7: push   r12
    0x22757f9: push   rbx
    0x22757fa: sub    rsp,0x38
    0x22757fe: mov    r15,rdi
    0x2275801: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275806: mov    rax,QWORD PTR [rip+0x1891343]        # 3b06b50 <vtable for GameCore::Definition::UnitCommand+0xdebe8>
    0x227580d: add    rax,0x10
    0x2275811: mov    QWORD PTR [r15],rax
    0x2275814: lea    r14,[r15+0x20]
    0x2275818: mov    rdi,r14
    0x227581b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275820: lea    rbp,[r15+0x28]
    0x2275824: mov    rdi,rbp
    0x2275827: mov    QWORD PTR [rsp+0x30],r14
    0x227582c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275831: lea    r12,[r15+0x30]
    0x2275835: mov    rdi,r12
    0x2275838: mov    QWORD PTR [rsp+0x28],rbp
    0x227583d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275842: lea    rbx,[r15+0x38]
    0x2275846: mov    rdi,rbx
    0x2275849: mov    QWORD PTR [rsp+0x20],r12
    0x227584e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275853: lea    rbp,[r15+0x48]
    0x2275857: mov    rdi,rbp
    0x227585a: mov    QWORD PTR [rsp+0x18],rbx
    0x227585f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275864: lea    r14,[r15+0x58]
    0x2275868: mov    rdi,r14
    0x227586b: mov    QWORD PTR [rsp+0x10],rbp
    0x2275870: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275875: lea    rbx,[r15+0x68]
    0x2275879: mov    rdi,rbx
    0x227587c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275881: lea    r12,[r15+0x78]
    0x2275885: mov    rdi,r12
    0x2275888: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227588d: lea    r13,[r15+0x88]
    0x2275894: mov    rdi,r13
    0x2275897: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227589c: lea    rbp,[r15+0x98]
    0x22758a3: mov    rdi,rbp
    0x22758a6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22758ab: lea    rdi,[r15+0xa8]
    0x22758b2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22758b7: add    rsp,0x38
    0x22758bb: pop    rbx
    0x22758bc: pop    r12
    0x22758be: pop    r13
    0x22758c0: pop    r14
    0x22758c2: pop    r15
    0x22758c4: pop    rbp
    0x22758c5: ret
    0x22758c6: mov    QWORD PTR [rsp+0x8],rax
    0x22758cb: mov    rdi,rbp
    0x22758ce: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22758d3: jmp    22758da
    0x22758d5: mov    QWORD PTR [rsp+0x8],rax
    0x22758da: mov    rdi,r13
    0x22758dd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22758e2: jmp    22758e9
    0x22758e4: mov    QWORD PTR [rsp+0x8],rax
    0x22758e9: mov    rdi,r12
    0x22758ec: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22758f1: jmp    22758f8
    0x22758f3: mov    QWORD PTR [rsp+0x8],rax
    0x22758f8: mov    rdi,rbx
    0x22758fb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275900: jmp    2275907
    0x2275902: mov    QWORD PTR [rsp+0x8],rax
    0x2275907: mov    rdi,r14
    0x227590a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227590f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2275914: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275919: mov    rdi,QWORD PTR [rsp+0x18]
    0x227591e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275923: mov    rdi,QWORD PTR [rsp+0x20]
    0x2275928: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227592d: mov    rdi,QWORD PTR [rsp+0x28]
    0x2275932: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275937: mov    rdi,QWORD PTR [rsp+0x30]
    0x227593c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275941: mov    rdi,r15
    0x2275944: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2275949: mov    rdi,QWORD PTR [rsp+0x8]
    0x227594e: call   1f76d40 <_Unwind_Resume@plt>
    0x2275953: mov    QWORD PTR [rsp+0x8],rax
    0x2275958: jmp    227590f
    0x227595a: mov    QWORD PTR [rsp+0x8],rax
    0x227595f: jmp    2275919
    0x2275961: mov    QWORD PTR [rsp+0x8],rax
    0x2275966: jmp    2275923
    0x2275968: mov    QWORD PTR [rsp+0x8],rax
    0x227596d: jmp    227592d
    0x227596f: mov    QWORD PTR [rsp+0x8],rax
    0x2275974: jmp    2275937
    0x2275976: mov    QWORD PTR [rsp+0x8],rax
    0x227597b: jmp    2275941
    */
    ::xp2::unimplemented(0x22757f0);
}

// XP2 pending 0x2281620
// XP2 pending 0x22816b0
void UnitCommand::Destruct() {
    /* XP2 assembly
    0x2281620: push   rbx
    0x2281621: mov    rbx,rdi
    0x2281624: mov    rax,QWORD PTR [rip+0x1885525]        # 3b06b50 <vtable for GameCore::Definition::UnitCommand+0xdebe8>
    0x228162b: add    rax,0x10
    0x228162f: mov    QWORD PTR [rbx],rax
    0x2281632: lea    rdi,[rbx+0xa8]
    0x2281639: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228163e: lea    rdi,[rbx+0x98]
    0x2281645: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228164a: lea    rdi,[rbx+0x88]
    0x2281651: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281656: lea    rdi,[rbx+0x78]
    0x228165a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228165f: lea    rdi,[rbx+0x68]
    0x2281663: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281668: lea    rdi,[rbx+0x58]
    0x228166c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281671: lea    rdi,[rbx+0x48]
    0x2281675: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228167a: lea    rdi,[rbx+0x38]
    0x228167e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281683: lea    rdi,[rbx+0x30]
    0x2281687: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228168c: lea    rdi,[rbx+0x28]
    0x2281690: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281695: lea    rdi,[rbx+0x20]
    0x2281699: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228169e: mov    rdi,rbx
    0x22816a1: pop    rbx
    0x22816a2: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22816b0: push   rbx
    0x22816b1: mov    rbx,rdi
    0x22816b4: call   1fa8e80 <GameCore::Definition::UnitCommand::~UnitCommand()@plt>
    0x22816b9: mov    rdi,rbx
    0x22816bc: pop    rbx
    0x22816bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281620);
}

// XP2 pending 0x231efb0
void UnitCommand::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231efb0: push   r14
    0x231efb2: push   rbx
    0x231efb3: push   rax
    0x231efb4: mov    r14,rsi
    0x231efb7: mov    rbx,rdi
    0x231efba: call   1f06d50 <GameCore::Definition::UnitCommand::GetTypeName() const@plt>
    0x231efbf: mov    rdi,rbx
    0x231efc2: mov    rsi,r14
    0x231efc5: mov    rdx,rax
    0x231efc8: add    rsp,0x8
    0x231efcc: pop    rbx
    0x231efcd: pop    r14
    0x231efcf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231efb0);
}

// Linux XP2 RVA 0x231efe0
const char* UnitCommand::GetTypeName() const {
    return m_CommandType.c_str();
}

// Linux XP2 RVA 0x295cb70
const char* UnitCommand::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
