#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::AiGrandStrategic::EventStream::Entry */
    // XP2 declaration 0x2707de0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2707320
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::AiGrandStrategic::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::AiGrandStrategic::EventStream::Entry &&);
    GameCore::Cache::AiGrandStrategic::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * pNext;  // offset 0x98
    bool bDeleted;  // offset 0xa0
    // XP2 declaration 0x2707f70
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2707390
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2707380
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2707410
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2707450
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::City::EventStream::Entry */
    // XP2 declaration 0x27190f0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2717cf0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::City::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::City::EventStream::Entry &&);
    GameCore::Cache::City::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * pNext;  // offset 0x530
    bool bDeleted;  // offset 0x538
    // XP2 declaration 0x27192d0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2717d60
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2717d50
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2717de0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2717df0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::CityBuildQueue::EventStream::Entry */
    // XP2 declaration 0x270d490
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x270ca00
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::CityBuildQueue::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::CityBuildQueue::EventStream::Entry &&);
    GameCore::Cache::CityBuildQueue::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * pNext;  // offset 0x370
    bool bDeleted;  // offset 0x378
    // XP2 declaration 0x270d730
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x270ca70
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x270ca60
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x270caf0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x270cb00
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::CityBuildings::EventStream::Entry */
    // XP2 declaration 0x270fc50
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x270f1c0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::CityBuildings::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::CityBuildings::EventStream::Entry &&);
    GameCore::Cache::CityBuildings::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * pNext;  // offset 0x40
    bool bDeleted;  // offset 0x48
    // XP2 declaration 0x270fde0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x270f230
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x270f220
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x270f2b0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x270f2c0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::CityCitizens::EventStream::Entry */
    // XP2 declaration 0x2711a80
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2710ff0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::CityCitizens::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::CityCitizens::EventStream::Entry &&);
    GameCore::Cache::CityCitizens::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * pNext;  // offset 0x68
    bool bDeleted;  // offset 0x70
    // XP2 declaration 0x2711c10
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2711060
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2711050
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27110e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27110f0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::District::EventStream::Entry */
    // XP2 declaration 0x2726530
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27269f0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2726520
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::District::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::District::EventStream::Entry &&);
    GameCore::Cache::District::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * pNext;  // offset 0x58
    bool bDeleted;  // offset 0x60
    // XP2 declaration 0x2727b60
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2726a80
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2726a70
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2726b00
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2726b10
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> {
public:
    /* template argument T = GameCore::Cache::Emergency::EventStream::InstanceEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2729140
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Emergency::EventStream::InstanceEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Emergency::EventStream::InstanceEntry &&);
    GameCore::Cache::Emergency::EventStream::InstanceEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * pNext;  // offset 0x8
    bool bDeleted;  // offset 0x10
    // XP2 declaration 0x272c030
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2729bc0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2729bb0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2729c40
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2729c50
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> {
public:
    /* template argument T = GameCore::Cache::Emergency::EventStream::ManagerEntry */
    // XP2 declaration 0x27291c0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x272a310
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27291b0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Emergency::EventStream::ManagerEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Emergency::EventStream::ManagerEntry &&);
    GameCore::Cache::Emergency::EventStream::ManagerEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * pNext;  // offset 0x30
    bool bDeleted;  // offset 0x38
    // XP2 declaration 0x272c710
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x272a3a0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x272a390
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x272a420
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x272a430
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273e1b0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry &&);
    GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * pNext;  // offset 0x10
    bool bDeleted;  // offset 0x18
    // XP2 declaration 0x27405e0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27405f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2743700
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2743780
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2740600
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273dfb0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry &&);
    GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * pNext;  // offset 0x38
    bool bDeleted;  // offset 0x40
    // XP2 declaration 0x27457a0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2741ae0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2741ad0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2741b60
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2741b70
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Climate::EventStream::DroughtEntry */
    // XP2 declaration 0x273e140
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2743090
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273e130
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::DroughtEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::DroughtEntry &&);
    GameCore::Cache::Game::Climate::EventStream::DroughtEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * pNext;  // offset 0x58
    bool bDeleted;  // offset 0x60
    // XP2 declaration 0x273fc00
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x273fc10
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2743100
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2743180
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x273fc20
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Climate::EventStream::OneOffEntry */
    // XP2 declaration 0x273e230
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2743c50
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273e220
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::OneOffEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::OneOffEntry &&);
    GameCore::Cache::Game::Climate::EventStream::OneOffEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * pNext;  // offset 0x48
    bool bDeleted;  // offset 0x50
    // XP2 declaration 0x2740fe0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2740ff0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2743cc0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2743d40
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2741000
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry */
    // XP2 declaration 0x2742230
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273e030
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &&);
    GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x2745e60
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27422c0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27422b0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2742340
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2742350
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Climate::EventStream::StormEntry */
    // XP2 declaration 0x273e0b0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2742a50
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x273e0a0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Climate::EventStream::StormEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Climate::EventStream::StormEntry &&);
    GameCore::Cache::Game::Climate::EventStream::StormEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * pNext;  // offset 0x78
    bool bDeleted;  // offset 0x80
    // XP2 declaration 0x273f200
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x273f210
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2742ac0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2742b40
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x273f220
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::Game::Economic::EventStream::Entry */
    // XP2 declaration 0x27490a0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Economic::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Economic::EventStream::Entry &&);
    GameCore::Cache::Game::Economic::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * pNext;  // offset 0x8
    bool bDeleted;  // offset 0x10
    // XP2 declaration 0x2749c50
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2749110
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2749100
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2749190
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27491a0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> {
public:
    /* template argument T = GameCore::Cache::Game::EventStream::GameEntry */
    // XP2 declaration 0x2751110
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x274fce0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::EventStream::GameEntry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::EventStream::GameEntry &&);
    GameCore::Cache::Game::EventStream::GameEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * pNext;  // offset 0x68
    bool bDeleted;  // offset 0x70
    // XP2 declaration 0x2751470
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x274fd50
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x274fd40
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x274fdd0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x274fde0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> {
public:
    /* template argument T = GameCore::Cache::Game::EventStream::GamePauseEntry */
    // XP2 declaration 0x27504f0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::EventStream::GamePauseEntry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::EventStream::GamePauseEntry &&);
    GameCore::Cache::Game::EventStream::GamePauseEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * pNext;  // offset 0x8
    bool bDeleted;  // offset 0x10
    // XP2 declaration 0x2751b30
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2750560
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2750550
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27505e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27505f0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Fallout::EventStream::FalloutEntry */
    // XP2 declaration 0x2753c40
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Fallout::EventStream::FalloutEntry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Fallout::EventStream::FalloutEntry &&);
    GameCore::Cache::Game::Fallout::EventStream::FalloutEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * pNext;  // offset 0x10
    bool bDeleted;  // offset 0x18
    // XP2 declaration 0x2755360
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2753cb0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2753ca0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2753d30
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2753d40
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> {
public:
    /* template argument T = GameCore::Cache::Game::Fallout::EventStream::ReactorEntry */
    // XP2 declaration 0x2754440
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Game::Fallout::EventStream::ReactorEntry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Game::Fallout::EventStream::ReactorEntry &&);
    GameCore::Cache::Game::Fallout::EventStream::ReactorEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * pNext;  // offset 0x8
    bool bDeleted;  // offset 0x10
    // XP2 declaration 0x2755a20
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27544b0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27544a0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2754530
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2754540
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::GameEras::EventStream::Entry */
    // XP2 declaration 0x274e620
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x274db90
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameEras::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameEras::EventStream::Entry &&);
    GameCore::Cache::GameEras::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * pNext;  // offset 0x9120
    bool bDeleted;  // offset 0x9128
    // XP2 declaration 0x274e7b0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x274dc00
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x274dbf0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x274dc80
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x274dc90
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::GameGreatPeople::EventStream::Entry */
    // XP2 declaration 0x275a380
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27598f0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameGreatPeople::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameGreatPeople::EventStream::Entry &&);
    GameCore::Cache::GameGreatPeople::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * pNext;  // offset 0x40
    bool bDeleted;  // offset 0x48
    // XP2 declaration 0x275a510
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2759960
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2759950
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27599e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27599f0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::GameHeroesManager::EventStream::Entry */
    // XP2 declaration 0x275d620
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x275cb90
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameHeroesManager::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameHeroesManager::EventStream::Entry &&);
    GameCore::Cache::GameHeroesManager::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * pNext;  // offset 0x40
    bool bDeleted;  // offset 0x48
    // XP2 declaration 0x275d7b0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x275cc00
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x275cbf0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x275cc80
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x275cc90
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> {
public:
    /* template argument T = GameCore::Cache::GameHistoryManager::EventStream::MomentEntry */
    // XP2 declaration 0x2761d30
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2760ef0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameHistoryManager::EventStream::MomentEntry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameHistoryManager::EventStream::MomentEntry &&);
    GameCore::Cache::GameHistoryManager::EventStream::MomentEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * pNext;  // offset 0x50
    bool bDeleted;  // offset 0x58
    // XP2 declaration 0x27625a0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2760f60
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2760f50
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2760fe0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2760ff0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> {
public:
    /* template argument T = GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry */
    // XP2 declaration 0x2761b20
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27606e0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry &&);
    GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x2761ec0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2760750
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2760740
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27607d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27607e0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::GameNationalParks::EventStream::Entry */
    // XP2 declaration 0x27665b0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2765b20
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameNationalParks::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameNationalParks::EventStream::Entry &&);
    GameCore::Cache::GameNationalParks::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x2766740
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2765b90
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2765b80
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2765c10
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2765c20
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::GameReligion::EventStream::Entry */
    // XP2 declaration 0x27697a0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2768d10
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameReligion::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameReligion::EventStream::Entry &&);
    GameCore::Cache::GameReligion::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x2769930
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2768d80
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2768d70
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2768e00
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2768e10
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::GameVictory::EventStream::Entry */
    // XP2 declaration 0x276c530
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x276baa0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::GameVictory::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::GameVictory::EventStream::Entry &&);
    GameCore::Cache::GameVictory::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * pNext;  // offset 0x18
    bool bDeleted;  // offset 0x20
    // XP2 declaration 0x276c6c0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x276bb10
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x276bb00
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x276bb90
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x276bba0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> {
public:
    /* template argument T = GameCore::Cache::Map::EventStream::PlotAppealEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::EventStream::PlotAppealEntry &);
    // XP2 declaration 0x27bd9a0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotAppealEntry && x);
    GameCore::Cache::Map::EventStream::PlotAppealEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * pNext;  // offset 0x10
    bool bDeleted;  // offset 0x18
    // XP2 declaration 0x27be5e0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27be5f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27c0770
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c07f0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27be600
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> {
public:
    /* template argument T = GameCore::Cache::Map::EventStream::PlotEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27bd7e0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::EventStream::PlotEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotEntry &&);
    GameCore::Cache::Map::EventStream::PlotEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * pNext;  // offset 0x48
    bool bDeleted;  // offset 0x50
    // XP2 declaration 0x27c1ba0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27bf060
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27bf050
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27bf0e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27bf0f0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> {
public:
    /* template argument T = GameCore::Cache::Map::EventStream::PlotPropertiesEntry */
    // XP2 declaration 0x27bd870
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27bf7b0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry &);
    // XP2 declaration 0x27bd860
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && x);
    GameCore::Cache::Map::EventStream::PlotPropertiesEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x27c2280
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27bf840
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27bf830
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27bf8c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27bf8d0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> {
public:
    /* template argument T = GameCore::Cache::Map::EventStream::VisibilityEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27bd940
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::EventStream::VisibilityEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::EventStream::VisibilityEntry &&);
    GameCore::Cache::Map::EventStream::VisibilityEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * pNext;  // offset 0x18
    bool bDeleted;  // offset 0x20
    // XP2 declaration 0x27c2940
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27bfff0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27bffe0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c0070
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27c0080
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> {
public:
    /* template argument T = GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2815cd0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry &&);
    GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * pNext;  // offset 0x28
    bool bDeleted;  // offset 0x30
    // XP2 declaration 0x2816c70
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2816130
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2816120
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x28161b0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x28161c0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::ObjectPairing::EventStream::Entry */
    // XP2 declaration 0x27c54b0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27c50c0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::ObjectPairing::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::ObjectPairing::EventStream::Entry &&);
    GameCore::Cache::ObjectPairing::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * pNext;  // offset 0x18
    bool bDeleted;  // offset 0x20
    // XP2 declaration 0x27c6100
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27c5540
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27c5530
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c55c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27c55d0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> {
public:
    /* template argument T = GameCore::Cache::Player::EventStream::PlayerEntry */
    // XP2 declaration 0x27d2ee0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d3af0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d2ed0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Player::EventStream::PlayerEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Player::EventStream::PlayerEntry &&);
    GameCore::Cache::Player::EventStream::PlayerEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * pNext;  // offset 0xa8
    bool bDeleted;  // offset 0xb0
    // XP2 declaration 0x27d64e0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27d3b90
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d3b80
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d3c10
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d3c20
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> {
public:
    /* template argument T = GameCore::Cache::Player::EventStream::PlayerInitializationEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d2fc0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Player::EventStream::PlayerInitializationEntry &&);
    GameCore::Cache::Player::EventStream::PlayerInitializationEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * pNext;  // offset 0x8
    bool bDeleted;  // offset 0x10
    // XP2 declaration 0x27d7260
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27d51e0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d51d0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d5260
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d5270
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> {
public:
    /* template argument T = GameCore::Cache::Player::EventStream::PlayerManagerEntry */
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d2f60
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Player::EventStream::PlayerManagerEntry &&);
    GameCore::Cache::Player::EventStream::PlayerManagerEntry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * pNext;  // offset 0x8
    bool bDeleted;  // offset 0x10
    // XP2 declaration 0x27d6ba0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27d4a40
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d4a30
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d4ac0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d4ad0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerAi::EventStream::Entry */
    // XP2 declaration 0x27c6d20
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27c7550
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27c6d10
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerAi::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerAi::EventStream::Entry &&);
    GameCore::Cache::PlayerAi::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * pNext;  // offset 0xc8
    bool bDeleted;  // offset 0xd0
    // XP2 declaration 0x27c8a40
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27c75f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27c75e0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27c7670
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27c7680
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerCulture::EventStream::Entry */
    // XP2 declaration 0x27cd700
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ccc50
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerCulture::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerCulture::EventStream::Entry &&);
    GameCore::Cache::PlayerCulture::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * pNext;  // offset 0x160
    bool bDeleted;  // offset 0x168
    // XP2 declaration 0x27cd8a0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27cccc0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27cccb0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27ccd40
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27ccd50
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerDiplomacy::EventStream::Entry */
    // XP2 declaration 0x27cfc00
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27cfff0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27cfbf0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerDiplomacy::EventStream::Entry &&);
    GameCore::Cache::PlayerDiplomacy::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * pNext;  // offset 0x1150
    bool bDeleted;  // offset 0x1158
    // XP2 declaration 0x27d0e30
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27d0090
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d0080
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d0110
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d0120
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerGovernors::EventStream::Entry */
    // XP2 declaration 0x27d9460
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d9850
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27d9450
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerGovernors::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerGovernors::EventStream::Entry &&);
    GameCore::Cache::PlayerGovernors::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * pNext;  // offset 0x38
    bool bDeleted;  // offset 0x40
    // XP2 declaration 0x27da810
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27d98e0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27d98d0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27d9960
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27d9970
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry */
    // XP2 declaration 0x27dc2a0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27db7d0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry &&);
    GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * pNext;  // offset 0x38
    bool bDeleted;  // offset 0x40
    // XP2 declaration 0x27dc430
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27db840
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27db830
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27db8c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27db8d0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerImprovements::EventStream::Entry */
    // XP2 declaration 0x27dcfb0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27dd3a0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27dcfa0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerImprovements::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerImprovements::EventStream::Entry &&);
    GameCore::Cache::PlayerImprovements::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x27de010
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27dd430
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27dd420
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27dd4b0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27dd4c0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerInfluence::EventStream::Entry */
    // XP2 declaration 0x27e0e00
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e0a20
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerInfluence::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerInfluence::EventStream::Entry &&);
    GameCore::Cache::PlayerInfluence::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * pNext;  // offset 0x170
    bool bDeleted;  // offset 0x178
    // XP2 declaration 0x27e1ac0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27e0ea0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27e0e90
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27e0f20
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27e0f30
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerInfluenceMap::EventStream::Entry */
    // XP2 declaration 0x27dfc40
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27df1b0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerInfluenceMap::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerInfluenceMap::EventStream::Entry &&);
    GameCore::Cache::PlayerInfluenceMap::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x27dfdd0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27df220
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27df210
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27df2a0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27df2b0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerReligion::EventStream::Entry */
    // XP2 declaration 0x27e74b0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e69d0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerReligion::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerReligion::EventStream::Entry &&);
    GameCore::Cache::PlayerReligion::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * pNext;  // offset 0x98
    bool bDeleted;  // offset 0xa0
    // XP2 declaration 0x27e7640
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27e6a40
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27e6a30
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27e6ac0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27e6ad0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerResources::EventStream::Entry */
    // XP2 declaration 0x27e9d40
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27e92b0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerResources::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerResources::EventStream::Entry &&);
    GameCore::Cache::PlayerResources::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * pNext;  // offset 0xf8
    bool bDeleted;  // offset 0x100
    // XP2 declaration 0x27e9ed0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27e9320
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27e9310
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27e93a0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27e93b0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerStats::EventStream::Entry */
    // XP2 declaration 0x27eaf00
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27eb2f0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27eaef0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerStats::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerStats::EventStream::Entry &&);
    GameCore::Cache::PlayerStats::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * pNext;  // offset 0x98
    bool bDeleted;  // offset 0xa0
    // XP2 declaration 0x27ec030
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27eb390
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27eb380
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27eb410
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27eb420
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerTechs::EventStream::Entry */
    // XP2 declaration 0x27ee660
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27edbb0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerTechs::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerTechs::EventStream::Entry &&);
    GameCore::Cache::PlayerTechs::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * pNext;  // offset 0x118
    bool bDeleted;  // offset 0x120
    // XP2 declaration 0x27ee800
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27edc20
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27edc10
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27edca0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27edcb0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerTrade::EventStream::Entry */
    // XP2 declaration 0x27ef4d0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ef8c0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ef4c0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerTrade::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerTrade::EventStream::Entry &&);
    GameCore::Cache::PlayerTrade::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * pNext;  // offset 0x40
    bool bDeleted;  // offset 0x48
    // XP2 declaration 0x27f0590
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27ef950
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27ef940
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27ef9d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27ef9e0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerTreasury::EventStream::Entry */
    // XP2 declaration 0x27f2aa0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27f1f80
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerTreasury::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerTreasury::EventStream::Entry &&);
    GameCore::Cache::PlayerTreasury::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * pNext;  // offset 0xe0
    bool bDeleted;  // offset 0xe8
    // XP2 declaration 0x27f2c40
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27f1ff0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27f1fe0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27f2070
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27f2080
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::PlayerWMDs::EventStream::Entry */
    // XP2 declaration 0x27f67f0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27f6be0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27f67e0
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::PlayerWMDs::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::PlayerWMDs::EventStream::Entry &&);
    GameCore::Cache::PlayerWMDs::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x27f7850
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27f6c70
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27f6c60
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27f6cf0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27f6d00
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::Unit::EventStream::Entry */
    // XP2 declaration 0x27ffb80
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ffff0
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> &&);
    // No separate body
    BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27ffb70
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::Unit::EventStream::Entry & x);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::Unit::EventStream::Entry &&);
    GameCore::Cache::Unit::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * pNext;  // offset 0x128
    bool bDeleted;  // offset 0x130
    // XP2 declaration 0x2800e90
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2800090
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2800080
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2800110
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2800120
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::UnitAbility::EventStream::Entry */
    // XP2 declaration 0x27fc530
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x27fbaa0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::UnitAbility::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::UnitAbility::EventStream::Entry &&);
    GameCore::Cache::UnitAbility::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x27fc6c0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27fbb10
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27fbb00
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27fbb90
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27fbba0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::UnitArchaeology::EventStream::Entry */
    // XP2 declaration 0x27fd680
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::UnitArchaeology::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::UnitArchaeology::EventStream::Entry &&);
    GameCore::Cache::UnitArchaeology::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * pNext;  // offset 0x20
    bool bDeleted;  // offset 0x28
    // XP2 declaration 0x27fe230
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x27fd6f0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x27fd6e0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x27fd770
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x27fd780
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::UnitExperience::EventStream::Entry */
    // XP2 declaration 0x28029d0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2801f40
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::UnitExperience::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::UnitExperience::EventStream::Entry &&);
    GameCore::Cache::UnitExperience::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * pNext;  // offset 0x38
    bool bDeleted;  // offset 0x40
    // XP2 declaration 0x2802b60
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2801fb0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2801fa0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2802030
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2802040
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::UnitGreatPerson::EventStream::Entry */
    // XP2 declaration 0x28047e0
    ~BlockAllocatorEventStreamNodePolicy();
    // XP2 declaration 0x2803d50
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::UnitGreatPerson::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::UnitGreatPerson::EventStream::Entry &&);
    GameCore::Cache::UnitGreatPerson::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * pNext;  // offset 0x28
    bool bDeleted;  // offset 0x30
    // XP2 declaration 0x2804970
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2803dc0
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2803db0
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2803e40
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2803e50
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::UnitRockBand::EventStream::Entry */
    // XP2 declaration 0x2808a20
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::UnitRockBand::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::UnitRockBand::EventStream::Entry &&);
    GameCore::Cache::UnitRockBand::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * pNext;  // offset 0x18
    bool bDeleted;  // offset 0x20
    // XP2 declaration 0x28095e0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x2808a90
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x2808a80
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x2808b10
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x2808b20
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>
namespace GameCore::Cache {
struct BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> {
public:
    /* template argument T = GameCore::Cache::UnitTrade::EventStream::Entry */
    // XP2 declaration 0x280a4f0
    BlockAllocatorEventStreamNodePolicy();
    // No separate body
    BlockAllocatorEventStreamNodePolicy(const GameCore::Cache::UnitTrade::EventStream::Entry &);
    // No separate body
    BlockAllocatorEventStreamNodePolicy(GameCore::Cache::UnitTrade::EventStream::Entry &&);
    GameCore::Cache::UnitTrade::EventStream::Entry data;  // offset 0x0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * pNext;  // offset 0x18
    bool bDeleted;  // offset 0x20
    // XP2 declaration 0x280b0b0
    bool ALLOC_GetDeleted() const;
    // XP2 declaration 0x280a560
    void ALLOC_SetDeleted(bool bDel);
    // XP2 declaration 0x280a550
    void ALLOC_InitializeBlockElement();
    // XP2 declaration 0x280a5e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * ALLOC_GetNext() const;
    // XP2 declaration 0x280a5f0
    void ALLOC_SetNext(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * pElement);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 2688 */
public:
    // XP2 declaration 0x2706d60
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2706d00
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> &&);
    // XP2 declaration 0x2706e20
    KeyType Alloc();
    // XP2 declaration 0x2706e90
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2706de0
    uint size() const;
    // XP2 declaration 0x2706df0
    uint capacity() const;
    // XP2 declaration 0x2706f20
    void clear();
    // XP2 declaration 0x2706da0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2706e00
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2706e10
    uint max_allocated() const;
    // XP2 declaration 0x2707c40
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2707c20
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::THIS_TYPE &);
    // XP2 declaration 0x2706e70
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2707c80
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27072a0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 21504 */
public:
    // XP2 declaration 0x2717830
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27177d0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> &&);
    // XP2 declaration 0x27178c0
    KeyType Alloc();
    // XP2 declaration 0x2717940
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2717880
    uint size() const;
    // XP2 declaration 0x2717890
    uint capacity() const;
    // XP2 declaration 0x27179d0
    void clear();
    // XP2 declaration 0x2717870
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27178a0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27178b0
    uint max_allocated() const;
    // XP2 declaration 0x2718f50
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2718f30
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::THIS_TYPE &);
    // XP2 declaration 0x2717910
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2718f90
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2717c70
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21512, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 14336 */
public:
    // XP2 declaration 0x270c560
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x270c500
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> &&);
    // XP2 declaration 0x270c5f0
    KeyType Alloc();
    // XP2 declaration 0x270c660
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x270c5b0
    uint size() const;
    // XP2 declaration 0x270c5c0
    uint capacity() const;
    // XP2 declaration 0x270c6f0
    void clear();
    // XP2 declaration 0x270c5a0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x270c5d0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x270c5e0
    uint max_allocated() const;
    // XP2 declaration 0x270d2f0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x270d2d0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::THIS_TYPE &);
    // XP2 declaration 0x270c640
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x270d330
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x270c980
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14344, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1280 */
public:
    // XP2 declaration 0x270ed20
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x270ecc0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> &&);
    // XP2 declaration 0x270edb0
    KeyType Alloc();
    // XP2 declaration 0x270ee20
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x270ed70
    uint size() const;
    // XP2 declaration 0x270ed80
    uint capacity() const;
    // XP2 declaration 0x270eeb0
    void clear();
    // XP2 declaration 0x270ed60
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x270ed90
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x270eda0
    uint max_allocated() const;
    // XP2 declaration 0x270fab0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x270fa90
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::THIS_TYPE &);
    // XP2 declaration 0x270ee00
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x270faf0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x270f140
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1920 */
public:
    // XP2 declaration 0x2710b50
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2710af0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> &&);
    // XP2 declaration 0x2710be0
    KeyType Alloc();
    // XP2 declaration 0x2710c50
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2710ba0
    uint size() const;
    // XP2 declaration 0x2710bb0
    uint capacity() const;
    // XP2 declaration 0x2710ce0
    void clear();
    // XP2 declaration 0x2710b90
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2710bc0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2710bd0
    uint max_allocated() const;
    // XP2 declaration 0x27118e0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27118c0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::THIS_TYPE &);
    // XP2 declaration 0x2710c30
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2711920
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2710f70
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1664 */
public:
    // XP2 declaration 0x2726420
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27263c0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> &);
    // XP2 declaration 0x27264d0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x2726550
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2726470
    uint size() const;
    // XP2 declaration 0x2726480
    uint capacity() const;
    // XP2 declaration 0x2726610
    void clear();
    // XP2 declaration 0x2726460
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2726490
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27264a0
    uint max_allocated() const;
    // XP2 declaration 0x2727850
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2727830
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::THIS_TYPE &);
    // XP2 declaration 0x2726590
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2727890
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2726970
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> */
    /* template argument BLOCK_SIZE = 384 */
