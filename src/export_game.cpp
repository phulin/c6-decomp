
#if 0 // XP2 scaffold
// GameCore::Exports::Game
// XP2 pending 0x2c85ce0
GameCore::Exports::Game::Game(GameCore::Game::Instance * pkGame) {
    throw "TODO: reconstruct 0x2c85ce0";
}
// XP2 pending 0x2c85d40
GameCore::Exports::Game::Game(const GameCore::Cache::Game::Instance * pkGame) {
    throw "TODO: reconstruct 0x2c85d40";
}
// XP2 pending 0x2c85d80
GameCore::Exports::Game::~Game() {
    throw "TODO: reconstruct 0x2c85d80";
}
// XP2 pending 0x2c85dc0
void * GameCore::Exports::Game::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c85dc0";
}
// XP2 pending 0x2c85fe0
void GameCore::Exports::Game::Initialize() {
    throw "TODO: reconstruct 0x2c85fe0";
}
// XP2 pending 0x2c85ff0
void GameCore::Exports::Game::Uninitialize() {
    throw "TODO: reconstruct 0x2c85ff0";
}
// XP2 pending 0x2c86000
GameCore::Interfaces::ICvUnknown * GameCore::Exports::Game::EditComponent(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c86000";
}
// XP2 pending 0x2c86010
const GameCore::Interfaces::ICvUnknown * GameCore::Exports::Game::GetComponent(Types::GUID guidInterface) const {
    throw "TODO: reconstruct 0x2c86010";
}
// XP2 pending 0x2c862e0
void GameCore::Exports::Game::Update() {
    throw "TODO: reconstruct 0x2c862e0";
}
// XP2 pending 0x2c862f0
void GameCore::Exports::Game::InitializeCache(bool bInitailizeChildObjects) {
    throw "TODO: reconstruct 0x2c862f0";
}
// XP2 pending 0x2c86320
void GameCore::Exports::Game::UninitializeCache() {
    throw "TODO: reconstruct 0x2c86320";
}
// XP2 pending 0x2c86330
void GameCore::Exports::Game::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    throw "TODO: reconstruct 0x2c86330";
}
// XP2 pending 0x2c86a60
bool GameCore::Exports::Game::NeedsUpdate() const {
    throw "TODO: reconstruct 0x2c86a60";
}
// XP2 pending 0x2c863c0
const GameCore::Interfaces::ITradeManager1 * GameCore::Exports::Game::GetTradeManager() const {
    throw "TODO: reconstruct 0x2c863c0";
}
// XP2 pending 0x2c86410
const GameCore::Interfaces::IGameGreatPeople1 * GameCore::Exports::Game::GetGreatPeople() const {
    throw "TODO: reconstruct 0x2c86410";
}
// XP2 pending 0x2c86460
const GameCore::Interfaces::IGameNationalParks1 * GameCore::Exports::Game::GetNationalParks() const {
    throw "TODO: reconstruct 0x2c86460";
}
// XP2 pending 0x2c864b0
const GameCore::Interfaces::IQuestsManager1 * GameCore::Exports::Game::GetQuestsManager() const {
    throw "TODO: reconstruct 0x2c864b0";
}
// XP2 pending 0x2c86500
const GameCore::Interfaces::IGameReligion1 * GameCore::Exports::Game::GetReligion() const {
    throw "TODO: reconstruct 0x2c86500";
}
// XP2 pending 0x2c86550
GameCore::Interfaces::IMap1 * GameCore::Exports::Game::GetMap() {
    throw "TODO: reconstruct 0x2c86550";
}
// XP2 pending 0x2c865a0
const GameCore::Interfaces::IMap1 * GameCore::Exports::Game::GetMap() const {
    throw "TODO: reconstruct 0x2c865a0";
}
// XP2 pending 0x2c86620
GameCore::Interfaces::IPlayer1 * GameCore::Exports::Game::GetPlayer(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2c86620";
}
// XP2 pending 0x2c86690
const GameCore::Interfaces::IPlayer1 * GameCore::Exports::Game::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c86690";
}
// XP2 pending 0x2c86740
GameCore::Interfaces::IGameSummary1 * GameCore::Exports::Game::GetGameSummary() {
    throw "TODO: reconstruct 0x2c86740";
}
// XP2 pending 0x2c86790
const GameCore::Interfaces::IGameSummary1 * GameCore::Exports::Game::GetGameSummary() const {
    throw "TODO: reconstruct 0x2c86790";
}
// XP2 pending 0x2c867e0
bool GameCore::Exports::Game::IsAiProcessing() const {
    throw "TODO: reconstruct 0x2c867e0";
}
// XP2 pending 0x2c86800
bool GameCore::Exports::Game::IsTurnProcessing() const {
    throw "TODO: reconstruct 0x2c86800";
}
// XP2 pending 0x2c86820
bool GameCore::Exports::Game::IsHumanFirstActivated() const {
    throw "TODO: reconstruct 0x2c86820";
}
// XP2 pending 0x2c86840
GameCore::PlayerTypes GameCore::Exports::Game::GetPlayerProcessingAutomation() const {
    throw "TODO: reconstruct 0x2c86840";
}
// XP2 pending 0x2c86850
int GameCore::Exports::Game::GetCurrentPhase() const {
    throw "TODO: reconstruct 0x2c86850";
}
// XP2 pending 0x2c86870
bool GameCore::Exports::Game::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c86870";
}
// XP2 pending 0x2c86890
bool GameCore::Exports::Game::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c86890";
}
// XP2 pending 0x2c868b0
int GameCore::Exports::Game::GetCurrentTurn() const {
    throw "TODO: reconstruct 0x2c868b0";
}
// XP2 pending 0x2c869f0
bool GameCore::Exports::Game::NeedsTurnAdvance() const {
    throw "TODO: reconstruct 0x2c869f0";
}
// XP2 pending 0x2c868d0
int GameCore::Exports::Game::GetMaxTurns() const {
    throw "TODO: reconstruct 0x2c868d0";
}
// XP2 pending 0x2c868f0
void GameCore::Exports::Game::SetMaxTurns(int iMaxTurns) {
    throw "TODO: reconstruct 0x2c868f0";
}
// XP2 pending 0x2c86920
int GameCore::Exports::Game::GetEndTurn() const {
    throw "TODO: reconstruct 0x2c86920";
}
// XP2 pending 0x2c86940
const Data::TypedVariantMap & GameCore::Exports::Game::GetDynamicProperties() const {
    throw "TODO: reconstruct 0x2c86940";
}
// XP2 pending 0x2c86960
Data::TypedVariantMap & GameCore::Exports::Game::EditDynamicProperties() {
    throw "TODO: reconstruct 0x2c86960";
}
// XP2 pending 0x2c86a00
uint32 GameCore::Exports::Game::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    throw "TODO: reconstruct 0x2c86a00";
}
// XP2 pending 0x2c86380
GameCore::PlayerTypes GameCore::Exports::Game::GetLocalPlayer() const {
    throw "TODO: reconstruct 0x2c86380";
}
// XP2 pending 0x2c863a0
bool GameCore::Exports::Game::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c863a0";
}
// XP2 pending 0x2c86a20
void GameCore::Exports::Game::FillCache(GameCore::Game::Reflection::Constants1 * pkData) const {
    throw "TODO: reconstruct 0x2c86a20";
}
// XP2 pending 0x2c86a40
void GameCore::Exports::Game::FillCache(GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    throw "TODO: reconstruct 0x2c86a40";
}
// XP2 pending 0x2c86370
void GameCore::Exports::Game::Destroy() {
    throw "TODO: reconstruct 0x2c86370";
}
// XP2 pending 0x2c86ab0
unsigned int GameCore::Exports::Game::IncrementReference() {
    throw "TODO: reconstruct 0x2c86ab0";
}
// XP2 pending 0x2c86b80
unsigned int GameCore::Exports::Game::DecrementReference() {
    throw "TODO: reconstruct 0x2c86b80";
}
// XP2 pending 0x2c85cc0
void GameCore::Exports::Game::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c85cc0";
}
// XP2 pending 0x2c85cd0
void * GameCore::Exports::Game::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c85cd0";
}
#endif // XP2 scaffold
