#pragma once

#if 0 // XP2 scaffold
// GameCore::City::BuildQueueType
namespace GameCore::City {
class BuildQueueType : public GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> {
public:
    // XP2 declaration 0x270bae0
    GameCore::City::BuildQueueType & operator=(const GameCore::City::BuildQueueType &);
    // XP2 declaration 0x270bbc0
    BuildQueueType();
    // XP2 declaration 0x285f3c0
    GameCore::City::BuildQueueType & operator=(GameCore::City::BuildQueueType &&);
    // XP2 declaration 0x28607e0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::DistrictBuildingProductionModifier
namespace GameCore::City {
class DistrictBuildingProductionModifier {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_eDistrict;  // offset 0x0
    int m_iModifier;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::FeatureOverride
namespace GameCore::City {
struct FeatureOverride {
public:
    // XP2 declaration 0x2860840
    AutoVariableString toString() const;
    GameCore::DistrictTypes eDistrict;  // offset 0x0
    GameCore::FeatureTypes eFeature;  // offset 0x4
};
}
#endif // XP2 scaffold