public:
    // XP2 declaration 0x2728f90
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2728f30
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> &);
    // XP2 declaration 0x27290f0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27291e0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2729070
    uint size() const;
    // XP2 declaration 0x2729080
    uint capacity() const;
    // XP2 declaration 0x2729350
    void clear();
    // XP2 declaration 0x2729050
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2729090
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27290a0
    uint max_allocated() const;
    // XP2 declaration 0x272bb70
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x272bb50
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::THIS_TYPE &);
    // XP2 declaration 0x2729220
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x272bbb0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2729ae0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> */
    /* template argument BLOCK_SIZE = 1024 */
public:
    // XP2 declaration 0x2729010
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2728fb0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> &);
    // XP2 declaration 0x2729160
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x2729240
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27290b0
    uint size() const;
    // XP2 declaration 0x27290c0
    uint capacity() const;
    // XP2 declaration 0x27293e0
    void clear();
    // XP2 declaration 0x2729060
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27290d0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27290e0
    uint max_allocated() const;
    // XP2 declaration 0x272bd40
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x272bd20
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::THIS_TYPE &);
    // XP2 declaration 0x2729280
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x272bd80
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x272a290
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1032, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> */
    /* template argument BLOCK_SIZE = 512 */
public:
    // XP2 declaration 0x273dcb0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x273dc50
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> &);
    // XP2 declaration 0x273e160
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x273e3e0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x273ded0
    uint size() const;
    // XP2 declaration 0x273dee0
    uint capacity() const;
    // XP2 declaration 0x2740420
    void clear();
    // XP2 declaration 0x273ddb0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x273def0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x273df00
    uint max_allocated() const;
    // XP2 declaration 0x27453c0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27453a0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::THIS_TYPE &);
    // XP2 declaration 0x273e420
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2745400
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2743640
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> */
    /* template argument BLOCK_SIZE = 1152 */
