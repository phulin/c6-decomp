#include "xp2/GameCore/ParentPtr.hpp"

namespace xp2::GameCore {

// XP2 pending 0x263cd50
ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">>::ParentPtr() {
    /* XP2 assembly
    0x263cd50: mov    QWORD PTR [rdi],0x0
    0x263cd57: ret
    */
    xp2::unimplemented(0x263cd50);
}

// XP2 pending 0x263cd70
ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">>::~ParentPtr() {
    /* XP2 assembly
    0x263cd70: ret
    */
    xp2::unimplemented(0x263cd70);
}

// XP2 pending 0x263cd80
ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">>::ParentPtr(GameCore::Barbarian::Manager * ptr) {
    /* XP2 assembly
    0x263cd80: mov    QWORD PTR [rdi],rsi
    0x263cd83: ret
    */
    xp2::unimplemented(0x263cd80);
}

// XP2 pending 0x263cd90
ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">> & ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">>::operator=(const ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">> & rhs) {
    /* XP2 assembly
    0x263cd90: cmp    rdi,rsi
    0x263cd93: je     263cd9b
    0x263cd95: mov    rax,QWORD PTR [rsi]
    0x263cd98: mov    QWORD PTR [rdi],rax
    0x263cd9b: mov    rax,rdi
    0x263cd9e: ret
    */
    xp2::unimplemented(0x263cd90);
}

// XP2 pending 0x263cdc0
GameCore::Barbarian::Manager * ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">>::operator->() {
    /* XP2 assembly
    0x263cdc0: mov    rax,QWORD PTR [rdi]
    0x263cdc3: ret
    */
    xp2::unimplemented(0x263cdc0);
}

// XP2 pending 0x263cf70
const GameCore::Barbarian::Manager * ParentPtr<xp2::Type<"GameCore::Barbarian::Manager">>::operator->() const {
    /* XP2 assembly
    0x263cf70: mov    rax,QWORD PTR [rdi]
    0x263cf73: ret
    */
    xp2::unimplemented(0x263cf70);
}

// XP2 pending 0x20e2390
ParentPtr<xp2::Type<"GameCore::City::Instance">>::ParentPtr(const ParentPtr<xp2::Type<"GameCore::City::Instance">> & rhs) {
    /* XP2 assembly
    0x20e2390: mov    rax,QWORD PTR [rsi]
    0x20e2393: mov    QWORD PTR [rdi],rax
    0x20e2396: ret
    */
    xp2::unimplemented(0x20e2390);
}

// XP2 pending 0x20e2450
ParentPtr<xp2::Type<"GameCore::City::Instance">>::~ParentPtr() {
    /* XP2 assembly
    0x20e2450: ret
    */
    xp2::unimplemented(0x20e2450);
}

// XP2 pending 0x271a430
const GameCore::City::Instance & ParentPtr<xp2::Type<"GameCore::City::Instance">>::operator*() const {
    /* XP2 assembly
    0x271a430: mov    rax,QWORD PTR [rdi]
    0x271a433: ret
    */
    xp2::unimplemented(0x271a430);
}

// XP2 pending 0x285f040
ParentPtr<xp2::Type<"GameCore::City::Instance">>::ParentPtr(GameCore::City::Instance * ptr) {
    /* XP2 assembly
    0x285f040: mov    QWORD PTR [rdi],rsi
    0x285f043: ret
    */
    xp2::unimplemented(0x285f040);
}

// XP2 pending 0x285f0e0
const GameCore::City::Instance * ParentPtr<xp2::Type<"GameCore::City::Instance">>::get() const {
    /* XP2 assembly
    0x285f0e0: mov    rax,QWORD PTR [rdi]
    0x285f0e3: ret
    */
    xp2::unimplemented(0x285f0e0);
}

// XP2 pending 0x285f0f0
ParentPtr<xp2::Type<"GameCore::City::Instance">> & ParentPtr<xp2::Type<"GameCore::City::Instance">>::operator=(const ParentPtr<xp2::Type<"GameCore::City::Instance">> & rhs) {
    /* XP2 assembly
    0x285f0f0: cmp    rdi,rsi
    0x285f0f3: je     285f0fb
    0x285f0f5: mov    rax,QWORD PTR [rsi]
    0x285f0f8: mov    QWORD PTR [rdi],rax
    0x285f0fb: mov    rax,rdi
    0x285f0fe: ret
    */
    xp2::unimplemented(0x285f0f0);
}

