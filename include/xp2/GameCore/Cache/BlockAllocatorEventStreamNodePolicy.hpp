#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache {

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::AiGrandStrategic::EventStream::Entry">> {
public:
    // XP2 declaration 0x2707320
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2707380
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2707390
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2707410
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::AiGrandStrategic::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2707450
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::AiGrandStrategic::EventStream::Entry">> * pElement);
    // XP2 declaration 0x2707de0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2707f70
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::AiGrandStrategic::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::AiGrandStrategic::EventStream::Entry">> * pNext;  // 0x98
    bool bDeleted;  // 0xa0
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::City::EventStream::Entry">> {
public:
    // XP2 declaration 0x2717cf0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2717d50
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2717d60
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2717de0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::City::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2717df0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::City::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27190f0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27192d0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::City::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::City::EventStream::Entry">> * pNext;  // 0x530
    bool bDeleted;  // 0x538
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildQueue::EventStream::Entry">> {
public:
    // XP2 declaration 0x270ca00
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x270ca60
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x270ca70
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x270caf0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildQueue::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x270cb00
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildQueue::EventStream::Entry">> * pElement);
    // XP2 declaration 0x270d490
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x270d730
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::CityBuildQueue::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildQueue::EventStream::Entry">> * pNext;  // 0x370
    bool bDeleted;  // 0x378
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildings::EventStream::Entry">> {
public:
    // XP2 declaration 0x270f1c0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x270f220
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x270f230
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x270f2b0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildings::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x270f2c0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildings::EventStream::Entry">> * pElement);
    // XP2 declaration 0x270fc50
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x270fde0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::CityBuildings::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityBuildings::EventStream::Entry">> * pNext;  // 0x40
    bool bDeleted;  // 0x48
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityCitizens::EventStream::Entry">> {
public:
    // XP2 declaration 0x2710ff0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2711050
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2711060
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27110e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityCitizens::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27110f0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityCitizens::EventStream::Entry">> * pElement);
    // XP2 declaration 0x2711a80
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2711c10
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::CityCitizens::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::CityCitizens::EventStream::Entry">> * pNext;  // 0x68
    bool bDeleted;  // 0x70
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::District::EventStream::Entry">> {
public:
    // XP2 declaration 0x2726520
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::District::EventStream::Entry & x);
    // XP2 declaration 0x2726530
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27269f0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::District::EventStream::Entry">> &&);
    // XP2 declaration 0x2726a70
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2726a80
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2726b00
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::District::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2726b10
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::District::EventStream::Entry">> * pElement);
    // XP2 declaration 0x2727b60
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::District::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::District::EventStream::Entry">> * pNext;  // 0x58
    bool bDeleted;  // 0x60
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::InstanceEntry">> {
public:
    // XP2 declaration 0x2729140
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Emergency::EventStream::InstanceEntry & x);
    // XP2 declaration 0x2729bb0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2729bc0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2729c40
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::InstanceEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2729c50
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::InstanceEntry">> * pElement);
    // XP2 declaration 0x272c030
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Emergency::EventStream::InstanceEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::InstanceEntry">> * pNext;  // 0x8
    bool bDeleted;  // 0x10
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::ManagerEntry">> {
public:
    // XP2 declaration 0x27291b0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Emergency::EventStream::ManagerEntry & x);
    // XP2 declaration 0x27291c0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x272a310
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::ManagerEntry">> &&);
    // XP2 declaration 0x272a390
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x272a3a0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x272a420
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::ManagerEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x272a430
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::ManagerEntry">> * pElement);
    // XP2 declaration 0x272c710
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::Emergency::EventStream::ManagerEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Emergency::EventStream::ManagerEntry">> * pNext;  // 0x30
    bool bDeleted;  // 0x38
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry">> {
public:
    // XP2 declaration 0x273e1b0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry & x);
    // XP2 declaration 0x27405e0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27405f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2740600
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry">> * pElement);
    // XP2 declaration 0x2743700
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2743780
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry">> * ALLOC_GetNext() const;
private:
    GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry">> * pNext;  // 0x10
    bool bDeleted;  // 0x18
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry">> {
public:
    // XP2 declaration 0x273dfb0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry & x);
    // XP2 declaration 0x2741ad0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2741ae0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2741b60
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2741b70
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry">> * pElement);
    // XP2 declaration 0x27457a0
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry">> * pNext;  // 0x38
    bool bDeleted;  // 0x40
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::DroughtEntry">> {
public:
    // XP2 declaration 0x273e130
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::DroughtEntry & x);
    // XP2 declaration 0x273e140
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273fc00
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x273fc10
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x273fc20
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::DroughtEntry">> * pElement);
    // XP2 declaration 0x2743090
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::DroughtEntry">> &&);
    // XP2 declaration 0x2743100
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2743180
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::DroughtEntry">> * ALLOC_GetNext() const;
private:
    xp2::Type<"GameCore::Cache::Game::Climate::EventStream::DroughtEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::DroughtEntry">> * pNext;  // 0x58
    bool bDeleted;  // 0x60
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::OneOffEntry">> {
public:
    // XP2 declaration 0x273e220
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::OneOffEntry & x);
    // XP2 declaration 0x273e230
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2740fe0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2740ff0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2741000
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::OneOffEntry">> * pElement);
    // XP2 declaration 0x2743c50
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::OneOffEntry">> &&);
    // XP2 declaration 0x2743cc0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2743d40
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::OneOffEntry">> * ALLOC_GetNext() const;
private:
    xp2::Type<"GameCore::Cache::Game::Climate::EventStream::OneOffEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::OneOffEntry">> * pNext;  // 0x48
    bool bDeleted;  // 0x50
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry">> {
public:
    // XP2 declaration 0x273e030
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry & x);
    // XP2 declaration 0x2742230
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry">> &&);
    // XP2 declaration 0x27422b0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27422c0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2742340
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2742350
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry">> * pElement);
    // XP2 declaration 0x2745e60
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::StormEntry">> {
public:
    // XP2 declaration 0x273e0a0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::StormEntry & x);
    // XP2 declaration 0x273e0b0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273f200
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x273f210
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x273f220
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::StormEntry">> * pElement);
    // XP2 declaration 0x2742a50
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::StormEntry">> &&);
    // XP2 declaration 0x2742ac0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2742b40
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::StormEntry">> * ALLOC_GetNext() const;
private:
    xp2::Type<"GameCore::Cache::Game::Climate::EventStream::StormEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Climate::EventStream::StormEntry">> * pNext;  // 0x78
    bool bDeleted;  // 0x80
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Economic::EventStream::Entry">> {
public:
    // XP2 declaration 0x27490a0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2749100
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2749110
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2749190
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Economic::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27491a0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Economic::EventStream::Entry">> * pElement);
    // XP2 declaration 0x2749c50
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Game::Economic::EventStream::Entry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Economic::EventStream::Entry">> * pNext;  // 0x8
    bool bDeleted;  // 0x10
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GameEntry">> {
public:
    // XP2 declaration 0x274fce0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x274fd40
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x274fd50
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x274fdd0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GameEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x274fde0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GameEntry">> * pElement);
    // XP2 declaration 0x2751110
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2751470
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::Game::EventStream::GameEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GameEntry">> * pNext;  // 0x68
    bool bDeleted;  // 0x70
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GamePauseEntry">> {
public:
    // XP2 declaration 0x27504f0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2750550
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2750560
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27505e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GamePauseEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27505f0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GamePauseEntry">> * pElement);
    // XP2 declaration 0x2751b30
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Game::EventStream::GamePauseEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::EventStream::GamePauseEntry">> * pNext;  // 0x8
    bool bDeleted;  // 0x10
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::FalloutEntry">> {
public:
    // XP2 declaration 0x2753c40
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2753ca0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2753cb0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2753d30
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::FalloutEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2753d40
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::FalloutEntry">> * pElement);
    // XP2 declaration 0x2755360
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Game::Fallout::EventStream::FalloutEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::FalloutEntry">> * pNext;  // 0x10
    bool bDeleted;  // 0x18
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::ReactorEntry">> {
public:
    // XP2 declaration 0x2754440
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27544a0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27544b0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2754530
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::ReactorEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2754540
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::ReactorEntry">> * pElement);
    // XP2 declaration 0x2755a20
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Game::Fallout::EventStream::ReactorEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Game::Fallout::EventStream::ReactorEntry">> * pNext;  // 0x8
    bool bDeleted;  // 0x10
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameEras::EventStream::Entry">> {
public:
    // XP2 declaration 0x274db90
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x274dbf0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x274dc00
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x274dc80
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameEras::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x274dc90
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameEras::EventStream::Entry">> * pElement);
    // XP2 declaration 0x274e620
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x274e7b0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameEras::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameEras::EventStream::Entry">> * pNext;  // 0x9120
    bool bDeleted;  // 0x9128
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameGreatPeople::EventStream::Entry">> {
public:
    // XP2 declaration 0x27598f0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2759950
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2759960
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27599e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameGreatPeople::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27599f0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameGreatPeople::EventStream::Entry">> * pElement);
    // XP2 declaration 0x275a380
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x275a510
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameGreatPeople::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameGreatPeople::EventStream::Entry">> * pNext;  // 0x40
    bool bDeleted;  // 0x48
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHeroesManager::EventStream::Entry">> {
public:
    // XP2 declaration 0x275cb90
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x275cbf0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x275cc00
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x275cc80
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHeroesManager::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x275cc90
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHeroesManager::EventStream::Entry">> * pElement);
    // XP2 declaration 0x275d620
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x275d7b0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameHeroesManager::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHeroesManager::EventStream::Entry">> * pNext;  // 0x40
    bool bDeleted;  // 0x48
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::MomentEntry">> {
public:
    // XP2 declaration 0x2760ef0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2760f50
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2760f60
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2760fe0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::MomentEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2760ff0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::MomentEntry">> * pElement);
    // XP2 declaration 0x2761d30
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27625a0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::MomentEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::MomentEntry">> * pNext;  // 0x50
    bool bDeleted;  // 0x58
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry">> {
public:
    // XP2 declaration 0x27606e0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2760740
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2760750
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27607d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27607e0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry">> * pElement);
    // XP2 declaration 0x2761b20
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2761ec0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameNationalParks::EventStream::Entry">> {
public:
    // XP2 declaration 0x2765b20
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2765b80
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2765b90
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2765c10
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameNationalParks::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2765c20
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameNationalParks::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27665b0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2766740
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameNationalParks::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameNationalParks::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameReligion::EventStream::Entry">> {
public:
    // XP2 declaration 0x2768d10
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2768d70
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2768d80
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2768e00
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameReligion::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2768e10
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameReligion::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27697a0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2769930
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameReligion::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameReligion::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameVictory::EventStream::Entry">> {
public:
    // XP2 declaration 0x276baa0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x276bb00
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x276bb10
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x276bb90
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameVictory::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x276bba0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameVictory::EventStream::Entry">> * pElement);
    // XP2 declaration 0x276c530
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x276c6c0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::GameVictory::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::GameVictory::EventStream::Entry">> * pNext;  // 0x18
    bool bDeleted;  // 0x20
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotAppealEntry">> {
public:
    // XP2 declaration 0x27bd9a0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotAppealEntry && x);
    // XP2 declaration 0x27be5e0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27be5f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27be600
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotAppealEntry">> * pElement);
    // XP2 declaration 0x27c0770
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c07f0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotAppealEntry">> * ALLOC_GetNext() const;
private:
    xp2::Type<"GameCore::Cache::Map::EventStream::PlotAppealEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotAppealEntry">> * pNext;  // 0x10
    bool bDeleted;  // 0x18
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotEntry">> {
public:
    // XP2 declaration 0x27bd7e0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::EventStream::PlotEntry & x);
    // XP2 declaration 0x27bf050
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27bf060
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27bf0e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27bf0f0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotEntry">> * pElement);
    // XP2 declaration 0x27c1ba0
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Map::EventStream::PlotEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotEntry">> * pNext;  // 0x48
    bool bDeleted;  // 0x50
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotPropertiesEntry">> {
public:
    // XP2 declaration 0x27bd860
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && x);
    // XP2 declaration 0x27bd870
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27bf7b0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotPropertiesEntry">> &&);
    // XP2 declaration 0x27bf830
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27bf840
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27bf8c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotPropertiesEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27bf8d0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotPropertiesEntry">> * pElement);
    // XP2 declaration 0x27c2280
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::Map::EventStream::PlotPropertiesEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::PlotPropertiesEntry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::VisibilityEntry">> {
public:
    // XP2 declaration 0x27bd940
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::EventStream::VisibilityEntry & x);
    // XP2 declaration 0x27bffe0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27bfff0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27c0070
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::VisibilityEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27c0080
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::VisibilityEntry">> * pElement);
    // XP2 declaration 0x27c2940
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Map::EventStream::VisibilityEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::EventStream::VisibilityEntry">> * pNext;  // 0x18
    bool bDeleted;  // 0x20
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry">> {
public:
    // XP2 declaration 0x2815cd0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry & x);
    // XP2 declaration 0x2816120
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2816130
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x28161b0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x28161c0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry">> * pElement);
    // XP2 declaration 0x2816c70
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry">> * pNext;  // 0x28
    bool bDeleted;  // 0x30
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::ObjectPairing::EventStream::Entry">> {
public:
    // XP2 declaration 0x27c50c0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::ObjectPairing::EventStream::Entry & x);
    // XP2 declaration 0x27c54b0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::ObjectPairing::EventStream::Entry">> &&);
    // XP2 declaration 0x27c5530
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c5540
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27c55c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::ObjectPairing::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27c55d0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::ObjectPairing::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27c6100
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::ObjectPairing::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::ObjectPairing::EventStream::Entry">> * pNext;  // 0x18
    bool bDeleted;  // 0x20
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerEntry">> {
public:
    // XP2 declaration 0x27d2ed0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Player::EventStream::PlayerEntry & x);
    // XP2 declaration 0x27d2ee0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d3af0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerEntry">> &&);
    // XP2 declaration 0x27d3b80
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d3b90
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d3c10
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d3c20
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerEntry">> * pElement);
    // XP2 declaration 0x27d64e0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::Player::EventStream::PlayerEntry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerEntry">> * pNext;  // 0xa8
    bool bDeleted;  // 0xb0
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerInitializationEntry">> {
public:
    // XP2 declaration 0x27d2fc0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & x);
    // XP2 declaration 0x27d51d0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d51e0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d5260
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerInitializationEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d5270
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerInitializationEntry">> * pElement);
    // XP2 declaration 0x27d7260
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Player::EventStream::PlayerInitializationEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerInitializationEntry">> * pNext;  // 0x8
    bool bDeleted;  // 0x10
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerManagerEntry">> {
public:
    // XP2 declaration 0x27d2f60
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & x);
    // XP2 declaration 0x27d4a30
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d4a40
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d4ac0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerManagerEntry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d4ad0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerManagerEntry">> * pElement);
    // XP2 declaration 0x27d6ba0
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::Player::EventStream::PlayerManagerEntry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Player::EventStream::PlayerManagerEntry">> * pNext;  // 0x8
    bool bDeleted;  // 0x10
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerAi::EventStream::Entry">> {
public:
    // XP2 declaration 0x27c6d10
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerAi::EventStream::Entry & x);
    // XP2 declaration 0x27c6d20
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27c7550
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerAi::EventStream::Entry">> &&);
    // XP2 declaration 0x27c75e0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c75f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27c7670
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerAi::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27c7680
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerAi::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27c8a40
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerAi::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerAi::EventStream::Entry">> * pNext;  // 0xc8
    bool bDeleted;  // 0xd0
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerCulture::EventStream::Entry">> {
public:
    // XP2 declaration 0x27ccc50
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27cccb0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27cccc0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27ccd40
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerCulture::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27ccd50
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerCulture::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27cd700
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27cd8a0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerCulture::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerCulture::EventStream::Entry">> * pNext;  // 0x160
    bool bDeleted;  // 0x168
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerDiplomacy::EventStream::Entry">> {
public:
    // XP2 declaration 0x27cfbf0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & x);
    // XP2 declaration 0x27cfc00
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27cfff0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerDiplomacy::EventStream::Entry">> &&);
    // XP2 declaration 0x27d0080
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d0090
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d0110
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerDiplomacy::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d0120
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerDiplomacy::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27d0e30
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerDiplomacy::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerDiplomacy::EventStream::Entry">> * pNext;  // 0x1150
    bool bDeleted;  // 0x1158
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGovernors::EventStream::Entry">> {
public:
    // XP2 declaration 0x27d9450
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerGovernors::EventStream::Entry & x);
    // XP2 declaration 0x27d9460
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d9850
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGovernors::EventStream::Entry">> &&);
    // XP2 declaration 0x27d98d0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d98e0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d9960
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGovernors::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d9970
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGovernors::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27da810
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerGovernors::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGovernors::EventStream::Entry">> * pNext;  // 0x38
    bool bDeleted;  // 0x40
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry">> {
public:
    // XP2 declaration 0x27db7d0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27db830
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27db840
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27db8c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27db8d0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27dc2a0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27dc430
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry">> * pNext;  // 0x38
    bool bDeleted;  // 0x40
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerImprovements::EventStream::Entry">> {
public:
    // XP2 declaration 0x27dcfa0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerImprovements::EventStream::Entry & x);
    // XP2 declaration 0x27dcfb0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27dd3a0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerImprovements::EventStream::Entry">> &&);
    // XP2 declaration 0x27dd420
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27dd430
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27dd4b0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerImprovements::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27dd4c0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerImprovements::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27de010
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerImprovements::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerImprovements::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluence::EventStream::Entry">> {
public:
    // XP2 declaration 0x27e0a20
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerInfluence::EventStream::Entry & x);
    // XP2 declaration 0x27e0e00
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluence::EventStream::Entry">> &&);
    // XP2 declaration 0x27e0e90
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27e0ea0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27e0f20
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluence::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27e0f30
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluence::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27e1ac0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerInfluence::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluence::EventStream::Entry">> * pNext;  // 0x170
    bool bDeleted;  // 0x178
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluenceMap::EventStream::Entry">> {
public:
    // XP2 declaration 0x27df1b0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27df210
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27df220
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27df2a0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluenceMap::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27df2b0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluenceMap::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27dfc40
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27dfdd0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerInfluenceMap::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerInfluenceMap::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerReligion::EventStream::Entry">> {
public:
    // XP2 declaration 0x27e69d0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e6a30
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27e6a40
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27e6ac0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerReligion::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27e6ad0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerReligion::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27e74b0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e7640
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerReligion::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerReligion::EventStream::Entry">> * pNext;  // 0x98
    bool bDeleted;  // 0xa0
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerResources::EventStream::Entry">> {
public:
    // XP2 declaration 0x27e92b0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e9310
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27e9320
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27e93a0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerResources::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27e93b0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerResources::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27e9d40
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e9ed0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerResources::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerResources::EventStream::Entry">> * pNext;  // 0xf8
    bool bDeleted;  // 0x100
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerStats::EventStream::Entry">> {
public:
    // XP2 declaration 0x27eaef0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerStats::EventStream::Entry & x);
    // XP2 declaration 0x27eaf00
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27eb2f0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerStats::EventStream::Entry">> &&);
    // XP2 declaration 0x27eb380
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27eb390
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27eb410
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerStats::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27eb420
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerStats::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27ec030
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerStats::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerStats::EventStream::Entry">> * pNext;  // 0x98
    bool bDeleted;  // 0xa0
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTechs::EventStream::Entry">> {
public:
    // XP2 declaration 0x27edbb0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27edc10
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27edc20
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27edca0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTechs::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27edcb0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTechs::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27ee660
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ee800
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerTechs::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTechs::EventStream::Entry">> * pNext;  // 0x118
    bool bDeleted;  // 0x120
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTrade::EventStream::Entry">> {
public:
    // XP2 declaration 0x27ef4c0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerTrade::EventStream::Entry & x);
    // XP2 declaration 0x27ef4d0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ef8c0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTrade::EventStream::Entry">> &&);
    // XP2 declaration 0x27ef940
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27ef950
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27ef9d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTrade::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27ef9e0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTrade::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27f0590
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerTrade::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTrade::EventStream::Entry">> * pNext;  // 0x40
    bool bDeleted;  // 0x48
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTreasury::EventStream::Entry">> {
public:
    // XP2 declaration 0x27f1f80
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27f1fe0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27f1ff0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27f2070
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTreasury::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27f2080
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTreasury::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27f2aa0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27f2c40
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerTreasury::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerTreasury::EventStream::Entry">> * pNext;  // 0xe0
    bool bDeleted;  // 0xe8
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerWMDs::EventStream::Entry">> {
public:
    // XP2 declaration 0x27f67e0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerWMDs::EventStream::Entry & x);
    // XP2 declaration 0x27f67f0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27f6be0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerWMDs::EventStream::Entry">> &&);
    // XP2 declaration 0x27f6c60
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27f6c70
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27f6cf0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerWMDs::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27f6d00
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerWMDs::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27f7850
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::PlayerWMDs::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::PlayerWMDs::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Unit::EventStream::Entry">> {
public:
    // XP2 declaration 0x27ffb70
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Unit::EventStream::Entry & x);
    // XP2 declaration 0x27ffb80
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ffff0
    // DWARF: BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> &&);
    BlockAllocatorEventStreamNodePolicy(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Unit::EventStream::Entry">> &&);
    // XP2 declaration 0x2800080
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2800090
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2800110
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Unit::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2800120
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Unit::EventStream::Entry">> * pElement);
    // XP2 declaration 0x2800e90
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::Unit::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::Unit::EventStream::Entry">> * pNext;  // 0x128
    bool bDeleted;  // 0x130
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitAbility::EventStream::Entry">> {
public:
    // XP2 declaration 0x27fbaa0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27fbb00
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27fbb10
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27fbb90
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitAbility::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27fbba0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitAbility::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27fc530
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27fc6c0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::UnitAbility::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitAbility::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitArchaeology::EventStream::Entry">> {
public:
    // XP2 declaration 0x27fd680
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27fd6e0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27fd6f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27fd770
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitArchaeology::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x27fd780
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitArchaeology::EventStream::Entry">> * pElement);
    // XP2 declaration 0x27fe230
    bool ALLOC_GetDeleted() const;
private:
    GameCore::Cache::UnitArchaeology::EventStream::Entry data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitArchaeology::EventStream::Entry">> * pNext;  // 0x20
    bool bDeleted;  // 0x28
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitExperience::EventStream::Entry">> {
public:
    // XP2 declaration 0x2801f40
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2801fa0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2801fb0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2802030
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitExperience::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2802040
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitExperience::EventStream::Entry">> * pElement);
    // XP2 declaration 0x28029d0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2802b60
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::UnitExperience::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitExperience::EventStream::Entry">> * pNext;  // 0x38
    bool bDeleted;  // 0x40
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitGreatPerson::EventStream::Entry">> {
public:
    // XP2 declaration 0x2803d50
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2803db0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2803dc0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2803e40
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitGreatPerson::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2803e50
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitGreatPerson::EventStream::Entry">> * pElement);
    // XP2 declaration 0x28047e0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2804970
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::UnitGreatPerson::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitGreatPerson::EventStream::Entry">> * pNext;  // 0x28
    bool bDeleted;  // 0x30
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitRockBand::EventStream::Entry">> {
public:
    // XP2 declaration 0x2808a20
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2808a80
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2808a90
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2808b10
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitRockBand::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x2808b20
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitRockBand::EventStream::Entry">> * pElement);
    // XP2 declaration 0x28095e0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::UnitRockBand::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitRockBand::EventStream::Entry">> * pNext;  // 0x18
    bool bDeleted;  // 0x20
};

template<> class BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitTrade::EventStream::Entry">> {
public:
    // XP2 declaration 0x280a4f0
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x280a550
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x280a560
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x280a5e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * ALLOC_GetNext() const;
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitTrade::EventStream::Entry">> * ALLOC_GetNext() const;
    // XP2 declaration 0x280a5f0
    // DWARF: void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * pElement);
    void ALLOC_SetNext(BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitTrade::EventStream::Entry">> * pElement);
    // XP2 declaration 0x280b0b0
    bool ALLOC_GetDeleted() const;
private:
    xp2::Type<"GameCore::Cache::UnitTrade::EventStream::Entry"> data;  // 0x0
    BlockAllocatorEventStreamNodePolicy<xp2::Type<"GameCore::Cache::UnitTrade::EventStream::Entry">> * pNext;  // 0x18
    bool bDeleted;  // 0x20
};

} // namespace xp2::GameCore::Cache
