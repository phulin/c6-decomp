
#if 0 // XP2 scaffold
// GameCore::AI::ActionEvalVector
// XP2 pending 0x20756c0
GameCore::AI::ActionEvalVector::~ActionEvalVector() {
    throw "TODO: reconstruct 0x20756c0";
}
// XP2 pending 0x208ec90
GameCore::AI::ActionEvalVector::~ActionEvalVector() {
    throw "TODO: reconstruct 0x208ec90";
}
// XP2 pending 0x20757a0
GameCore::AI::ActionEvalVector & GameCore::AI::ActionEvalVector::operator=(GameCore::AI::ActionEvalVector &&) {
    throw "TODO: reconstruct 0x20757a0";
}
// XP2 pending 0x2086380
GameCore::AI::ActionEvalVector::ActionEvalVector() {
    throw "TODO: reconstruct 0x2086380";
}
// XP2 pending 0x20863d0
void GameCore::AI::ActionEvalVector::Initialize(int numPlayers) {
    throw "TODO: reconstruct 0x20863d0";
}
// XP2 pending 0x206d4d0
void GameCore::AI::ActionEvalVector::Uninitialize() {
    throw "TODO: reconstruct 0x206d4d0";
}
// XP2 pending 0x20863e0
void GameCore::AI::ActionEvalVector::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x20863e0";
}
// XP2 pending 0x206da20
bool GameCore::AI::ActionEvalVector::IsReady() const {
    throw "TODO: reconstruct 0x206da20";
}
// XP2 pending 0x20825a0
void GameCore::AI::ActionEvalVector::ResetTurn() {
    throw "TODO: reconstruct 0x20825a0";
}
// XP2 pending 0x2084460
AutoVariableString GameCore::AI::ActionEvalVector::toString() const {
    throw "TODO: reconstruct 0x2084460";
}
// XP2 pending 0x206d490
GameCore::AI::ActionEvalVector::iterator GameCore::AI::ActionEvalVector::begin() {
    throw "TODO: reconstruct 0x206d490";
}
// XP2 pending 0x206d4a0
GameCore::AI::ActionEvalVector::iterator GameCore::AI::ActionEvalVector::end() {
    throw "TODO: reconstruct 0x206d4a0";
}
// XP2 pending 0x206da00
GameCore::AI::DiplomaticActionHandler & GameCore::AI::ActionEvalVector::operator[](int i) {
    throw "TODO: reconstruct 0x206da00";
}
// XP2 pending 0x206d980
const GameCore::AI::DiplomaticActionHandler & GameCore::AI::ActionEvalVector::operator[](int i) const {
    throw "TODO: reconstruct 0x206d980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclareFriendEvaluator
// XP2 pending 0x2086450
GameCore::FixedPoint GameCore::AI::DeclareFriendEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2086450";
}
// XP2 pending 0x2086640
GameCore::FixedPoint GameCore::AI::DeclareFriendEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2086640";
}
// XP2 pending 0x20867d0
bool GameCore::AI::DeclareFriendEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped) {
    throw "TODO: reconstruct 0x20867d0";
}
// XP2 pending 0x2092f30
void GameCore::AI::DeclareFriendEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092f30";
}
// XP2 pending 0x2086890
void GameCore::AI::DeclareFriendEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2086890";
}
// XP2 pending 0x2092f40
GameCore::FixedPoint GameCore::AI::DeclareFriendEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclareWarEvaluator
// XP2 pending 0x2092b70
GameCore::FixedPoint GameCore::AI::DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    throw "TODO: reconstruct 0x2092b70";
}
// XP2 pending 0x2086900
GameCore::FixedPoint GameCore::AI::DeclareWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x2086900";
}
// XP2 pending 0x2086ba0
bool GameCore::AI::DeclareWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x2086ba0";
}
// XP2 pending 0x2086c40
void GameCore::AI::DeclareWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2086c40";
}
// XP2 pending 0x2086d70
void GameCore::AI::DeclareWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x2086d70";
}
// XP2 pending 0x2092a30
GameCore::FixedPoint GameCore::AI::DeclareWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DefaultDiplomaticActionEvaluator
// XP2 pending 0x2092340
GameCore::FixedPoint GameCore::AI::DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2092340";
}
// XP2 pending 0x2092360
GameCore::FixedPoint GameCore::AI::DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2092360";
}
// XP2 pending 0x2092370
bool GameCore::AI::DefaultDiplomaticActionEvaluator::IsReady(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool) {
    throw "TODO: reconstruct 0x2092370";
}
// XP2 pending 0x2092380
void GameCore::AI::DefaultDiplomaticActionEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092380";
}
// XP2 pending 0x2092390
void GameCore::AI::DefaultDiplomaticActionEvaluator::TakeAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092390";
}
// XP2 pending 0x20923a0
GameCore::FixedPoint GameCore::AI::DefaultDiplomaticActionEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20923a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DefensivePactEvaluator
// XP2 pending 0x2087d30
GameCore::FixedPoint GameCore::AI::DefensivePactEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2087d30";
}
// XP2 pending 0x2087dd0
GameCore::FixedPoint GameCore::AI::DefensivePactEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2087dd0";
}
// XP2 pending 0x2087e70
bool GameCore::AI::DefensivePactEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x2087e70";
}
// XP2 pending 0x20922d0
void GameCore::AI::DefensivePactEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x20922d0";
}
// XP2 pending 0x2087ec0
void GameCore::AI::DefensivePactEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2087ec0";
}
// XP2 pending 0x20922e0
GameCore::FixedPoint GameCore::AI::DefensivePactEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20922e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DemandTributeEvaluator
// XP2 pending 0x2087ed0
GameCore::FixedPoint GameCore::AI::DemandTributeEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2087ed0";
}
// XP2 pending 0x2087f40
GameCore::FixedPoint GameCore::AI::DemandTributeEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2087f40";
}
// XP2 pending 0x20880b0
bool GameCore::AI::DemandTributeEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x20880b0";
}
// XP2 pending 0x2092290
void GameCore::AI::DemandTributeEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092290";
}
// XP2 pending 0x2088100
void GameCore::AI::DemandTributeEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2088100";
}
// XP2 pending 0x20922a0
GameCore::FixedPoint GameCore::AI::DemandTributeEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20922a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DenouncementEvaluator
// XP2 pending 0x2088110
GameCore::FixedPoint GameCore::AI::DenouncementEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2088110";
}
// XP2 pending 0x2088120
bool GameCore::AI::DenouncementEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x2088120";
}
// XP2 pending 0x2088170
void GameCore::AI::DenouncementEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2088170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionEvaluators
// XP2 pending 0x2084d70
GameCore::AI::DiplomaticActionEvaluators::DiplomaticActionEvaluators() {
    throw "TODO: reconstruct 0x2084d70";
}
// XP2 pending 0x2084e50
GameCore::AI::DiplomaticActionEvaluators::~DiplomaticActionEvaluators() {
    throw "TODO: reconstruct 0x2084e50";
}
// XP2 pending 0x2084ea0
void GameCore::AI::DiplomaticActionEvaluators::Initialize() {
    throw "TODO: reconstruct 0x2084ea0";
}
// XP2 pending 0x20853e0
void GameCore::AI::DiplomaticActionEvaluators::Uninitialize() {
    throw "TODO: reconstruct 0x20853e0";
}
// XP2 pending 0x2085430
GameCore::FixedPoint GameCore::AI::DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    throw "TODO: reconstruct 0x2085430";
}
// XP2 pending 0x20855c0
GameCore::FixedPoint GameCore::AI::DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    throw "TODO: reconstruct 0x20855c0";
}
// XP2 pending 0x208e670
bool GameCore::AI::DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    throw "TODO: reconstruct 0x208e670";
}
// XP2 pending 0x208e6f0
void GameCore::AI::DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    throw "TODO: reconstruct 0x208e6f0";
}
// XP2 pending 0x208e750
void GameCore::AI::DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    throw "TODO: reconstruct 0x208e750";
}
// XP2 pending 0x208e620
bool GameCore::AI::DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    throw "TODO: reconstruct 0x208e620";
}
// XP2 pending 0x2085750
GameCore::FixedPoint GameCore::AI::DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, uint & secondExtra, GameCore::AI::DealDirection direction) const {
    throw "TODO: reconstruct 0x2085750";
}
// XP2 pending 0x208c880
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208c880";
}
// XP2 pending 0x208c9a0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208c9a0";
}
// XP2 pending 0x208cac0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208cac0";
}
// XP2 pending 0x208cbe0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208cbe0";
}
// XP2 pending 0x208cd00
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208cd00";
}
// XP2 pending 0x208ce20
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208ce20";
}
// XP2 pending 0x208cf40
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208cf40";
}
// XP2 pending 0x208d060
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d060";
}
// XP2 pending 0x208d180
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d180";
}
// XP2 pending 0x208d4e0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d4e0";
}
// XP2 pending 0x208d600
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d600";
}
// XP2 pending 0x208d720
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d720";
}
// XP2 pending 0x208d840
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d840";
}
// XP2 pending 0x208d960
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d960";
}
// XP2 pending 0x208dbb0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208dbb0";
}
// XP2 pending 0x208dcd0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208dcd0";
}
// XP2 pending 0x208ddf0
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208ddf0";
}
// XP2 pending 0x208df10
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208df10";
}
// XP2 pending 0x208e030
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208e030";
}
// XP2 pending 0x208e150
void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208e150";
}
// XP2 pending 0x208d2a0
void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d2a0";
}
// XP2 pending 0x208d3c0
void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208d3c0";
}
// XP2 pending 0x208da80
void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals) {
    throw "TODO: reconstruct 0x208da80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionHandler
// XP2 pending 0x2085820
GameCore::AI::DiplomaticActionHandler::DiplomaticActionHandler() {
    throw "TODO: reconstruct 0x2085820";
}
// XP2 pending 0x20858b0
GameCore::AI::DiplomaticActionHandler::~DiplomaticActionHandler() {
    throw "TODO: reconstruct 0x20858b0";
}
// XP2 pending 0x20858e0
GameCore::AI::DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs) {
    throw "TODO: reconstruct 0x20858e0";
}
// XP2 pending 0x2085990
GameCore::AI::DiplomaticActionHandler & GameCore::AI::DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    throw "TODO: reconstruct 0x2085990";
}
// XP2 pending 0x20840e0
void GameCore::AI::DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x20840e0";
}
// XP2 pending 0x206d990
bool GameCore::AI::DiplomaticActionHandler::IsInitialized() const {
    throw "TODO: reconstruct 0x206d990";
}
// XP2 pending 0x206de30
GameCore::PlayerTypes GameCore::AI::DiplomaticActionHandler::GetOpponent() const {
    throw "TODO: reconstruct 0x206de30";
}
// XP2 pending 0x2085ab0
void GameCore::AI::DiplomaticActionHandler::Uninitialize() {
    throw "TODO: reconstruct 0x2085ab0";
}
// XP2 pending 0x2085ad0
void GameCore::AI::DiplomaticActionHandler::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x2085ad0";
}
// XP2 pending 0x2085cc0
void GameCore::AI::DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x2085cc0";
}
// XP2 pending 0x2085ec0
void GameCore::AI::DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    throw "TODO: reconstruct 0x2085ec0";
}
// XP2 pending 0x20860c0
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const {
    throw "TODO: reconstruct 0x20860c0";
}
// XP2 pending 0x20861a0
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam, GameCore::AI::DealDirection direction) const {
    throw "TODO: reconstruct 0x20861a0";
}
// XP2 pending 0x206f960
void GameCore::AI::DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions action) {
    throw "TODO: reconstruct 0x206f960";
}
// XP2 pending 0x2086280
bool GameCore::AI::DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    throw "TODO: reconstruct 0x2086280";
}
// XP2 pending 0x20862f0
void GameCore::AI::DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    throw "TODO: reconstruct 0x20862f0";
}
// XP2 pending 0x2086330
void GameCore::AI::DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    throw "TODO: reconstruct 0x2086330";
}
// XP2 pending 0x208eb90
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::GetAllianceValue() const {
    throw "TODO: reconstruct 0x208eb90";
}
// XP2 pending 0x208e8f0
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::GetWarValue() const {
    throw "TODO: reconstruct 0x208e8f0";
}
// XP2 pending 0x208e910
GameCore::FixedPoint GameCore::AI::DiplomaticActionHandler::GetWarCost() const {
    throw "TODO: reconstruct 0x208e910";
}
// XP2 pending 0x2084330
AutoVariableString GameCore::AI::DiplomaticActionHandler::toString() const {
    throw "TODO: reconstruct 0x2084330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator
// XP2 pending 0x2086370
GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    throw "TODO: reconstruct 0x2086370";
}
// XP2 pending 0x2085aa0
void GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    throw "TODO: reconstruct 0x2085aa0";
}
// XP2 pending 0x2085c00
void GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    throw "TODO: reconstruct 0x2085c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticDelegationEvaluator
// XP2 pending 0x20881d0
GameCore::FixedPoint GameCore::AI::DiplomaticDelegationEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x20881d0";
}
// XP2 pending 0x2088230
GameCore::FixedPoint GameCore::AI::DiplomaticDelegationEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2088230";
}
// XP2 pending 0x2088390
bool GameCore::AI::DiplomaticDelegationEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x2088390";
}
// XP2 pending 0x2092ef0
void GameCore::AI::DiplomaticDelegationEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092ef0";
}
// XP2 pending 0x20884e0
void GameCore::AI::DiplomaticDelegationEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x20884e0";
}
// XP2 pending 0x2092f00
GameCore::FixedPoint GameCore::AI::DiplomaticDelegationEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticEmbassyEvaluator
// XP2 pending 0x20885b0
GameCore::FixedPoint GameCore::AI::DiplomaticEmbassyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x20885b0";
}
// XP2 pending 0x2088610
GameCore::FixedPoint GameCore::AI::DiplomaticEmbassyEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2088610";
}
// XP2 pending 0x2088770
bool GameCore::AI::DiplomaticEmbassyEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x2088770";
}
// XP2 pending 0x2091d30
void GameCore::AI::DiplomaticEmbassyEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2091d30";
}
// XP2 pending 0x20888c0
void GameCore::AI::DiplomaticEmbassyEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x20888c0";
}
// XP2 pending 0x2091d80
GameCore::FixedPoint GameCore::AI::DiplomaticEmbassyEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2091d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceEvaluator
// XP2 pending 0x20935c0
GameCore::FixedPoint GameCore::AI::GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x20935c0";
}
// XP2 pending 0x208bbc0
GameCore::FixedPoint GameCore::AI::GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208bbc0";
}
// XP2 pending 0x208be20
bool GameCore::AI::GrantInfluenceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208be20";
}
// XP2 pending 0x208be70
void GameCore::AI::GrantInfluenceEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208be70";
}
// XP2 pending 0x208be80
void GameCore::AI::GrantInfluenceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208be80";
}
// XP2 pending 0x20935d0
GameCore::FixedPoint GameCore::AI::GrantInfluenceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20935d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::JointWarEvaluator
// XP2 pending 0x2088990
GameCore::FixedPoint GameCore::AI::JointWarEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2088990";
}
// XP2 pending 0x20889a0
GameCore::FixedPoint GameCore::AI::JointWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x20889a0";
}
// XP2 pending 0x2088bb0
bool GameCore::AI::JointWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x2088bb0";
}
// XP2 pending 0x20922f0
void GameCore::AI::JointWarEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x20922f0";
}
// XP2 pending 0x2088bc0
void GameCore::AI::JointWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2088bc0";
}
// XP2 pending 0x2088bd0
GameCore::FixedPoint GameCore::AI::JointWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2088bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontConvertEvaluator
// XP2 pending 0x208bff0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontConvertEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208bff0";
}
// XP2 pending 0x2093530
GameCore::FixedPoint GameCore::AI::KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2093530";
}
// XP2 pending 0x208c090
bool GameCore::AI::KeepPromiseDontConvertEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208c090";
}
// XP2 pending 0x2093540
void GameCore::AI::KeepPromiseDontConvertEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2093540";
}
// XP2 pending 0x208c0e0
void GameCore::AI::KeepPromiseDontConvertEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208c0e0";
}
// XP2 pending 0x2093550
GameCore::FixedPoint GameCore::AI::KeepPromiseDontConvertEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2093550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontDigArtifactsEvaluator
// XP2 pending 0x208c0f0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208c0f0";
}
// XP2 pending 0x2093560
GameCore::FixedPoint GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2093560";
}
// XP2 pending 0x208c190
bool GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208c190";
}
// XP2 pending 0x2093570
void GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2093570";
}
// XP2 pending 0x208c1e0
void GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208c1e0";
}
// XP2 pending 0x2093580
GameCore::FixedPoint GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2093580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontSettleTooNearEvaluator
// XP2 pending 0x208c1f0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208c1f0";
}
// XP2 pending 0x2093590
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2093590";
}
// XP2 pending 0x208c290
bool GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208c290";
}
// XP2 pending 0x20935a0
void GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x20935a0";
}
// XP2 pending 0x208c2e0
void GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208c2e0";
}
// XP2 pending 0x20935b0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20935b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::KeepPromiseDontSpyEvaluator
// XP2 pending 0x208bef0
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSpyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208bef0";
}
// XP2 pending 0x2093500
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2093500";
}
// XP2 pending 0x208bf90
bool GameCore::AI::KeepPromiseDontSpyEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208bf90";
}
// XP2 pending 0x2093510
void GameCore::AI::KeepPromiseDontSpyEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2093510";
}
// XP2 pending 0x208bfe0
void GameCore::AI::KeepPromiseDontSpyEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208bfe0";
}
// XP2 pending 0x2093520
GameCore::FixedPoint GameCore::AI::KeepPromiseDontSpyEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2093520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MakeAllianceEvaluator
// XP2 pending 0x2089720
GameCore::FixedPoint GameCore::AI::MakeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2089720";
}
// XP2 pending 0x2089830
GameCore::FixedPoint GameCore::AI::MakeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2089830";
}
// XP2 pending 0x2089940
bool GameCore::AI::MakeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool) {
    throw "TODO: reconstruct 0x2089940";
}
// XP2 pending 0x2092f10
void GameCore::AI::MakeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092f10";
}
// XP2 pending 0x2089950
void GameCore::AI::MakeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x2089950";
}
// XP2 pending 0x2092f20
GameCore::FixedPoint GameCore::AI::MakeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MinorCivWarEvaluator
// XP2 pending 0x20935e0
GameCore::FixedPoint GameCore::AI::MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x20935e0";
}
// XP2 pending 0x208b430
GameCore::FixedPoint GameCore::AI::MinorCivWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208b430";
}
// XP2 pending 0x208b740
bool GameCore::AI::MinorCivWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208b740";
}
// XP2 pending 0x208b7d0
void GameCore::AI::MinorCivWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208b7d0";
}
// XP2 pending 0x208b800
void GameCore::AI::MinorCivWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208b800";
}
// XP2 pending 0x20935f0
GameCore::FixedPoint GameCore::AI::MinorCivWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20935f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpenBordersEvaluator
// XP2 pending 0x208a200
GameCore::FixedPoint GameCore::AI::OpenBordersEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208a200";
}
// XP2 pending 0x208a2a0
GameCore::FixedPoint GameCore::AI::OpenBordersEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208a2a0";
}
// XP2 pending 0x208a570
bool GameCore::AI::OpenBordersEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208a570";
}
// XP2 pending 0x20922b0
void GameCore::AI::OpenBordersEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x20922b0";
}
// XP2 pending 0x208a580
void GameCore::AI::OpenBordersEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208a580";
}
// XP2 pending 0x20922c0
GameCore::FixedPoint GameCore::AI::OpenBordersEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20922c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposeAllianceEvaluator
// XP2 pending 0x2089960
GameCore::FixedPoint GameCore::AI::ProposeAllianceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    throw "TODO: reconstruct 0x2089960";
}
// XP2 pending 0x2089ba0
GameCore::FixedPoint GameCore::AI::ProposeAllianceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType) {
    throw "TODO: reconstruct 0x2089ba0";
}
// XP2 pending 0x2089de0
bool GameCore::AI::ProposeAllianceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType) {
    throw "TODO: reconstruct 0x2089de0";
}
// XP2 pending 0x2093040
void GameCore::AI::ProposeAllianceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2093040";
}
// XP2 pending 0x2089df0
void GameCore::AI::ProposeAllianceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType) {
    throw "TODO: reconstruct 0x2089df0";
}
// XP2 pending 0x2093090
GameCore::FixedPoint GameCore::AI::ProposeAllianceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2093090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposeDealEvaluator
// XP2 pending 0x2092f50
GameCore::FixedPoint GameCore::AI::ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x2092f50";
}
// XP2 pending 0x208a8b0
GameCore::FixedPoint GameCore::AI::ProposeDealEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208a8b0";
}
// XP2 pending 0x208ab70
bool GameCore::AI::ProposeDealEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208ab70";
}
// XP2 pending 0x2092f60
void GameCore::AI::ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092f60";
}
// XP2 pending 0x208ad70
void GameCore::AI::ProposeDealEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208ad70";
}
// XP2 pending 0x2092f70
GameCore::FixedPoint GameCore::AI::ProposeDealEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ProposePeaceEvaluator
// XP2 pending 0x20877b0
GameCore::FixedPoint GameCore::AI::ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x20877b0";
}
// XP2 pending 0x2087800
GameCore::FixedPoint GameCore::AI::ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x2087800";
}
// XP2 pending 0x2087810
bool GameCore::AI::ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x2087810";
}
// XP2 pending 0x2092ed0
void GameCore::AI::ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092ed0";
}
// XP2 pending 0x20879d0
void GameCore::AI::ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x20879d0";
}
// XP2 pending 0x2092ee0
GameCore::FixedPoint GameCore::AI::ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RequestAssistanceEvaluator
// XP2 pending 0x208b1d0
GameCore::FixedPoint GameCore::AI::RequestAssistanceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208b1d0";
}
// XP2 pending 0x208b2e0
GameCore::FixedPoint GameCore::AI::RequestAssistanceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208b2e0";
}
// XP2 pending 0x208b3d0
bool GameCore::AI::RequestAssistanceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208b3d0";
}
// XP2 pending 0x2092320
void GameCore::AI::RequestAssistanceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092320";
}
// XP2 pending 0x208b420
void GameCore::AI::RequestAssistanceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208b420";
}
// XP2 pending 0x2092330
GameCore::FixedPoint GameCore::AI::RequestAssistanceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2092330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResearchAgreementEvaluator
// XP2 pending 0x208a590
GameCore::FixedPoint GameCore::AI::ResearchAgreementEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208a590";
}
// XP2 pending 0x208a630
GameCore::FixedPoint GameCore::AI::ResearchAgreementEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x208a630";
}
// XP2 pending 0x208a6d0
bool GameCore::AI::ResearchAgreementEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x208a6d0";
}
// XP2 pending 0x2092310
void GameCore::AI::ResearchAgreementEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092310";
}
// XP2 pending 0x208a6e0
void GameCore::AI::ResearchAgreementEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208a6e0";
}
// XP2 pending 0x208a6f0
GameCore::FixedPoint GameCore::AI::ResearchAgreementEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x208a6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SurpriseWarEvaluator
// XP2 pending 0x20925f0
GameCore::FixedPoint GameCore::AI::SurpriseWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x20925f0";
}
// XP2 pending 0x208b840
GameCore::FixedPoint GameCore::AI::SurpriseWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x208b840";
}
// XP2 pending 0x208b9c0
bool GameCore::AI::SurpriseWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x208b9c0";
}
// XP2 pending 0x208ba50
void GameCore::AI::SurpriseWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x208ba50";
}
// XP2 pending 0x208bb80
void GameCore::AI::SurpriseWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType) {
    throw "TODO: reconstruct 0x208bb80";
}
// XP2 pending 0x20924b0
GameCore::FixedPoint GameCore::AI::SurpriseWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x20924b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ThirdPartyWarEvaluator
// XP2 pending 0x20892a0
GameCore::FixedPoint GameCore::AI::ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    throw "TODO: reconstruct 0x20892a0";
}
// XP2 pending 0x20892b0
GameCore::FixedPoint GameCore::AI::ThirdPartyWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    throw "TODO: reconstruct 0x20892b0";
}
// XP2 pending 0x20893e0
bool GameCore::AI::ThirdPartyWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    throw "TODO: reconstruct 0x20893e0";
}
// XP2 pending 0x2092300
void GameCore::AI::ThirdPartyWarEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    throw "TODO: reconstruct 0x2092300";
}
// XP2 pending 0x20893f0
void GameCore::AI::ThirdPartyWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    throw "TODO: reconstruct 0x20893f0";
}
// XP2 pending 0x2089400
GameCore::FixedPoint GameCore::AI::ThirdPartyWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    throw "TODO: reconstruct 0x2089400";
}
#endif // XP2 scaffold
