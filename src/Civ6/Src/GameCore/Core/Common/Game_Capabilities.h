#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_OwnershipTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Capabilities {

class PlayerAllowances {
    std::vector<GameCore::AllowanceTypes, std::allocator<GameCore::AllowanceTypes> > m_aAllowances;
public:
    // XP2 declaration 0x29652b0
    GameCore::AllowanceTypes Get(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29652d0
    void Set(GameCore::PlayerTypes ePlayer, GameCore::AllowanceTypes eAllowance);
    // XP2 declaration 0x29652f0
    void ClearTo(uint uiSize, GameCore::AllowanceTypes eAllowance);
    // XP2 declaration 0x2965310
    bool operator==(const GameCore::Game::Capabilities::PlayerAllowances & rhs) const;
};

} // namespace GameCore::Game::Capabilities

namespace GameCore::Game::Capabilities { class PlayerAllowances; }

namespace GameCore::Game::Capabilities {

class Instance {
public:
    uint m_hType;
    const GameCore::Game::Capabilities::PlayerAllowances * m_pkPlayerAllowances;
    Instance();
    // XP2 declaration 0x2965ac0
    Instance(uint hType);
    Instance(uint, const GameCore::Game::Capabilities::PlayerAllowances *);
    // XP2 declaration 0x2965af0
    uint GetType() const;
    // XP2 declaration 0x2965b70
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2965b00
    void SetAllowances(const GameCore::Game::Capabilities::PlayerAllowances * pkPlayerAllowances);
    // XP2 declaration 0x2966370
    bool operator<(const GameCore::Game::Capabilities::Instance & rhs) const;
};

} // namespace GameCore::Game::Capabilities

namespace GameCore::Game::Capabilities { class Instance; }

namespace GameCore::Game::Capabilities {

class InstanceComparator {
public:
    // XP2 declaration 0x29669c0
    bool operator()(const GameCore::Game::Capabilities::Instance & a, const GameCore::Game::Capabilities::Instance & b) const;
    // XP2 declaration 0x29669b0
    bool operator()(const GameCore::Game::Capabilities::Instance & a, const uint & b) const;
};

} // namespace GameCore::Game::Capabilities

namespace Database { class IDatabaseConnection1; }
namespace GameCore::Game::Capabilities { class Instance; }
namespace GameCore::Game::Capabilities { class PlayerAllowances; }
namespace GameCore::Game { class IInstance; }

namespace GameCore::Game::Capabilities {

class Manager {
    using SharedPlayerAllowances = std::list<GameCore::Game::Capabilities::PlayerAllowances, std::allocator<GameCore::Game::Capabilities::PlayerAllowances> >;
    std::vector<GameCore::Game::Capabilities::Instance, std::allocator<GameCore::Game::Capabilities::Instance> > m_Capabilities;
    GameCore::Game::Capabilities::Manager::SharedPlayerAllowances m_kSharedPlayerAllowances;
public:
    // XP2 declaration 0x2965360
    Manager(::Database::IDatabaseConnection1 * pDatabase);
    Manager(const GameCore::Game::Capabilities::Manager &);
    GameCore::Game::Capabilities::Manager & operator=(const GameCore::Game::Capabilities::Manager &);
    // XP2 declaration 0x290deb0
    ~Manager() = default;
    // XP2 declaration 0x2965520
    void Initialize(GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x29653b0
    void Initialize(::Database::IDatabaseConnection1 * pDatabase);
    // XP2 declaration 0x29656e0
    bool HasCapability(const char * szCapability) const;
    // XP2 declaration 0x2965700
    bool HasCapability(uint32_t uiCapabilityHash) const;
    // XP2 declaration 0x2965730
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes ePlayer, const char * szCapability) const;
    // XP2 declaration 0x2965760
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes ePlayer, uint32_t uiCapabilityHash) const;
    // XP2 declaration 0x29657c0
    static const GameCore::Game::Capabilities::Manager & Get();
    // XP2 declaration 0x29658e0
    static const GameCore::Game::Capabilities::Manager & GetInstance();
    // XP2 declaration 0x2965850
    static GameCore::Game::Capabilities::Manager & Edit();
    // XP2 declaration 0x29658f0
    static bool HasInstance();
private:
    // XP2 declaration 0x2965530
    void IntializePlayerAllowances();
    // XP2 declaration 0x2965670
    const GameCore::Game::Capabilities::PlayerAllowances * GetSharedAllowance(const GameCore::Game::Capabilities::PlayerAllowances & kAllownaces);
};

inline GameCore::AllowanceTypes PlayerAllowances::Get(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<uint>(ePlayer);
    return index < m_aAllowances.size() ? m_aAllowances[index] : AllowanceTypes::None;
}
}

namespace GameCore::Game::Capabilities {
inline bool PlayerAllowances::operator==(const GameCore::Game::Capabilities::PlayerAllowances & rhs) const {
    return m_aAllowances == rhs.m_aAllowances;
}
}

namespace GameCore::Game::Capabilities {
inline Instance::Instance(uint hType) : m_hType(hType), m_pkPlayerAllowances(nullptr) {}
}
namespace GameCore::Game::Capabilities {
inline AllowanceTypes Instance::GetAllowance(PlayerTypes player) const {
    return m_pkPlayerAllowances ? m_pkPlayerAllowances->Get(player) : AllowanceTypes::Full;
}
}
namespace GameCore::Game::Capabilities {
inline bool Instance::operator<(const Instance& rhs) const {
    return m_hType < rhs.m_hType;
}
}

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965af0
inline uint Instance::GetType() const {
    return m_hType;
}

// Linux XP2 RVA 0x2965b00
inline void Instance::SetAllowances(const PlayerAllowances* allowances) {
    m_pkPlayerAllowances = allowances;
}

inline bool InstanceComparator::operator()(const Instance& a, const uint& b) const {
    return a.m_hType < b;
}
}
namespace GameCore::Game::Capabilities {
inline bool InstanceComparator::operator()(const Instance& a, const Instance& b) const {
    return a.m_hType < b.m_hType;
}
}

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Game::Capabilities {
inline AllowanceTypes Manager::GetAllowance(PlayerTypes player, const char* name) const {
    return name ? GetAllowance(player, Utilities::MakeHash(name)) : AllowanceTypes::None;
}
}
