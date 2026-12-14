#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache {

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688">> {
public:
    // XP2 declaration 0x2706d00
    KeyedBlockContainer();
    // XP2 declaration 0x2706d60
    ~KeyedBlockContainer();
    // XP2 declaration 0x2706da0
    void destroy();
    // XP2 declaration 0x2706de0
    unsigned int size() const;
    // XP2 declaration 0x2706df0
    unsigned int capacity() const;
    // XP2 declaration 0x2706e00
    unsigned int entry_size() const;
    // XP2 declaration 0x2706e10
    unsigned int max_allocated() const;
    // XP2 declaration 0x2706e20
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2706e70
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2706e90
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2706f20
    void clear();
protected:
    // XP2 declaration 0x27072a0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2707c20
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2707c40
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2707c80
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504">> {
public:
    // XP2 declaration 0x27177d0
    KeyedBlockContainer();
    // XP2 declaration 0x2717830
    ~KeyedBlockContainer();
    // XP2 declaration 0x2717870
    void destroy();
    // XP2 declaration 0x2717880
    unsigned int size() const;
    // XP2 declaration 0x2717890
    unsigned int capacity() const;
    // XP2 declaration 0x27178a0
    unsigned int entry_size() const;
    // XP2 declaration 0x27178b0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27178c0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2717910
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2717940
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27179d0
    void clear();
protected:
    // XP2 declaration 0x2717c70
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2718f30
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2718f50
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2718f90
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336">> {
public:
    // XP2 declaration 0x270c500
    KeyedBlockContainer();
    // XP2 declaration 0x270c560
    ~KeyedBlockContainer();
    // XP2 declaration 0x270c5a0
    void destroy();
    // XP2 declaration 0x270c5b0
    unsigned int size() const;
    // XP2 declaration 0x270c5c0
    unsigned int capacity() const;
    // XP2 declaration 0x270c5d0
    unsigned int entry_size() const;
    // XP2 declaration 0x270c5e0
    unsigned int max_allocated() const;
    // XP2 declaration 0x270c5f0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x270c640
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x270c660
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x270c6f0
    void clear();
protected:
    // XP2 declaration 0x270c980
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x270d2d0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x270d2f0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x270d330
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280">> {
public:
    // XP2 declaration 0x270ecc0
    KeyedBlockContainer();
    // XP2 declaration 0x270ed20
    ~KeyedBlockContainer();
    // XP2 declaration 0x270ed60
    void destroy();
    // XP2 declaration 0x270ed70
    unsigned int size() const;
    // XP2 declaration 0x270ed80
    unsigned int capacity() const;
    // XP2 declaration 0x270ed90
    unsigned int entry_size() const;
    // XP2 declaration 0x270eda0
    unsigned int max_allocated() const;
    // XP2 declaration 0x270edb0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x270ee00
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x270ee20
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x270eeb0
    void clear();
protected:
    // XP2 declaration 0x270f140
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x270fa90
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x270fab0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x270faf0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920">> {
public:
    // XP2 declaration 0x2710af0
    KeyedBlockContainer();
    // XP2 declaration 0x2710b50
    ~KeyedBlockContainer();
    // XP2 declaration 0x2710b90
    void destroy();
    // XP2 declaration 0x2710ba0
    unsigned int size() const;
    // XP2 declaration 0x2710bb0
    unsigned int capacity() const;
    // XP2 declaration 0x2710bc0
    unsigned int entry_size() const;
    // XP2 declaration 0x2710bd0
    unsigned int max_allocated() const;
    // XP2 declaration 0x2710be0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2710c30
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2710c50
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2710ce0
    void clear();
protected:
    // XP2 declaration 0x2710f70
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27118c0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27118e0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2711920
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664">> {
public:
    // XP2 declaration 0x27263c0
    KeyedBlockContainer();
    // XP2 declaration 0x2726420
    ~KeyedBlockContainer();
    // XP2 declaration 0x2726460
    void destroy();
    // XP2 declaration 0x2726470
    unsigned int size() const;
    // XP2 declaration 0x2726480
    unsigned int capacity() const;
    // XP2 declaration 0x2726490
    unsigned int entry_size() const;
    // XP2 declaration 0x27264a0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27264d0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>"> && x);
    // XP2 declaration 0x2726550
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2726590
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2726610
    void clear();
protected:
    // XP2 declaration 0x2726970
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2727830
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2727850
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2727890
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384">> {
public:
    // XP2 declaration 0x2728f30
    KeyedBlockContainer();
    // XP2 declaration 0x2728f90
    ~KeyedBlockContainer();
    // XP2 declaration 0x2729050
    void destroy();
    // XP2 declaration 0x2729070
    unsigned int size() const;
    // XP2 declaration 0x2729080
    unsigned int capacity() const;
    // XP2 declaration 0x2729090
    unsigned int entry_size() const;
    // XP2 declaration 0x27290a0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27290f0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>"> && x);
    // XP2 declaration 0x27291e0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2729220
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2729350
    void clear();
protected:
    // XP2 declaration 0x2729ae0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x272bb50
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x272bb70
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x272bbb0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024">> {
public:
    // XP2 declaration 0x2728fb0
    KeyedBlockContainer();
    // XP2 declaration 0x2729010
    ~KeyedBlockContainer();
    // XP2 declaration 0x2729060
    void destroy();
    // XP2 declaration 0x27290b0
    unsigned int size() const;
    // XP2 declaration 0x27290c0
    unsigned int capacity() const;
    // XP2 declaration 0x27290d0
    unsigned int entry_size() const;
    // XP2 declaration 0x27290e0
    unsigned int max_allocated() const;
    // XP2 declaration 0x2729160
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>"> && x);
    // XP2 declaration 0x2729240
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2729280
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27293e0
    void clear();