public:
    // XP2 declaration 0x273dab0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x273da50
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> &);
    // XP2 declaration 0x273df60
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x273e250
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x273ddd0
    uint size() const;
    // XP2 declaration 0x273dde0
    uint capacity() const;
    // XP2 declaration 0x273e680
    void clear();
    // XP2 declaration 0x273dd70
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x273ddf0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x273de00
    uint max_allocated() const;
    // XP2 declaration 0x2744d20
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2744d00
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::THIS_TYPE &);
    // XP2 declaration 0x273e290
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2744d60
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2741a00
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> */
    /* template argument BLOCK_SIZE = 1664 */
public:
    // XP2 declaration 0x273dc30
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x273dbd0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> &);
    // XP2 declaration 0x273e0e0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x273e380
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x273de90
    uint size() const;
    // XP2 declaration 0x273dea0
    uint capacity() const;
    // XP2 declaration 0x273fa20
    void clear();
    // XP2 declaration 0x273dda0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x273deb0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x273dec0
    uint max_allocated() const;
    // XP2 declaration 0x2745240
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2745220
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::THIS_TYPE &);
    // XP2 declaration 0x273e3c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2745280
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2743010
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1672, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> */
    /* template argument BLOCK_SIZE = 1408 */
public:
    // XP2 declaration 0x273dd30
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x273dcd0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> &);
    // XP2 declaration 0x273e1d0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x273e440
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x273df10
    uint size() const;
    // XP2 declaration 0x273df20
    uint capacity() const;
    // XP2 declaration 0x2740e00
    void clear();
    // XP2 declaration 0x273ddc0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x273df30
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x273df40
    uint max_allocated() const;
    // XP2 declaration 0x2745520
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2745500
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::THIS_TYPE &);
    // XP2 declaration 0x273e480
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2745560
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2743bd0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x273db30
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x273dad0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> &);
    // XP2 declaration 0x273dfe0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x273e2c0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x273de10
    uint size() const;
    // XP2 declaration 0x273de20
    uint capacity() const;
    // XP2 declaration 0x273e710
    void clear();
    // XP2 declaration 0x273dd80
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x273de30
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x273de40
    uint max_allocated() const;
    // XP2 declaration 0x2744ef0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2744ed0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x273e300
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2744f30
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27421b0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> */
    /* template argument BLOCK_SIZE = 2176 */
