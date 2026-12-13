#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::DealItemEval
namespace GameCore::AI {
struct DealItemEval {
public:
    // XP2 declaration 0x20835e0
    DealItemEval(GameCore::AI::DealItemEval &&);
    // XP2 declaration 0x2083620
    GameCore::AI::DealItemEval & operator=(const GameCore::AI::DealItemEval &);
    // XP2 declaration 0x2083780
    DealItemEval(const GameCore::AI::DealItemEval &);
    // XP2 declaration 0x20837b0
    GameCore::AI::DealItemEval & operator=(GameCore::AI::DealItemEval &&);
    int DealItemIndex;  // offset 0x0
    GameCore::FixedPoint DealItemValue;  // offset 0x4
    uint NumItems;  // offset 0x8
    // XP2 declaration 0x206f570
    DealItemEval(int itemIndex, GameCore::FixedPoint val);
    // XP2 declaration 0x206f3b0
    DealItemEval();
    // XP2 declaration 0x2065540
    GameCore::AI::DealItemEval operator+(const GameCore::AI::DealItemEval & rhs) const;
    // XP2 declaration 0x2065600
    bool operator>(const GameCore::AI::DealItemEval & rhs) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TradeItem
namespace GameCore::AI {
struct TradeItem {
public:
    int GameTurn;  // offset 0x0
    GameCore::PlayerTypes OtherPlayer;  // offset 0x4
    uint ItemType;  // offset 0x8
    uint ItemSubType;  // offset 0xc
    uint ItemValue;  // offset 0x10
    // XP2 declaration 0x206e250
    TradeItem();
};
}
#endif // XP2 scaffold