protected:
    // XP2 declaration 0x272a290
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x272bd20
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x272bd40
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x272bd80
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512">> {
public:
    // XP2 declaration 0x273dc50
    KeyedBlockContainer();
    // XP2 declaration 0x273dcb0
    ~KeyedBlockContainer();
    // XP2 declaration 0x273ddb0
    void destroy();
    // XP2 declaration 0x273ded0
    unsigned int size() const;
    // XP2 declaration 0x273dee0
    unsigned int capacity() const;
    // XP2 declaration 0x273def0
    unsigned int entry_size() const;
    // XP2 declaration 0x273df00
    unsigned int max_allocated() const;
    // XP2 declaration 0x273e160
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>"> && x);
    // XP2 declaration 0x273e3e0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x273e420
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2740420
    void clear();
protected:
    // XP2 declaration 0x2743640
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27453a0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27453c0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2745400
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152">> {
public:
    // XP2 declaration 0x273da50
    KeyedBlockContainer();
    // XP2 declaration 0x273dab0
    ~KeyedBlockContainer();
    // XP2 declaration 0x273dd70
    void destroy();
    // XP2 declaration 0x273ddd0
    unsigned int size() const;
    // XP2 declaration 0x273dde0
    unsigned int capacity() const;
    // XP2 declaration 0x273ddf0
    unsigned int entry_size() const;
    // XP2 declaration 0x273de00
    unsigned int max_allocated() const;
    // XP2 declaration 0x273df60
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>"> && x);
    // XP2 declaration 0x273e250
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x273e290
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x273e680
    void clear();
protected:
    // XP2 declaration 0x2741a00
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2744d00
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2744d20
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2744d60
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664">> {
public:
    // XP2 declaration 0x273dbd0
    KeyedBlockContainer();
    // XP2 declaration 0x273dc30
    ~KeyedBlockContainer();
    // XP2 declaration 0x273dda0
    void destroy();
    // XP2 declaration 0x273de90
    unsigned int size() const;
    // XP2 declaration 0x273dea0
    unsigned int capacity() const;
    // XP2 declaration 0x273deb0
    unsigned int entry_size() const;
    // XP2 declaration 0x273dec0
    unsigned int max_allocated() const;
    // XP2 declaration 0x273e0e0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>"> && x);
    // XP2 declaration 0x273e380
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x273e3c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x273fa20
    void clear();
protected:
    // XP2 declaration 0x2743010
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2745220
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2745240
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2745280
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408">> {
public:
    // XP2 declaration 0x273dcd0
    KeyedBlockContainer();
    // XP2 declaration 0x273dd30
    ~KeyedBlockContainer();
    // XP2 declaration 0x273ddc0
    void destroy();
    // XP2 declaration 0x273df10
    unsigned int size() const;
    // XP2 declaration 0x273df20
    unsigned int capacity() const;
    // XP2 declaration 0x273df30
    unsigned int entry_size() const;
    // XP2 declaration 0x273df40
    unsigned int max_allocated() const;
    // XP2 declaration 0x273e1d0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>"> && x);
    // XP2 declaration 0x273e440
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x273e480
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2740e00
    void clear();
protected:
    // XP2 declaration 0x2743bd0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2745500
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2745520
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2745560
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768">> {
public:
    // XP2 declaration 0x273dad0
    KeyedBlockContainer();
    // XP2 declaration 0x273db30
    ~KeyedBlockContainer();
    // XP2 declaration 0x273dd80
    void destroy();
    // XP2 declaration 0x273de10
    unsigned int size() const;
    // XP2 declaration 0x273de20
    unsigned int capacity() const;
    // XP2 declaration 0x273de30
    unsigned int entry_size() const;
    // XP2 declaration 0x273de40
    unsigned int max_allocated() const;
    // XP2 declaration 0x273dfe0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>"> && x);
    // XP2 declaration 0x273e2c0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x273e300
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x273e710
    void clear();
protected:
    // XP2 declaration 0x27421b0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2744ed0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2744ef0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2744f30
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176">> {
public:
    // XP2 declaration 0x273db50
    KeyedBlockContainer();
    // XP2 declaration 0x273dbb0
    ~KeyedBlockContainer();
    // XP2 declaration 0x273dd90
    void destroy();
    // XP2 declaration 0x273de50
    unsigned int size() const;
    // XP2 declaration 0x273de60
    unsigned int capacity() const;
    // XP2 declaration 0x273de70
    unsigned int entry_size() const;
    // XP2 declaration 0x273de80
    unsigned int max_allocated() const;
    // XP2 declaration 0x273e050
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>"> && x);
    // XP2 declaration 0x273e320
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x273e360
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x273f020
    void clear();
protected:
    // XP2 declaration 0x27429d0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27450a0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27450c0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2745100
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384">> {
public:
    // XP2 declaration 0x2748b90
    KeyedBlockContainer();
    // XP2 declaration 0x2748bf0
    ~KeyedBlockContainer();
    // XP2 declaration 0x2748c30
    void destroy();
    // XP2 declaration 0x2748c40
    unsigned int size() const;
    // XP2 declaration 0x2748c50
    unsigned int capacity() const;
    // XP2 declaration 0x2748c60
    unsigned int entry_size() const;
    // XP2 declaration 0x2748c70
    unsigned int max_allocated() const;
    // XP2 declaration 0x2748c80
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2748cd0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2748cf0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2748d90
    void clear();
