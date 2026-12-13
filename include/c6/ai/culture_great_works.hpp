#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CultureAi_GreatWorks
namespace GameCore::AI {
class CultureAi_GreatWorks : public Platform::Job {
public:
    // XP2 declaration 0x2046c80
    // XP2 declaration 0x2059b20
    virtual ~CultureAi_GreatWorks();  // virtual slot 0
    // XP2 declaration 0x203de40
    GameCore::AI::CultureAi_GreatWorks & operator=(const GameCore::AI::CultureAi_GreatWorks &);
    // XP2 declaration 0x2046d00
    GameCore::AI::CultureAi_GreatWorks & operator=(GameCore::AI::CultureAi_GreatWorks &&);
    // XP2 declaration 0x2053f80
    CultureAi_GreatWorks();
    // XP2 declaration 0x2054010
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2051800
    void ResetTurn();
    // XP2 declaration 0x2054050
    void DoTurnActivate();
    // XP2 declaration 0x2054060
    void ExecuteRequests();
    // XP2 declaration 0x2054130
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex index) const;
    // XP2 declaration 0x2053f40
    AutoVariableString toString() const;
    // XP2 declaration 0x2054d10
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
private:
    // XP2 declaration 0x2055950
    void CalculateGreatWorkValues();
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // offset 0x28
    bool m_doneOffTurn;  // offset 0x30
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_greatWorkValues;  // offset 0x38
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_workingGreatWorkValues;  // offset 0x50
    Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1, 0> > m_requests;  // offset 0x68
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkBuildingInfo
namespace GameCore::AI {
struct GreatWorkBuildingInfo {
public:
    // XP2 declaration 0x205a230
    ~GreatWorkBuildingInfo();
    // XP2 declaration 0x205a450
    GreatWorkBuildingInfo(GameCore::AI::GreatWorkBuildingInfo &&);
    GameCore::BuildingTypes BuildingType;  // offset 0x0
    GameCore::IDType CityId;  // offset 0x4
    GameCore::GreatWorkSlotTypes SlotType;  // offset 0x8
    uint Capacity;  // offset 0xc
    uint Index;  // offset 0x10
    bool ThemedByCreator;  // offset 0x14
    bool ThemedByEra;  // offset 0x15
    GameCore::FixedPoint NonUniqueYieldScore;  // offset 0x18
    GameCore::FixedPoint NonUniqueTourismScore;  // offset 0x1c
    int ThemedYieldBonus;  // offset 0x20
    int ThemedTourismBonus;  // offset 0x24
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > EmptySlots;  // offset 0x28
    // XP2 declaration 0x2054180
    GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId, uint index, const GameCore::Definition::Building_GreatWork * slotDef, const GameCore::Player::Instance * player);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkComboInfo
namespace GameCore::AI {
struct GreatWorkComboInfo {
public:
    // XP2 declaration 0x2059390
    GreatWorkComboInfo(const GameCore::AI::GreatWorkComboInfo &);
    // XP2 declaration 0x2059630
    ~GreatWorkComboInfo();
    // XP2 declaration 0x205a5f0
    GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo &&);
    // XP2 declaration 0x205af70
    GameCore::AI::GreatWorkComboInfo & operator=(const GameCore::AI::GreatWorkComboInfo &);
    // XP2 declaration 0x205b170
    GameCore::AI::GreatWorkComboInfo & operator=(GameCore::AI::GreatWorkComboInfo &&);
    int Index;  // offset 0x0
    Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > GreatWorkListIndices;  // offset 0x8
    Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1, 0> > ObjectTypes;  // offset 0x20
    Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1, 0> > Creators;  // offset 0x38
    Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1, 0> > Eras;  // offset 0x50
    Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > Civilizations;  // offset 0x68
    int Building;  // offset 0x80
    int OriginalSlot;  // offset 0x84
    bool ThemedByCreator;  // offset 0x88
    bool ThemedByEra;  // offset 0x89
    uint DuplicateCreators;  // offset 0x8c
    uint DuplicateEras;  // offset 0x90
    GameCore::FixedPoint BaseYieldScore;  // offset 0x94
    GameCore::FixedPoint BaseTourismScore;  // offset 0x98
    GameCore::FixedPoint WorkingScore;  // offset 0x9c
    GameCore::FixedPoint AssignedScore;  // offset 0xa0
    int GoalBuilding;  // offset 0xa4
    // XP2 declaration 0x20542d0
    GreatWorkComboInfo();
    // XP2 declaration 0x20543e0
    GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, uint slot, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2054730
    bool CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const;
    // XP2 declaration 0x20548a0
    GameCore::AI::GreatWorkComboInfo operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const;
};
}
#endif // XP2 scaffold
