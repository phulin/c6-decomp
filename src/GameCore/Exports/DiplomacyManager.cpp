#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85540
void DiplomacyManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c85550
void* DiplomacyManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c85560
DiplomacyManager::DiplomacyManager()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c85580
DiplomacyManager::~DiplomacyManager() = default;

// Linux XP2 RVA 0x2c85590
void * DiplomacyManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IDiplomacyManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IDiplomacyManager1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c855f0
void DiplomacyManager::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c85600
const char * DiplomacyManager::GetKeyName(unsigned int uiKey) {
    /* XP2 assembly
    0x2c85600: mov    edi,esi
    0x2c85602: jmp    1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    */
    xp2::unimplemented(0x2c85600);
}

// XP2 pending 0x2c85610
bool DiplomacyManager::FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    /* XP2 assembly
    0x2c85610: mov    eax,DWORD PTR [rsp+0x8]
    0x2c85614: mov    rdi,rsi
    0x2c85617: mov    esi,edx
    0x2c85619: mov    rdx,rcx
    0x2c8561c: mov    ecx,r8d
    0x2c8561f: mov    r8d,r9d
    0x2c85622: mov    r9d,eax
    0x2c85625: jmp    1ee8e60 <GameCore::Diplomacy::Manager::FindTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c85610);
}

// XP2 pending 0x2c85630
bool DiplomacyManager::FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2c85630: mov    eax,DWORD PTR [rsp+0x8]
    0x2c85634: mov    rdi,rsi
    0x2c85637: mov    esi,edx
    0x2c85639: mov    rdx,rcx
    0x2c8563c: mov    ecx,r8d
    0x2c8563f: mov    r8d,r9d
    0x2c85642: mov    r9d,eax
    0x2c85645: jmp    1f06970 <GameCore::Diplomacy::Manager::FindReasonTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)@plt>
    */
    xp2::unimplemented(0x2c85630);
}

// XP2 pending 0x2c85650
bool DiplomacyManager::AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85650: mov    edi,esi
    0x2c85652: mov    esi,edx
    0x2c85654: mov    edx,ecx
    0x2c85656: mov    rcx,r8
    0x2c85659: jmp    1f8a070 <GameCore::Diplomacy::Manager::AddStatement(unsigned int, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    */
    xp2::unimplemented(0x2c85650);
}

// XP2 pending 0x2c85660
bool DiplomacyManager::AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, unsigned int uiResponseKey, const ::Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85660: mov    edi,esi
    0x2c85662: mov    esi,edx
    0x2c85664: mov    edx,ecx
    0x2c85666: mov    rcx,r8
    0x2c85669: jmp    1e1d310 <GameCore::Diplomacy::Manager::AddResponse(unsigned int, GameCore::PlayerTypes, unsigned int, Data::TypedVariantVectorMap const*)@plt>
    */
    xp2::unimplemented(0x2c85660);
}

// XP2 pending 0x2c85670
bool DiplomacyManager::AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const ::Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85670: mov    edi,esi
    0x2c85672: mov    esi,edx
    0x2c85674: mov    edx,ecx
    0x2c85676: mov    rcx,r8
    0x2c85679: jmp    1ef0d00 <GameCore::Diplomacy::Manager::AddCommand(unsigned int, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, Data::TypedVariantVectorMap const*)@plt>
    */
    xp2::unimplemented(0x2c85670);
}

// XP2 pending 0x2c85680
bool DiplomacyManager::RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) {
    /* XP2 assembly
    0x2c85680: mov    edi,esi
    0x2c85682: mov    esi,edx
    0x2c85684: mov    edx,ecx
    0x2c85686: mov    rcx,r8
    0x2c85689: jmp    1f5d780 <GameCore::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    */
    xp2::unimplemented(0x2c85680);
}

// XP2 pending 0x2c85690
bool DiplomacyManager::SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues) {
    /* XP2 assembly
    0x2c85690: mov    edi,esi
    0x2c85692: mov    esi,edx
    0x2c85694: mov    edx,ecx
    0x2c85696: mov    rcx,r8
    0x2c85699: jmp    1e05f10 <GameCore::Diplomacy::Manager::SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, Data::TypedVariantMap const*)@plt>
    */
    xp2::unimplemented(0x2c85690);
}

// XP2 pending 0x2c856a0
bool DiplomacyManager::HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    /* XP2 assembly
    0x2c856a0: mov    edi,esi
    0x2c856a2: mov    esi,edx
    0x2c856a4: jmp    1fb2630 <GameCore::Diplomacy::Manager::HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    */
    xp2::unimplemented(0x2c856a0);
}

// XP2 pending 0x2c856b0
bool DiplomacyManager::HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer) {
    /* XP2 assembly
    0x2c856b0: mov    edi,esi
    0x2c856b2: mov    esi,edx
    0x2c856b4: jmp    1eb2920 <GameCore::Diplomacy::Manager::HasOpenSession(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c856b0);
}

// XP2 pending 0x2c856c0
bool DiplomacyManager::HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    /* XP2 assembly
    0x2c856c0: mov    edi,esi
    0x2c856c2: mov    esi,edx
    0x2c856c4: jmp    1f1dea0 <GameCore::Diplomacy::Manager::HasPendingAction(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    */
    xp2::unimplemented(0x2c856c0);
}

// XP2 pending 0x2c856d0
bool DiplomacyManager::HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    /* XP2 assembly
    0x2c856d0: mov    edi,esi
    0x2c856d2: mov    esi,edx
    0x2c856d4: jmp    1f64230 <GameCore::Diplomacy::Manager::HasPendingDeal(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection)@plt>
    */
    xp2::unimplemented(0x2c856d0);
}

// Linux XP2 RVA 0x2c85720
unsigned int DiplomacyManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85730
unsigned int DiplomacyManager::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