protected:
    // XP2 declaration 0x2749020
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2749960
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2749980
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27499c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920">> {
public:
    // XP2 declaration 0x274f3e0
    KeyedBlockContainer();
    // XP2 declaration 0x274f440
    ~KeyedBlockContainer();
    // XP2 declaration 0x274f500
    void destroy();
    // XP2 declaration 0x274f520
    unsigned int size() const;
    // XP2 declaration 0x274f530
    unsigned int capacity() const;
    // XP2 declaration 0x274f540
    unsigned int entry_size() const;
    // XP2 declaration 0x274f550
    unsigned int max_allocated() const;
    // XP2 declaration 0x274f5a0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x274f5f0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x274f680
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x274f7a0
    void clear();
protected:
    // XP2 declaration 0x274fc60
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2750f50
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2750f70
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2750fb0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384">> {
public:
    // XP2 declaration 0x274f460
    KeyedBlockContainer();
    // XP2 declaration 0x274f4c0
    ~KeyedBlockContainer();
    // XP2 declaration 0x274f510
    void destroy();
    // XP2 declaration 0x274f560
    unsigned int size() const;
    // XP2 declaration 0x274f570
    unsigned int capacity() const;
    // XP2 declaration 0x274f580
    unsigned int entry_size() const;
    // XP2 declaration 0x274f590
    unsigned int max_allocated() const;
    // XP2 declaration 0x274f610
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x274f660
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x274f6c0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x274f830
    void clear();
protected:
    // XP2 declaration 0x2750470
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2751160
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2751180
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27511c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512">> {
public:
    // XP2 declaration 0x2753330
    KeyedBlockContainer();
    // XP2 declaration 0x2753390
    ~KeyedBlockContainer();
    // XP2 declaration 0x2753450
    void destroy();
    // XP2 declaration 0x2753470
    unsigned int size() const;
    // XP2 declaration 0x2753480
    unsigned int capacity() const;
    // XP2 declaration 0x2753490
    unsigned int entry_size() const;
    // XP2 declaration 0x27534a0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27534f0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2753540
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27535d0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2753700
    void clear();
protected:
    // XP2 declaration 0x2753bc0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2754ea0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2754ec0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2754f00
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384">> {
public:
    // XP2 declaration 0x27533b0
    KeyedBlockContainer();
    // XP2 declaration 0x2753410
    ~KeyedBlockContainer();
    // XP2 declaration 0x2753460
    void destroy();
    // XP2 declaration 0x27534b0
    unsigned int size() const;
    // XP2 declaration 0x27534c0
    unsigned int capacity() const;
    // XP2 declaration 0x27534d0
    unsigned int entry_size() const;
    // XP2 declaration 0x27534e0
    unsigned int max_allocated() const;
    // XP2 declaration 0x2753560
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27535b0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2753620
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2753790
    void clear();
protected:
    // XP2 declaration 0x27543c0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2755070
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2755090
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27550d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336">> {
public:
    // XP2 declaration 0x274d680
    KeyedBlockContainer();
    // XP2 declaration 0x274d6e0
    ~KeyedBlockContainer();
    // XP2 declaration 0x274d720
    void destroy();
    // XP2 declaration 0x274d730
    unsigned int size() const;
    // XP2 declaration 0x274d740
    unsigned int capacity() const;
    // XP2 declaration 0x274d750
    unsigned int entry_size() const;
    // XP2 declaration 0x274d760
    unsigned int max_allocated() const;
    // XP2 declaration 0x274d770
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x274d7c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x274d7e0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x274d880
    void clear();
protected:
    // XP2 declaration 0x274db10
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x274e460
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x274e480
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x274e4c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280">> {
public:
    // XP2 declaration 0x27593e0
    KeyedBlockContainer();
    // XP2 declaration 0x2759440
    ~KeyedBlockContainer();
    // XP2 declaration 0x2759480
    void destroy();
    // XP2 declaration 0x2759490
    unsigned int size() const;
    // XP2 declaration 0x27594a0
    unsigned int capacity() const;
    // XP2 declaration 0x27594b0
    unsigned int entry_size() const;
    // XP2 declaration 0x27594c0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27594d0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2759520
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2759540
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27595e0
    void clear();
protected:
    // XP2 declaration 0x2759870
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x275a1c0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x275a1e0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x275a220
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280">> {
public:
    // XP2 declaration 0x275c680
    KeyedBlockContainer();
    // XP2 declaration 0x275c6e0
    ~KeyedBlockContainer();
    // XP2 declaration 0x275c720
    void destroy();
    // XP2 declaration 0x275c730
    unsigned int size() const;
    // XP2 declaration 0x275c740
    unsigned int capacity() const;
    // XP2 declaration 0x275c750
    unsigned int entry_size() const;
    // XP2 declaration 0x275c760
    unsigned int max_allocated() const;
    // XP2 declaration 0x275c770
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x275c7c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x275c7e0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x275c880
    void clear();
protected:
    // XP2 declaration 0x275cb10
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x275d460
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x275d480
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x275d4c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536">> {
public:
    // XP2 declaration 0x275fe50
    KeyedBlockContainer();
    // XP2 declaration 0x275feb0
    ~KeyedBlockContainer();
    // XP2 declaration 0x275ff00
    void destroy();
    // XP2 declaration 0x275ff50
    unsigned int size() const;
    // XP2 declaration 0x275ff60
    unsigned int capacity() const;
    // XP2 declaration 0x275ff70
    unsigned int entry_size() const;
    // XP2 declaration 0x275ff80
    unsigned int max_allocated() const;
    // XP2 declaration 0x2760000
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2760050
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27600c0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2760230
    void clear();
