
#if 0 // XP2 scaffold
// GameCore::AI::CivicAnalysis
// XP2 pending 0x203c850
GameCore::AI::CivicAnalysis & GameCore::AI::CivicAnalysis::operator=(const GameCore::AI::CivicAnalysis &) {
    throw "TODO: reconstruct 0x203c850";
}
// XP2 pending 0x2047c60
GameCore::AI::CivicAnalysis::CivicAnalysis(const GameCore::AI::CivicAnalysis &) {
    throw "TODO: reconstruct 0x2047c60";
}
// XP2 pending 0x202a7e0
GameCore::AI::CivicAnalysis::CivicAnalysis() {
    throw "TODO: reconstruct 0x202a7e0";
}
// XP2 pending 0x202a850
GameCore::AI::CivicAnalysis::~CivicAnalysis() {
    throw "TODO: reconstruct 0x202a850";
}
// XP2 pending 0x20282c0
void GameCore::AI::CivicAnalysis::Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x20282c0";
}
// XP2 pending 0x202a870
void GameCore::AI::CivicAnalysis::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x202a870";
}
// XP2 pending 0x202acd0
void GameCore::AI::CivicAnalysis::CalculateFullValue(const Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & civicAnalysis, bool isFavored) {
    throw "TODO: reconstruct 0x202acd0";
}
// XP2 pending 0x2037960
GameCore::CivicTypes GameCore::AI::CivicAnalysis::GoalCivic() const {
    throw "TODO: reconstruct 0x2037960";
}
// XP2 pending 0x2037920
bool GameCore::AI::CivicAnalysis::IsOwned() const {
    throw "TODO: reconstruct 0x2037920";
}
// XP2 pending 0x203b700
bool GameCore::AI::CivicAnalysis::HasBoost() const {
    throw "TODO: reconstruct 0x203b700";
}
// XP2 pending 0x2037950
GameCore::CivicTypes GameCore::AI::CivicAnalysis::NextCivicNeeded() const {
    throw "TODO: reconstruct 0x2037950";
}
// XP2 pending 0x2037930
int GameCore::AI::CivicAnalysis::TurnsNeeded() const {
    throw "TODO: reconstruct 0x2037930";
}
// XP2 pending 0x2053150
GameCore::FixedPoint GameCore::AI::CivicAnalysis::SoloValue() const {
    throw "TODO: reconstruct 0x2053150";
}
// XP2 pending 0x2037970
GameCore::FixedPoint GameCore::AI::CivicAnalysis::Value() const {
    throw "TODO: reconstruct 0x2037970";
}
// XP2 pending 0x20379b0
void GameCore::AI::CivicAnalysis::Increase(GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x20379b0";
}
// XP2 pending 0x202a400
AutoVariableString GameCore::AI::CivicAnalysis::toString() const {
    throw "TODO: reconstruct 0x202a400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivicAnalyzer
// XP2 pending 0x203bc20
GameCore::AI::CivicAnalyzer::~CivicAnalyzer() {
    throw "TODO: reconstruct 0x203bc20";
}
// XP2 pending 0x202b490
GameCore::AI::CivicAnalyzer::CivicAnalyzer() {
    throw "TODO: reconstruct 0x202b490";
}
// XP2 pending 0x202b4c0
void GameCore::AI::CivicAnalyzer::Initialize(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    throw "TODO: reconstruct 0x202b4c0";
}
// XP2 pending 0x202b4d0
void GameCore::AI::CivicAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x202b4d0";
}
// XP2 pending 0x2036270
void GameCore::AI::CivicAnalyzer::ResetTurn() {
    throw "TODO: reconstruct 0x2036270";
}
// XP2 pending 0x203bd60
bool GameCore::AI::CivicAnalyzer::IsUpdated() const {
    throw "TODO: reconstruct 0x203bd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CultureAi
// XP2 pending 0x202bd40
GameCore::AI::CultureAi::CultureAi() {
    throw "TODO: reconstruct 0x202bd40";
}
// XP2 pending 0x202c820
GameCore::AI::CultureAi::~CultureAi() {
    throw "TODO: reconstruct 0x202c820";
}
// XP2 pending 0x202ce70
void GameCore::AI::CultureAi::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x202ce70";
}
// XP2 pending 0x20310b0
void GameCore::AI::CultureAi::InitializePostLoad() {
    throw "TODO: reconstruct 0x20310b0";
}
// XP2 pending 0x2031100
void GameCore::AI::CultureAi::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x2031100";
}
// XP2 pending 0x202cc00
void GameCore::AI::CultureAi::Uninitialize() {
    throw "TODO: reconstruct 0x202cc00";
}
// XP2 pending 0x202cf40
GameCore::Player::Culture & GameCore::AI::CultureAi::GetCulture() {
    throw "TODO: reconstruct 0x202cf40";
}
// XP2 pending 0x202cf60
const GameCore::Player::Culture & GameCore::AI::CultureAi::GetCulture() const {
    throw "TODO: reconstruct 0x202cf60";
}
// XP2 pending 0x202cf80
int GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes civic) const {
    throw "TODO: reconstruct 0x202cf80";
}
// XP2 pending 0x202b230
GameCore::FixedPoint GameCore::AI::CultureAi::CivicValue(GameCore::CivicTypes civic) const {
    throw "TODO: reconstruct 0x202b230";
}
// XP2 pending 0x202d070
void GameCore::AI::CultureAi::IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount) {
    throw "TODO: reconstruct 0x202d070";
}
// XP2 pending 0x203b850
bool GameCore::AI::CultureAi::HasAnalyzedCivicTree() const {
    throw "TODO: reconstruct 0x203b850";
}
// XP2 pending 0x1fe50e0
bool GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const {
    throw "TODO: reconstruct 0x1fe50e0";
}
// XP2 pending 0x202d110
GameCore::FixedPoint GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes policy) const {
    throw "TODO: reconstruct 0x202d110";
}
// XP2 pending 0x21d5580
GameCore::FixedPoint GameCore::AI::CultureAi::GetValueOfGovt(GameCore::GovernmentTypes govt) const {
    throw "TODO: reconstruct 0x21d5580";
}
// XP2 pending 0x202d150
int GameCore::AI::CultureAi::GetBestParkSpot() const {
    throw "TODO: reconstruct 0x202d150";
}
// XP2 pending 0x202d180
int GameCore::AI::CultureAi::GetBestParkTourism() const {
    throw "TODO: reconstruct 0x202d180";
}
// XP2 pending 0x21d65a0
bool GameCore::AI::CultureAi::HasNaturalist() const {
    throw "TODO: reconstruct 0x21d65a0";
}
// XP2 pending 0x202ef80
void GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x202ef80";
}
// XP2 pending 0x202d1d0
GameCore::FixedPoint GameCore::AI::CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const {
    throw "TODO: reconstruct 0x202d1d0";
}
// XP2 pending 0x21d5bc0
GameCore::FixedPoint GameCore::AI::CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const {
    throw "TODO: reconstruct 0x21d5bc0";
}
// XP2 pending 0x2036770
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetCivicAnalyzers() const {
    throw "TODO: reconstruct 0x2036770";
}
// XP2 pending 0x2036760
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetGovernmentAnalyzers() const {
    throw "TODO: reconstruct 0x2036760";
}
// XP2 pending 0x2036750
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetPolicyAnalyzers() const {
    throw "TODO: reconstruct 0x2036750";
}
// XP2 pending 0x213d030
const Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetRockBandDestinations() const {
    throw "TODO: reconstruct 0x213d030";
}
// XP2 pending 0x202d250
void GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager & congress) {
    throw "TODO: reconstruct 0x202d250";
}
// XP2 pending 0x202de80
void GameCore::AI::CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager & congress) {
    throw "TODO: reconstruct 0x202de80";
}
// XP2 pending 0x202e530
void GameCore::AI::CultureAi::ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress) {
    throw "TODO: reconstruct 0x202e530";
}
// XP2 pending 0x210e430
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::EditFavoredResolutions() {
    throw "TODO: reconstruct 0x210e430";
}
// XP2 pending 0x2036970
bool GameCore::AI::CultureAi::IsResolutionFavored(GameCore::ResolutionTypes res) const {
    throw "TODO: reconstruct 0x2036970";
}
// XP2 pending 0x2036990
bool GameCore::AI::CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes res) const {
    throw "TODO: reconstruct 0x2036990";
}
// XP2 pending 0x210e4c0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::EditFavoredDiscussions() {
    throw "TODO: reconstruct 0x210e4c0";
}
// XP2 pending 0x2038e10
bool GameCore::AI::CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes res) const {
    throw "TODO: reconstruct 0x2038e10";
}
// XP2 pending 0x2038e30
bool GameCore::AI::CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes res) const {
    throw "TODO: reconstruct 0x2038e30";
}
// XP2 pending 0x202ecb0
void GameCore::AI::CultureAi::GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & civics, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const {
    throw "TODO: reconstruct 0x202ecb0";
}
// XP2 pending 0x20292f0
void GameCore::AI::CultureAi::InitArchive() {
    throw "TODO: reconstruct 0x20292f0";
}
// XP2 pending 0x20293b0
void GameCore::AI::CultureAi::InitializeLists() {
    throw "TODO: reconstruct 0x20293b0";
}
// XP2 pending 0x2030810
GameCore::AI::OffTurnProcessingStatus GameCore::AI::CultureAi::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x2030810";
}
// XP2 pending 0x20307c0
bool GameCore::AI::CultureAi::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x20307c0";
}
// XP2 pending 0x2031500
void GameCore::AI::CultureAi::QueueNextCivic(GameCore::CivicTypes completedCivic) {
    throw "TODO: reconstruct 0x2031500";
}
// XP2 pending 0x20300c0
void GameCore::AI::CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic) {
    throw "TODO: reconstruct 0x20300c0";
}
// XP2 pending 0x2030df0
void GameCore::AI::CultureAi::OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn) {
    throw "TODO: reconstruct 0x2030df0";
}
// XP2 pending 0x2030f50
void GameCore::AI::CultureAi::OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn) {
    throw "TODO: reconstruct 0x2030f50";
}
// XP2 pending 0x2031270
void GameCore::AI::CultureAi::LogPolicyScores() {
    throw "TODO: reconstruct 0x2031270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkAnalyzer
// XP2 pending 0x203bca0
GameCore::AI::GreatWorkAnalyzer::~GreatWorkAnalyzer() {
    throw "TODO: reconstruct 0x203bca0";
}
// XP2 pending 0x202b520
GameCore::AI::GreatWorkAnalyzer::GreatWorkAnalyzer() {
    throw "TODO: reconstruct 0x202b520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkCollectionAnalysis
// XP2 pending 0x203d0f0
GameCore::AI::GreatWorkCollectionAnalysis::~GreatWorkCollectionAnalysis() {
    throw "TODO: reconstruct 0x203d0f0";
}
// XP2 pending 0x203d2f0
GameCore::AI::GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &) {
    throw "TODO: reconstruct 0x203d2f0";
}
// XP2 pending 0x203d3f0
GameCore::AI::GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&) {
    throw "TODO: reconstruct 0x203d3f0";
}
// XP2 pending 0x202af40
GameCore::AI::GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis() {
    throw "TODO: reconstruct 0x202af40";
}
// XP2 pending 0x202a540
AutoVariableString GameCore::AI::GreatWorkCollectionAnalysis::toString() const {
    throw "TODO: reconstruct 0x202a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PolicyAnalysis
// XP2 pending 0x203bc00
GameCore::AI::PolicyAnalysis::~PolicyAnalysis() {
    throw "TODO: reconstruct 0x203bc00";
}
// XP2 pending 0x203cf00
GameCore::AI::PolicyAnalysis & GameCore::AI::PolicyAnalysis::operator=(const GameCore::AI::PolicyAnalysis &) {
    throw "TODO: reconstruct 0x203cf00";
}
// XP2 pending 0x2048f00
GameCore::AI::PolicyAnalysis::PolicyAnalysis(GameCore::AI::PolicyAnalysis &&) {
    throw "TODO: reconstruct 0x2048f00";
}
// XP2 pending 0x20525b0
GameCore::AI::PolicyAnalysis::PolicyAnalysis(const GameCore::AI::PolicyAnalysis &) {
    throw "TODO: reconstruct 0x20525b0";
}
// XP2 pending 0x202afb0
GameCore::AI::PolicyAnalysis::PolicyAnalysis() {
    throw "TODO: reconstruct 0x202afb0";
}
// XP2 pending 0x20379e0
GameCore::FixedPoint GameCore::AI::PolicyAnalysis::Value() const {
    throw "TODO: reconstruct 0x20379e0";
}
// XP2 pending 0x2028880
void GameCore::AI::PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x2028880";
}
// XP2 pending 0x202b010
void GameCore::AI::PolicyAnalysis::Execute(const uint32 threadId) {
    throw "TODO: reconstruct 0x202b010";
}
// XP2 pending 0x203bbf0
GameCore::PolicyTypes GameCore::AI::PolicyAnalysis::Policy() const {
    throw "TODO: reconstruct 0x203bbf0";
}
// XP2 pending 0x203bd40
GameCore::GovernmentSlotTypes GameCore::AI::PolicyAnalysis::SlotType() const {
    throw "TODO: reconstruct 0x203bd40";
}
// XP2 pending 0x202a5f0
AutoVariableString GameCore::AI::PolicyAnalysis::toString() const {
    throw "TODO: reconstruct 0x202a5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PolicyAnalyzer
// XP2 pending 0x203bc40
GameCore::AI::PolicyAnalyzer::~PolicyAnalyzer() {
    throw "TODO: reconstruct 0x203bc40";
}
// XP2 pending 0x202b550
GameCore::AI::PolicyAnalyzer::PolicyAnalyzer() {
    throw "TODO: reconstruct 0x202b550";
}
// XP2 pending 0x202b580
void GameCore::AI::PolicyAnalyzer::Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    throw "TODO: reconstruct 0x202b580";
}
// XP2 pending 0x202b590
void GameCore::AI::PolicyAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x202b590";
}
// XP2 pending 0x2036280
void GameCore::AI::PolicyAnalyzer::ResetTurn() {
    throw "TODO: reconstruct 0x2036280";
}
// XP2 pending 0x1fe7220
bool GameCore::AI::PolicyAnalyzer::IsUpdated() const {
    throw "TODO: reconstruct 0x1fe7220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResolutionAnalysis
// XP2 pending 0x203d650
GameCore::AI::ResolutionAnalysis & GameCore::AI::ResolutionAnalysis::operator=(const GameCore::AI::ResolutionAnalysis &) {
    throw "TODO: reconstruct 0x203d650";
}
// XP2 pending 0x204a100
GameCore::AI::ResolutionAnalysis::ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&) {
    throw "TODO: reconstruct 0x204a100";
}
// XP2 pending 0x20526b0
GameCore::AI::ResolutionAnalysis::ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &) {
    throw "TODO: reconstruct 0x20526b0";
}
// XP2 pending 0x202b270
GameCore::AI::ResolutionAnalysis::ResolutionAnalysis() {
    throw "TODO: reconstruct 0x202b270";
}
// XP2 pending 0x2037ab0
GameCore::FixedPoint GameCore::AI::ResolutionAnalysis::Value() const {
    throw "TODO: reconstruct 0x2037ab0";
}
// XP2 pending 0x2037ad0
int GameCore::AI::ResolutionAnalysis::BestOption() const {
    throw "TODO: reconstruct 0x2037ad0";
}
// XP2 pending 0x2028af0
void GameCore::AI::ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x2028af0";
}
// XP2 pending 0x202b2c0
void GameCore::AI::ResolutionAnalysis::Execute() {
    throw "TODO: reconstruct 0x202b2c0";
}
// XP2 pending 0x202a6a0
AutoVariableString GameCore::AI::ResolutionAnalysis::toString() const {
    throw "TODO: reconstruct 0x202a6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResolutionAnalyzer
// XP2 pending 0x203bc60
GameCore::AI::ResolutionAnalyzer::~ResolutionAnalyzer() {
    throw "TODO: reconstruct 0x203bc60";
}
// XP2 pending 0x202b600
GameCore::AI::ResolutionAnalyzer::ResolutionAnalyzer() {
    throw "TODO: reconstruct 0x202b600";
}
// XP2 pending 0x202b630
void GameCore::AI::ResolutionAnalyzer::Initialize(Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    throw "TODO: reconstruct 0x202b630";
}
// XP2 pending 0x202b640
void GameCore::AI::ResolutionAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x202b640";
}
// XP2 pending 0x2036290
void GameCore::AI::ResolutionAnalyzer::ResetTurn() {
    throw "TODO: reconstruct 0x2036290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RockBandAnalysis
// XP2 pending 0x203dc10
GameCore::AI::RockBandAnalysis::RockBandAnalysis(const GameCore::AI::RockBandAnalysis &) {
    throw "TODO: reconstruct 0x203dc10";
}
// XP2 pending 0x203dce0
GameCore::AI::RockBandAnalysis::RockBandAnalysis(GameCore::AI::RockBandAnalysis &&) {
    throw "TODO: reconstruct 0x203dce0";
}
// XP2 pending 0x202b410
GameCore::AI::RockBandAnalysis::RockBandAnalysis() {
    throw "TODO: reconstruct 0x202b410";
}
// XP2 pending 0x203f050
GameCore::PlayerTypes GameCore::AI::RockBandAnalysis::Opponent() const {
    throw "TODO: reconstruct 0x203f050";
}
// XP2 pending 0x203ef90
GameCore::FixedPoint GameCore::AI::RockBandAnalysis::BaseValue() const {
    throw "TODO: reconstruct 0x203ef90";
}
// XP2 pending 0x203efb0
GameCore::DistrictTypes GameCore::AI::RockBandAnalysis::District() const {
    throw "TODO: reconstruct 0x203efb0";
}
// XP2 pending 0x203eff0
GameCore::ImprovementTypes GameCore::AI::RockBandAnalysis::Improvement() const {
    throw "TODO: reconstruct 0x203eff0";
}
// XP2 pending 0x203f020
bool GameCore::AI::RockBandAnalysis::IsNationalPark() const {
    throw "TODO: reconstruct 0x203f020";
}
// XP2 pending 0x203ef70
GameCore::PlotCoord GameCore::AI::RockBandAnalysis::Location() const {
    throw "TODO: reconstruct 0x203ef70";
}
// XP2 pending 0x203f0a0
GameCore::IDType & GameCore::AI::RockBandAnalysis::BestUnit() {
    throw "TODO: reconstruct 0x203f0a0";
}
// XP2 pending 0x213d040
const GameCore::IDType & GameCore::AI::RockBandAnalysis::BestUnit() const {
    throw "TODO: reconstruct 0x213d040";
}
// XP2 pending 0x202b440
void GameCore::AI::RockBandAnalysis::Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark) {
    throw "TODO: reconstruct 0x202b440";
}
// XP2 pending 0x202a750
AutoVariableString GameCore::AI::RockBandAnalysis::toString() const {
    throw "TODO: reconstruct 0x202a750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RockBandAnalyzer
// XP2 pending 0x203bc80
GameCore::AI::RockBandAnalyzer::~RockBandAnalyzer() {
    throw "TODO: reconstruct 0x203bc80";
}
// XP2 pending 0x202b690
GameCore::AI::RockBandAnalyzer::RockBandAnalyzer() {
    throw "TODO: reconstruct 0x202b690";
}
// XP2 pending 0x202b6c0
void GameCore::AI::RockBandAnalyzer::Initialize(Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner) {
    throw "TODO: reconstruct 0x202b6c0";
}
// XP2 pending 0x202b6d0
void GameCore::AI::RockBandAnalyzer::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x202b6d0";
}
// XP2 pending 0x20362a0
void GameCore::AI::RockBandAnalyzer::ResetTurn() {
    throw "TODO: reconstruct 0x20362a0";
}
#endif // XP2 scaffold
