#include "GameCore/Player/ComponentID.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe21f0
ComponentID::ComponentID() noexcept : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {}

// Linux XP2 RVA 0x1fe4710
ComponentID::ComponentID(PlayerTypes playerID, unsigned int objectID, Type eType) noexcept
    : m_eOwner(static_cast<std::int16_t>(playerID)), m_eType(static_cast<std::int16_t>(eType)), m_nID(objectID) {}

// Linux XP2 RVA 0x1ff8e80
ComponentID::ComponentID(const ComponentID& rhs) noexcept
    : m_eOwner(rhs.m_eOwner), m_eType(rhs.m_eType), m_nID(rhs.m_nID) {}

// Linux XP2 RVA 0x2697520
ComponentID::ComponentID(const ComponentID* prhs) noexcept : ComponentID() {
    if (prhs) {
        m_eOwner = prhs->m_eOwner;
        m_eType = prhs->m_eType;
        m_nID = prhs->m_nID;
    }
}

// Linux XP2 RVA 0x1fd0e20
ComponentID::ComponentID(std::uint64_t newBits) noexcept
    : m_eOwner(static_cast<std::int16_t>(newBits)), m_eType(static_cast<std::int16_t>(newBits >> 16)),
      m_nID(static_cast<IDType>(newBits >> 32)) {}

// Linux XP2 RVA 0x1fcd6d0
ComponentID& ComponentID::operator=(const ComponentID& rhs) noexcept {
    m_eOwner = rhs.m_eOwner;
    m_nID = rhs.m_nID;
    m_eType = rhs.m_eType;
    return *this;
}

// Linux XP2 RVA 0x1fd0e30
PlayerTypes ComponentID::GetPlayer() const noexcept { return PlayerTypes{m_eOwner}; }

// Linux XP2 RVA 0x1fe6b70
PlayerTypes ComponentID::GetOwner() const noexcept { return PlayerTypes{m_eOwner}; }

// Linux XP2 RVA 0x1fd1080
std::uint32_t ComponentID::GetID() const noexcept { return m_nID; }

// Linux XP2 RVA 0x2724910
void ComponentID::SetOwner(PlayerTypes player) noexcept { m_eOwner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x277c7f0
void ComponentID::SetPlayer(PlayerTypes player) noexcept { m_eOwner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2724930
void ComponentID::SetID(std::uint32_t value) noexcept { m_nID = value; }

// Linux XP2 RVA 0x2724940
void ComponentID::SetType(Type kind) noexcept { m_eType = static_cast<std::int16_t>(kind); }

// Linux XP2 RVA 0x2724990
void ComponentID::Set(PlayerTypes player, std::uint32_t value) noexcept {
    m_eOwner = static_cast<std::int16_t>(player);
    m_nID = value;
}

// Linux XP2 RVA 0x2c9b100
void ComponentID::Set(PlayerTypes player, std::uint32_t value, Type kind) noexcept {
    m_eOwner = static_cast<std::int16_t>(player);
    m_eType = static_cast<std::int16_t>(kind);
    m_nID = value;
}

// Linux XP2 RVA 0x2003840
void ComponentID::Reset() noexcept {
    m_eOwner = -1;
    m_nID = INVALID_ID;
}

// Linux XP2 RVA 0x21a37d0
bool ComponentID::IsInvalid() const noexcept {
    return m_eOwner == -1 && m_nID == INVALID_ID;
}

// Linux XP2 RVA 0x208e9e0
bool ComponentID::IsValid() const {
    return m_eOwner != -1 && m_nID != INVALID_ID;
}

// Linux XP2 RVA 0x2006720
bool ComponentID::operator==(const ComponentID& rhs) const {
    return m_eOwner == rhs.m_eOwner && m_nID == rhs.m_nID && m_eType == rhs.m_eType;
}

// Linux XP2 RVA 0x1fe2480
bool ComponentID::operator!=(const ComponentID& rhs) const {
    return m_eOwner != rhs.m_eOwner || m_nID != rhs.m_nID || m_eType != rhs.m_eType;
}

// Linux XP2 RVA 0x242fef0
bool ComponentID::operator<(const ComponentID& rhs) const {
    const auto bits = GetBits();
    return bits < rhs.GetBits();
}

// Linux XP2 RVA 0x2166b20
ComponentID::Type ComponentID::GetType() const noexcept { return Type{m_eType}; }

// Linux XP2 RVA 0x1fe5c30
std::uint64_t ComponentID::GetBits() const noexcept {
    return (std::uint64_t{m_nID} << 32) | (std::uint32_t{static_cast<std::uint16_t>(m_eType)} << 16)
        | static_cast<std::uint16_t>(m_eOwner);
}

// XP2 pending 0x2d56260
AutoVariableString ComponentID::toString() const {
    /* XP2 assembly
    0x2d56260: push   r14
    0x2d56262: push   rbx
    0x2d56263: push   rax
    0x2d56264: mov    rbx,rsi
    0x2d56267: mov    r14,rdi
    0x2d5626a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d5626f: mov    esi,0x40
    0x2d56274: mov    rdi,r14
    0x2d56277: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d5627c: movsx  edx,WORD PTR [rbx+0x2]
    0x2d56280: movsx  ecx,WORD PTR [rbx]
    0x2d56283: mov    r8d,DWORD PTR [rbx+0x4]
    0x2d56287: lea    rsi,[rip+0x232f33]        # 2f891c1 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1a1>
    0x2d5628e: xor    eax,eax
    0x2d56290: mov    rdi,r14
    0x2d56293: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d56298: mov    rax,r14
    0x2d5629b: add    rsp,0x8
    0x2d5629f: pop    rbx
    0x2d562a0: pop    r14
    0x2d562a2: ret
    0x2d562a3: mov    rbx,rax
    0x2d562a6: mov    rdi,r14
    0x2d562a9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d562ae: mov    rdi,rbx
    0x2d562b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d56260);
}

} // namespace GameCore::Player