protected:
    // XP2 declaration 0x2760e70
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2761b70
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2761b90
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2761bd0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768">> {
public:
    // XP2 declaration 0x275fdd0
    KeyedBlockContainer();
    // XP2 declaration 0x275fe30
    ~KeyedBlockContainer();
    // XP2 declaration 0x275fef0
    void destroy();
    // XP2 declaration 0x275ff10
    unsigned int size() const;
    // XP2 declaration 0x275ff20
    unsigned int capacity() const;
    // XP2 declaration 0x275ff30
    unsigned int entry_size() const;
    // XP2 declaration 0x275ff40
    unsigned int max_allocated() const;
    // XP2 declaration 0x275ff90
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x275ffe0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2760070
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27601a0
    void clear();
protected:
    // XP2 declaration 0x2760660
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2761960
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2761980
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27619c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x2765610
    KeyedBlockContainer();
    // XP2 declaration 0x2765670
    ~KeyedBlockContainer();
    // XP2 declaration 0x27656b0
    void destroy();
    // XP2 declaration 0x27656c0
    unsigned int size() const;
    // XP2 declaration 0x27656d0
    unsigned int capacity() const;
    // XP2 declaration 0x27656e0
    unsigned int entry_size() const;
    // XP2 declaration 0x27656f0
    unsigned int max_allocated() const;
    // XP2 declaration 0x2765700
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2765750
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2765770
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2765810
    void clear();
protected:
    // XP2 declaration 0x2765aa0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27663f0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2766410
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2766450
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x2768800
    KeyedBlockContainer();
    // XP2 declaration 0x2768860
    ~KeyedBlockContainer();
    // XP2 declaration 0x27688a0
    void destroy();
    // XP2 declaration 0x27688b0
    unsigned int size() const;
    // XP2 declaration 0x27688c0
    unsigned int capacity() const;
    // XP2 declaration 0x27688d0
    unsigned int entry_size() const;
    // XP2 declaration 0x27688e0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27688f0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2768940
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2768960
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2768a00
    void clear();
protected:
    // XP2 declaration 0x2768c90
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27695e0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2769600
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2769640
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640">> {
public:
    // XP2 declaration 0x276b590
    KeyedBlockContainer();
    // XP2 declaration 0x276b5f0
    ~KeyedBlockContainer();
    // XP2 declaration 0x276b630
    void destroy();
    // XP2 declaration 0x276b640
    unsigned int size() const;
    // XP2 declaration 0x276b650
    unsigned int capacity() const;
    // XP2 declaration 0x276b660
    unsigned int entry_size() const;
    // XP2 declaration 0x276b670
    unsigned int max_allocated() const;
    // XP2 declaration 0x276b680
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x276b6d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x276b6f0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x276b790
    void clear();
protected:
    // XP2 declaration 0x276ba20
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x276c370
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x276c390
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x276c3d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512">> {
public:
    // XP2 declaration 0x27bd5b0
    KeyedBlockContainer();
    // XP2 declaration 0x27bd610
    ~KeyedBlockContainer();
    // XP2 declaration 0x27bd680
    void destroy();
    // XP2 declaration 0x27bd710
    unsigned int size() const;
    // XP2 declaration 0x27bd720
    unsigned int capacity() const;
    // XP2 declaration 0x27bd730
    unsigned int entry_size() const;
    // XP2 declaration 0x27bd740
    unsigned int max_allocated() const;
    // XP2 declaration 0x27bd950
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>"> && x);
    // XP2 declaration 0x27bdaf0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27bdb30
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27be420
    void clear();
protected:
    // XP2 declaration 0x27c06b0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27c1920
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c1940
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27c1980
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408">> {
public:
    // XP2 declaration 0x27bd430
    KeyedBlockContainer();
    // XP2 declaration 0x27bd490
    ~KeyedBlockContainer();
    // XP2 declaration 0x27bd650
    void destroy();
    // XP2 declaration 0x27bd690
    unsigned int size() const;
    // XP2 declaration 0x27bd6a0
    unsigned int capacity() const;
    // XP2 declaration 0x27bd6b0
    unsigned int entry_size() const;
    // XP2 declaration 0x27bd6c0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27bd790
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>"> && x);
    // XP2 declaration 0x27bd9b0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27bd9f0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27bdc90
    void clear();
protected:
    // XP2 declaration 0x27bef80
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27c1390
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c13b0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27c13f0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768">> {
public:
    // XP2 declaration 0x27bd530
    KeyedBlockContainer();
    // XP2 declaration 0x27bd590
    ~KeyedBlockContainer();
    // XP2 declaration 0x27bd670
    void destroy();
    // XP2 declaration 0x27bd6d0
    unsigned int size() const;
    // XP2 declaration 0x27bd6e0
    unsigned int capacity() const;
    // XP2 declaration 0x27bd6f0
    unsigned int entry_size() const;
    // XP2 declaration 0x27bd700
    unsigned int max_allocated() const;
    // XP2 declaration 0x27bd810
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>"> && x);
    // XP2 declaration 0x27bda10
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27bda50
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27bdd20
    void clear();
protected:
    // XP2 declaration 0x27bf730
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27c1560
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c1580
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27c15c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640">> {
public:
    // XP2 declaration 0x27bd4b0
    KeyedBlockContainer();
    // XP2 declaration 0x27bd510
    ~KeyedBlockContainer();
    // XP2 declaration 0x27bd660
    void destroy();
    // XP2 declaration 0x27bd750
    unsigned int size() const;
    // XP2 declaration 0x27bd760
    unsigned int capacity() const;
    // XP2 declaration 0x27bd770
    unsigned int entry_size() const;
    // XP2 declaration 0x27bd780
    unsigned int max_allocated() const;
    // XP2 declaration 0x27bd8f0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>"> && x);
    // XP2 declaration 0x27bda70
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27bdab0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27bddb0
    void clear();