public:
    // XP2 declaration 0x273dbb0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x273db50
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> &);
    // XP2 declaration 0x273e050
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x273e320
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x273de50
    uint size() const;
    // XP2 declaration 0x273de60
    uint capacity() const;
    // XP2 declaration 0x273f020
    void clear();
    // XP2 declaration 0x273dd90
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x273de70
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x273de80
    uint max_allocated() const;
    // XP2 declaration 0x27450c0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27450a0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::THIS_TYPE &);
    // XP2 declaration 0x273e360
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2745100
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27429d0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2184, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 384 */
public:
    // XP2 declaration 0x2748bf0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2748b90
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> &&);
    // XP2 declaration 0x2748c80
    KeyType Alloc();
    // XP2 declaration 0x2748cf0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2748c40
    uint size() const;
    // XP2 declaration 0x2748c50
    uint capacity() const;
    // XP2 declaration 0x2748d90
    void clear();
    // XP2 declaration 0x2748c30
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2748c60
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2748c70
    uint max_allocated() const;
    // XP2 declaration 0x2749980
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2749960
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::THIS_TYPE &);
    // XP2 declaration 0x2748cd0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27499c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2749020
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> */
    /* template argument BLOCK_SIZE = 1920 */
public:
    // XP2 declaration 0x274f440
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x274f3e0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> &&);
    // XP2 declaration 0x274f5a0
    KeyType Alloc();
    // XP2 declaration 0x274f680
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x274f520
    uint size() const;
    // XP2 declaration 0x274f530
    uint capacity() const;
    // XP2 declaration 0x274f7a0
    void clear();
    // XP2 declaration 0x274f500
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x274f540
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x274f550
    uint max_allocated() const;
    // XP2 declaration 0x2750f70
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2750f50
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::THIS_TYPE &);
    // XP2 declaration 0x274f5f0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2750fb0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x274fc60
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1928, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> */
    /* template argument BLOCK_SIZE = 384 */
