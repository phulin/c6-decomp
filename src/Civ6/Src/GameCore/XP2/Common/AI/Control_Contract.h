#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI::Control { class Contract; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI::Control { class Handle; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Control::Handle &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Control::Handle &);
}

namespace GameCore::AI::Control {

class Handle {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Control::Handle &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Control::Handle &);
    GameCore::AI::Control::Contract * m_contract;
    GameCore::PlayerTypes m_player;
    GameCore::IDType m_id;
public:
    // XP2 declaration 0x20182e0
    Handle();
    // XP2 declaration 0x20182f0
    ~Handle();
    // XP2 declaration 0x20183c0
    Handle(GameCore::AI::Control::Handle && other);
    // XP2 declaration 0x20183e0
    GameCore::AI::Control::Handle & operator=(GameCore::AI::Control::Handle && rhs);
    // XP2 declaration 0x2018410
    Handle(const GameCore::AI::Control::Handle & other);
    // XP2 declaration 0x2018470
    GameCore::AI::Control::Handle & operator=(const GameCore::AI::Control::Handle & rhs);
    // XP2 declaration 0x20184a0
    void InitializePostLoad();
    // XP2 declaration 0x2018510
    GameCore::AI::Control::Contract * get();
    // XP2 declaration 0x2018550
    const GameCore::AI::Control::Contract * get() const;
    // XP2 declaration 0x1fe3a80
    GameCore::AI::Control::Contract * operator->();
    // XP2 declaration 0x1fe4900
    const GameCore::AI::Control::Contract * operator->() const;
    // XP2 declaration 0x2018430
    void Subscribe(GameCore::AI::Control::Contract * contract);
    // XP2 declaration 0x20184c0
    void Subscribe(GameCore::PlayerTypes player, GameCore::IDType id);
    // XP2 declaration 0x2018310
    void Release();
    // XP2 declaration 0x1fe48b0
    bool operator==(const GameCore::AI::Control::Contract * rhs) const;
    // XP2 declaration 0x1fe48d0
    bool operator!=(const GameCore::AI::Control::Contract * rhs) const;
    // XP2 declaration 0x2018560
    AutoVariableString toString() const;
    // XP2 declaration 0x1fe5960
    // XP2 declaration 0x26d16b0
    // XP2 declaration 0x26d1760
    // XP2 declaration 0x26e0210
    // XP2 declaration 0x2702ed0
    template<class MethodT0>
    MethodT0 * As();
    // XP2 declaration 0x1fe4c00
    // XP2 declaration 0x26d1670
    // XP2 declaration 0x26d1690
    // XP2 declaration 0x26e0200
    template<class MethodT0>
    const MethodT0 * As() const;
};

} // namespace GameCore::AI::Control