protected:
    // XP2 declaration 0x27bff10
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27c1750
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c1770
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27c17b0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896">> {
public:
    // XP2 declaration 0x2815b90
    KeyedBlockContainer();
    // XP2 declaration 0x2815bf0
    ~KeyedBlockContainer();
    // XP2 declaration 0x2815c30
    void destroy();
    // XP2 declaration 0x2815c40
    unsigned int size() const;
    // XP2 declaration 0x2815c50
    unsigned int capacity() const;
    // XP2 declaration 0x2815c60
    unsigned int entry_size() const;
    // XP2 declaration 0x2815c70
    unsigned int max_allocated() const;
    // XP2 declaration 0x2815c80
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>"> && x);
    // XP2 declaration 0x2815cf0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2815d30
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2815db0
    void clear();
protected:
    // XP2 declaration 0x2816050
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2816980
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x28169a0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x28169e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640">> {
public:
    // XP2 declaration 0x27c4f60
    KeyedBlockContainer();
    // XP2 declaration 0x27c4fc0
    ~KeyedBlockContainer();
    // XP2 declaration 0x27c5000
    void destroy();
    // XP2 declaration 0x27c5010
    unsigned int size() const;
    // XP2 declaration 0x27c5020
    unsigned int capacity() const;
    // XP2 declaration 0x27c5030
    unsigned int entry_size() const;
    // XP2 declaration 0x27c5040
    unsigned int max_allocated() const;
    // XP2 declaration 0x27c5070
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>"> && x);
    // XP2 declaration 0x27c50d0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27c5110
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c5190
    void clear();
protected:
    // XP2 declaration 0x27c5430
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27c5e10
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c5e30
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27c5e70
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944">> {
public:
    // XP2 declaration 0x27d2bb0
    KeyedBlockContainer();
    // XP2 declaration 0x27d2c10
    ~KeyedBlockContainer();
    // XP2 declaration 0x27d2d50
    void destroy();
    // XP2 declaration 0x27d2d80
    unsigned int size() const;
    // XP2 declaration 0x27d2d90
    unsigned int capacity() const;
    // XP2 declaration 0x27d2da0
    unsigned int entry_size() const;
    // XP2 declaration 0x27d2db0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27d2e80
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>"> && x);
    // XP2 declaration 0x27d2fd0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27d3010
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d31e0
    void clear();
protected:
    // XP2 declaration 0x27d3a70
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27d5e10
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d5e30
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27d5e70
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384">> {
public:
    // XP2 declaration 0x27d2cb0
    KeyedBlockContainer();
    // XP2 declaration 0x27d2d10
    ~KeyedBlockContainer();
    // XP2 declaration 0x27d2d70
    void destroy();
    // XP2 declaration 0x27d2e00
    unsigned int size() const;
    // XP2 declaration 0x27d2e10
    unsigned int capacity() const;
    // XP2 declaration 0x27d2e20
    unsigned int entry_size() const;
    // XP2 declaration 0x27d2e30
    unsigned int max_allocated() const;
    // XP2 declaration 0x27d2f70
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>"> && x);
    // XP2 declaration 0x27d3090
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27d30d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d3300
    void clear();
protected:
    // XP2 declaration 0x27d5100
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27d61d0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d61f0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27d6230
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384">> {
public:
    // XP2 declaration 0x27d2c30
    KeyedBlockContainer();
    // XP2 declaration 0x27d2c90
    ~KeyedBlockContainer();
    // XP2 declaration 0x27d2d60
    void destroy();
    // XP2 declaration 0x27d2dc0
    unsigned int size() const;
    // XP2 declaration 0x27d2dd0
    unsigned int capacity() const;
    // XP2 declaration 0x27d2de0
    unsigned int entry_size() const;
    // XP2 declaration 0x27d2df0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27d2f10
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>"> && x);
    // XP2 declaration 0x27d3030
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27d3070
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d3270
    void clear();
protected:
    // XP2 declaration 0x27d4960
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27d6000
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d6020
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27d6060
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456">> {
public:
    // XP2 declaration 0x27c6af0
    KeyedBlockContainer();
    // XP2 declaration 0x27c6b50
    ~KeyedBlockContainer();
    // XP2 declaration 0x27c6b90
    void destroy();
    // XP2 declaration 0x27c6ba0
    unsigned int size() const;
    // XP2 declaration 0x27c6bb0
    unsigned int capacity() const;
    // XP2 declaration 0x27c6bc0
    unsigned int entry_size() const;
    // XP2 declaration 0x27c6bd0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27c6cc0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>"> && x);
    // XP2 declaration 0x27c6d60
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27c6da0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c6e60
    void clear();
protected:
    // XP2 declaration 0x27c74d0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27c8710
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27c8730
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27c8770
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888">> {
public:
    // XP2 declaration 0x27cc750
    KeyedBlockContainer();
    // XP2 declaration 0x27cc7b0
    ~KeyedBlockContainer();
    // XP2 declaration 0x27cc7f0
    void destroy();
    // XP2 declaration 0x27cc800
    unsigned int size() const;
    // XP2 declaration 0x27cc810
    unsigned int capacity() const;
    // XP2 declaration 0x27cc820
    unsigned int entry_size() const;
    // XP2 declaration 0x27cc830
    unsigned int max_allocated() const;
    // XP2 declaration 0x27cc840
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27cc890
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27cc8b0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27cc940
    void clear();
