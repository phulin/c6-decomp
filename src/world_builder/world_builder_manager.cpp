
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Manager
// XP2 pending 0x2d5dfc0
GameCore::WorldBuilder::Manager::Manager() {
    throw "TODO: reconstruct 0x2d5dfc0";
}
// XP2 pending 0x290d890
GameCore::WorldBuilder::Manager::~Manager() {
    throw "TODO: reconstruct 0x290d890";
}
// XP2 pending 0x2d5e0e0
void GameCore::WorldBuilder::Manager::Initialize() {
    throw "TODO: reconstruct 0x2d5e0e0";
}
// XP2 pending 0x2d5e170
void GameCore::WorldBuilder::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2d5e170";
}
// XP2 pending 0x2d5e1f0
void GameCore::WorldBuilder::Manager::StartupGame() {
    throw "TODO: reconstruct 0x2d5e1f0";
}
// XP2 pending 0x2d5e180
void GameCore::WorldBuilder::Manager::ShutdownGame() {
    throw "TODO: reconstruct 0x2d5e180";
}
// XP2 pending 0x2d5ea40
bool GameCore::WorldBuilder::Manager::IsUnserializing() const {
    throw "TODO: reconstruct 0x2d5ea40";
}
// XP2 pending 0x2d5ea50
bool GameCore::WorldBuilder::Manager::IsGenerating() const {
    throw "TODO: reconstruct 0x2d5ea50";
}
// XP2 pending 0x2d5e200
bool GameCore::WorldBuilder::Manager::IsMod() const {
    throw "TODO: reconstruct 0x2d5e200";
}
// XP2 pending 0x2d5e210
void GameCore::WorldBuilder::Manager::SetMod(bool bState) {
    throw "TODO: reconstruct 0x2d5e210";
}
// XP2 pending 0x2d5e220
bool GameCore::WorldBuilder::Manager::IsAdvancedMode() const {
    throw "TODO: reconstruct 0x2d5e220";
}
// XP2 pending 0x2d5e230
void GameCore::WorldBuilder::Manager::SetAdvancedMode(bool bNewValue) {
    throw "TODO: reconstruct 0x2d5e230";
}
// XP2 pending 0x2d5e240
const Types::GUID & GameCore::WorldBuilder::Manager::GetID() const {
    throw "TODO: reconstruct 0x2d5e240";
}
// XP2 pending 0x2d5e160
void GameCore::WorldBuilder::Manager::SetID(Types::GUID & kID) {
    throw "TODO: reconstruct 0x2d5e160";
}
// XP2 pending 0x2d414b0
GameCore::WorldBuilder::Player::Manager & GameCore::WorldBuilder::Manager::GetPlayerManager() {
    throw "TODO: reconstruct 0x2d414b0";
}
// XP2 pending 0x2d41710
GameCore::WorldBuilder::Unit::Manager & GameCore::WorldBuilder::Manager::GetUnitManager() {
    throw "TODO: reconstruct 0x2d41710";
}
// XP2 pending 0x2d41970
GameCore::WorldBuilder::City::Manager & GameCore::WorldBuilder::Manager::GetCityManager() {
    throw "TODO: reconstruct 0x2d41970";
}
// XP2 pending 0x2d41bd0
GameCore::WorldBuilder::Map::Manager & GameCore::WorldBuilder::Manager::GetMapManager() {
    throw "TODO: reconstruct 0x2d41bd0";
}
// XP2 pending 0x2d420a0
GameCore::WorldBuilder::Command::Manager & GameCore::WorldBuilder::Manager::GetCommandManager() {
    throw "TODO: reconstruct 0x2d420a0";
}
// XP2 pending 0x2d41e30
GameCore::WorldBuilder::Mod::Manager & GameCore::WorldBuilder::Manager::GetModManager() {
    throw "TODO: reconstruct 0x2d41e30";
}
// XP2 pending 0x2d42090
GameCore::WorldBuilder::Configuration::Manager & GameCore::WorldBuilder::Manager::GetConfigurationManager() {
    throw "TODO: reconstruct 0x2d42090";
}
// XP2 pending 0x2d5e270
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::CreateSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    throw "TODO: reconstruct 0x2d5e270";
}
// XP2 pending 0x2d5e2f0
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::OpenSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    throw "TODO: reconstruct 0x2d5e2f0";
}
// XP2 pending 0x2d5e9f0
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::GetSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e9f0";
}
// XP2 pending 0x2d5e350
bool GameCore::WorldBuilder::Manager::ReadFromSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e350";
}
// XP2 pending 0x2d5e4f0
bool GameCore::WorldBuilder::Manager::ReadGameStateFromSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e4f0";
}
// XP2 pending 0x2d5e5a0
bool GameCore::WorldBuilder::Manager::ReadConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig) {
    throw "TODO: reconstruct 0x2d5e5a0";
}
// XP2 pending 0x2d5e5e0
bool GameCore::WorldBuilder::Manager::ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig) {
    throw "TODO: reconstruct 0x2d5e5e0";
}
// XP2 pending 0x2d5e620
bool GameCore::WorldBuilder::Manager::ResolvePlayerRemapping(GameCore::Configuration::Game::Instance & kConfig) {
    throw "TODO: reconstruct 0x2d5e620";
}
// XP2 pending 0x2d5e960
bool GameCore::WorldBuilder::Manager::WriteToSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e960";
}
// XP2 pending 0x2d5e2d0
void GameCore::WorldBuilder::Manager::CloseSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e2d0";
}
// XP2 pending 0x2d5ea20
void GameCore::WorldBuilder::Manager::PreSave() {
    throw "TODO: reconstruct 0x2d5ea20";
}
// XP2 pending 0x2d5ea60
void GameCore::WorldBuilder::Manager::SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2d5ea60";
}
// XP2 pending 0x2d420b0
void GameCore::WorldBuilder::Manager::ClearVisibilityPreviewPlayer() {
    throw "TODO: reconstruct 0x2d420b0";
}
// XP2 pending 0x2d5ea90
void GameCore::WorldBuilder::Manager::OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed) {
    throw "TODO: reconstruct 0x2d5ea90";
}
// XP2 pending 0x2d5e6f0
bool GameCore::WorldBuilder::Manager::GetBoolean(const char * pszValue) {
    throw "TODO: reconstruct 0x2d5e6f0";
}
// XP2 pending 0x2d5e4e0
GameCore::WorldBuilder::Manager & GameCore::WorldBuilder::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2d5e4e0";
}
// XP2 pending 0x2d5e440
bool GameCore::WorldBuilder::Manager::ReadMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    throw "TODO: reconstruct 0x2d5e440";
}
// XP2 pending 0x2d5e730
bool GameCore::WorldBuilder::Manager::WriteMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    throw "TODO: reconstruct 0x2d5e730";
}
// XP2 pending 0x2d5e670
bool GameCore::WorldBuilder::Manager::ApplyMetaDataAttribute(const char * pszName, const char * pszValue) {
    throw "TODO: reconstruct 0x2d5e670";
}
#endif // XP2 scaffold