// XP2 pending 0x285f5c0
GameCore::City::Instance * ParentPtr<xp2::Type<"GameCore::City::Instance">>::operator->() {
    /* XP2 assembly
    0x285f5c0: mov    rax,QWORD PTR [rdi]
    0x285f5c3: ret
    */
    xp2::unimplemented(0x285f5c0);
}

// XP2 pending 0x285f630
GameCore::City::Instance * ParentPtr<xp2::Type<"GameCore::City::Instance">>::edit() {
    /* XP2 assembly
    0x285f630: mov    rax,QWORD PTR [rdi]
    0x285f633: ret
    */
    xp2::unimplemented(0x285f630);
}

// XP2 pending 0x285fa50
const GameCore::City::Instance * ParentPtr<xp2::Type<"GameCore::City::Instance">>::operator->() const {
    /* XP2 assembly
    0x285fa50: mov    rax,QWORD PTR [rdi]
    0x285fa53: ret
    */
    xp2::unimplemented(0x285fa50);
}

// XP2 pending 0x2860a90
GameCore::City::Instance & ParentPtr<xp2::Type<"GameCore::City::Instance">>::operator*() {
    /* XP2 assembly
    0x2860a90: mov    rax,QWORD PTR [rdi]
    0x2860a93: ret
    */
    xp2::unimplemented(0x2860a90);
}

// XP2 pending 0x2868fc0
bool ParentPtr<xp2::Type<"GameCore::City::Instance">>::IsNULL() const {
    /* XP2 assembly
    0x2868fc0: cmp    QWORD PTR [rdi],0x0
    0x2868fc4: sete   al
    0x2868fc7: ret
    */
    xp2::unimplemented(0x2868fc0);
}

// XP2 pending 0x2868ff0
ParentPtr<xp2::Type<"GameCore::City::Instance">>::ParentPtr() {
    /* XP2 assembly
    0x2868ff0: mov    QWORD PTR [rdi],0x0
    0x2868ff7: ret
    */
    xp2::unimplemented(0x2868ff0);
}

// XP2 pending 0x2882d00
bool ParentPtr<xp2::Type<"GameCore::City::Instance">>::operator!=(const ParentPtr<xp2::Type<"GameCore::City::Instance">> & a) const {
    /* XP2 assembly
    0x2882d00: mov    rax,QWORD PTR [rdi]
    0x2882d03: cmp    rax,QWORD PTR [rsi]
    0x2882d06: setne  al
    0x2882d09: ret
    */
    xp2::unimplemented(0x2882d00);
}

// XP2 pending 0x291cbc0
ParentPtr<xp2::Type<"GameCore::District::Instance">>::ParentPtr(GameCore::District::Instance * ptr) {
    /* XP2 assembly
    0x291cbc0: mov    QWORD PTR [rdi],rsi
    0x291cbc3: ret
    */
    xp2::unimplemented(0x291cbc0);
}

// XP2 pending 0x291cbd0
ParentPtr<xp2::Type<"GameCore::District::Instance">> & ParentPtr<xp2::Type<"GameCore::District::Instance">>::operator=(const ParentPtr<xp2::Type<"GameCore::District::Instance">> & rhs) {
    /* XP2 assembly
    0x291cbd0: cmp    rdi,rsi
    0x291cbd3: je     291cbdb
    0x291cbd5: mov    rax,QWORD PTR [rsi]
    0x291cbd8: mov    QWORD PTR [rdi],rax
    0x291cbdb: mov    rax,rdi
    0x291cbde: ret
    */
    xp2::unimplemented(0x291cbd0);
}

// XP2 pending 0x291cbe0
ParentPtr<xp2::Type<"GameCore::District::Instance">>::~ParentPtr() {
    /* XP2 assembly
    0x291cbe0: ret
    */
    xp2::unimplemented(0x291cbe0);
}

// XP2 pending 0x291cbf0
GameCore::District::Instance * ParentPtr<xp2::Type<"GameCore::District::Instance">>::operator->() {
    /* XP2 assembly
    0x291cbf0: mov    rax,QWORD PTR [rdi]
    0x291cbf3: ret
    */
    xp2::unimplemented(0x291cbf0);
}

// XP2 pending 0x2921b10
ParentPtr<xp2::Type<"GameCore::District::Instance">>::ParentPtr() {
    /* XP2 assembly
    0x2921b10: mov    QWORD PTR [rdi],0x0
    0x2921b17: ret
    */
    xp2::unimplemented(0x2921b10);
}