protected:
    // XP2 declaration 0x27ccbd0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27cd540
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27cd560
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27cd5a0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168">> {
public:
    // XP2 declaration 0x27cfaa0
    KeyedBlockContainer();
    // XP2 declaration 0x27cfb00
    ~KeyedBlockContainer();
    // XP2 declaration 0x27cfb40
    void destroy();
    // XP2 declaration 0x27cfb50
    unsigned int size() const;
    // XP2 declaration 0x27cfb60
    unsigned int capacity() const;
    // XP2 declaration 0x27cfb70
    unsigned int entry_size() const;
    // XP2 declaration 0x27cfb80
    unsigned int max_allocated() const;
    // XP2 declaration 0x27cfba0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>"> && x);
    // XP2 declaration 0x27cfc20
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27cfc60
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27cfcd0
    void clear();
protected:
    // XP2 declaration 0x27cff70
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27d0b00
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d0b20
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27d0b60
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152">> {
public:
    // XP2 declaration 0x27d9300
    KeyedBlockContainer();
    // XP2 declaration 0x27d9360
    ~KeyedBlockContainer();
    // XP2 declaration 0x27d93a0
    void destroy();
    // XP2 declaration 0x27d93b0
    unsigned int size() const;
    // XP2 declaration 0x27d93c0
    unsigned int capacity() const;
    // XP2 declaration 0x27d93d0
    unsigned int entry_size() const;
    // XP2 declaration 0x27d93e0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27d9400
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>"> && x);
    // XP2 declaration 0x27d9480
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27d94c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27d9530
    void clear();
protected:
    // XP2 declaration 0x27d97d0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27da4e0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27da500
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27da540
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152">> {
public:
    // XP2 declaration 0x27db310
    KeyedBlockContainer();
    // XP2 declaration 0x27db370
    ~KeyedBlockContainer();
    // XP2 declaration 0x27db3b0
    void destroy();
    // XP2 declaration 0x27db3c0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27db410
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27db430
    unsigned int size() const;
    // XP2 declaration 0x27db440
    unsigned int capacity() const;
    // XP2 declaration 0x27db450
    unsigned int entry_size() const;
    // XP2 declaration 0x27db460
    unsigned int max_allocated() const;
    // XP2 declaration 0x27db470
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27db500
    void clear();
protected:
    // XP2 declaration 0x27db750
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27dc0e0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27dc100
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27dc140
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x27dce50
    KeyedBlockContainer();
    // XP2 declaration 0x27dceb0
    ~KeyedBlockContainer();
    // XP2 declaration 0x27dcef0
    void destroy();
    // XP2 declaration 0x27dcf00
    unsigned int size() const;
    // XP2 declaration 0x27dcf10
    unsigned int capacity() const;
    // XP2 declaration 0x27dcf20
    unsigned int entry_size() const;
    // XP2 declaration 0x27dcf30
    unsigned int max_allocated() const;
    // XP2 declaration 0x27dcf50
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>"> && x);
    // XP2 declaration 0x27dcfd0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27dd010
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27dd080
    void clear();
protected:
    // XP2 declaration 0x27dd320
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27ddce0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27ddd00
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27ddd40
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144">> {
public:
    // XP2 declaration 0x27e08d0
    KeyedBlockContainer();
    // XP2 declaration 0x27e0930
    ~KeyedBlockContainer();
    // XP2 declaration 0x27e0970
    void destroy();
    // XP2 declaration 0x27e0980
    unsigned int size() const;
    // XP2 declaration 0x27e0990
    unsigned int capacity() const;
    // XP2 declaration 0x27e09a0
    unsigned int entry_size() const;
    // XP2 declaration 0x27e09b0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27e09d0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>"> && x);
    // XP2 declaration 0x27e0a30
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27e0a70
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27e0ae0
    void clear();
protected:
    // XP2 declaration 0x27e0d80
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27e17d0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27e17f0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27e1830
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x27decb0
    KeyedBlockContainer();
    // XP2 declaration 0x27ded10
    ~KeyedBlockContainer();
    // XP2 declaration 0x27ded50
    void destroy();
    // XP2 declaration 0x27ded60
    unsigned int size() const;
    // XP2 declaration 0x27ded70
    unsigned int capacity() const;
    // XP2 declaration 0x27ded80
    unsigned int entry_size() const;
    // XP2 declaration 0x27ded90
    unsigned int max_allocated() const;
    // XP2 declaration 0x27deda0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27dedf0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27dee10
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27deea0
    void clear();
protected:
    // XP2 declaration 0x27df130
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27dfa80
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27dfaa0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27dfae0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688">> {
public:
    // XP2 declaration 0x27e64d0
    KeyedBlockContainer();
    // XP2 declaration 0x27e6530
    ~KeyedBlockContainer();
    // XP2 declaration 0x27e6570
    void destroy();
    // XP2 declaration 0x27e6580
    unsigned int size() const;
    // XP2 declaration 0x27e6590
    unsigned int capacity() const;
    // XP2 declaration 0x27e65a0
    unsigned int entry_size() const;
    // XP2 declaration 0x27e65b0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27e65c0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27e6610
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27e6630
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27e66c0
    void clear();
