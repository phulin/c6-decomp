
#if 0 // XP2 scaffold
// GameCore::AI::Research
// XP2 pending 0x2184a60
GameCore::AI::Research::Research() {
    throw "TODO: reconstruct 0x2184a60";
}
// XP2 pending 0x2184fa0
GameCore::AI::Research::~Research() {
    throw "TODO: reconstruct 0x2184fa0";
}
// XP2 pending 0x2185090
bool GameCore::AI::Research::Initialize(GameCore::Player::Instance * pPlayer) {
    throw "TODO: reconstruct 0x2185090";
}
// XP2 pending 0x21871b0
void GameCore::AI::Research::InitializePostLoad() {
    throw "TODO: reconstruct 0x21871b0";
}
// XP2 pending 0x2187200
void GameCore::AI::Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x2187200";
}
// XP2 pending 0x2185920
bool GameCore::AI::Research::IsInitialized() const {
    throw "TODO: reconstruct 0x2185920";
}
// XP2 pending 0x2185930
void GameCore::AI::Research::Uninitialize() {
    throw "TODO: reconstruct 0x2185930";
}
// XP2 pending 0x2186b40
GameCore::PlayerTypes GameCore::AI::Research::GetOwner() const {
    throw "TODO: reconstruct 0x2186b40";
}
// XP2 pending 0x2186b50
void GameCore::AI::Research::OnResearchCompleted(GameCore::TechTypes completedTech) {
    throw "TODO: reconstruct 0x2186b50";
}
// XP2 pending 0x2186d70
GameCore::TechTypes GameCore::AI::Research::GetCurrentResearch() const {
    throw "TODO: reconstruct 0x2186d70";
}
// XP2 pending 0x2186d90
void GameCore::AI::Research::SetResearchTarget(GameCore::TechTypes tech) {
    throw "TODO: reconstruct 0x2186d90";
}
// XP2 pending 0x2186db0
bool GameCore::AI::Research::HasTech(GameCore::TechTypes tech) const {
    throw "TODO: reconstruct 0x2186db0";
}
// XP2 pending 0x2186dd0
GameCore::TechTypes GameCore::AI::Research::GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const {
    throw "TODO: reconstruct 0x2186dd0";
}
// XP2 pending 0x2186f60
int GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes tech) const {
    throw "TODO: reconstruct 0x2186f60";
}
// XP2 pending 0x2187000
GameCore::FixedPoint GameCore::AI::Research::TechValue(GameCore::TechTypes tech) const {
    throw "TODO: reconstruct 0x2187000";
}
// XP2 pending 0x2187060
void GameCore::AI::Research::IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount) {
    throw "TODO: reconstruct 0x2187060";
}
// XP2 pending 0x1fe50b0
bool GameCore::AI::Research::HasAnalyzedTechTree() const {
    throw "TODO: reconstruct 0x1fe50b0";
}
// XP2 pending 0x2187040
bool GameCore::AI::Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    throw "TODO: reconstruct 0x2187040";
}
// XP2 pending 0x210ce40
Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Research::EditFavoredTechs() {
    throw "TODO: reconstruct 0x210ce40";
}
// XP2 pending 0x2187100
void GameCore::AI::Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    throw "TODO: reconstruct 0x2187100";
}
// XP2 pending 0x21d6250
bool GameCore::AI::Research::IsFavoredTech(GameCore::TechTypes tech) const {
    throw "TODO: reconstruct 0x21d6250";
}
// XP2 pending 0x2185a70
void GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x2185a70";
}
// XP2 pending 0x2186670
void GameCore::AI::Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x2186670";
}
// XP2 pending 0x2189660
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Research::GetTechModifierAnalyzers() const {
    throw "TODO: reconstruct 0x2189660";
}
// XP2 pending 0x21867e0
void GameCore::AI::Research::GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & techs, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const {
    throw "TODO: reconstruct 0x21867e0";
}
// XP2 pending 0x21851b0
void GameCore::AI::Research::InitializeLists(const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x21851b0";
}
// XP2 pending 0x2186110
void GameCore::AI::Research::QueueNextTech(GameCore::TechTypes completedTech) {
    throw "TODO: reconstruct 0x2186110";
}
// XP2 pending 0x2186aa0
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Research::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x2186aa0";
}
// XP2 pending 0x2186f00
bool GameCore::AI::Research::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x2186f00";
}
// XP2 pending 0x2186af0
void GameCore::AI::Research::AnalyzeMilitaryTech() {
    throw "TODO: reconstruct 0x2186af0";
}
// XP2 pending 0x21866c0
void GameCore::AI::Research::UpdateTreeSearchInfo() {
    throw "TODO: reconstruct 0x21866c0";
}
// XP2 pending 0x2186410
void GameCore::AI::Research::LogTechScores() {
    throw "TODO: reconstruct 0x2186410";
}
// XP2 pending 0x2185100
void GameCore::AI::Research::InitArchive() {
    throw "TODO: reconstruct 0x2185100";
}
// XP2 pending 0x2183e40
void GameCore::AI::Research::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2183e40";
}
// XP2 pending 0x2183d20
void GameCore::AI::Research::Write(Serialization::OStream & stream) const {
    throw "TODO: reconstruct 0x2183d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TechAnalyzer
// XP2 pending 0x218a5d0
GameCore::AI::TechAnalyzer::~TechAnalyzer() {
    throw "TODO: reconstruct 0x218a5d0";
}
// XP2 pending 0x21849d0
GameCore::AI::TechAnalyzer::TechAnalyzer() {
    throw "TODO: reconstruct 0x21849d0";
}
// XP2 pending 0x2184a00
void GameCore::AI::TechAnalyzer::Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    throw "TODO: reconstruct 0x2184a00";
}
// XP2 pending 0x2184a10
void GameCore::AI::TechAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x2184a10";
}
// XP2 pending 0x2191740
void GameCore::AI::TechAnalyzer::ResetTurn() {
    throw "TODO: reconstruct 0x2191740";
}
// XP2 pending 0x218a3f0
void GameCore::AI::TechAnalyzer::SetUpdated() {
    throw "TODO: reconstruct 0x218a3f0";
}
// XP2 pending 0x1fe7210
bool GameCore::AI::TechAnalyzer::IsUpdated() const {
    throw "TODO: reconstruct 0x1fe7210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TechTreeAnalysis
// XP2 pending 0x218d860
GameCore::AI::TechTreeAnalysis::TechTreeAnalysis(const GameCore::AI::TechTreeAnalysis &) {
    throw "TODO: reconstruct 0x218d860";
}
// XP2 pending 0x2190b20
GameCore::AI::TechTreeAnalysis & GameCore::AI::TechTreeAnalysis::operator=(const GameCore::AI::TechTreeAnalysis &) {
    throw "TODO: reconstruct 0x2190b20";
}
// XP2 pending 0x2184100
GameCore::AI::TechTreeAnalysis::TechTreeAnalysis() {
    throw "TODO: reconstruct 0x2184100";
}
// XP2 pending 0x2184170
GameCore::AI::TechTreeAnalysis::~TechTreeAnalysis() {
    throw "TODO: reconstruct 0x2184170";
}
// XP2 pending 0x2184190
void GameCore::AI::TechTreeAnalysis::Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x2184190";
}
// XP2 pending 0x21843a0
void GameCore::AI::TechTreeAnalysis::Reset() {
    throw "TODO: reconstruct 0x21843a0";
}
// XP2 pending 0x21843d0
void GameCore::AI::TechTreeAnalysis::Evaluate() {
    throw "TODO: reconstruct 0x21843d0";
}
// XP2 pending 0x218a000
void GameCore::AI::TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    throw "TODO: reconstruct 0x218a000";
}
// XP2 pending 0x2184770
void GameCore::AI::TechTreeAnalysis::CalculateFullValue(const Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & techAnalysis, bool isFavored) {
    throw "TODO: reconstruct 0x2184770";
}
// XP2 pending 0x2189f60
bool GameCore::AI::TechTreeAnalysis::HasTech() const {
    throw "TODO: reconstruct 0x2189f60";
}
// XP2 pending 0x2189dc0
bool GameCore::AI::TechTreeAnalysis::HasBoost() const {
    throw "TODO: reconstruct 0x2189dc0";
}
// XP2 pending 0x218a5f0
bool GameCore::AI::TechTreeAnalysis::IsLeaf() const {
    throw "TODO: reconstruct 0x218a5f0";
}
// XP2 pending 0x2189d00
GameCore::TechTypes GameCore::AI::TechTreeAnalysis::GoalTech() const {
    throw "TODO: reconstruct 0x2189d00";
}
// XP2 pending 0x2189d70
GameCore::TechTypes GameCore::AI::TechTreeAnalysis::NextTech() const {
    throw "TODO: reconstruct 0x2189d70";
}
// XP2 pending 0x2189db0
int GameCore::AI::TechTreeAnalysis::GetNumTurns() const {
    throw "TODO: reconstruct 0x2189db0";
}
// XP2 pending 0x2189fb0
int GameCore::AI::TechTreeAnalysis::GetNumUnits() const {
    throw "TODO: reconstruct 0x2189fb0";
}
// XP2 pending 0x2189fc0
GameCore::UnitTypes GameCore::AI::TechTreeAnalysis::GetUnit(int i) const {
    throw "TODO: reconstruct 0x2189fc0";
}
// XP2 pending 0x2190b00
GameCore::FixedPoint GameCore::AI::TechTreeAnalysis::SoloValue() const {
    throw "TODO: reconstruct 0x2190b00";
}
// XP2 pending 0x2189d20
GameCore::FixedPoint GameCore::AI::TechTreeAnalysis::Value() const {
    throw "TODO: reconstruct 0x2189d20";
}
// XP2 pending 0x2184070
AutoVariableString GameCore::AI::TechTreeAnalysis::toString() const {
    throw "TODO: reconstruct 0x2184070";
}
#endif // XP2 scaffold