public:
    // XP2 declaration 0x274f4c0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x274f460
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> &&);
    // XP2 declaration 0x274f610
    KeyType Alloc();
    // XP2 declaration 0x274f6c0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x274f560
    uint size() const;
    // XP2 declaration 0x274f570
    uint capacity() const;
    // XP2 declaration 0x274f830
    void clear();
    // XP2 declaration 0x274f510
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x274f580
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x274f590
    uint max_allocated() const;
    // XP2 declaration 0x2751180
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2751160
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::THIS_TYPE &);
    // XP2 declaration 0x274f660
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27511c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2750470
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> */
    /* template argument BLOCK_SIZE = 512 */
public:
    // XP2 declaration 0x2753390
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2753330
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> &&);
    // XP2 declaration 0x27534f0
    KeyType Alloc();
    // XP2 declaration 0x27535d0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2753470
    uint size() const;
    // XP2 declaration 0x2753480
    uint capacity() const;
    // XP2 declaration 0x2753700
    void clear();
    // XP2 declaration 0x2753450
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2753490
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27534a0
    uint max_allocated() const;
    // XP2 declaration 0x2754ec0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2754ea0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::THIS_TYPE &);
    // XP2 declaration 0x2753540
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2754f00
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2753bc0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> */
    /* template argument BLOCK_SIZE = 384 */
public:
    // XP2 declaration 0x2753410
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27533b0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> &&);
    // XP2 declaration 0x2753560
    KeyType Alloc();
    // XP2 declaration 0x2753620
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27534b0
    uint size() const;
    // XP2 declaration 0x27534c0
    uint capacity() const;
    // XP2 declaration 0x2753790
    void clear();
    // XP2 declaration 0x2753460
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27534d0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27534e0
    uint max_allocated() const;
    // XP2 declaration 0x2755090
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2755070
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::THIS_TYPE &);
    // XP2 declaration 0x27535b0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27550d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27543c0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 74336 */
public:
    // XP2 declaration 0x274d6e0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x274d680
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> &&);
    // XP2 declaration 0x274d770
    KeyType Alloc();
    // XP2 declaration 0x274d7e0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x274d730
    uint size() const;
    // XP2 declaration 0x274d740
    uint capacity() const;
    // XP2 declaration 0x274d880
    void clear();
    // XP2 declaration 0x274d720
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x274d750
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x274d760
    uint max_allocated() const;
    // XP2 declaration 0x274e480
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x274e460
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::THIS_TYPE &);
    // XP2 declaration 0x274d7c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x274e4c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x274db10
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74344, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1280 */
public:
    // XP2 declaration 0x2759440
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27593e0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> &&);
    // XP2 declaration 0x27594d0
    KeyType Alloc();
    // XP2 declaration 0x2759540
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2759490
    uint size() const;
    // XP2 declaration 0x27594a0
    uint capacity() const;
    // XP2 declaration 0x27595e0
    void clear();
    // XP2 declaration 0x2759480
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27594b0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27594c0
    uint max_allocated() const;
    // XP2 declaration 0x275a1e0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x275a1c0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::THIS_TYPE &);
    // XP2 declaration 0x2759520
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x275a220
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2759870
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1280 */
public:
    // XP2 declaration 0x275c6e0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x275c680
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> &&);
    // XP2 declaration 0x275c770
    KeyType Alloc();
    // XP2 declaration 0x275c7e0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x275c730
    uint size() const;
    // XP2 declaration 0x275c740
    uint capacity() const;
    // XP2 declaration 0x275c880
    void clear();
    // XP2 declaration 0x275c720
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x275c750
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x275c760
    uint max_allocated() const;
    // XP2 declaration 0x275d480
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x275d460
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::THIS_TYPE &);
    // XP2 declaration 0x275c7c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x275d4c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x275cb10
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> */
    /* template argument BLOCK_SIZE = 1536 */