protected:
    // XP2 declaration 0x27e6950
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27e72f0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27e7310
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27e7350
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224">> {
public:
    // XP2 declaration 0x27e8db0
    KeyedBlockContainer();
    // XP2 declaration 0x27e8e10
    ~KeyedBlockContainer();
    // XP2 declaration 0x27e8e50
    void destroy();
    // XP2 declaration 0x27e8e60
    unsigned int size() const;
    // XP2 declaration 0x27e8e70
    unsigned int capacity() const;
    // XP2 declaration 0x27e8e80
    unsigned int entry_size() const;
    // XP2 declaration 0x27e8e90
    unsigned int max_allocated() const;
    // XP2 declaration 0x27e8ea0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27e8ef0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27e8f10
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27e8fa0
    void clear();
protected:
    // XP2 declaration 0x27e9230
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27e9b80
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27e9ba0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27e9be0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688">> {
public:
    // XP2 declaration 0x27eada0
    KeyedBlockContainer();
    // XP2 declaration 0x27eae00
    ~KeyedBlockContainer();
    // XP2 declaration 0x27eae40
    void destroy();
    // XP2 declaration 0x27eae50
    unsigned int size() const;
    // XP2 declaration 0x27eae60
    unsigned int capacity() const;
    // XP2 declaration 0x27eae70
    unsigned int entry_size() const;
    // XP2 declaration 0x27eae80
    unsigned int max_allocated() const;
    // XP2 declaration 0x27eaea0
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>"> && x);
    // XP2 declaration 0x27eaf20
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27eaf60
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27eafd0
    void clear();
protected:
    // XP2 declaration 0x27eb270
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27ebd00
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27ebd20
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27ebd60
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736">> {
public:
    // XP2 declaration 0x27ed6b0
    KeyedBlockContainer();
    // XP2 declaration 0x27ed710
    ~KeyedBlockContainer();
    // XP2 declaration 0x27ed750
    void destroy();
    // XP2 declaration 0x27ed760
    unsigned int size() const;
    // XP2 declaration 0x27ed770
    unsigned int capacity() const;
    // XP2 declaration 0x27ed780
    unsigned int entry_size() const;
    // XP2 declaration 0x27ed790
    unsigned int max_allocated() const;
    // XP2 declaration 0x27ed7a0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27ed7f0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27ed810
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27ed8a0
    void clear();
protected:
    // XP2 declaration 0x27edb30
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27ee4a0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27ee4c0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27ee500
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280">> {
public:
    // XP2 declaration 0x27ef3b0
    KeyedBlockContainer();
    // XP2 declaration 0x27ef410
    ~KeyedBlockContainer();
    // XP2 declaration 0x27ef450
    void destroy();
    // XP2 declaration 0x27ef470
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>"> && x);
    // XP2 declaration 0x27ef4f0
    unsigned int size() const;
    // XP2 declaration 0x27ef500
    unsigned int capacity() const;
    // XP2 declaration 0x27ef510
    unsigned int entry_size() const;
    // XP2 declaration 0x27ef520
    unsigned int max_allocated() const;
    // XP2 declaration 0x27ef530
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27ef570
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27ef5e0
    void clear();
protected:
    // XP2 declaration 0x27ef840
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27f0260
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27f0280
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27f02c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840">> {
public:
    // XP2 declaration 0x27f1a80
    KeyedBlockContainer();
    // XP2 declaration 0x27f1ae0
    ~KeyedBlockContainer();
    // XP2 declaration 0x27f1b20
    void destroy();
    // XP2 declaration 0x27f1b30
    unsigned int size() const;
    // XP2 declaration 0x27f1b40
    unsigned int capacity() const;
    // XP2 declaration 0x27f1b50
    unsigned int entry_size() const;
    // XP2 declaration 0x27f1b60
    unsigned int max_allocated() const;
    // XP2 declaration 0x27f1b70
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27f1bc0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27f1be0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27f1c70
    void clear();
protected:
    // XP2 declaration 0x27f1f00
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27f28e0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27f2900
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27f2940
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>, 3840>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x27f6690
    KeyedBlockContainer();
    // XP2 declaration 0x27f66f0
    ~KeyedBlockContainer();
    // XP2 declaration 0x27f6730
    void destroy();
    // XP2 declaration 0x27f6740
    unsigned int size() const;
    // XP2 declaration 0x27f6750
    unsigned int capacity() const;
    // XP2 declaration 0x27f6760
    unsigned int entry_size() const;
    // XP2 declaration 0x27f6770
    unsigned int max_allocated() const;
    // XP2 declaration 0x27f6790
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>"> && x);
    // XP2 declaration 0x27f6810
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27f6850
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27f68c0
    void clear();
protected:
    // XP2 declaration 0x27f6b60
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27f7520
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27f7540
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27f7580
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992">> {
public:
    // XP2 declaration 0x27ff9f0
    KeyedBlockContainer();
    // XP2 declaration 0x27ffa50
    ~KeyedBlockContainer();
    // XP2 declaration 0x27ffa90
    void destroy();
    // XP2 declaration 0x27ffaa0
    unsigned int size() const;
    // XP2 declaration 0x27ffab0
    unsigned int capacity() const;
    // XP2 declaration 0x27ffac0
    unsigned int entry_size() const;
    // XP2 declaration 0x27ffad0
    unsigned int max_allocated() const;
    // XP2 declaration 0x27ffb20
    // DWARF: GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::KeyType Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> && x);
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::KeyType"> Alloc(xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>"> && x);
    // XP2 declaration 0x27ffbb0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27ffbf0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27ffc60
    void clear();
