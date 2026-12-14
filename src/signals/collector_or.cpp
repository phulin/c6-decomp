
#if 0 // XP2 scaffold
// GameCore::Message::CollectorOr<bool>
// XP2 pending 0x2026e30
GameCore::Message::CollectorOr<bool>::CollectorOr() {
    /* XP2 assembly
    0x2026e30: mov    BYTE PTR [rdi],0x0
    0x2026e33: ret
    */
    throw "TODO: reconstruct 0x2026e30";
}
// XP2 pending 0x2026e70
bool GameCore::Message::CollectorOr<bool>::operator()(bool r) {
    /* XP2 assembly
    0x2026e70: mov    al,0x1
    0x2026e72: test   esi,esi
    0x2026e74: jne    2026e78
    0x2026e76: mov    al,BYTE PTR [rdi]
    0x2026e78: mov    BYTE PTR [rdi],al
    0x2026e7a: mov    al,0x1
    0x2026e7c: ret
    */
    throw "TODO: reconstruct 0x2026e70";
}
// XP2 pending 0x2026e40
CollectorResult GameCore::Message::CollectorOr<bool>::Result() {
    /* XP2 assembly
    0x2026e40: mov    al,BYTE PTR [rdi]
    0x2026e42: ret
    */
    throw "TODO: reconstruct 0x2026e40";
}
#endif // XP2 scaffold