// XP2 pending 0x20357b0
const GameCore::Player::Instance * ParentPtr<xp2::Type<"GameCore::Player::Instance">>::operator->() const {
    /* XP2 assembly
    0x20357b0: mov    rax,QWORD PTR [rdi]
    0x20357b3: ret
    */
    xp2::unimplemented(0x20357b0);
}

// XP2 pending 0x2035ba0
ParentPtr<xp2::Type<"GameCore::Player::Instance">>::ParentPtr(GameCore::Player::Instance * ptr) {
    /* XP2 assembly
    0x2035ba0: mov    QWORD PTR [rdi],rsi
    0x2035ba3: ret
    */
    xp2::unimplemented(0x2035ba0);
}

// XP2 pending 0x2035bb0
ParentPtr<xp2::Type<"GameCore::Player::Instance">> & ParentPtr<xp2::Type<"GameCore::Player::Instance">>::operator=(const ParentPtr<xp2::Type<"GameCore::Player::Instance">> & rhs) {
    /* XP2 assembly
    0x2035bb0: cmp    rdi,rsi
    0x2035bb3: je     2035bbb
    0x2035bb5: mov    rax,QWORD PTR [rsi]
    0x2035bb8: mov    QWORD PTR [rdi],rax
    0x2035bbb: mov    rax,rdi
    0x2035bbe: ret
    */
    xp2::unimplemented(0x2035bb0);
}

// XP2 pending 0x2035bc0
ParentPtr<xp2::Type<"GameCore::Player::Instance">>::~ParentPtr() {
    /* XP2 assembly
    0x2035bc0: ret
    */
    xp2::unimplemented(0x2035bc0);
}

// XP2 pending 0x20361d0
GameCore::Player::Instance * ParentPtr<xp2::Type<"GameCore::Player::Instance">>::edit() {
    /* XP2 assembly
    0x20361d0: mov    rax,QWORD PTR [rdi]
    0x20361d3: ret
    */
    xp2::unimplemented(0x20361d0);
}

// XP2 pending 0x20377d0
bool ParentPtr<xp2::Type<"GameCore::Player::Instance">>::operator!=(const ParentPtr<xp2::Type<"GameCore::Player::Instance">> & a) const {
    /* XP2 assembly
    0x20377d0: mov    rax,QWORD PTR [rdi]
    0x20377d3: cmp    rax,QWORD PTR [rsi]
    0x20377d6: setne  al
    0x20377d9: ret
    */
    xp2::unimplemented(0x20377d0);
}

// XP2 pending 0x20377e0
GameCore::Player::Instance * ParentPtr<xp2::Type<"GameCore::Player::Instance">>::operator->() {
    /* XP2 assembly
    0x20377e0: mov    rax,QWORD PTR [rdi]
    0x20377e3: ret
    */
    xp2::unimplemented(0x20377e0);
}

// XP2 pending 0x2037940
const GameCore::Player::Instance * ParentPtr<xp2::Type<"GameCore::Player::Instance">>::get() const {
    /* XP2 assembly
    0x2037940: mov    rax,QWORD PTR [rdi]
    0x2037943: ret
    */
    xp2::unimplemented(0x2037940);
}

// XP2 pending 0x2037b00
GameCore::Player::Instance & ParentPtr<xp2::Type<"GameCore::Player::Instance">>::operator*() {
    /* XP2 assembly
    0x2037b00: mov    rax,QWORD PTR [rdi]
    0x2037b03: ret
    */
    xp2::unimplemented(0x2037b00);
}

// XP2 pending 0x2058f80
ParentPtr<xp2::Type<"GameCore::Player::Instance">>::ParentPtr() {
    /* XP2 assembly
    0x2058f80: mov    QWORD PTR [rdi],0x0
    0x2058f87: ret
    */
    xp2::unimplemented(0x2058f80);
}

// XP2 pending 0x2118d00
bool ParentPtr<xp2::Type<"GameCore::Player::Instance">>::IsNULL() const {
    /* XP2 assembly
    0x2118d00: cmp    QWORD PTR [rdi],0x0
    0x2118d04: sete   al
    0x2118d07: ret
    */
    xp2::unimplemented(0x2118d00);
}

// XP2 pending 0x27cf380
const GameCore::Player::Instance & ParentPtr<xp2::Type<"GameCore::Player::Instance">>::operator*() const {
    /* XP2 assembly
    0x27cf380: mov    rax,QWORD PTR [rdi]
    0x27cf383: ret
    */
    xp2::unimplemented(0x27cf380);
}