protected:
    // XP2 declaration 0x27fff70
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2800b60
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2800b80
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2800bc0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x27fb5a0
    KeyedBlockContainer();
    // XP2 declaration 0x27fb600
    ~KeyedBlockContainer();
    // XP2 declaration 0x27fb640
    void destroy();
    // XP2 declaration 0x27fb650
    unsigned int size() const;
    // XP2 declaration 0x27fb660
    unsigned int capacity() const;
    // XP2 declaration 0x27fb670
    unsigned int entry_size() const;
    // XP2 declaration 0x27fb680
    unsigned int max_allocated() const;
    // XP2 declaration 0x27fb690
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27fb6e0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27fb700
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27fb790
    void clear();
protected:
    // XP2 declaration 0x27fba20
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27fc370
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27fc390
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27fc3d0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768">> {
public:
    // XP2 declaration 0x27fd180
    KeyedBlockContainer();
    // XP2 declaration 0x27fd1e0
    ~KeyedBlockContainer();
    // XP2 declaration 0x27fd220
    void destroy();
    // XP2 declaration 0x27fd230
    unsigned int size() const;
    // XP2 declaration 0x27fd240
    unsigned int capacity() const;
    // XP2 declaration 0x27fd250
    unsigned int entry_size() const;
    // XP2 declaration 0x27fd260
    unsigned int max_allocated() const;
    // XP2 declaration 0x27fd270
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x27fd2c0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27fd2e0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x27fd370
    void clear();
protected:
    // XP2 declaration 0x27fd600
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x27fdf40
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x27fdf60
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x27fdfa0
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152">> {
public:
    // XP2 declaration 0x2801a40
    KeyedBlockContainer();
    // XP2 declaration 0x2801aa0
    ~KeyedBlockContainer();
    // XP2 declaration 0x2801ae0
    void destroy();
    // XP2 declaration 0x2801af0
    unsigned int size() const;
    // XP2 declaration 0x2801b00
    unsigned int capacity() const;
    // XP2 declaration 0x2801b10
    unsigned int entry_size() const;
    // XP2 declaration 0x2801b20
    unsigned int max_allocated() const;
    // XP2 declaration 0x2801b30
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2801b80
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2801ba0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2801c30
    void clear();
protected:
    // XP2 declaration 0x2801ec0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2802810
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2802830
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2802870
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896">> {
public:
    // XP2 declaration 0x2803850
    KeyedBlockContainer();
    // XP2 declaration 0x28038b0
    ~KeyedBlockContainer();
    // XP2 declaration 0x28038f0
    void destroy();
    // XP2 declaration 0x2803900
    unsigned int size() const;
    // XP2 declaration 0x2803910
    unsigned int capacity() const;
    // XP2 declaration 0x2803920
    unsigned int entry_size() const;
    // XP2 declaration 0x2803930
    unsigned int max_allocated() const;
    // XP2 declaration 0x2803940
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2803990
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x28039b0
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2803a40
    void clear();
protected:
    // XP2 declaration 0x2803cd0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x2804620
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2804640
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2804680
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640">> {
public:
    // XP2 declaration 0x2808520
    KeyedBlockContainer();
    // XP2 declaration 0x2808580
    ~KeyedBlockContainer();
    // XP2 declaration 0x28085c0
    void destroy();
    // XP2 declaration 0x28085d0
    unsigned int size() const;
    // XP2 declaration 0x28085e0
    unsigned int capacity() const;
    // XP2 declaration 0x28085f0
    unsigned int entry_size() const;
    // XP2 declaration 0x2808600
    unsigned int max_allocated() const;
    // XP2 declaration 0x2808610
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x2808660
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2808680
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x2808710
    void clear();
protected:
    // XP2 declaration 0x28089a0
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x28092f0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x2809310
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x2809350
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

template<> class KeyedBlockContainer<xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640">> {
public:
    // XP2 declaration 0x2809ff0
    KeyedBlockContainer();
    // XP2 declaration 0x280a050
    ~KeyedBlockContainer();
    // XP2 declaration 0x280a090
    void destroy();
    // XP2 declaration 0x280a0a0
    unsigned int size() const;
    // XP2 declaration 0x280a0b0
    unsigned int capacity() const;
    // XP2 declaration 0x280a0c0
    unsigned int entry_size() const;
    // XP2 declaration 0x280a0d0
    unsigned int max_allocated() const;
    // XP2 declaration 0x280a0e0
    // DWARF: KeyType Alloc();
    xp2::Type<"KeyType"> Alloc();
    // XP2 declaration 0x280a130
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> & operator[](KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>"> & operator[](xp2::Type<"KeyType"> key);
    // XP2 declaration 0x280a150
    // DWARF: bool is_element_valid(KeyType key) const;
    bool is_element_valid(xp2::Type<"KeyType"> key) const;
    // XP2 declaration 0x280a1e0
    void clear();
protected:
    // XP2 declaration 0x280a470
    void UpdateMaxAllocated();
public:
    // XP2 declaration 0x280adc0
    // DWARF: void Free(KeyType key);
    void Free(xp2::Type<"KeyType"> key);
    // XP2 declaration 0x280ade0
    void max_reserve(unsigned int uiMaxReservedEntries);
protected:
    // XP2 declaration 0x280ae20
    // DWARF: GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry> * FindAndRemove(KeyType key);
    xp2::Type<"GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>"> * FindAndRemove(xp2::Type<"KeyType"> key);
private:
    xp2::Type<"const uint"> INVALID_KEY;
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::ITERABLE_ALLOCATOR"> m_kAllocator;  // 0x0
    xp2::Type<"GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>::XREF_CONTAINER"> m_kXRef;  // 0x20
    xp2::Type<"KeyType"> m_kNextKey;  // 0x48
    unsigned int m_uiMaxAllocated;  // 0x4c
};

} // namespace xp2::GameCore::Cache