class FAutoArchive;
namespace GameCore::AI { class CityBuild; }
namespace GameCore::AI::Control { class Factory; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI::Control { class Manager; }
namespace GameCore::AI { class CultureAi; }
namespace GameCore::AI { class Diplomatic; }
namespace GameCore::AI { class Economic; }
namespace GameCore::AI { class Religious; }
namespace GameCore::AI { class Research; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::AI::Control { class Contract; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Control::Contract &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Control::Contract &);
}

namespace GameCore::AI::Control {

class Contract {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Control::Contract &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Control::Contract &);
    friend class Handle;
    friend class Factory;
    friend class Manager;
public:
    enum class ContractProgress : int { CP_INVALID = 0, CP_CLAIMED = 1, CP_SUBMITTED = 2, CP_ACCEPTED = 3, CP_FAILED = 4, CP_IN_PROGRESS = 5, CP_CANCELLED = 6, CP_COMPLETED = 7, };
protected:
    FAutoArchiveClassContainer<GameCore::AI::Control::Contract> m_syncArchive;
private:
    GameCore::AI::Control::ContractType m_contractType;
    FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract> m_status;
    FAutoVariable<int, GameCore::AI::Control::Contract> m_priority;
    FAutoVariable<int, GameCore::AI::Control::Contract> m_timeLimit;
    FAutoVariable<int, GameCore::AI::Control::Contract> m_timeEstimate;
    FAutoVariable<unsigned int, GameCore::AI::Control::Contract> m_id;
    FAutoVariable<unsigned int, GameCore::AI::Control::Contract> m_owner;
    FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract> m_player;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Control::Contract> m_extraPresentValue;
    int m_numHandles;
public:
    // XP2 declaration 0x2018960
    // XP2 declaration 0x2018ac0
    virtual ~Contract();
    // XP2 declaration 0x200dbd0
    virtual void InitializePostLoad();
    // XP2 declaration 0x200e6c0
    virtual bool Execute(GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e5c0
    virtual bool Execute(GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e5d0
    virtual bool Execute(GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200e6d0
    virtual bool Execute(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200e6e0
    virtual bool Execute(GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e5e0
    virtual bool Execute(GameCore::AI::Research & controller);
    // XP2 declaration 0x200e6f0
    virtual bool Update(const GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e5f0
    virtual bool Update(const GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e600
    virtual bool Update(const GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200e700
    virtual bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200e710
    virtual bool Update(const GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e610
    virtual bool Update(const GameCore::AI::Research & controller);
    // XP2 declaration 0x200e720
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200e620
    virtual bool Validate(const GameCore::AI::CultureAi & controller) const;
    // XP2 declaration 0x200e630
    virtual bool Validate(const GameCore::AI::Diplomatic & controller) const;
    // XP2 declaration 0x200e730
    virtual bool Validate(const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x200e740
    virtual bool Validate(const GameCore::AI::Religious & controller) const;
    // XP2 declaration 0x200e640
    virtual bool Validate(const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200e750
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200e650
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200dca0
    GameCore::IDType GetId() const;
    // XP2 declaration 0x200dc60
    GameCore::IDType GetOwner() const;
    // XP2 declaration 0x1fe48c0
    GameCore::AI::Control::Contract::ContractProgress GetProgress() const;
    // XP2 declaration 0x1fe5790
    int GetPriority() const;
    // XP2 declaration 0x1fe48e0
    GameCore::FixedPoint GetPresentValue() const;
    // XP2 declaration 0x200dcf0
    int GetTimeLimit() const;
    // XP2 declaration 0x2702bf0
    void SetTimeLimit(int limit);
    // XP2 declaration 0x2019140
    void Claim(GameCore::IDType owner);
    void SubmitContract(GameCore::IDType);
    // XP2 declaration 0x2021200
    void SubmitContract();
    // XP2 declaration 0x1fe3a90
    void FailContract();
    // XP2 declaration 0x1fe4b80
    void CancelContract();
    // XP2 declaration 0x200df40
    void CompleteContract();
    // XP2 declaration 0x2021310
    void MarkContractAccepted();
    void InvalidateContract();
    // XP2 declaration 0x26db260
    int TimeEstimate() const;
    bool operator<(const GameCore::AI::Control::Contract &) const;
    // XP2 declaration 0x201cd30
    FAutoArchive & GetAutoArchive();
protected:
    // XP2 declaration 0x20185c0
    Contract();
    // XP2 declaration 0x2018ae0
    GameCore::AI::Control::Handle InitializeBase(GameCore::PlayerTypes player, GameCore::IDType systemOwner, int priority);
    // XP2 declaration 0x200dc40
    void SetStatus(GameCore::AI::Control::Contract::ContractProgress status);
    // XP2 declaration 0x200dc00
    void SetPresentValue(GameCore::FixedPoint value);
    // XP2 declaration 0x200dcc0
    void SetEstimate(int estimate);
    // XP2 declaration 0x200d8d0
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x2018bd0
    const char * GetStatusString(GameCore::AI::Control::Contract::ContractProgress progress) const;
    // XP2 declaration 0x2018be0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2018cc0
    virtual void Write(::Serialization::OStream & stream) const;
private:
    // XP2 declaration 0x2018b80
    void InitArchive();
    // XP2 declaration 0x2018e00
    void AddHandle();
    // XP2 declaration 0x2018e20
    bool RemoveHandle();
public:
    // XP2 declaration 0x200e970
    // XP2 declaration 0x200e980
    // XP2 declaration 0x200e990
    // XP2 declaration 0x200f460
    // XP2 declaration 0x200f470
    // XP2 declaration 0x200f480
    template<class MethodT0>
    bool Execute(MethodT0 & controller);
    // XP2 declaration 0x200e9a0
    // XP2 declaration 0x200e9b0
    // XP2 declaration 0x200e9c0
    // XP2 declaration 0x200f490
    // XP2 declaration 0x200f4a0
    // XP2 declaration 0x200f4b0
    template<class MethodT0>
    bool Update(const MethodT0 & controller);
    // XP2 declaration 0x200e9d0
    // XP2 declaration 0x200e9e0
    // XP2 declaration 0x200e9f0
    // XP2 declaration 0x200f4c0
    // XP2 declaration 0x200f4d0
    // XP2 declaration 0x200f4e0
    template<class MethodT0>
    bool Validate(const MethodT0 & controller) const;
    // XP2 declaration 0x200ea00
    // XP2 declaration 0x200f4f0
    // XP2 declaration 0x20a8da0
    // XP2 declaration 0x217a5c0
    template<class MethodT0>
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const MethodT0 & controller) const;
};

// Linux XP2 RVA 0x200dca0
inline IDType Contract::GetId() const { return m_id.get(); }

// Linux XP2 RVA 0x200e970
// Linux XP2 RVA 0x200e980
// Linux XP2 RVA 0x200e990
// Linux XP2 RVA 0x200f460
// Linux XP2 RVA 0x200f470
// Linux XP2 RVA 0x200f480
template<class Controller>
bool Contract::Execute(Controller&) {
    return false;
}

// Linux XP2 RVA 0x200e9a0
// Linux XP2 RVA 0x200e9b0
// Linux XP2 RVA 0x200e9c0
// Linux XP2 RVA 0x200f490
// Linux XP2 RVA 0x200f4a0
// Linux XP2 RVA 0x200f4b0
template<class Controller>
bool Contract::Update(const Controller&) {
    return false;
}

// Linux XP2 RVA 0x200e9d0
// Linux XP2 RVA 0x200e9e0
// Linux XP2 RVA 0x200e9f0
// Linux XP2 RVA 0x200f4c0
// Linux XP2 RVA 0x200f4d0
// Linux XP2 RVA 0x200f4e0
template<class Controller>
bool Contract::Validate(const Controller&) const {
    return false;
}

// Linux XP2 RVA 0x200ea00
// Linux XP2 RVA 0x200f4f0
// Linux XP2 RVA 0x20a8da0
// Linux XP2 RVA 0x217a5c0
template<class Controller>
void Contract::LogContract(GameCore::Interfaces::ILogFile1*, const Controller&) const {}

// Linux XP2 RVA 0x1fe48b0
inline bool Handle::operator==(const Contract* rhs) const {
    return m_contract == rhs;
}

// Linux XP2 RVA 0x1fe48d0
inline bool Handle::operator!=(const Contract* rhs) const {
    return m_contract != rhs;
}

template<class ContractT>
ContractT* Handle::As() {
    return static_cast<ContractT*>(get());
}

template<class ContractT>
const ContractT* Handle::As() const {
    return static_cast<const ContractT*>(get());
}

inline GameCore::AI::Control::Contract * Handle::operator->() {
    return get();
}
}
namespace GameCore::AI::Control {
inline const GameCore::AI::Control::Contract * Handle::operator->() const {
    return get();
}
}

namespace GameCore::AI::Control {
inline IDType Contract::GetOwner() const { return m_owner.get(); }
}
namespace GameCore::AI::Control {
inline Contract::ContractProgress Contract::GetProgress() const { return m_status.get(); }
}
namespace GameCore::AI::Control {
inline FixedPoint Contract::GetPresentValue() const { return m_extraPresentValue.get(); }
}
namespace GameCore::AI::Control {
inline void Contract::SetPresentValue(FixedPoint value) { m_extraPresentValue = value; }
}
namespace GameCore::AI::Control {
inline void Contract::Claim(IDType owner) {
    m_status = ContractProgress::CP_CLAIMED;
    m_owner = owner;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress status) {
    m_status = status;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetEstimate(int estimate) {
    m_timeEstimate = estimate;
}
}
namespace GameCore::AI::Control {
inline void Contract::CompleteContract() {
    m_status = ContractProgress::CP_COMPLETED;
}
}
namespace GameCore::AI::Control {
inline FAutoArchive & Contract::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI::Control {
inline void Contract::SubmitContract() {
    m_status = ContractProgress::CP_SUBMITTED;
}
}
namespace GameCore::AI::Control {
inline void Contract::MarkContractAccepted() {
    m_status = ContractProgress::CP_ACCEPTED;
}
}
namespace GameCore::AI::Control {
inline void Contract::SetTimeLimit(int limit) {
    m_timeLimit = limit;
}
}
inline int GameCore::AI::Control::Contract::GetPriority() const { return m_priority.get(); }
inline int GameCore::AI::Control::Contract::GetTimeLimit() const { return m_timeLimit.get(); }
inline int GameCore::AI::Control::Contract::TimeEstimate() const { return m_timeEstimate.get(); }
inline GameCore::PlayerTypes GameCore::AI::Control::Contract::GetPlayer() const { return m_player.get(); }
inline void GameCore::AI::Control::Contract::InitializePostLoad() {
}

namespace GameCore::AI::Control {
inline void Contract::FailContract() { m_status = ContractProgress::CP_FAILED; }
}
namespace GameCore::AI::Control {
inline void Contract::CancelContract() { m_status = ContractProgress::CP_CANCELLED; }
}
namespace GameCore::AI::Control {
inline void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    LogContract<Research>(log, controller);
}
}
namespace GameCore::AI::Control {
inline void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    LogContract<CityBuild>(log, controller);
}
}
namespace GameCore::AI::Control {
inline void Contract::AddHandle() {
    ++m_numHandles;
}
}
namespace GameCore::AI::Control {
inline bool Contract::RemoveHandle() {
    return --m_numHandles == 0;
}
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200e5c0
inline bool Contract::Execute(GameCore::AI::CultureAi & controller) {
    return Execute<CultureAi>(controller);
}

// Linux XP2 RVA 0x200e5d0
inline bool Contract::Execute(GameCore::AI::Diplomatic & controller) {
    return Execute<Diplomatic>(controller);
}

// Linux XP2 RVA 0x200e5e0
inline bool Contract::Execute(GameCore::AI::Research & controller) {
    return Execute<Research>(controller);
}

// Linux XP2 RVA 0x200e5f0
inline bool Contract::Update(const GameCore::AI::CultureAi & controller) {
    return Update<CultureAi>(controller);
}

// Linux XP2 RVA 0x200e600
inline bool Contract::Update(const GameCore::AI::Diplomatic & controller) {
    return Update<Diplomatic>(controller);
}

// Linux XP2 RVA 0x200e610
inline bool Contract::Update(const GameCore::AI::Research & controller) {
    return Update<Research>(controller);
}

// Linux XP2 RVA 0x200e620
inline bool Contract::Validate(const GameCore::AI::CultureAi & controller) const {
    return Validate<CultureAi>(controller);
}

// Linux XP2 RVA 0x200e630
inline bool Contract::Validate(const GameCore::AI::Diplomatic & controller) const {
    return Validate<Diplomatic>(controller);
}

// Linux XP2 RVA 0x200e640
inline bool Contract::Validate(const GameCore::AI::Research & controller) const {
    return Validate<Research>(controller);
}

// Linux XP2 RVA 0x200e6c0
inline bool Contract::Execute(GameCore::AI::CityBuild & controller) {
    return Execute<CityBuild>(controller);
}

// Linux XP2 RVA 0x200e6d0
inline bool Contract::Execute(GameCore::AI::Economic & controller) {
    return Execute<Economic>(controller);
}

// Linux XP2 RVA 0x200e6e0
inline bool Contract::Execute(GameCore::AI::Religious & controller) {
    return Execute<Religious>(controller);
}

// Linux XP2 RVA 0x200e6f0
inline bool Contract::Update(const GameCore::AI::CityBuild & controller) {
    return Update<CityBuild>(controller);
}

// Linux XP2 RVA 0x200e700
inline bool Contract::Update(const GameCore::AI::Economic & controller) {
    return Update<Economic>(controller);
}

// Linux XP2 RVA 0x200e710
inline bool Contract::Update(const GameCore::AI::Religious & controller) {
    return Update<Religious>(controller);
}

// Linux XP2 RVA 0x200e720
inline bool Contract::Validate(const GameCore::AI::CityBuild & controller) const {
    return Validate<CityBuild>(controller);
}

// Linux XP2 RVA 0x200e730
inline bool Contract::Validate(const GameCore::AI::Economic & controller) const {
    return Validate<Economic>(controller);
}

// Linux XP2 RVA 0x200e740
inline bool Contract::Validate(const GameCore::AI::Religious & controller) const {
    return Validate<Religious>(controller);
}

} // namespace GameCore::AI::Control

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::Control {

// XP2 declaration 0x2018d60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Contract::ContractProgress & readFrom);
// XP2 declaration 0x2018d90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Contract::ContractProgress & writeTo);

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {
Serialization::OStream& operator<<(Serialization::OStream&, const Contract::ContractProgress&);
Serialization::IStream& operator>>(Serialization::IStream&, Contract::ContractProgress&);
} // namespace GameCore::AI::Control
