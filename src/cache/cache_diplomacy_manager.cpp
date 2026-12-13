
#if 0 // XP2 scaffold
// GameCore::Cache::Diplomacy::Manager
// XP2 pending 0x2722e50
const char * GameCore::Cache::Diplomacy::Manager::GetKeyName(uint uiKey) {
    throw "TODO: reconstruct 0x2722e50";
}
// XP2 pending 0x2722e60
bool GameCore::Cache::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    throw "TODO: reconstruct 0x2722e60";
}
// XP2 pending 0x2722f20
GameCore::Diplomacy::SessionID GameCore::Cache::Diplomacy::Manager::FindOpenSessionID(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer) {
    throw "TODO: reconstruct 0x2722f20";
}
// XP2 pending 0x2722f40
const GameCore::Diplomacy::Session::Instance * GameCore::Cache::Diplomacy::Manager::FindOpenSession(GameCore::Diplomacy::SessionID id) {
    throw "TODO: reconstruct 0x2722f40";
}
// XP2 pending 0x2722f50
const GameCore::Diplomacy::Session::Instance * GameCore::Cache::Diplomacy::Manager::FindClosedSession(GameCore::Diplomacy::SessionID id) {
    throw "TODO: reconstruct 0x2722f50";
}
// XP2 pending 0x2722e70
bool GameCore::Cache::Diplomacy::Manager::AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    throw "TODO: reconstruct 0x2722e70";
}
// XP2 pending 0x2722e80
bool GameCore::Cache::Diplomacy::Manager::AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    throw "TODO: reconstruct 0x2722e80";
}
// XP2 pending 0x2722e90
bool GameCore::Cache::Diplomacy::Manager::AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    throw "TODO: reconstruct 0x2722e90";
}
// XP2 pending 0x2722ea0
bool GameCore::Cache::Diplomacy::Manager::CloseSession(GameCore::Diplomacy::SessionID sessionID) {
    throw "TODO: reconstruct 0x2722ea0";
}
// XP2 pending 0x2722ed0
bool GameCore::Cache::Diplomacy::Manager::SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues) {
    throw "TODO: reconstruct 0x2722ed0";
}
// XP2 pending 0x2722ee0
bool GameCore::Cache::Diplomacy::Manager::TestAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues, Data::TypedVariantMap * pkResults) {
    throw "TODO: reconstruct 0x2722ee0";
}
// XP2 pending 0x2722ef0
bool GameCore::Cache::Diplomacy::Manager::FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    throw "TODO: reconstruct 0x2722ef0";
}
// XP2 pending 0x2722f00
bool GameCore::Cache::Diplomacy::Manager::FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    throw "TODO: reconstruct 0x2722f00";
}
// XP2 pending 0x2722f10
Localization::String GameCore::Cache::Diplomacy::Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    throw "TODO: reconstruct 0x2722f10";
}
// XP2 pending 0x2722f60
bool GameCore::Cache::Diplomacy::Manager::HasQueuedSession(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2722f60";
}
#endif // XP2 scaffold
