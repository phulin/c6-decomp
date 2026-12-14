#include "GameCore/Definition/random_event_notification.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char* notificationType) {
    m_NotificationType = notificationType ? notificationType : "";
    m_NotificationTypeHash = notificationType ? c6::initialization::MakeHash(notificationType) : 0;
}

// Linux XP2 RVA 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209550
void RandomEvent_Notification::SetSummary(const char* summary) {
    m_Summary = summary ? summary : "";
}

// Linux XP2 RVA 0x2209570
void RandomEvent_Notification::SetTitle(const char* title) {
    m_Title = title ? title : "";
}

// XP2 pending 0x2245ee0
void RandomEvent_Notification::Construct() {
    /* XP2 assembly
    0x2245ee0: push   r15
    0x2245ee2: push   r14
    0x2245ee4: push   r13
    0x2245ee6: push   r12
    0x2245ee8: push   rbx
    0x2245ee9: mov    rbx,rdi
    0x2245eec: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245ef1: mov    rax,QWORD PTR [rip+0x18dbc10]        # 3b21b08 <vtable for GameCore::Definition::RandomEvent_Notification+0xface0>
    0x2245ef8: add    rax,0x10
    0x2245efc: mov    QWORD PTR [rbx],rax
    0x2245eff: lea    rdi,[rbx+0x20]
    0x2245f03: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f08: lea    rdi,[rbx+0x28]
    0x2245f0c: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f11: lea    rdi,[rbx+0x30]
    0x2245f15: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f1a: lea    r14,[rbx+0x38]
    0x2245f1e: mov    rdi,r14
    0x2245f21: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f26: lea    r15,[rbx+0x40]
    0x2245f2a: mov    rdi,r15
    0x2245f2d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f32: lea    r13,[rbx+0x48]
    0x2245f36: mov    rdi,r13
    0x2245f39: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f3e: lea    rdi,[rbx+0x50]
    0x2245f42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f47: pop    rbx
    0x2245f48: pop    r12
    0x2245f4a: pop    r13
    0x2245f4c: pop    r14
    0x2245f4e: pop    r15
    0x2245f50: ret
    0x2245f51: mov    r12,rax
    0x2245f54: mov    rdi,r13
    0x2245f57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f5c: jmp    2245f61
    0x2245f5e: mov    r12,rax
    0x2245f61: mov    rdi,r15
    0x2245f64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f69: jmp    2245f6e
    0x2245f6b: mov    r12,rax
    0x2245f6e: mov    rdi,r14
    0x2245f71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f76: jmp    2245f7b
    0x2245f78: mov    r12,rax
    0x2245f7b: mov    rdi,rbx
    0x2245f7e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245f83: mov    rdi,r12
    0x2245f86: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245ee0);
}

// XP2 pending 0x227f720
// XP2 pending 0x227f760
void RandomEvent_Notification::Destruct() {
    /* XP2 assembly
    0x227f720: push   rbx
    0x227f721: mov    rbx,rdi
    0x227f724: mov    rax,QWORD PTR [rip+0x18a23dd]        # 3b21b08 <vtable for GameCore::Definition::RandomEvent_Notification+0xface0>
    0x227f72b: add    rax,0x10
    0x227f72f: mov    QWORD PTR [rbx],rax
    0x227f732: lea    rdi,[rbx+0x50]
    0x227f736: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f73b: lea    rdi,[rbx+0x48]
    0x227f73f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f744: lea    rdi,[rbx+0x40]
    0x227f748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f74d: lea    rdi,[rbx+0x38]
    0x227f751: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f756: mov    rdi,rbx
    0x227f759: pop    rbx
    0x227f75a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f760: push   rbx
    0x227f761: mov    rbx,rdi
    0x227f764: call   1fa6070 <GameCore::Definition::RandomEvent_Notification::~RandomEvent_Notification()@plt>
    0x227f769: mov    rdi,rbx
    0x227f76c: pop    rbx
    0x227f76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f720);
}

// XP2 pending 0x231db10
void RandomEvent_Notification::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db10: ret
    */
    ::xp2::unimplemented(0x231db10);
}

} // namespace GameCore::Definition
