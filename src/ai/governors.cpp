
#if 0 // XP2 scaffold
// GameCore::AI::GovernorAnalysis
// XP2 pending 0x211c280
GameCore::AI::GovernorAnalysis::~GovernorAnalysis() {
    throw "TODO: reconstruct 0x211c280";
}
// XP2 pending 0x211c6f0
GameCore::AI::GovernorAnalysis & GameCore::AI::GovernorAnalysis::operator=(GameCore::AI::GovernorAnalysis &&) {
    throw "TODO: reconstruct 0x211c6f0";
}
// XP2 pending 0x211c8e0
GameCore::AI::GovernorAnalysis::GovernorAnalysis(GameCore::AI::GovernorAnalysis &&) {
    throw "TODO: reconstruct 0x211c8e0";
}
// XP2 pending 0x211def0
GameCore::AI::GovernorAnalysis & GameCore::AI::GovernorAnalysis::operator=(const GameCore::AI::GovernorAnalysis &) {
    throw "TODO: reconstruct 0x211def0";
}
// XP2 pending 0x211df30
GameCore::AI::GovernorAnalysis::GovernorAnalysis(const GameCore::AI::GovernorAnalysis &) {
    throw "TODO: reconstruct 0x211df30";
}
// XP2 pending 0x2116270
GameCore::AI::GovernorAnalysis::GovernorAnalysis() {
    throw "TODO: reconstruct 0x2116270";
}
// XP2 pending 0x21162c0
void GameCore::AI::GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21162c0";
}
// XP2 pending 0x21162e0
void GameCore::AI::GovernorAnalysis::Evaluate() {
    throw "TODO: reconstruct 0x21162e0";
}
// XP2 pending 0x21167b0
GameCore::FixedPoint GameCore::AI::GovernorAnalysis::Value() const {
    throw "TODO: reconstruct 0x21167b0";
}
// XP2 pending 0x2116850
GameCore::FixedPoint GameCore::AI::GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    throw "TODO: reconstruct 0x2116850";
}
// XP2 pending 0x2116130
AutoVariableString GameCore::AI::GovernorAnalysis::toString() const {
    throw "TODO: reconstruct 0x2116130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorAnalyzer
// XP2 pending 0x2119530
GameCore::AI::GovernorAnalyzer::~GovernorAnalyzer() {
    throw "TODO: reconstruct 0x2119530";
}
// XP2 pending 0x2116ad0
GameCore::AI::GovernorAnalyzer::GovernorAnalyzer() {
    throw "TODO: reconstruct 0x2116ad0";
}
// XP2 pending 0x2116b00
void GameCore::AI::GovernorAnalyzer::Initialize(GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs) {
    throw "TODO: reconstruct 0x2116b00";
}
// XP2 pending 0x2116b10
void GameCore::AI::GovernorAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x2116b10";
}
// XP2 pending 0x211dd70
void GameCore::AI::GovernorAnalyzer::ResetTurn() {
    throw "TODO: reconstruct 0x211dd70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorPromotionAnalysis
// XP2 pending 0x211a090
GameCore::AI::GovernorPromotionAnalysis & GameCore::AI::GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis &&) {
    throw "TODO: reconstruct 0x211a090";
}
// XP2 pending 0x211a0d0
GameCore::AI::GovernorPromotionAnalysis::~GovernorPromotionAnalysis() {
    throw "TODO: reconstruct 0x211a0d0";
}
// XP2 pending 0x211a520
GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&) {
    throw "TODO: reconstruct 0x211a520";
}
// XP2 pending 0x211a690
GameCore::AI::GovernorPromotionAnalysis & GameCore::AI::GovernorPromotionAnalysis::operator=(const GameCore::AI::GovernorPromotionAnalysis &) {
    throw "TODO: reconstruct 0x211a690";
}
// XP2 pending 0x211a6d0
GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &) {
    throw "TODO: reconstruct 0x211a6d0";
}
// XP2 pending 0x21168f0
GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis() {
    throw "TODO: reconstruct 0x21168f0";
}
// XP2 pending 0x2116940
void GameCore::AI::GovernorPromotionAnalysis::Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x2116940";
}
// XP2 pending 0x21169f0
void GameCore::AI::GovernorPromotionAnalysis::Evaluate() {
    throw "TODO: reconstruct 0x21169f0";
}
// XP2 pending 0x2119370
GameCore::FixedPoint GameCore::AI::GovernorPromotionAnalysis::Value() const {
    throw "TODO: reconstruct 0x2119370";
}
// XP2 pending 0x2118030
bool GameCore::AI::GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    throw "TODO: reconstruct 0x2118030";
}
// XP2 pending 0x2116210
AutoVariableString GameCore::AI::GovernorPromotionAnalysis::toString() const {
    throw "TODO: reconstruct 0x2116210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Governors
// XP2 pending 0x2116bb0
const GameCore::AI::Governors & GameCore::AI::Governors::Get(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2116bb0";
}
// XP2 pending 0x2116be0
const GameCore::AI::Governors & GameCore::AI::Governors::Get(const GameCore::Player::IInstance * pkPlayer) {
    throw "TODO: reconstruct 0x2116be0";
}
// XP2 pending 0x2116c00
const GameCore::AI::Governors & GameCore::AI::Governors::Get(const GameCore::Player::IInstance & kPlayer) {
    throw "TODO: reconstruct 0x2116c00";
}
// XP2 pending 0x2116c20
GameCore::AI::Governors & GameCore::AI::Governors::Edit(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2116c20";
}
// XP2 pending 0x2116c50
GameCore::AI::Governors & GameCore::AI::Governors::Edit(GameCore::Player::IInstance * pkPlayer) {
    throw "TODO: reconstruct 0x2116c50";
}
// XP2 pending 0x2116c70
GameCore::AI::Governors & GameCore::AI::Governors::Edit(GameCore::Player::IInstance & kPlayer) {
    throw "TODO: reconstruct 0x2116c70";
}
// XP2 pending 0x2116c90
void GameCore::AI::Governors::Register(const char * pszComponentID, GameCore::Player::CreateAIComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2116c90";
}
// XP2 pending 0x2116d00
GameCore::AI::Governors * GameCore::AI::Governors::Create() {
    throw "TODO: reconstruct 0x2116d00";
}
// XP2 pending 0x2116d70
GameCore::AI::Governors::Governors() {
    throw "TODO: reconstruct 0x2116d70";
}
// XP2 pending 0x2116fb0
GameCore::AI::Governors::~Governors() {
    throw "TODO: reconstruct 0x2116fb0";
}
// XP2 pending 0x2117040
GameCore::AI::Governors::~Governors() {
    throw "TODO: reconstruct 0x2117040";
}
// XP2 pending 0x2117060
void GameCore::AI::Governors::Initialize(GameCore::Player::IInstance * player) {
    throw "TODO: reconstruct 0x2117060";
}
// XP2 pending 0x21170b0
void GameCore::AI::Governors::Uninitialize() {
    throw "TODO: reconstruct 0x21170b0";
}
// XP2 pending 0x2117120
void GameCore::AI::Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x2117120";
}
// XP2 pending 0x2117eb0
GameCore::FixedPoint GameCore::AI::Governors::BestGovernorValue() const {
    throw "TODO: reconstruct 0x2117eb0";
}
// XP2 pending 0x2115d40
void GameCore::AI::Governors::InitArchive() {
    throw "TODO: reconstruct 0x2115d40";
}
// XP2 pending 0x2115e10
void GameCore::AI::Governors::InitializeLists() {
    throw "TODO: reconstruct 0x2115e10";
}
// XP2 pending 0x2117660
void GameCore::AI::Governors::LogGovernorAnalysis() const {
    throw "TODO: reconstruct 0x2117660";
}
// XP2 pending 0x2118080
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Governors::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x2118080";
}
// XP2 pending 0x2118170
bool GameCore::AI::Governors::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x2118170";
}
// XP2 pending 0x21178e0
void GameCore::AI::Governors::DoKnapsackAssignments() {
    throw "TODO: reconstruct 0x21178e0";
}
#endif // XP2 scaffold
