
#if 0 // XP2 scaffold
// GameCore::Cache::Diplomacy::Manager
// XP2 pending 0x2722e50
const char * GameCore::Cache::Diplomacy::Manager::GetKeyName(uint uiKey) {
    /* XP2 assembly
    0x2722e50: jmp    1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2722e50";
}
// XP2 pending 0x2722e60
bool GameCore::Cache::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    /* XP2 assembly
    0x2722e60: jmp    1f5d780 <GameCore::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2722e60";
}
// XP2 pending 0x2722f20
GameCore::Diplomacy::SessionID GameCore::Cache::Diplomacy::Manager::FindOpenSessionID(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer) {
    /* XP2 assembly
    0x2722f20: push   rax
    0x2722f21: call   1f2abd0 <GameCore::Diplomacy::Manager::FindOpenSession(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2722f26: test   rax,rax
    0x2722f29: je     2722f34
    0x2722f2b: mov    rdi,rax
    0x2722f2e: pop    rax
    0x2722f2f: jmp    1f2fc60 <GameCore::Diplomacy::Session::Instance::GetID() const@plt>
    0x2722f34: mov    eax,0xffffffff
    0x2722f39: pop    rcx
    0x2722f3a: ret
    */
    throw "TODO: reconstruct 0x2722f20";
}
// XP2 pending 0x2722f40
const GameCore::Diplomacy::Session::Instance * GameCore::Cache::Diplomacy::Manager::FindOpenSession(GameCore::Diplomacy::SessionID id) {
    /* XP2 assembly
    0x2722f40: jmp    1e85860 <GameCore::Diplomacy::Manager::FindOpenSession(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2722f40";
}
// XP2 pending 0x2722f50
const GameCore::Diplomacy::Session::Instance * GameCore::Cache::Diplomacy::Manager::FindClosedSession(GameCore::Diplomacy::SessionID id) {
    /* XP2 assembly
    0x2722f50: jmp    1e6a710 <GameCore::Diplomacy::Manager::FindClosedSession(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2722f50";
}
// XP2 pending 0x2722e70
bool GameCore::Cache::Diplomacy::Manager::AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    /* XP2 assembly
    0x2722e70: jmp    1f8a070 <GameCore::Diplomacy::Manager::AddStatement(unsigned int, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2722e70";
}
// XP2 pending 0x2722e80
bool GameCore::Cache::Diplomacy::Manager::AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    /* XP2 assembly
    0x2722e80: jmp    1e1d310 <GameCore::Diplomacy::Manager::AddResponse(unsigned int, GameCore::PlayerTypes, unsigned int, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2722e80";
}
// XP2 pending 0x2722e90
bool GameCore::Cache::Diplomacy::Manager::AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    /* XP2 assembly
    0x2722e90: jmp    1ef0d00 <GameCore::Diplomacy::Manager::AddCommand(unsigned int, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2722e90";
}
// XP2 pending 0x2722ea0
bool GameCore::Cache::Diplomacy::Manager::CloseSession(GameCore::Diplomacy::SessionID sessionID) {
    /* XP2 assembly
    0x2722ea0: push   rbx
    0x2722ea1: mov    ebx,edi
    0x2722ea3: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x2722ea8: mov    rdi,rax
    0x2722eab: call   1f7bfd0 <GameCore::Cache::Player::Manager::GetLocalPlayer() const@plt>
    0x2722eb0: mov    esi,0x1baabc8b
    0x2722eb5: xor    ecx,ecx
    0x2722eb7: mov    edi,ebx
    0x2722eb9: mov    edx,eax
    0x2722ebb: pop    rbx
    0x2722ebc: jmp    1ef0d00 <GameCore::Diplomacy::Manager::AddCommand(unsigned int, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, Data::TypedVariantVectorMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2722ea0";
}
// XP2 pending 0x2722ed0
bool GameCore::Cache::Diplomacy::Manager::SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues) {
    /* XP2 assembly
    0x2722ed0: jmp    1e05f10 <GameCore::Diplomacy::Manager::SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, Data::TypedVariantMap const*)@plt>
    */
    throw "TODO: reconstruct 0x2722ed0";
}
// XP2 pending 0x2722ee0
bool GameCore::Cache::Diplomacy::Manager::TestAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues, Data::TypedVariantMap * pkResults) {
    /* XP2 assembly
    0x2722ee0: jmp    1f97160 <GameCore::Diplomacy::Manager::TestAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, Data::TypedVariantMap const*, Data::TypedVariantMap*)@plt>
    */
    throw "TODO: reconstruct 0x2722ee0";
}
// XP2 pending 0x2722ef0
bool GameCore::Cache::Diplomacy::Manager::FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    /* XP2 assembly
    0x2722ef0: jmp    1ee8e60 <GameCore::Diplomacy::Manager::FindTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2722ef0";
}
// XP2 pending 0x2722f00
bool GameCore::Cache::Diplomacy::Manager::FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2722f00: jmp    1f06970 <GameCore::Diplomacy::Manager::FindReasonTextKey(char*, unsigned int, char const*, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2722f00";
}
// XP2 pending 0x2722f10
Localization::String GameCore::Cache::Diplomacy::Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2722f10: push   rbx
    0x2722f11: mov    rbx,rdi
    0x2722f14: call   1e0c880 <GameCore::Diplomacy::Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)@plt>
    0x2722f19: mov    rax,rbx
    0x2722f1c: pop    rbx
    0x2722f1d: ret
    */
    throw "TODO: reconstruct 0x2722f10";
}
// XP2 pending 0x2722f60
bool GameCore::Cache::Diplomacy::Manager::HasQueuedSession(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722f60: jmp    1ed6ce0 <GameCore::Diplomacy::Manager::HasQueuedSession(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2722f60";
}
#endif // XP2 scaffold
