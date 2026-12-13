
#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticState
// XP2 pending 0x2095c90
GameCore::AI::DiplomaticState::DiplomaticState() {
    throw "TODO: reconstruct 0x2095c90";
}
// XP2 pending 0x2095d70
GameCore::AI::DiplomaticState::~DiplomaticState() {
    throw "TODO: reconstruct 0x2095d70";
}
// XP2 pending 0x2095de0
GameCore::AI::DiplomaticState::DiplomaticState(GameCore::AI::DiplomaticState && rhs) {
    throw "TODO: reconstruct 0x2095de0";
}
// XP2 pending 0x2095ef0
GameCore::AI::DiplomaticState & GameCore::AI::DiplomaticState::operator=(GameCore::AI::DiplomaticState && rhs) {
    throw "TODO: reconstruct 0x2095ef0";
}
// XP2 pending 0x2096040
void GameCore::AI::DiplomaticState::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, bool allowSecondStateChange) {
    throw "TODO: reconstruct 0x2096040";
}
// XP2 pending 0x2096140
void GameCore::AI::DiplomaticState::Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy) {
    throw "TODO: reconstruct 0x2096140";
}
// XP2 pending 0x206d8f0
void GameCore::AI::DiplomaticState::Activate(bool active) {
    throw "TODO: reconstruct 0x206d8f0";
}
// XP2 pending 0x206d8d0
bool GameCore::AI::DiplomaticState::IsValid() const {
    throw "TODO: reconstruct 0x206d8d0";
}
// XP2 pending 0x206d8e0
GameCore::PlayerTypes GameCore::AI::DiplomaticState::GetOpponent() const {
    throw "TODO: reconstruct 0x206d8e0";
}
// XP2 pending 0x206df60
const char * GameCore::AI::DiplomaticState::GetStateName() const {
    throw "TODO: reconstruct 0x206df60";
}
// XP2 pending 0x206df70
int GameCore::AI::DiplomaticState::GetStateIndex() const {
    throw "TODO: reconstruct 0x206df70";
}
// XP2 pending 0x206e000
GameCore::FixedPoint GameCore::AI::DiplomaticState::GetDiplomaticBonus() const {
    throw "TODO: reconstruct 0x206e000";
}
// XP2 pending 0x206d940
bool GameCore::AI::DiplomaticState::HasChangedState() const {
    throw "TODO: reconstruct 0x206d940";
}
// XP2 pending 0x20961c0
void GameCore::AI::DiplomaticState::InitializeSignals(GameCore::AI::Diplomatic * ownerDiplomacy) {
    throw "TODO: reconstruct 0x20961c0";
}
// XP2 pending 0x206d950
const GameCore::AI::ActionList & GameCore::AI::DiplomaticState::GetAllowedActions() const {
    throw "TODO: reconstruct 0x206d950";
}
// XP2 pending 0x206f940
const GameCore::AI::ActionList & GameCore::AI::DiplomaticState::GetResponseActions() const {
    throw "TODO: reconstruct 0x206f940";
}
// XP2 pending 0x2095280
AutoVariableString GameCore::AI::DiplomaticState::toString() const {
    throw "TODO: reconstruct 0x2095280";
}
// XP2 pending 0x20964f0
void GameCore::AI::DiplomaticState::UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy) {
    throw "TODO: reconstruct 0x20964f0";
}
// XP2 pending 0x20961d0
void GameCore::AI::DiplomaticState::UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy) {
    throw "TODO: reconstruct 0x20961d0";
}
// XP2 pending 0x2096590
void GameCore::AI::DiplomaticState::ImmediateUpdate(GameCore::PlayerTypes opponent) {
    throw "TODO: reconstruct 0x2096590";
}
// XP2 pending 0x20965d0
void GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers trigger) {
    throw "TODO: reconstruct 0x20965d0";
}
// XP2 pending 0x2094e90
void GameCore::AI::DiplomaticState::ChangeState(int stateIndex, bool fromLoad) {
    throw "TODO: reconstruct 0x2094e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticTransition
// XP2 pending 0x20985c0
GameCore::AI::DiplomaticTransition & GameCore::AI::DiplomaticTransition::operator=(const GameCore::AI::DiplomaticTransition &) {
    throw "TODO: reconstruct 0x20985c0";
}
// XP2 pending 0x2098770
GameCore::AI::DiplomaticTransition::DiplomaticTransition(const GameCore::AI::DiplomaticTransition &) {
    throw "TODO: reconstruct 0x2098770";
}
// XP2 pending 0x2095400
GameCore::AI::DiplomaticTransition::DiplomaticTransition() {
    throw "TODO: reconstruct 0x2095400";
}
// XP2 pending 0x20954f0
GameCore::AI::DiplomaticTransition::~DiplomaticTransition() {
    throw "TODO: reconstruct 0x20954f0";
}
// XP2 pending 0x2095530
void GameCore::AI::DiplomaticTransition::Initialize(int transitionIndex, const GameCore::AI::ActionList & actions) {
    throw "TODO: reconstruct 0x2095530";
}
// XP2 pending 0x2095910
void GameCore::AI::DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    throw "TODO: reconstruct 0x2095910";
}
// XP2 pending 0x2095930
void GameCore::AI::DiplomaticTransition::EvaluateTransition() {
    throw "TODO: reconstruct 0x2095930";
}
// XP2 pending 0x2096ee0
bool GameCore::AI::DiplomaticTransition::MustTransition() const {
    throw "TODO: reconstruct 0x2096ee0";
}
// XP2 pending 0x2096f00
bool GameCore::AI::DiplomaticTransition::WantsTransition() const {
    throw "TODO: reconstruct 0x2096f00";
}
// XP2 pending 0x2096f70
GameCore::FixedPoint GameCore::AI::DiplomaticTransition::TransitionScore() const {
    throw "TODO: reconstruct 0x2096f70";
}
// XP2 pending 0x2096f60
int GameCore::AI::DiplomaticTransition::GetTransitionIndex() const {
    throw "TODO: reconstruct 0x2096f60";
}
// XP2 pending 0x2096ef0
int GameCore::AI::DiplomaticTransition::GetStateIndex() const {
    throw "TODO: reconstruct 0x2096ef0";
}
// XP2 pending 0x2095bc0
bool GameCore::AI::DiplomaticTransition::RunTransitionScript() {
    throw "TODO: reconstruct 0x2095bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::StateVector
// XP2 pending 0x2076640
GameCore::AI::StateVector::~StateVector() {
    throw "TODO: reconstruct 0x2076640";
}
// XP2 pending 0x20974c0
GameCore::AI::StateVector::~StateVector() {
    throw "TODO: reconstruct 0x20974c0";
}
// XP2 pending 0x2076720
GameCore::AI::StateVector & GameCore::AI::StateVector::operator=(GameCore::AI::StateVector &&) {
    throw "TODO: reconstruct 0x2076720";
}
// XP2 pending 0x2096650
GameCore::AI::StateVector::StateVector() {
    throw "TODO: reconstruct 0x2096650";
}
// XP2 pending 0x20966a0
void GameCore::AI::StateVector::Initialize(int numPlayers) {
    throw "TODO: reconstruct 0x20966a0";
}
// XP2 pending 0x206d4b0
void GameCore::AI::StateVector::Uninitialize() {
    throw "TODO: reconstruct 0x206d4b0";
}
// XP2 pending 0x20966b0
void GameCore::AI::StateVector::Execute(const uint32 nThreadID) {
    throw "TODO: reconstruct 0x20966b0";
}
// XP2 pending 0x2082590
void GameCore::AI::StateVector::ResetTurn() {
    throw "TODO: reconstruct 0x2082590";
}
// XP2 pending 0x20953b0
AutoVariableString GameCore::AI::StateVector::toString() const {
    throw "TODO: reconstruct 0x20953b0";
}
// XP2 pending 0x206c510
GameCore::AI::StateVector::iterator GameCore::AI::StateVector::begin() {
    throw "TODO: reconstruct 0x206c510";
}
// XP2 pending 0x206c520
GameCore::AI::StateVector::iterator GameCore::AI::StateVector::end() {
    throw "TODO: reconstruct 0x206c520";
}
// XP2 pending 0x206d450
GameCore::AI::DiplomaticState & GameCore::AI::StateVector::operator[](int i) {
    throw "TODO: reconstruct 0x206d450";
}
// XP2 pending 0x206d930
const GameCore::AI::DiplomaticState & GameCore::AI::StateVector::operator[](int i) const {
    throw "TODO: reconstruct 0x206d930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TriggeredTransition
// XP2 pending 0x2098be0
GameCore::AI::TriggeredTransition::~TriggeredTransition() {
    throw "TODO: reconstruct 0x2098be0";
}
// XP2 pending 0x2098c60
GameCore::AI::TriggeredTransition & GameCore::AI::TriggeredTransition::operator=(const GameCore::AI::TriggeredTransition &) {
    throw "TODO: reconstruct 0x2098c60";
}
// XP2 pending 0x2098d80
GameCore::AI::TriggeredTransition::TriggeredTransition(const GameCore::AI::TriggeredTransition &) {
    throw "TODO: reconstruct 0x2098d80";
}
// XP2 pending 0x209a3a0
GameCore::AI::TriggeredTransition & GameCore::AI::TriggeredTransition::operator=(GameCore::AI::TriggeredTransition &&) {
    throw "TODO: reconstruct 0x209a3a0";
}
// XP2 pending 0x209a470
GameCore::AI::TriggeredTransition::TriggeredTransition(GameCore::AI::TriggeredTransition &&) {
    throw "TODO: reconstruct 0x209a470";
}
// XP2 pending 0x2095c20
GameCore::AI::TriggeredTransition::TriggeredTransition() {
    throw "TODO: reconstruct 0x2095c20";
}
// XP2 pending 0x2095c40
void GameCore::AI::TriggeredTransition::Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger) {
    throw "TODO: reconstruct 0x2095c40";
}
// XP2 pending 0x2096fc0
int GameCore::AI::TriggeredTransition::Next() const {
    throw "TODO: reconstruct 0x2096fc0";
}
// XP2 pending 0x2096fb0
GameCore::AI::DiplomaticTriggers GameCore::AI::TriggeredTransition::Trigger() const {
    throw "TODO: reconstruct 0x2096fb0";
}
#endif // XP2 scaffold
