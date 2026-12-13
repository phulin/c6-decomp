
#if 0 // XP2 scaffold
// GameCore::AI::BoostManager
// XP2 pending 0x2043a50
GameCore::AI::BoostManager::~BoostManager() {
    throw "TODO: reconstruct 0x2043a50";
}
// XP2 pending 0x2043ab0
GameCore::AI::BoostManager & GameCore::AI::BoostManager::operator=(GameCore::AI::BoostManager &&) {
    throw "TODO: reconstruct 0x2043ab0";
}
// XP2 pending 0x1fc98a0
GameCore::AI::BoostManager::BoostManager() {
    throw "TODO: reconstruct 0x1fc98a0";
}
// XP2 pending 0x1fc9700
void GameCore::AI::BoostManager::Initialize(GameCore::Player::Instance * player, uint allowedActiveBoosts) {
    throw "TODO: reconstruct 0x1fc9700";
}
// XP2 pending 0x1fc9940
void GameCore::AI::BoostManager::Uninitialize() {
    throw "TODO: reconstruct 0x1fc9940";
}
// XP2 pending 0x1fc9970
void GameCore::AI::BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    throw "TODO: reconstruct 0x1fc9970";
}
// XP2 pending 0x1fca2b0
void GameCore::AI::BoostManager::ManageBoosts(const Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> > & desiredTechs, const char * systemName) {
    throw "TODO: reconstruct 0x1fca2b0";
}
// XP2 pending 0x1fc99c0
void GameCore::AI::BoostManager::ManageBoosts(const Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1, 0> > & desiredCivics, const char * systemName) {
    throw "TODO: reconstruct 0x1fc99c0";
}
// XP2 pending 0x1fc9820
AutoVariableString GameCore::AI::BoostManager::toString() const {
    throw "TODO: reconstruct 0x1fc9820";
}
// XP2 pending 0x1fca490
const GameCore::Definition::Boost * GameCore::AI::BoostManager::GetBoostPtr(GameCore::TechTypes tech) {
    throw "TODO: reconstruct 0x1fca490";
}
// XP2 pending 0x1fc9ba0
const GameCore::Definition::Boost * GameCore::AI::BoostManager::GetBoostPtr(GameCore::CivicTypes civic) {
    throw "TODO: reconstruct 0x1fc9ba0";
}
// XP2 pending 0x1fc9be0
void GameCore::AI::BoostManager::ManageBoosts(const Types::Vector<const GameCore::Definition::Boost *, Types::LinearAlloc::Default<1, 0> > & desiredBoosts, GameCore::AI::BoostManager::BoostPresentValue valueFcn, GameCore::AI::BoostManager::TreeSystemName nameFcn) {
    throw "TODO: reconstruct 0x1fc9be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostSupport
// XP2 pending 0x1fce3d0
GameCore::AI::BoostSupport::BoostSupport(const GameCore::AI::BoostSupport &) {
    throw "TODO: reconstruct 0x1fce3d0";
}
// XP2 pending 0x1fce4a0
GameCore::AI::BoostSupport::BoostSupport(GameCore::AI::BoostSupport &&) {
    throw "TODO: reconstruct 0x1fce4a0";
}
// XP2 pending 0x1fce580
GameCore::AI::BoostSupport::~BoostSupport() {
    throw "TODO: reconstruct 0x1fce580";
}
// XP2 pending 0x21135b0
GameCore::AI::BoostSupport & GameCore::AI::BoostSupport::operator=(const GameCore::AI::BoostSupport &) {
    throw "TODO: reconstruct 0x21135b0";
}
// XP2 pending 0x21037b0
GameCore::AI::BoostSupport::BoostSupport() {
    throw "TODO: reconstruct 0x21037b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostSupportFunctions
// XP2 pending 0x21018f0
GameCore::AI::BoostSupportFunctions::~BoostSupportFunctions() {
    throw "TODO: reconstruct 0x21018f0";
}
// XP2 pending 0x1fca5c0
GameCore::AI::BoostSupportFunctions::BoostSupportFunctions() {
    throw "TODO: reconstruct 0x1fca5c0";
}
// XP2 pending 0x1fca5f0
void GameCore::AI::BoostSupportFunctions::Initialize() {
    throw "TODO: reconstruct 0x1fca5f0";
}
// XP2 pending 0x1fca9f0
void GameCore::AI::BoostSupportFunctions::Uninitialize() {
    throw "TODO: reconstruct 0x1fca9f0";
}
// XP2 pending 0x1fc98e0
void GameCore::AI::BoostSupportFunctions::SetUpFunctions(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > & boosts) {
    throw "TODO: reconstruct 0x1fc98e0";
}
// XP2 pending 0x1fcaa00
bool GameCore::AI::BoostSupportFunctions::HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcaa00";
}
// XP2 pending 0x1fcab20
bool GameCore::AI::BoostSupportFunctions::HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcab20";
}
// XP2 pending 0x1fcab60
bool GameCore::AI::BoostSupportFunctions::HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcab60";
}
// XP2 pending 0x1fcace0
bool GameCore::AI::BoostSupportFunctions::HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcace0";
}
// XP2 pending 0x1fcae90
bool GameCore::AI::BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcae90";
}
// XP2 pending 0x1fcaee0
bool GameCore::AI::BoostSupportFunctions::CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcaee0";
}
// XP2 pending 0x1fcafe0
bool GameCore::AI::BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcafe0";
}
// XP2 pending 0x1fcb000
bool GameCore::AI::BoostSupportFunctions::NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcb000";
}
// XP2 pending 0x1fcb120
bool GameCore::AI::BoostSupportFunctions::NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    throw "TODO: reconstruct 0x1fcb120";
}
#endif // XP2 scaffold
