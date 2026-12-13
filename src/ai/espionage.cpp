
#if 0 // XP2 scaffold
// GameCore::AI::Espionage
// XP2 pending 0x20b1410
GameCore::AI::Espionage::Espionage() {
    throw "TODO: reconstruct 0x20b1410";
}
// XP2 pending 0x20b1b30
GameCore::AI::Espionage::~Espionage() {
    throw "TODO: reconstruct 0x20b1b30";
}
// XP2 pending 0x20b1c40
bool GameCore::AI::Espionage::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20b1c40";
}
// XP2 pending 0x20b1d00
void GameCore::AI::Espionage::Uninitialize() {
    throw "TODO: reconstruct 0x20b1d00";
}
// XP2 pending 0x20b1dc0
GameCore::PlayerTypes GameCore::AI::Espionage::GetOwner() const {
    throw "TODO: reconstruct 0x20b1dc0";
}
// XP2 pending 0x20b1dd0
GameCore::AI::EspionageAct GameCore::AI::Espionage::GetBestOpFor(GameCore::Player::CityID city, const GameCore::Unit::Instance * spy) const {
    throw "TODO: reconstruct 0x20b1dd0";
}
// XP2 pending 0x20b2040
void GameCore::AI::Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x20b2040";
}
// XP2 pending 0x20b2a90
void GameCore::AI::Espionage::NoteCapturedSpy(const GameCore::Player::CityID & cityId, GameCore::PlayerTypes player) {
    throw "TODO: reconstruct 0x20b2a90";
}
// XP2 pending 0x20b2bd0
GameCore::UnitOperationTypes GameCore::AI::Espionage::GetMostUsedSpyMission() const {
    throw "TODO: reconstruct 0x20b2bd0";
}
// XP2 pending 0x20b1ad0
GameCore::UnitOperationTypes GameCore::AI::Espionage::GetUnitOperationType(GameCore::AI::EspionageAct act) {
    throw "TODO: reconstruct 0x20b1ad0";
}
// XP2 pending 0x20b13b0
GameCore::UnitOperationTypes GameCore::AI::Espionage::GetUnitOperationOperationType(GameCore::AI::EspionageAct act) {
    throw "TODO: reconstruct 0x20b13b0";
}
// XP2 pending 0x20b9ef0
FAutoArchive & GameCore::AI::Espionage::GetAutoArchive() {
    throw "TODO: reconstruct 0x20b9ef0";
}
// XP2 pending 0x20aff30
void GameCore::AI::Espionage::InitArchive() {
    throw "TODO: reconstruct 0x20aff30";
}
// XP2 pending 0x20af990
void GameCore::AI::Espionage::InitializeSignals() {
    throw "TODO: reconstruct 0x20af990";
}
// XP2 pending 0x20b2c70
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Espionage::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x20b2c70";
}
// XP2 pending 0x20b2ef0
void GameCore::AI::Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    throw "TODO: reconstruct 0x20b2ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EspionageAnalyzer
// XP2 pending 0x20b4700
GameCore::AI::EspionageAnalyzer::~EspionageAnalyzer() {
    throw "TODO: reconstruct 0x20b4700";
}
// XP2 pending 0x20b0140
GameCore::AI::EspionageAnalyzer::EspionageAnalyzer() {
    throw "TODO: reconstruct 0x20b0140";
}
// XP2 pending 0x20b0170
void GameCore::AI::EspionageAnalyzer::Initialize(Types::Vector<GameCore::AI::EspionageCityAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes playerId) {
    throw "TODO: reconstruct 0x20b0170";
}
// XP2 pending 0x20b0180
void GameCore::AI::EspionageAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x20b0180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EspionageCityAnalysis
// XP2 pending 0x20b6680
GameCore::AI::EspionageCityAnalysis::EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&) {
    throw "TODO: reconstruct 0x20b6680";
}
// XP2 pending 0x20b00a0
GameCore::AI::EspionageCityAnalysis::EspionageCityAnalysis() {
    throw "TODO: reconstruct 0x20b00a0";
}
// XP2 pending 0x20b00e0
void GameCore::AI::EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    throw "TODO: reconstruct 0x20b00e0";
}
// XP2 pending 0x20b3da0
const GameCore::Player::CityID & GameCore::AI::EspionageCityAnalysis::GetCity() const {
    throw "TODO: reconstruct 0x20b3da0";
}
// XP2 pending 0x20b42a0
GameCore::FixedPoint GameCore::AI::EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    throw "TODO: reconstruct 0x20b42a0";
}
// XP2 pending 0x20afff0
AutoVariableString GameCore::AI::EspionageCityAnalysis::toString() const {
    throw "TODO: reconstruct 0x20afff0";
}
// XP2 pending 0x20b42d0
GameCore::AI::EspionageCityAnalysis::const_iterator GameCore::AI::EspionageCityAnalysis::begin() const {
    throw "TODO: reconstruct 0x20b42d0";
}
// XP2 pending 0x20b42e0
GameCore::AI::EspionageCityAnalysis::const_iterator GameCore::AI::EspionageCityAnalysis::end() const {
    throw "TODO: reconstruct 0x20b42e0";
}
#endif // XP2 scaffold
