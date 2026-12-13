
#if 0 // XP2 scaffold
// GameCore::Definition::Policy
// XP2 pending 0x2241660
GameCore::Definition::Policy::Policy() {
    throw "TODO: reconstruct 0x2241660";
}
// XP2 pending 0x227e890
GameCore::Definition::Policy::~Policy() {
    throw "TODO: reconstruct 0x227e890";
}
// XP2 pending 0x227e8f0
GameCore::Definition::Policy::~Policy() {
    throw "TODO: reconstruct 0x227e8f0";
}
// XP2 pending 0x210c7d0
int32 GameCore::Definition::Policy::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x210c7d0";
}
// XP2 pending 0x2241750
void GameCore::Definition::Policy::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2241750";
}
// XP2 pending 0x20364d0
uint32 GameCore::Definition::Policy::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x20364d0";
}
// XP2 pending 0x22ef820
void GameCore::Definition::Policy::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22ef820";
}
// XP2 pending 0x2036890
uint32 GameCore::Definition::Policy::GetTypeHash() const {
    throw "TODO: reconstruct 0x2036890";
}
// XP2 pending 0x231d480
const char * GameCore::Definition::Policy::GetTypeName() const {
    throw "TODO: reconstruct 0x231d480";
}
// XP2 pending 0x2205320
void GameCore::Definition::Policy::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x2205320";
}
// XP2 pending 0x2a80e50
bool GameCore::Definition::Policy::IsExplicitUnlock() const {
    throw "TODO: reconstruct 0x2a80e50";
}
// XP2 pending 0x2241760
void GameCore::Definition::Policy::SetIsExplicitUnlock(bool explicitUnlock) {
    throw "TODO: reconstruct 0x2241760";
}
// XP2 pending 0x2849c90
const char * GameCore::Definition::Policy::GetGovernmentSlotType() const {
    throw "TODO: reconstruct 0x2849c90";
}
// XP2 pending 0x2205380
void GameCore::Definition::Policy::SetGovernmentSlotType(const char * governmentSlotType) {
    throw "TODO: reconstruct 0x2205380";
}
// XP2 pending 0x295ba60
const char * GameCore::Definition::Policy::GetName() const {
    throw "TODO: reconstruct 0x295ba60";
}
// XP2 pending 0x22053a0
void GameCore::Definition::Policy::SetName(const char * name) {
    throw "TODO: reconstruct 0x22053a0";
}
// XP2 pending 0x203b140
const char * GameCore::Definition::Policy::GetPolicyType() const {
    throw "TODO: reconstruct 0x203b140";
}
// XP2 pending 0x21d5fb0
uint32 GameCore::Definition::Policy::GetPolicyTypeHash() const {
    throw "TODO: reconstruct 0x21d5fb0";
}
// XP2 pending 0x22053c0
void GameCore::Definition::Policy::SetPolicyType(const char * policyType) {
    throw "TODO: reconstruct 0x22053c0";
}
// XP2 pending 0x2205400
void GameCore::Definition::Policy::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x2205400";
}
// XP2 pending 0x2205460
void GameCore::Definition::Policy::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x2205460";
}
// XP2 pending 0x2a80e60
GameCore::Optional<bool> GameCore::Definition::Policy::IsRequiresGovernmentUnlock() const {
    throw "TODO: reconstruct 0x2a80e60";
}
// XP2 pending 0x2241770
void GameCore::Definition::Policy::SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock) {
    throw "TODO: reconstruct 0x2241770";
}
// XP2 pending 0x229aa20
void GameCore::Definition::Policy::SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers) {
    throw "TODO: reconstruct 0x229aa20";
}
// XP2 pending 0x20368f0
const GameCore::Definition::Civic * GameCore::Definition::Policy::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x20368f0";
}
// XP2 pending 0x229aae0
void GameCore::Definition::Policy::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x229aae0";
}
// XP2 pending 0x26ae220
const GameCore::Definition::Technology * GameCore::Definition::Policy::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x26ae220";
}
// XP2 pending 0x229ab10
void GameCore::Definition::Policy::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x229ab10";
}
// XP2 pending 0x2036800
const GameCore::Definition::GovernmentSlot * GameCore::Definition::Policy::GetSlotReference() const {
    throw "TODO: reconstruct 0x2036800";
}
// XP2 pending 0x229ab40
void GameCore::Definition::Policy::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) {
    throw "TODO: reconstruct 0x229ab40";
}
// XP2 pending 0x231d450
void GameCore::Definition::Policy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231d450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyCollectionBuilder
// XP2 pending 0x22054c0
GameCore::Definition::Policy * GameCore::Definition::PolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x22054c0";
}
// XP2 pending 0x22056d0
const char * GameCore::Definition::PolicyCollectionBuilder::GetBuilderCountSql() {
    throw "TODO: reconstruct 0x22056d0";
}
// XP2 pending 0x22056e0
const char * GameCore::Definition::PolicyCollectionBuilder::GetBuilderSql() {
    throw "TODO: reconstruct 0x22056e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPolicyModifiersPropertyBuilder
// XP2 pending 0x229a720
const char * GameCore::Definition::PolicyPolicyModifiersPropertyBuilder::GetPropertySql() {
    throw "TODO: reconstruct 0x229a720";
}
// XP2 pending 0x229a7d0
void GameCore::Definition::PolicyPolicyModifiersPropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers) {
    throw "TODO: reconstruct 0x229a7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder
// XP2 pending 0x229aac0
const char * GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    throw "TODO: reconstruct 0x229aac0";
}
// XP2 pending 0x229aad0
void GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x229aad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder
// XP2 pending 0x229aaf0
const char * GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder::GetPropertySql() {
    throw "TODO: reconstruct 0x229aaf0";
}
// XP2 pending 0x229ab00
void GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x229ab00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicySlotReferencePropertyBuilder
// XP2 pending 0x229ab20
const char * GameCore::Definition::PolicySlotReferencePropertyBuilder::GetPropertySql() {
    throw "TODO: reconstruct 0x229ab20";
}
// XP2 pending 0x229ab30
void GameCore::Definition::PolicySlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference) {
    throw "TODO: reconstruct 0x229ab30";
}
#endif // XP2 scaffold