public:
    // XP2 declaration 0x275feb0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x275fe50
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> &&);
    // XP2 declaration 0x2760000
    KeyType Alloc();
    // XP2 declaration 0x27600c0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x275ff50
    uint size() const;
    // XP2 declaration 0x275ff60
    uint capacity() const;
    // XP2 declaration 0x2760230
    void clear();
    // XP2 declaration 0x275ff00
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x275ff70
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x275ff80
    uint max_allocated() const;
    // XP2 declaration 0x2761b90
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2761b70
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::THIS_TYPE &);
    // XP2 declaration 0x2760050
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2761bd0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2760e70
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1544, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x275fe30
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x275fdd0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> &&);
    // XP2 declaration 0x275ff90
    KeyType Alloc();
    // XP2 declaration 0x2760070
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x275ff10
    uint size() const;
    // XP2 declaration 0x275ff20
    uint capacity() const;
    // XP2 declaration 0x27601a0
    void clear();
    // XP2 declaration 0x275fef0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x275ff30
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x275ff40
    uint max_allocated() const;
    // XP2 declaration 0x2761980
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2761960
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x275ffe0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27619c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2760660
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x2765670
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2765610
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> &&);
    // XP2 declaration 0x2765700
    KeyType Alloc();
    // XP2 declaration 0x2765770
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27656c0
    uint size() const;
    // XP2 declaration 0x27656d0
    uint capacity() const;
    // XP2 declaration 0x2765810
    void clear();
    // XP2 declaration 0x27656b0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27656e0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27656f0
    uint max_allocated() const;
    // XP2 declaration 0x2766410
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27663f0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x2765750
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2766450
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2765aa0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x2768860
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2768800
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> &&);
    // XP2 declaration 0x27688f0
    KeyType Alloc();
    // XP2 declaration 0x2768960
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27688b0
    uint size() const;
    // XP2 declaration 0x27688c0
    uint capacity() const;
    // XP2 declaration 0x2768a00
    void clear();
    // XP2 declaration 0x27688a0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27688d0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27688e0
    uint max_allocated() const;
    // XP2 declaration 0x2769600
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27695e0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x2768940
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2769640
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2768c90
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 640 */
public:
    // XP2 declaration 0x276b5f0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x276b590
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> &&);
    // XP2 declaration 0x276b680
    KeyType Alloc();
    // XP2 declaration 0x276b6f0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x276b640
    uint size() const;
    // XP2 declaration 0x276b650
    uint capacity() const;
    // XP2 declaration 0x276b790
    void clear();
    // XP2 declaration 0x276b630
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x276b660
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x276b670
    uint max_allocated() const;
    // XP2 declaration 0x276c390
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x276c370
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::THIS_TYPE &);
    // XP2 declaration 0x276b6d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x276c3d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x276ba20
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> */
    /* template argument BLOCK_SIZE = 512 */
public:
    // XP2 declaration 0x27bd610
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27bd5b0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> &);
    // XP2 declaration 0x27bd950
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27bdaf0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27bd710
    uint size() const;
    // XP2 declaration 0x27bd720
    uint capacity() const;
    // XP2 declaration 0x27be420
    void clear();
    // XP2 declaration 0x27bd680
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27bd730
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27bd740
    uint max_allocated() const;
    // XP2 declaration 0x27c1940
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27c1920
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::THIS_TYPE &);
    // XP2 declaration 0x27bdb30
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27c1980
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27c06b0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 520, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> */
    /* template argument BLOCK_SIZE = 1408 */
public:
    // XP2 declaration 0x27bd490
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27bd430
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> &);
    // XP2 declaration 0x27bd790
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27bd9b0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27bd690
    uint size() const;
    // XP2 declaration 0x27bd6a0
    uint capacity() const;
    // XP2 declaration 0x27bdc90
    void clear();
    // XP2 declaration 0x27bd650
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27bd6b0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27bd6c0
    uint max_allocated() const;
    // XP2 declaration 0x27c13b0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27c1390
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::THIS_TYPE &);
    // XP2 declaration 0x27bd9f0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27c13f0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27bef80
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1416, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x27bd590
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27bd530
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> &);
    // XP2 declaration 0x27bd810
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27bda10
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27bd6d0
    uint size() const;
    // XP2 declaration 0x27bd6e0
    uint capacity() const;
    // XP2 declaration 0x27bdd20
    void clear();
    // XP2 declaration 0x27bd670
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27bd6f0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27bd700
    uint max_allocated() const;
    // XP2 declaration 0x27c1580
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27c1560
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x27bda50
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27c15c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27bf730
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> */
    /* template argument BLOCK_SIZE = 640 */
public:
    // XP2 declaration 0x27bd510
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27bd4b0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> &);
    // XP2 declaration 0x27bd8f0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27bda70
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27bd750
    uint size() const;
    // XP2 declaration 0x27bd760
    uint capacity() const;
    // XP2 declaration 0x27bddb0
    void clear();
    // XP2 declaration 0x27bd660
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27bd770
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27bd780
    uint max_allocated() const;
    // XP2 declaration 0x27c1770
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27c1750
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::THIS_TYPE &);
    // XP2 declaration 0x27bdab0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27c17b0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27bff10
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> */
    /* template argument BLOCK_SIZE = 896 */
public:
    // XP2 declaration 0x2815bf0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2815b90
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> &);
    // XP2 declaration 0x2815c80
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x2815cf0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2815c40
    uint size() const;
    // XP2 declaration 0x2815c50
    uint capacity() const;
    // XP2 declaration 0x2815db0
    void clear();
    // XP2 declaration 0x2815c30
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2815c60
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2815c70
    uint max_allocated() const;
    // XP2 declaration 0x28169a0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2816980
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::THIS_TYPE &);
    // XP2 declaration 0x2815d30
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x28169e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2816050
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 640 */
public:
    // XP2 declaration 0x27c4fc0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27c4f60
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> &);
    // XP2 declaration 0x27c5070
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27c50d0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27c5010
    uint size() const;
    // XP2 declaration 0x27c5020
    uint capacity() const;
    // XP2 declaration 0x27c5190
    void clear();
    // XP2 declaration 0x27c5000
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27c5030
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27c5040
    uint max_allocated() const;
    // XP2 declaration 0x27c5e30
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27c5e10
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::THIS_TYPE &);
    // XP2 declaration 0x27c5110
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27c5e70
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27c5430
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> */
    /* template argument BLOCK_SIZE = 2944 */
public:
    // XP2 declaration 0x27d2c10
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27d2bb0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> &);
    // XP2 declaration 0x27d2e80
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27d2fd0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27d2d80
    uint size() const;
    // XP2 declaration 0x27d2d90
    uint capacity() const;
    // XP2 declaration 0x27d31e0
    void clear();
    // XP2 declaration 0x27d2d50
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27d2da0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27d2db0
    uint max_allocated() const;
    // XP2 declaration 0x27d5e30
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27d5e10
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::THIS_TYPE &);
    // XP2 declaration 0x27d3010
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27d5e70
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27d3a70
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2952, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> */
    /* template argument BLOCK_SIZE = 384 */
public:
    // XP2 declaration 0x27d2d10
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27d2cb0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> &);
    // XP2 declaration 0x27d2f70
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27d3090
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27d2e00
    uint size() const;
    // XP2 declaration 0x27d2e10
    uint capacity() const;
    // XP2 declaration 0x27d3300
    void clear();
    // XP2 declaration 0x27d2d70
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27d2e20
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27d2e30
    uint max_allocated() const;
    // XP2 declaration 0x27d61f0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27d61d0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::THIS_TYPE &);
    // XP2 declaration 0x27d30d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27d6230
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27d5100
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> */
    /* template argument BLOCK_SIZE = 384 */
