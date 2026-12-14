
#if 0 // XP2 scaffold
// GameCore::Events::CacheEventStreamID
// XP2 pending 0x2707010
GameCore::Events::CacheEventStreamID::CacheEventStreamID(uint hTypeIn, uint uiIDIn) {
    /* XP2 assembly
    0x2707010: mov    DWORD PTR [rdi],esi
    0x2707012: mov    DWORD PTR [rdi+0x4],edx
    0x2707015: ret
    */
    throw "TODO: reconstruct 0x2707010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Events::EventData
// XP2 pending 0x27248c0
GameCore::Events::EventData::EventData(uint hWantType) {
    /* XP2 assembly
    0x27248c0: mov    DWORD PTR [rdi],esi
    0x27248c2: ret
    */
    throw "TODO: reconstruct 0x27248c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Events::EventData1
// XP2 pending 0x2724670
GameCore::Events::EventData1::EventData1() {
    /* XP2 assembly
    0x2724670: push   rbx
    0x2724671: mov    rbx,rdi
    0x2724674: mov    esi,0x6447c33d
    0x2724679: call   1f5a220 <GameCore::Events::EventData::EventData(unsigned int)@plt>
    0x272467e: mov    DWORD PTR [rbx+0x4],0x0
    0x2724685: lea    rdi,[rbx+0x8]
    0x2724689: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x272468e: lea    rdi,[rbx+0x10]
    0x2724692: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2724697: lea    rdi,[rbx+0x18]
    0x272469b: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27246a0: lea    rdi,[rbx+0x20]
    0x27246a4: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x27246a9: lea    rdi,[rbx+0x28]
    0x27246ad: call   1e9c450 <GameCore::Player::DistrictID::DistrictID()@plt>
    0x27246b2: lea    rdi,[rbx+0x30]
    0x27246b6: call   1e9c450 <GameCore::Player::DistrictID::DistrictID()@plt>
    0x27246bb: lea    rdi,[rbx+0x38]
    0x27246bf: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27246c4: lea    rdi,[rbx+0x40]
    0x27246c8: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27246cd: lea    rdi,[rbx+0x48]
    0x27246d1: xor    esi,esi
    0x27246d3: xor    edx,edx
    0x27246d5: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x27246da: mov    QWORD PTR [rbx+0x50],0x0
    0x27246e2: mov    QWORD PTR [rbx+0x5c],0x0
    0x27246ea: mov    QWORD PTR [rbx+0x68],0x0
    0x27246f2: pop    rbx
    0x27246f3: ret
    */
    throw "TODO: reconstruct 0x2724670";
}
#endif // XP2 scaffold
