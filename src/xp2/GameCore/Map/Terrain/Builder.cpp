#include "xp2/GameCore/Map/Terrain/Builder.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2d45630
Builder::FeatureParam::FeatureParam() {
    /* XP2 assembly
    0x2d45630: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x2d45637: ret
    */
    xp2::unimplemented(0x2d45630);
}

// XP2 pending 0x2cce670
Builder::FeatureCheckOptions::CheckMultiTiled & Builder::FeatureCheckOptions::CheckMultiTiled::operator=(bool bState) {
    /* XP2 assembly
    0x2cce670: mov    BYTE PTR [rdi],sil
    0x2cce673: mov    rax,rdi
    0x2cce676: ret
    */
    xp2::unimplemented(0x2cce670);
}

// XP2 pending 0x2cce6d0
Builder::FeatureCheckOptions::CheckMultiTiled::CheckMultiTiled(xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value"> eValue) {
    /* XP2 assembly
    0x2cce6d0: mov    BYTE PTR [rdi],sil
    0x2cce6d3: ret
    */
    xp2::unimplemented(0x2cce6d0);
}

// XP2 pending 0x2d19c90
Builder::FeatureCheckOptions::CheckMultiTiled::operator bool() const {
    /* XP2 assembly
    0x2d19c90: mov    al,BYTE PTR [rdi]
    0x2d19c92: ret
    */
    xp2::unimplemented(0x2d19c90);
}

// XP2 pending 0x2cce660
Builder::FeatureCheckOptions::IgnoreExistingFeature & Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool bState) {
    /* XP2 assembly
    0x2cce660: mov    BYTE PTR [rdi],sil
    0x2cce663: mov    rax,rdi
    0x2cce666: ret
    */
    xp2::unimplemented(0x2cce660);
}

// XP2 pending 0x2cce6e0
Builder::FeatureCheckOptions::IgnoreExistingFeature::IgnoreExistingFeature(xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value"> eValue) {
    /* XP2 assembly
    0x2cce6e0: mov    BYTE PTR [rdi],sil
    0x2cce6e3: ret
    */
    xp2::unimplemented(0x2cce6e0);
}

// XP2 pending 0x2d19bb0
Builder::FeatureCheckOptions::IgnoreExistingFeature::operator bool() const {
    /* XP2 assembly
    0x2d19bb0: mov    al,BYTE PTR [rdi]
    0x2d19bb2: ret
    */
    xp2::unimplemented(0x2d19bb0);
}

} // namespace xp2::GameCore::Map::Terrain