// XP2 pending 0x29509c0
ParentPtr<xp2::Type<"GameCore::Player::Instance">>::ParentPtr(const ParentPtr<xp2::Type<"GameCore::Player::Instance">> & rhs) {
    /* XP2 assembly
    0x29509c0: mov    rax,QWORD PTR [rsi]
    0x29509c3: mov    QWORD PTR [rdi],rax
    0x29509c6: ret
    */
    xp2::unimplemented(0x29509c0);
}

// XP2 pending 0x243c660
ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::ParentPtr(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & rhs) {
    /* XP2 assembly
    0x243c660: mov    rax,QWORD PTR [rsi]
    0x243c663: mov    QWORD PTR [rdi],rax
    0x243c666: ret
    */
    xp2::unimplemented(0x243c660);
}

// XP2 pending 0x243c670
ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::~ParentPtr() {
    /* XP2 assembly
    0x243c670: ret
    */
    xp2::unimplemented(0x243c670);
}

// XP2 pending 0x265b650
const GameCore::Unit::Instance * ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::get() const {
    /* XP2 assembly
    0x265b650: mov    rax,QWORD PTR [rdi]
    0x265b653: ret
    */
    xp2::unimplemented(0x265b650);
}

// XP2 pending 0x28e1610
ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::operator=(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & rhs) {
    /* XP2 assembly
    0x28e1610: cmp    rdi,rsi
    0x28e1613: je     28e161b
    0x28e1615: mov    rax,QWORD PTR [rsi]
    0x28e1618: mov    QWORD PTR [rdi],rax
    0x28e161b: mov    rax,rdi
    0x28e161e: ret
    */
    xp2::unimplemented(0x28e1610);
}

// XP2 pending 0x2c126d0
ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::ParentPtr() {
    /* XP2 assembly
    0x2c126d0: mov    QWORD PTR [rdi],0x0
    0x2c126d7: ret
    */
    xp2::unimplemented(0x2c126d0);
}

// XP2 pending 0x2c126e0
ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::ParentPtr(GameCore::Unit::Instance * ptr) {
    /* XP2 assembly
    0x2c126e0: mov    QWORD PTR [rdi],rsi
    0x2c126e3: ret
    */
    xp2::unimplemented(0x2c126e0);
}

// XP2 pending 0x2c12730
bool ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::operator!=(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & a) const {
    /* XP2 assembly
    0x2c12730: mov    rax,QWORD PTR [rdi]
    0x2c12733: cmp    rax,QWORD PTR [rsi]
    0x2c12736: setne  al
    0x2c12739: ret
    */
    xp2::unimplemented(0x2c12730);
}

// XP2 pending 0x2c12740
GameCore::Unit::Instance * ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::operator->() {
    /* XP2 assembly
    0x2c12740: mov    rax,QWORD PTR [rdi]
    0x2c12743: ret
    */
    xp2::unimplemented(0x2c12740);
}

// XP2 pending 0x2c12750
GameCore::Unit::Instance * ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::edit() {
    /* XP2 assembly
    0x2c12750: mov    rax,QWORD PTR [rdi]
    0x2c12753: ret
    */
    xp2::unimplemented(0x2c12750);
}

// XP2 pending 0x2c12760
const GameCore::Unit::Instance * ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::operator->() const {
    /* XP2 assembly
    0x2c12760: mov    rax,QWORD PTR [rdi]
    0x2c12763: ret
    */
    xp2::unimplemented(0x2c12760);
}

// XP2 pending 0x2c12770
bool ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::operator==(const ParentPtr<xp2::Type<"GameCore::Unit::Instance">> & a) const {
    /* XP2 assembly
    0x2c12770: mov    rax,QWORD PTR [rdi]
    0x2c12773: cmp    rax,QWORD PTR [rsi]
    0x2c12776: sete   al
    0x2c12779: ret
    */
    xp2::unimplemented(0x2c12770);
}

// XP2 pending 0x2c443d0
bool ParentPtr<xp2::Type<"GameCore::Unit::Instance">>::IsNULL() const {
    /* XP2 assembly
    0x2c443d0: cmp    QWORD PTR [rdi],0x0
    0x2c443d4: sete   al
    0x2c443d7: ret
    */
    xp2::unimplemented(0x2c443d0);
}

} // namespace xp2::GameCore