public:
    // XP2 declaration 0x27d2c90
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27d2c30
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> &);
    // XP2 declaration 0x27d2f10
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27d3030
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27d2dc0
    uint size() const;
    // XP2 declaration 0x27d2dd0
    uint capacity() const;
    // XP2 declaration 0x27d3270
    void clear();
    // XP2 declaration 0x27d2d60
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27d2de0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27d2df0
    uint max_allocated() const;
    // XP2 declaration 0x27d6020
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27d6000
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::THIS_TYPE &);
    // XP2 declaration 0x27d3070
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27d6060
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27d4960
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 392, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 3456 */
public:
    // XP2 declaration 0x27c6b50
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27c6af0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> &);
    // XP2 declaration 0x27c6cc0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27c6d60
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27c6ba0
    uint size() const;
    // XP2 declaration 0x27c6bb0
    uint capacity() const;
    // XP2 declaration 0x27c6e60
    void clear();
    // XP2 declaration 0x27c6b90
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27c6bc0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27c6bd0
    uint max_allocated() const;
    // XP2 declaration 0x27c8730
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27c8710
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::THIS_TYPE &);
    // XP2 declaration 0x27c6da0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27c8770
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27c74d0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3464, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 5888 */
public:
    // XP2 declaration 0x27cc7b0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27cc750
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> &&);
    // XP2 declaration 0x27cc840
    KeyType Alloc();
    // XP2 declaration 0x27cc8b0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27cc800
    uint size() const;
    // XP2 declaration 0x27cc810
    uint capacity() const;
    // XP2 declaration 0x27cc940
    void clear();
    // XP2 declaration 0x27cc7f0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27cc820
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27cc830
    uint max_allocated() const;
    // XP2 declaration 0x27cd560
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27cd540
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::THIS_TYPE &);
    // XP2 declaration 0x27cc890
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27cd5a0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27ccbd0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5896, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 71168 */
public:
    // XP2 declaration 0x27cfb00
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27cfaa0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> &);
    // XP2 declaration 0x27cfba0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27cfc20
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27cfb50
    uint size() const;
    // XP2 declaration 0x27cfb60
    uint capacity() const;
    // XP2 declaration 0x27cfcd0
    void clear();
    // XP2 declaration 0x27cfb40
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27cfb70
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27cfb80
    uint max_allocated() const;
    // XP2 declaration 0x27d0b20
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27d0b00
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::THIS_TYPE &);
    // XP2 declaration 0x27cfc60
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27d0b60
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27cff70
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71176, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1152 */
public:
    // XP2 declaration 0x27d9360
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27d9300
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> &);
    // XP2 declaration 0x27d9400
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27d9480
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27d93b0
    uint size() const;
    // XP2 declaration 0x27d93c0
    uint capacity() const;
    // XP2 declaration 0x27d9530
    void clear();
    // XP2 declaration 0x27d93a0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27d93d0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27d93e0
    uint max_allocated() const;
    // XP2 declaration 0x27da500
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27da4e0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::THIS_TYPE &);
    // XP2 declaration 0x27d94c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27da540
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27d97d0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1152 */
public:
    // XP2 declaration 0x27db370
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27db310
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> &&);
    // XP2 declaration 0x27db3c0
    KeyType Alloc();
    // XP2 declaration 0x27db470
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27db430
    uint size() const;
    // XP2 declaration 0x27db440
    uint capacity() const;
    // XP2 declaration 0x27db500
    void clear();
    // XP2 declaration 0x27db3b0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27db450
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27db460
    uint max_allocated() const;
    // XP2 declaration 0x27dc100
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27dc0e0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::THIS_TYPE &);
    // XP2 declaration 0x27db410
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27dc140
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27db750
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x27dceb0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27dce50
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> &);
    // XP2 declaration 0x27dcf50
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27dcfd0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27dcf00
    uint size() const;
    // XP2 declaration 0x27dcf10
    uint capacity() const;
    // XP2 declaration 0x27dd080
    void clear();
    // XP2 declaration 0x27dcef0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27dcf20
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27dcf30
    uint max_allocated() const;
    // XP2 declaration 0x27ddd00
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27ddce0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x27dd010
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27ddd40
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27dd320
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 6144 */
public:
    // XP2 declaration 0x27e0930
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27e08d0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> &);
    // XP2 declaration 0x27e09d0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27e0a30
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27e0980
    uint size() const;
    // XP2 declaration 0x27e0990
    uint capacity() const;
    // XP2 declaration 0x27e0ae0
    void clear();
    // XP2 declaration 0x27e0970
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27e09a0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27e09b0
    uint max_allocated() const;
    // XP2 declaration 0x27e17f0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27e17d0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::THIS_TYPE &);
    // XP2 declaration 0x27e0a70
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27e1830
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27e0d80
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6152, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x27ded10
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27decb0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> &&);
    // XP2 declaration 0x27deda0
    KeyType Alloc();
    // XP2 declaration 0x27dee10
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27ded60
    uint size() const;
    // XP2 declaration 0x27ded70
    uint capacity() const;
    // XP2 declaration 0x27deea0
    void clear();
    // XP2 declaration 0x27ded50
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27ded80
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27ded90
    uint max_allocated() const;
    // XP2 declaration 0x27dfaa0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27dfa80
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x27dedf0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27dfae0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27df130
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 2688 */
public:
    // XP2 declaration 0x27e6530
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27e64d0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> &&);
    // XP2 declaration 0x27e65c0
    KeyType Alloc();
    // XP2 declaration 0x27e6630
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27e6580
    uint size() const;
    // XP2 declaration 0x27e6590
    uint capacity() const;
    // XP2 declaration 0x27e66c0
    void clear();
    // XP2 declaration 0x27e6570
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27e65a0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27e65b0
    uint max_allocated() const;
    // XP2 declaration 0x27e7310
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27e72f0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::THIS_TYPE &);
    // XP2 declaration 0x27e6610
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27e7350
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27e6950
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 4224 */
public:
    // XP2 declaration 0x27e8e10
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27e8db0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> &&);
    // XP2 declaration 0x27e8ea0
    KeyType Alloc();
    // XP2 declaration 0x27e8f10
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27e8e60
    uint size() const;
    // XP2 declaration 0x27e8e70
    uint capacity() const;
    // XP2 declaration 0x27e8fa0
    void clear();
    // XP2 declaration 0x27e8e50
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27e8e80
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27e8e90
    uint max_allocated() const;
    // XP2 declaration 0x27e9ba0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27e9b80
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::THIS_TYPE &);
    // XP2 declaration 0x27e8ef0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27e9be0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27e9230
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4232, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 2688 */
public:
    // XP2 declaration 0x27eae00
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27eada0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> &);
    // XP2 declaration 0x27eaea0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27eaf20
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27eae50
    uint size() const;
    // XP2 declaration 0x27eae60
    uint capacity() const;
    // XP2 declaration 0x27eafd0
    void clear();
    // XP2 declaration 0x27eae40
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27eae70
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27eae80
    uint max_allocated() const;
    // XP2 declaration 0x27ebd20
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27ebd00
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::THIS_TYPE &);
    // XP2 declaration 0x27eaf60
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27ebd60
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27eb270
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2696, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 4736 */
public:
    // XP2 declaration 0x27ed710
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27ed6b0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> &&);
    // XP2 declaration 0x27ed7a0
    KeyType Alloc();
    // XP2 declaration 0x27ed810
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27ed760
    uint size() const;
    // XP2 declaration 0x27ed770
    uint capacity() const;
    // XP2 declaration 0x27ed8a0
    void clear();
    // XP2 declaration 0x27ed750
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27ed780
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27ed790
    uint max_allocated() const;
    // XP2 declaration 0x27ee4c0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27ee4a0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::THIS_TYPE &);
    // XP2 declaration 0x27ed7f0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27ee500
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27edb30
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4744, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1280 */
public:
    // XP2 declaration 0x27ef410
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27ef3b0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> &);
    // XP2 declaration 0x27ef470
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27ef530
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27ef4f0
    uint size() const;
    // XP2 declaration 0x27ef500
    uint capacity() const;
    // XP2 declaration 0x27ef5e0
    void clear();
    // XP2 declaration 0x27ef450
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27ef510
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27ef520
    uint max_allocated() const;
    // XP2 declaration 0x27f0280
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27f0260
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::THIS_TYPE &);
    // XP2 declaration 0x27ef570
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27f02c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27ef840
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1288, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 3840 */
public:
    // XP2 declaration 0x27f1ae0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27f1a80
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> &&);
    // XP2 declaration 0x27f1b70
    KeyType Alloc();
    // XP2 declaration 0x27f1be0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27f1b30
    uint size() const;
    // XP2 declaration 0x27f1b40
    uint capacity() const;
    // XP2 declaration 0x27f1c70
    void clear();
    // XP2 declaration 0x27f1b20
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27f1b50
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27f1b60
    uint max_allocated() const;
    // XP2 declaration 0x27f2900
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27f28e0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::THIS_TYPE &);
    // XP2 declaration 0x27f1bc0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27f2940
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27f1f00
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3848, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x27f66f0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27f6690
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> &);
    // XP2 declaration 0x27f6790
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27f6810
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27f6740
    uint size() const;
    // XP2 declaration 0x27f6750
    uint capacity() const;
    // XP2 declaration 0x27f68c0
    void clear();
    // XP2 declaration 0x27f6730
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27f6760
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27f6770
    uint max_allocated() const;
    // XP2 declaration 0x27f7540
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27f7520
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x27f6850
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27f7580
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27f6b60
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 4992 */
public:
    // XP2 declaration 0x27ffa50
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27ff9f0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> &);
    // XP2 declaration 0x27ffb20
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> && x);
    // No separate body
    KeyType Alloc();
    // XP2 declaration 0x27ffbb0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27ffaa0
    uint size() const;
    // XP2 declaration 0x27ffab0
    uint capacity() const;
    // XP2 declaration 0x27ffc60
    void clear();
    // XP2 declaration 0x27ffa90
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27ffac0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27ffad0
    uint max_allocated() const;
    // XP2 declaration 0x2800b80
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2800b60
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::THIS_TYPE &);
    // XP2 declaration 0x27ffbf0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2800bc0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27fff70
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 5000, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x27fb600
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27fb5a0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> &&);
    // XP2 declaration 0x27fb690
    KeyType Alloc();
    // XP2 declaration 0x27fb700
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27fb650
    uint size() const;
    // XP2 declaration 0x27fb660
    uint capacity() const;
    // XP2 declaration 0x27fb790
    void clear();
    // XP2 declaration 0x27fb640
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27fb670
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27fb680
    uint max_allocated() const;
    // XP2 declaration 0x27fc390
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27fc370
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x27fb6e0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27fc3d0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27fba20
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 768 */
public:
    // XP2 declaration 0x27fd1e0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x27fd180
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> &&);
    // XP2 declaration 0x27fd270
    KeyType Alloc();
    // XP2 declaration 0x27fd2e0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x27fd230
    uint size() const;
    // XP2 declaration 0x27fd240
    uint capacity() const;
    // XP2 declaration 0x27fd370
    void clear();
    // XP2 declaration 0x27fd220
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x27fd250
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x27fd260
    uint max_allocated() const;
    // XP2 declaration 0x27fdf60
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x27fdf40
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::THIS_TYPE &);
    // XP2 declaration 0x27fd2c0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x27fdfa0
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x27fd600
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 776, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 1152 */
public:
    // XP2 declaration 0x2801aa0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2801a40
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> &&);
    // XP2 declaration 0x2801b30
    KeyType Alloc();
    // XP2 declaration 0x2801ba0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2801af0
    uint size() const;
    // XP2 declaration 0x2801b00
    uint capacity() const;
    // XP2 declaration 0x2801c30
    void clear();
    // XP2 declaration 0x2801ae0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2801b10
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2801b20
    uint max_allocated() const;
    // XP2 declaration 0x2802830
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2802810
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::THIS_TYPE &);
    // XP2 declaration 0x2801b80
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2802870
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2801ec0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1160, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 896 */
public:
    // XP2 declaration 0x28038b0
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2803850
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> &&);
    // XP2 declaration 0x2803940
    KeyType Alloc();
    // XP2 declaration 0x28039b0
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x2803900
    uint size() const;
    // XP2 declaration 0x2803910
    uint capacity() const;
    // XP2 declaration 0x2803a40
    void clear();
    // XP2 declaration 0x28038f0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x2803920
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2803930
    uint max_allocated() const;
    // XP2 declaration 0x2804640
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x2804620
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::THIS_TYPE &);
    // XP2 declaration 0x2803990
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2804680
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x2803cd0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 904, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 640 */
public:
    // XP2 declaration 0x2808580
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2808520
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> &&);
    // XP2 declaration 0x2808610
    KeyType Alloc();
    // XP2 declaration 0x2808680
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x28085d0
    uint size() const;
    // XP2 declaration 0x28085e0
    uint capacity() const;
    // XP2 declaration 0x2808710
    void clear();
    // XP2 declaration 0x28085c0
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x28085f0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x2808600
    uint max_allocated() const;
    // XP2 declaration 0x2809310
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x28092f0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::THIS_TYPE &);
    // XP2 declaration 0x2808660
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x2809350
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x28089a0
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>
namespace GameCore::Cache {
class KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640> {
private:
    /* template argument T = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> */
    /* template argument BLOCK_SIZE = 640 */
public:
    // XP2 declaration 0x280a050
    ~KeyedBlockContainer();
private:
    using KeyType = uint;
public:
    static const uint INVALID_KEY = 4294967295;
private:
    using THIS_TYPE = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>;
    using XREF_CONTAINER = eastl::vector_map<unsigned int, GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> *, eastl::less<unsigned int>, eastl::allocator>;
public:
    // XP2 declaration 0x2809ff0
    KeyedBlockContainer();
    // No separate body
    void Reserve(uint);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::KeyType Alloc(const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> &);
    // No separate body
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> &&);
    // XP2 declaration 0x280a0e0
    KeyType Alloc();
    // XP2 declaration 0x280a150
    bool is_element_valid(KeyType key) const;
    // XP2 declaration 0x280a0a0
    uint size() const;
    // XP2 declaration 0x280a0b0
    uint capacity() const;
    // XP2 declaration 0x280a1e0
    void clear();
    // XP2 declaration 0x280a090
    void destroy();
    // No separate body
    uint EntrySize() const;
    // XP2 declaration 0x280a0c0
    uint entry_size() const;
    // No separate body
    uint MaxAllocated() const;
    // XP2 declaration 0x280a0d0
    uint max_allocated() const;
    // XP2 declaration 0x280ade0
    void max_reserve(uint uiMaxReservedEntries);
    // XP2 declaration 0x280adc0
    void Free(KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * Find(KeyType) const;
    // No separate body
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * Find(KeyType);
    // No separate body
    void operator=(const GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::THIS_TYPE &);
    // XP2 declaration 0x280a130
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> & operator[](KeyType key);
    // No separate body
    const GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> & operator[](KeyType) const;
protected:
    // XP2 declaration 0x280ae20
    GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * FindAndRemove(KeyType key);
    // XP2 declaration 0x280a470
    void UpdateMaxAllocated();
private:
    using ITERABLE_ALLOCATOR = Types::CustomIterableBlockAllocator<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 648, Platform::StaticHeapAllocator<51, 1005375309>, 8>;
protected:
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR m_kAllocator;  // offset 0x0
    GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::XREF_CONTAINER m_kXRef;  // offset 0x20
    KeyType m_kNextKey;  // offset 0x48
    uint m_uiMaxAllocated;  // offset 0x4c
};
}
#endif // XP2 scaffold
