
#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::Barbarian::Manager>
// XP2 pending 0x263cd50
GameCore::ParentPtr<GameCore::Barbarian::Manager>::ParentPtr() {
    /* XP2 assembly
    0x263cd50: mov    QWORD PTR [rdi],0x0
    0x263cd57: ret
    */
    throw "TODO: reconstruct 0x263cd50";
}
// XP2 pending 0x263cd80
GameCore::ParentPtr<GameCore::Barbarian::Manager>::ParentPtr(GameCore::Barbarian::Manager * ptr) {
    /* XP2 assembly
    0x263cd80: mov    QWORD PTR [rdi],rsi
    0x263cd83: ret
    */
    throw "TODO: reconstruct 0x263cd80";
}
// XP2 pending 0x263cd70
GameCore::ParentPtr<GameCore::Barbarian::Manager>::~ParentPtr() {
    /* XP2 assembly
    0x263cd70: ret
    */
    throw "TODO: reconstruct 0x263cd70";
}
// XP2 pending 0x263cd90
GameCore::ParentPtr<GameCore::Barbarian::Manager> & GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator=(const GameCore::ParentPtr<GameCore::Barbarian::Manager> & rhs) {
    /* XP2 assembly
    0x263cd90: cmp    rdi,rsi
    0x263cd93: je     263cd9b
    0x263cd95: mov    rax,QWORD PTR [rsi]
    0x263cd98: mov    QWORD PTR [rdi],rax
    0x263cd9b: mov    rax,rdi
    0x263cd9e: ret
    */
    throw "TODO: reconstruct 0x263cd90";
}
// XP2 pending 0x263cdc0
GameCore::Barbarian::Manager * GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->() {
    /* XP2 assembly
    0x263cdc0: mov    rax,QWORD PTR [rdi]
    0x263cdc3: ret
    */
    throw "TODO: reconstruct 0x263cdc0";
}
// XP2 pending 0x263cf70
const GameCore::Barbarian::Manager * GameCore::ParentPtr<GameCore::Barbarian::Manager>::operator->() const {
    /* XP2 assembly
    0x263cf70: mov    rax,QWORD PTR [rdi]
    0x263cf73: ret
    */
    throw "TODO: reconstruct 0x263cf70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::City::Instance>
// XP2 pending 0x2868ff0
GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr() {
    /* XP2 assembly
    0x2868ff0: mov    QWORD PTR [rdi],0x0
    0x2868ff7: ret
    */
    throw "TODO: reconstruct 0x2868ff0";
}
// XP2 pending 0x285f040
GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(GameCore::City::Instance * ptr) {
    /* XP2 assembly
    0x285f040: mov    QWORD PTR [rdi],rsi
    0x285f043: ret
    */
    throw "TODO: reconstruct 0x285f040";
}
// XP2 pending 0x20e2390
GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(const GameCore::ParentPtr<GameCore::City::Instance> & rhs) {
    /* XP2 assembly
    0x20e2390: mov    rax,QWORD PTR [rsi]
    0x20e2393: mov    QWORD PTR [rdi],rax
    0x20e2396: ret
    */
    throw "TODO: reconstruct 0x20e2390";
}
// XP2 pending 0x20e2450
GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr() {
    /* XP2 assembly
    0x20e2450: ret
    */
    throw "TODO: reconstruct 0x20e2450";
}
// XP2 pending 0x285f0f0
GameCore::ParentPtr<GameCore::City::Instance> & GameCore::ParentPtr<GameCore::City::Instance>::operator=(const GameCore::ParentPtr<GameCore::City::Instance> & rhs) {
    /* XP2 assembly
    0x285f0f0: cmp    rdi,rsi
    0x285f0f3: je     285f0fb
    0x285f0f5: mov    rax,QWORD PTR [rsi]
    0x285f0f8: mov    QWORD PTR [rdi],rax
    0x285f0fb: mov    rax,rdi
    0x285f0fe: ret
    */
    throw "TODO: reconstruct 0x285f0f0";
}
// XP2 pending 0x2860a90
GameCore::City::Instance & GameCore::ParentPtr<GameCore::City::Instance>::operator*() {
    /* XP2 assembly
    0x2860a90: mov    rax,QWORD PTR [rdi]
    0x2860a93: ret
    */
    throw "TODO: reconstruct 0x2860a90";
}
// XP2 pending 0x271a430
const GameCore::City::Instance & GameCore::ParentPtr<GameCore::City::Instance>::operator*() const {
    /* XP2 assembly
    0x271a430: mov    rax,QWORD PTR [rdi]
    0x271a433: ret
    */
    throw "TODO: reconstruct 0x271a430";
}
// XP2 pending 0x285f5c0
GameCore::City::Instance * GameCore::ParentPtr<GameCore::City::Instance>::operator->() {
    /* XP2 assembly
    0x285f5c0: mov    rax,QWORD PTR [rdi]
    0x285f5c3: ret
    */
    throw "TODO: reconstruct 0x285f5c0";
}
// XP2 pending 0x285fa50
const GameCore::City::Instance * GameCore::ParentPtr<GameCore::City::Instance>::operator->() const {
    /* XP2 assembly
    0x285fa50: mov    rax,QWORD PTR [rdi]
    0x285fa53: ret
    */
    throw "TODO: reconstruct 0x285fa50";
}
// XP2 pending 0x2868fc0
bool GameCore::ParentPtr<GameCore::City::Instance>::IsNULL() const {
    /* XP2 assembly
    0x2868fc0: cmp    QWORD PTR [rdi],0x0
    0x2868fc4: sete   al
    0x2868fc7: ret
    */
    throw "TODO: reconstruct 0x2868fc0";
}
// XP2 pending 0x2882d00
bool GameCore::ParentPtr<GameCore::City::Instance>::operator!=(const GameCore::ParentPtr<GameCore::City::Instance> & a) const {
    /* XP2 assembly
    0x2882d00: mov    rax,QWORD PTR [rdi]
    0x2882d03: cmp    rax,QWORD PTR [rsi]
    0x2882d06: setne  al
    0x2882d09: ret
    */
    throw "TODO: reconstruct 0x2882d00";
}
// XP2 pending 0x285f0e0
const GameCore::City::Instance * GameCore::ParentPtr<GameCore::City::Instance>::get() const {
    /* XP2 assembly
    0x285f0e0: mov    rax,QWORD PTR [rdi]
    0x285f0e3: ret
    */
    throw "TODO: reconstruct 0x285f0e0";
}
// XP2 pending 0x285f630
GameCore::City::Instance * GameCore::ParentPtr<GameCore::City::Instance>::edit() {
    /* XP2 assembly
    0x285f630: mov    rax,QWORD PTR [rdi]
    0x285f633: ret
    */
    throw "TODO: reconstruct 0x285f630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::District::Instance>
// XP2 pending 0x2921b10
GameCore::ParentPtr<GameCore::District::Instance>::ParentPtr() {
    /* XP2 assembly
    0x2921b10: mov    QWORD PTR [rdi],0x0
    0x2921b17: ret
    */
    throw "TODO: reconstruct 0x2921b10";
}
// XP2 pending 0x291cbc0
GameCore::ParentPtr<GameCore::District::Instance>::ParentPtr(GameCore::District::Instance * ptr) {
    /* XP2 assembly
    0x291cbc0: mov    QWORD PTR [rdi],rsi
    0x291cbc3: ret
    */
    throw "TODO: reconstruct 0x291cbc0";
}
// XP2 pending 0x291cbe0
GameCore::ParentPtr<GameCore::District::Instance>::~ParentPtr() {
    /* XP2 assembly
    0x291cbe0: ret
    */
    throw "TODO: reconstruct 0x291cbe0";
}
// XP2 pending 0x291cbd0
GameCore::ParentPtr<GameCore::District::Instance> & GameCore::ParentPtr<GameCore::District::Instance>::operator=(const GameCore::ParentPtr<GameCore::District::Instance> & rhs) {
    /* XP2 assembly
    0x291cbd0: cmp    rdi,rsi
    0x291cbd3: je     291cbdb
    0x291cbd5: mov    rax,QWORD PTR [rsi]
    0x291cbd8: mov    QWORD PTR [rdi],rax
    0x291cbdb: mov    rax,rdi
    0x291cbde: ret
    */
    throw "TODO: reconstruct 0x291cbd0";
}
// XP2 pending 0x291cbf0
GameCore::District::Instance * GameCore::ParentPtr<GameCore::District::Instance>::operator->() {
    /* XP2 assembly
    0x291cbf0: mov    rax,QWORD PTR [rdi]
    0x291cbf3: ret
    */
    throw "TODO: reconstruct 0x291cbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::Player::Instance>
// XP2 pending 0x2058f80
GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr() {
    /* XP2 assembly
    0x2058f80: mov    QWORD PTR [rdi],0x0
    0x2058f87: ret
    */
    throw "TODO: reconstruct 0x2058f80";
}
// XP2 pending 0x2035ba0
GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance * ptr) {
    /* XP2 assembly
    0x2035ba0: mov    QWORD PTR [rdi],rsi
    0x2035ba3: ret
    */
    throw "TODO: reconstruct 0x2035ba0";
}
// XP2 pending 0x29509c0
GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(const GameCore::ParentPtr<GameCore::Player::Instance> & rhs) {
    /* XP2 assembly
    0x29509c0: mov    rax,QWORD PTR [rsi]
    0x29509c3: mov    QWORD PTR [rdi],rax
    0x29509c6: ret
    */
    throw "TODO: reconstruct 0x29509c0";
}
// XP2 pending 0x2035bc0
GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr() {
    /* XP2 assembly
    0x2035bc0: ret
    */
    throw "TODO: reconstruct 0x2035bc0";
}
// XP2 pending 0x2035bb0
GameCore::ParentPtr<GameCore::Player::Instance> & GameCore::ParentPtr<GameCore::Player::Instance>::operator=(const GameCore::ParentPtr<GameCore::Player::Instance> & rhs) {
    /* XP2 assembly
    0x2035bb0: cmp    rdi,rsi
    0x2035bb3: je     2035bbb
    0x2035bb5: mov    rax,QWORD PTR [rsi]
    0x2035bb8: mov    QWORD PTR [rdi],rax
    0x2035bbb: mov    rax,rdi
    0x2035bbe: ret
    */
    throw "TODO: reconstruct 0x2035bb0";
}
// XP2 pending 0x2037b00
GameCore::Player::Instance & GameCore::ParentPtr<GameCore::Player::Instance>::operator*() {
    /* XP2 assembly
    0x2037b00: mov    rax,QWORD PTR [rdi]
    0x2037b03: ret
    */
    throw "TODO: reconstruct 0x2037b00";
}
// XP2 pending 0x27cf380
const GameCore::Player::Instance & GameCore::ParentPtr<GameCore::Player::Instance>::operator*() const {
    /* XP2 assembly
    0x27cf380: mov    rax,QWORD PTR [rdi]
    0x27cf383: ret
    */
    throw "TODO: reconstruct 0x27cf380";
}
// XP2 pending 0x20377e0
GameCore::Player::Instance * GameCore::ParentPtr<GameCore::Player::Instance>::operator->() {
    /* XP2 assembly
    0x20377e0: mov    rax,QWORD PTR [rdi]
    0x20377e3: ret
    */
    throw "TODO: reconstruct 0x20377e0";
}
// XP2 pending 0x20357b0
const GameCore::Player::Instance * GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const {
    /* XP2 assembly
    0x20357b0: mov    rax,QWORD PTR [rdi]
    0x20357b3: ret
    */
    throw "TODO: reconstruct 0x20357b0";
}
// XP2 pending 0x2118d00
bool GameCore::ParentPtr<GameCore::Player::Instance>::IsNULL() const {
    /* XP2 assembly
    0x2118d00: cmp    QWORD PTR [rdi],0x0
    0x2118d04: sete   al
    0x2118d07: ret
    */
    throw "TODO: reconstruct 0x2118d00";
}
// XP2 pending 0x20377d0
bool GameCore::ParentPtr<GameCore::Player::Instance>::operator!=(const GameCore::ParentPtr<GameCore::Player::Instance> & a) const {
    /* XP2 assembly
    0x20377d0: mov    rax,QWORD PTR [rdi]
    0x20377d3: cmp    rax,QWORD PTR [rsi]
    0x20377d6: setne  al
    0x20377d9: ret
    */
    throw "TODO: reconstruct 0x20377d0";
}
// XP2 pending 0x2037940
const GameCore::Player::Instance * GameCore::ParentPtr<GameCore::Player::Instance>::get() const {
    /* XP2 assembly
    0x2037940: mov    rax,QWORD PTR [rdi]
    0x2037943: ret
    */
    throw "TODO: reconstruct 0x2037940";
}
// XP2 pending 0x20361d0
GameCore::Player::Instance * GameCore::ParentPtr<GameCore::Player::Instance>::edit() {
    /* XP2 assembly
    0x20361d0: mov    rax,QWORD PTR [rdi]
    0x20361d3: ret
    */
    throw "TODO: reconstruct 0x20361d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::ParentPtr<GameCore::Unit::Instance>
// XP2 pending 0x2c126d0
GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr() {
    /* XP2 assembly
    0x2c126d0: mov    QWORD PTR [rdi],0x0
    0x2c126d7: ret
    */
    throw "TODO: reconstruct 0x2c126d0";
}
// XP2 pending 0x2c126e0
GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::Unit::Instance * ptr) {
    /* XP2 assembly
    0x2c126e0: mov    QWORD PTR [rdi],rsi
    0x2c126e3: ret
    */
    throw "TODO: reconstruct 0x2c126e0";
}
// XP2 pending 0x243c660
GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(const GameCore::ParentPtr<GameCore::Unit::Instance> & rhs) {
    /* XP2 assembly
    0x243c660: mov    rax,QWORD PTR [rsi]
    0x243c663: mov    QWORD PTR [rdi],rax
    0x243c666: ret
    */
    throw "TODO: reconstruct 0x243c660";
}
// XP2 pending 0x243c670
GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr() {
    /* XP2 assembly
    0x243c670: ret
    */
    throw "TODO: reconstruct 0x243c670";
}
// XP2 pending 0x28e1610
GameCore::ParentPtr<GameCore::Unit::Instance> & GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(const GameCore::ParentPtr<GameCore::Unit::Instance> & rhs) {
    /* XP2 assembly
    0x28e1610: cmp    rdi,rsi
    0x28e1613: je     28e161b
    0x28e1615: mov    rax,QWORD PTR [rsi]
    0x28e1618: mov    QWORD PTR [rdi],rax
    0x28e161b: mov    rax,rdi
    0x28e161e: ret
    */
    throw "TODO: reconstruct 0x28e1610";
}
// XP2 pending 0x2c12740
GameCore::Unit::Instance * GameCore::ParentPtr<GameCore::Unit::Instance>::operator->() {
    /* XP2 assembly
    0x2c12740: mov    rax,QWORD PTR [rdi]
    0x2c12743: ret
    */
    throw "TODO: reconstruct 0x2c12740";
}
// XP2 pending 0x2c12760
const GameCore::Unit::Instance * GameCore::ParentPtr<GameCore::Unit::Instance>::operator->() const {
    /* XP2 assembly
    0x2c12760: mov    rax,QWORD PTR [rdi]
    0x2c12763: ret
    */
    throw "TODO: reconstruct 0x2c12760";
}
// XP2 pending 0x2c443d0
bool GameCore::ParentPtr<GameCore::Unit::Instance>::IsNULL() const {
    /* XP2 assembly
    0x2c443d0: cmp    QWORD PTR [rdi],0x0
    0x2c443d4: sete   al
    0x2c443d7: ret
    */
    throw "TODO: reconstruct 0x2c443d0";
}
// XP2 pending 0x2c12770
bool GameCore::ParentPtr<GameCore::Unit::Instance>::operator==(const GameCore::ParentPtr<GameCore::Unit::Instance> & a) const {
    /* XP2 assembly
    0x2c12770: mov    rax,QWORD PTR [rdi]
    0x2c12773: cmp    rax,QWORD PTR [rsi]
    0x2c12776: sete   al
    0x2c12779: ret
    */
    throw "TODO: reconstruct 0x2c12770";
}
// XP2 pending 0x2c12730
bool GameCore::ParentPtr<GameCore::Unit::Instance>::operator!=(const GameCore::ParentPtr<GameCore::Unit::Instance> & a) const {
    /* XP2 assembly
    0x2c12730: mov    rax,QWORD PTR [rdi]
    0x2c12733: cmp    rax,QWORD PTR [rsi]
    0x2c12736: setne  al
    0x2c12739: ret
    */
    throw "TODO: reconstruct 0x2c12730";
}
// XP2 pending 0x265b650
const GameCore::Unit::Instance * GameCore::ParentPtr<GameCore::Unit::Instance>::get() const {
    /* XP2 assembly
    0x265b650: mov    rax,QWORD PTR [rdi]
    0x265b653: ret
    */
    throw "TODO: reconstruct 0x265b650";
}
// XP2 pending 0x2c12750
GameCore::Unit::Instance * GameCore::ParentPtr<GameCore::Unit::Instance>::edit() {
    /* XP2 assembly
    0x2c12750: mov    rax,QWORD PTR [rdi]
    0x2c12753: ret
    */
    throw "TODO: reconstruct 0x2c12750";
}
#endif // XP2 scaffold
