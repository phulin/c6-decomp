
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ChangedObjectEntry
// XP2 pending 0x2d5adc0
GameCore::WorldBuilder::ChangedObjectEntry::~ChangedObjectEntry() {
    throw "TODO: reconstruct 0x2d5adc0";
}
// XP2 pending 0x2d752a0
GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID kID) {
    throw "TODO: reconstruct 0x2d752a0";
}
// XP2 pending 0x2d752c0
GameCore::WorldBuilder::ChangedObjectEntry::ChangedObjectEntry(GameCore::WorldBuilder::ChangedObjectEntry && rhs) {
    throw "TODO: reconstruct 0x2d752c0";
}
// XP2 pending 0x2d75340
const GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Find(uint uiType) const {
    throw "TODO: reconstruct 0x2d75340";
}
// XP2 pending 0x2d75390
const GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Find(uint uiType, const char * pszName) const {
    throw "TODO: reconstruct 0x2d75390";
}
// XP2 pending 0x2d75410
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Edit(uint uiType) {
    throw "TODO: reconstruct 0x2d75410";
}
// XP2 pending 0x2d75460
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Edit(uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d75460";
}
// XP2 pending 0x2d754e0
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Add(uint uiType) {
    throw "TODO: reconstruct 0x2d754e0";
}
// XP2 pending 0x2d74df0
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ChangedObjectEntry::Add(uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d74df0";
}
// XP2 pending 0x2d75310
GameCore::WorldBuilder::ChangedObjectEntry & GameCore::WorldBuilder::ChangedObjectEntry::operator=(GameCore::WorldBuilder::ChangedObjectEntry && rhs) {
    throw "TODO: reconstruct 0x2d75310";
}
// XP2 pending 0x2d66f70
const GameCore::WorldBuilder::ValueChangedList & GameCore::WorldBuilder::ChangedObjectEntry::GetEntries() const {
    throw "TODO: reconstruct 0x2d66f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ChangedObjects
// XP2 pending 0x2d5a5e0
GameCore::WorldBuilder::ChangedObjects::ChangedObjects() {
    throw "TODO: reconstruct 0x2d5a5e0";
}
// XP2 pending 0x2d5a610
GameCore::WorldBuilder::ChangedObjects::~ChangedObjects() {
    throw "TODO: reconstruct 0x2d5a610";
}
// XP2 pending 0x2d75550
const GameCore::WorldBuilder::ChangedObjectEntry * GameCore::WorldBuilder::ChangedObjects::Find(GameCore::Player::ComponentID kID) const {
    throw "TODO: reconstruct 0x2d75550";
}
// XP2 pending 0x2d75590
GameCore::WorldBuilder::ChangedObjectEntry * GameCore::WorldBuilder::ChangedObjects::Edit(GameCore::Player::ComponentID kID) {
    throw "TODO: reconstruct 0x2d75590";
}
// XP2 pending 0x2d74d20
GameCore::WorldBuilder::ChangedObjectEntry * GameCore::WorldBuilder::ChangedObjects::Add(GameCore::Player::ComponentID kID) {
    throw "TODO: reconstruct 0x2d74d20";
}
// XP2 pending 0x2d755d0
void GameCore::WorldBuilder::ChangedObjects::Remove(GameCore::Player::ComponentID kID) {
    throw "TODO: reconstruct 0x2d755d0";
}
// XP2 pending 0x2d75620
void GameCore::WorldBuilder::ChangedObjects::Clear() {
    throw "TODO: reconstruct 0x2d75620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueChangeHandler
// XP2 pending 0x2d5ccd0
bool GameCore::WorldBuilder::ValueChangeHandler::Validate(const GameCore::Player::ComponentID & kID, const char * pszName) {
    throw "TODO: reconstruct 0x2d5ccd0";
}
// XP2 pending 0x2d5de60
bool GameCore::WorldBuilder::ValueChangeHandler::Validate(const GameCore::Player::ComponentID & kID, uint uiType) {
    throw "TODO: reconstruct 0x2d5de60";
}
// XP2 pending 0x2d757a0
bool GameCore::WorldBuilder::ValueChangeHandler::SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry) {
    throw "TODO: reconstruct 0x2d757a0";
}
// XP2 pending 0x2d757b0
bool GameCore::WorldBuilder::ValueChangeHandler::SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry) {
    throw "TODO: reconstruct 0x2d757b0";
}
// XP2 pending 0x2d5af20
GameCore::WorldBuilder::ValueChangeHandler::ValueChangeHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects) {
    throw "TODO: reconstruct 0x2d5af20";
}
// XP2 pending 0x2d5cce0
GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler() {
    throw "TODO: reconstruct 0x2d5cce0";
}
// XP2 pending 0x2d757c0
GameCore::WorldBuilder::ValueChangeHandler::~ValueChangeHandler() {
    throw "TODO: reconstruct 0x2d757c0";
}
// XP2 pending 0x2d74c70
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ValueChangeHandler::Add(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d74c70";
}
// XP2 pending 0x2d74fc0
void GameCore::WorldBuilder::ValueChangeHandler::Set(const GameCore::Player::ComponentID & kID, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    throw "TODO: reconstruct 0x2d74fc0";
}
// XP2 pending 0x2d74eb0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangeHandler::Get(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d74eb0";
}
// XP2 pending 0x2d74ed0
void GameCore::WorldBuilder::ValueChangeHandler::Remove(const GameCore::Player::ComponentID & kID, uint uiType, const char * pszName) {
    throw "TODO: reconstruct 0x2d74ed0";
}
// XP2 pending 0x2d75050
GameCore::WorldBuilder::ValueChangedEntry * GameCore::WorldBuilder::ValueChangeHandler::Add(const GameCore::Player::ComponentID & kID, const char * pszName) {
    throw "TODO: reconstruct 0x2d75050";
}
// XP2 pending 0x2d75210
void GameCore::WorldBuilder::ValueChangeHandler::Set(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry && kValue) {
    throw "TODO: reconstruct 0x2d75210";
}
// XP2 pending 0x2d75110
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangeHandler::Get(const GameCore::Player::ComponentID & kID, const char * pszName) {
    throw "TODO: reconstruct 0x2d75110";
}
// XP2 pending 0x2d75140
void GameCore::WorldBuilder::ValueChangeHandler::Remove(const GameCore::Player::ComponentID & kID, const char * pszName) {
    throw "TODO: reconstruct 0x2d75140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueChangedEntry
// XP2 pending 0x2d5ae50
GameCore::WorldBuilder::ValueChangedEntry::~ValueChangedEntry() {
    throw "TODO: reconstruct 0x2d5ae50";
}
// XP2 pending 0x2d74be0
GameCore::WorldBuilder::ValueChangedEntry::ValueChangedEntry(uint uiType) {
    throw "TODO: reconstruct 0x2d74be0";
}
// XP2 pending 0x2d74c20
GameCore::WorldBuilder::ValueChangedEntry::ValueChangedEntry(GameCore::WorldBuilder::ValueChangedEntry && rhs) {
    throw "TODO: reconstruct 0x2d74c20";
}
// XP2 pending 0x2d66f80
uint GameCore::WorldBuilder::ValueChangedEntry::GetType() const {
    throw "TODO: reconstruct 0x2d66f80";
}
// XP2 pending 0x2d66f90
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::GetOriginal() const {
    throw "TODO: reconstruct 0x2d66f90";
}
// XP2 pending 0x2d75630
GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::EditOriginal() {
    throw "TODO: reconstruct 0x2d75630";
}
// XP2 pending 0x2d5cbf0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::GetChanged() const {
    throw "TODO: reconstruct 0x2d5cbf0";
}
// XP2 pending 0x2d75670
GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::EditChanged() {
    throw "TODO: reconstruct 0x2d75670";
}
// XP2 pending 0x2d75640
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueChangedEntry::GetCurrent() const {
    throw "TODO: reconstruct 0x2d75640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::ValueEntry
// XP2 pending 0x2d749b0
GameCore::WorldBuilder::ValueEntry::ValueEntry() {
    throw "TODO: reconstruct 0x2d749b0";
}
// XP2 pending 0x2d749f0
GameCore::WorldBuilder::ValueEntry::ValueEntry(GameCore::WorldBuilder::ValueEntry && rhs) {
    throw "TODO: reconstruct 0x2d749f0";
}
// XP2 pending 0x2d74aa0
GameCore::WorldBuilder::ValueEntry::~ValueEntry() {
    throw "TODO: reconstruct 0x2d74aa0";
}
// XP2 pending 0x2d66fa0
const char * GameCore::WorldBuilder::ValueEntry::GetName() const {
    throw "TODO: reconstruct 0x2d66fa0";
}
// XP2 pending 0x2d74af0
void GameCore::WorldBuilder::ValueEntry::SetName(const char * pszName) {
    throw "TODO: reconstruct 0x2d74af0";
}
// XP2 pending 0x2d40330
const Data::TypedVariant & GameCore::WorldBuilder::ValueEntry::GetValue() const {
    throw "TODO: reconstruct 0x2d40330";
}
// XP2 pending 0x2d74b00
void GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant && kValue) {
    throw "TODO: reconstruct 0x2d74b00";
}
// XP2 pending 0x2d74b20
void GameCore::WorldBuilder::ValueEntry::SetValue(const char * pszString) {
    throw "TODO: reconstruct 0x2d74b20";
}
// XP2 pending 0x2d5cc00
bool GameCore::WorldBuilder::ValueEntry::IsValid() const {
    throw "TODO: reconstruct 0x2d5cc00";
}
// XP2 pending 0x2d74b60
void GameCore::WorldBuilder::ValueEntry::Clear() {
    throw "TODO: reconstruct 0x2d74b60";
}
// XP2 pending 0x2d74b90
void GameCore::WorldBuilder::ValueEntry::Copy(const GameCore::WorldBuilder::ValueEntry & kSrc) {
    throw "TODO: reconstruct 0x2d74b90";
}
// XP2 pending 0x2d74a60
GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::ValueEntry::operator=(GameCore::WorldBuilder::ValueEntry && rhs) {
    throw "TODO: reconstruct 0x2d74a60";
}
#endif // XP2 scaffold
