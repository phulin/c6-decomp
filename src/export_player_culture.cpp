
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCulture
// XP2 pending 0x2c8e200
GameCore::Exports::PlayerCulture::PlayerCulture(GameCore::Player::Culture * pkCulture) {
    throw "TODO: reconstruct 0x2c8e200";
}
// XP2 pending 0x2c8e240
GameCore::Exports::PlayerCulture::PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture) {
    throw "TODO: reconstruct 0x2c8e240";
}
// XP2 pending 0x2c8e280
GameCore::Exports::PlayerCulture::~PlayerCulture() {
    throw "TODO: reconstruct 0x2c8e280";
}
// XP2 pending 0x2c8e290
void * GameCore::Exports::PlayerCulture::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c8e290";
}
// XP2 pending 0x2c8e300
GameCore::FixedPoint GameCore::Exports::PlayerCulture::GetCultureYield() const {
    throw "TODO: reconstruct 0x2c8e300";
}
// XP2 pending 0x2c8e330
GameCore::FixedPoint GameCore::Exports::PlayerCulture::GetLifetimeCulture() const {
    throw "TODO: reconstruct 0x2c8e330";
}
// XP2 pending 0x2c8e360
int GameCore::Exports::PlayerCulture::GetStaycationers() const {
    throw "TODO: reconstruct 0x2c8e360";
}
// XP2 pending 0x2c8e380
int GameCore::Exports::PlayerCulture::GetTouristsTo() const {
    throw "TODO: reconstruct 0x2c8e380";
}
// XP2 pending 0x2c8e3a0
int GameCore::Exports::PlayerCulture::GetCurrentGovernment() const {
    throw "TODO: reconstruct 0x2c8e3a0";
}
// XP2 pending 0x2c8e3c0
bool GameCore::Exports::PlayerCulture::IsInAnarchy() const {
    throw "TODO: reconstruct 0x2c8e3c0";
}
// XP2 pending 0x2c8e3e0
bool GameCore::Exports::PlayerCulture::IsGovernmentUnlocked(GameCore::HashID governmentHash) const {
    throw "TODO: reconstruct 0x2c8e3e0";
}
// XP2 pending 0x2c8e490
int GameCore::Exports::PlayerCulture::GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const {
    throw "TODO: reconstruct 0x2c8e490";
}
// XP2 pending 0x2c8e4b0
bool GameCore::Exports::PlayerCulture::CanChangeGovernment(GameCore::HashID governmentHash) const {
    throw "TODO: reconstruct 0x2c8e4b0";
}
// XP2 pending 0x2c8e530
bool GameCore::Exports::PlayerCulture::RequestChangeGovernment(GameCore::HashID governmentHash) {
    throw "TODO: reconstruct 0x2c8e530";
}
// XP2 pending 0x2c8e5a0
int GameCore::Exports::PlayerCulture::GetNumPolicySlots() const {
    throw "TODO: reconstruct 0x2c8e5a0";
}
// XP2 pending 0x2c8e5c0
int GameCore::Exports::PlayerCulture::GetNumPoliciesUnlocked() const {
    throw "TODO: reconstruct 0x2c8e5c0";
}
// XP2 pending 0x2c8e5e0
int GameCore::Exports::PlayerCulture::GetSlotType(int iSlotIndex) const {
    throw "TODO: reconstruct 0x2c8e5e0";
}
// XP2 pending 0x2c8e600
int GameCore::Exports::PlayerCulture::GetSlotPolicy(int iSlotIndex) const {
    throw "TODO: reconstruct 0x2c8e600";
}
// XP2 pending 0x2c8e620
bool GameCore::Exports::PlayerCulture::IsPolicyUnlocked(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x2c8e620";
}
// XP2 pending 0x2c8e6d0
bool GameCore::Exports::PlayerCulture::IsPolicyObsolete(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x2c8e6d0";
}
// XP2 pending 0x2c8e810
int GameCore::Exports::PlayerCulture::GetEnactPolicyCost(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x2c8e810";
}
// XP2 pending 0x2c8e720
bool GameCore::Exports::PlayerCulture::CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const {
    throw "TODO: reconstruct 0x2c8e720";
}
// XP2 pending 0x2c8e780
bool GameCore::Exports::PlayerCulture::RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) {
    throw "TODO: reconstruct 0x2c8e780";
}
// XP2 pending 0x2c8e7f0
bool GameCore::Exports::PlayerCulture::RequestClearSlot(int iSlotIndex) {
    throw "TODO: reconstruct 0x2c8e7f0";
}
// XP2 pending 0x2c8e890
int GameCore::Exports::PlayerCulture::GetProgressingCivic() const {
    throw "TODO: reconstruct 0x2c8e890";
}
// XP2 pending 0x2c8e8b0
int GameCore::Exports::PlayerCulture::GetTurnsLeft(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x2c8e8b0";
}
// XP2 pending 0x2c8ead0
int GameCore::Exports::PlayerCulture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x2c8ead0";
}
// XP2 pending 0x2c8eb40
bool GameCore::Exports::PlayerCulture::CanProgress(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x2c8eb40";
}
// XP2 pending 0x2c8eb60
bool GameCore::Exports::PlayerCulture::HasCivic(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x2c8eb60";
}
// XP2 pending 0x2c8eb80
void GameCore::Exports::PlayerCulture::FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const {
    throw "TODO: reconstruct 0x2c8eb80";
}
// XP2 pending 0x2c8e8d0
uint GameCore::Exports::PlayerCulture::GetCivicListSize() const {
    throw "TODO: reconstruct 0x2c8e8d0";
}
// XP2 pending 0x2c8e8f0
void GameCore::Exports::PlayerCulture::GetCivicList(bool * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x2c8e8f0";
}
// XP2 pending 0x2c8e950
uint GameCore::Exports::PlayerCulture::GetCivicProgressListSize() const {
    throw "TODO: reconstruct 0x2c8e950";
}
// XP2 pending 0x2c8e970
void GameCore::Exports::PlayerCulture::GetCivicProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x2c8e970";
}
// XP2 pending 0x2c8e9d0
uint GameCore::Exports::PlayerCulture::GetBoostListSize() const {
    throw "TODO: reconstruct 0x2c8e9d0";
}
// XP2 pending 0x2c8e9f0
void GameCore::Exports::PlayerCulture::GetBoostList(bool * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x2c8e9f0";
}
// XP2 pending 0x2c8ea50
void GameCore::Exports::PlayerCulture::GetCanTriggerBoostList(bool * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x2c8ea50";
}
// XP2 pending 0x2c8eb90
bool GameCore::Exports::PlayerCulture::CivicCompletedThisTurn() const {
    throw "TODO: reconstruct 0x2c8eb90";
}
// XP2 pending 0x2c8ebb0
bool GameCore::Exports::PlayerCulture::PolicyChangeMade() const {
    throw "TODO: reconstruct 0x2c8ebb0";
}
// XP2 pending 0x2c8ebd0
bool GameCore::Exports::PlayerCulture::GovernmentChangeMade() const {
    throw "TODO: reconstruct 0x2c8ebd0";
}
// XP2 pending 0x2c8ebf0
int GameCore::Exports::PlayerCulture::GetCostToUnlockPolicies() const {
    throw "TODO: reconstruct 0x2c8ebf0";
}
// XP2 pending 0x2c8e2f0
void GameCore::Exports::PlayerCulture::Destroy() {
    throw "TODO: reconstruct 0x2c8e2f0";
}
// XP2 pending 0x2c8ec50
unsigned int GameCore::Exports::PlayerCulture::IncrementReference() {
    throw "TODO: reconstruct 0x2c8ec50";
}
// XP2 pending 0x2c8ec60
unsigned int GameCore::Exports::PlayerCulture::DecrementReference() {
    throw "TODO: reconstruct 0x2c8ec60";
}
// XP2 pending 0x2c8e1e0
void GameCore::Exports::PlayerCulture::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c8e1e0";
}
// XP2 pending 0x2c8e1f0
void * GameCore::Exports::PlayerCulture::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c8e1f0";
}
#endif // XP2 scaffold
