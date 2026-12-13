#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitArchaeology::Reflection::Variants1
namespace GameCore::UnitArchaeology::Reflection {
struct Variants1 {
public:
    GameCore::IDType m_kHomeCityID;  // offset 0x0
    GameCore::BuildingTypes m_eHomeBuilding;  // offset 0x4
    int m_iArtifactIndex;  // offset 0x8
    GameCore::GreatWorkListIndex m_iGreatWorkIndex;  // offset 0xc
    bool m_bCanExtractSeaArtifacts;  // offset 0x10
    bool m_bChoosingArtifact;  // offset 0x11
    // No separate body
    bool operator==(const GameCore::UnitArchaeology::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
