#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Control {

class Contract {
public:
    // XP2 declaration 0x1fe48c0
    // DWARF: GameCore::AI::Control::Contract::ContractProgress GetProgress() const;
    xp2::Type<"GameCore::AI::Control::Contract::ContractProgress"> GetProgress() const;
    // XP2 declaration 0x1fe48e0
    GameCore::FixedPoint GetPresentValue() const;
    // XP2 declaration 0x1fe5790
    int GetPriority() const;
protected:
    // XP2 declaration 0x200d8d0
    GameCore::PlayerTypes GetPlayer() const;
public:
    // XP2 declaration 0x200dbd0
    virtual void InitializePostLoad();
protected:
    // XP2 declaration 0x200dc00
    void SetPresentValue(GameCore::FixedPoint value);
    // XP2 declaration 0x200dc40
    // DWARF: void SetStatus(GameCore::AI::Control::Contract::ContractProgress status);
    void SetStatus(xp2::Type<"GameCore::AI::Control::Contract::ContractProgress"> status);
public:
    // XP2 declaration 0x200dc60
    GameCore::IDType GetOwner() const;
    // XP2 declaration 0x200dca0
    GameCore::IDType GetId() const;
protected:
    // XP2 declaration 0x200dcc0
    void SetEstimate(int estimate);
public:
    // XP2 declaration 0x200dcf0
    int GetTimeLimit() const;
    // XP2 declaration 0x200df40
    void CompleteContract();
    // XP2 declaration 0x200e5c0
    virtual bool Execute(GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e5d0
    virtual bool Execute(GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200e5e0
    virtual bool Execute(GameCore::AI::Research & controller);
    // XP2 declaration 0x200e5f0
    virtual bool Update(const GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e600
    virtual bool Update(const GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200e610
    virtual bool Update(const GameCore::AI::Research & controller);
    // XP2 declaration 0x200e620
    virtual bool Validate(const GameCore::AI::CultureAi & controller) const;
    // XP2 declaration 0x200e630
    virtual bool Validate(const GameCore::AI::Diplomatic & controller) const;
    // XP2 declaration 0x200e640
    virtual bool Validate(const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200e650
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200e6c0
    virtual bool Execute(GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e6d0
    virtual bool Execute(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200e6e0
    virtual bool Execute(GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e6f0
    virtual bool Update(const GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e700
    virtual bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200e710
    virtual bool Update(const GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e720
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200e730
    virtual bool Validate(const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x200e740
    virtual bool Validate(const GameCore::AI::Religious & controller) const;
    // XP2 declaration 0x200e750
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200e970
    // DWARF: bool Execute<GameCore::AI::CultureAi>(GameCore::AI::CultureAi & controller);
    bool Execute(GameCore::AI::CultureAi & controller, xp2::Specialization<"GameCore::AI::CultureAi">);
    // XP2 declaration 0x200e980
    // DWARF: bool Execute<GameCore::AI::Diplomatic>(GameCore::AI::Diplomatic & controller);
    bool Execute(GameCore::AI::Diplomatic & controller, xp2::Specialization<"GameCore::AI::Diplomatic">);
    // XP2 declaration 0x200e990
    // DWARF: bool Execute<GameCore::AI::Research>(GameCore::AI::Research & controller);
    bool Execute(GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">);
    // XP2 declaration 0x200e9a0
    // DWARF: bool Update<GameCore::AI::CultureAi>(const GameCore::AI::CultureAi & controller);
    bool Update(const GameCore::AI::CultureAi & controller, xp2::Specialization<"GameCore::AI::CultureAi">);
    // XP2 declaration 0x200e9b0
    // DWARF: bool Update<GameCore::AI::Diplomatic>(const GameCore::AI::Diplomatic & controller);
    bool Update(const GameCore::AI::Diplomatic & controller, xp2::Specialization<"GameCore::AI::Diplomatic">);
    // XP2 declaration 0x200e9c0
    // DWARF: bool Update<GameCore::AI::Research>(const GameCore::AI::Research & controller);
    bool Update(const GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">);
    // XP2 declaration 0x200e9d0
    // DWARF: bool Validate<GameCore::AI::CultureAi>(const GameCore::AI::CultureAi & controller) const;
    bool Validate(const GameCore::AI::CultureAi & controller, xp2::Specialization<"GameCore::AI::CultureAi">) const;
    // XP2 declaration 0x200e9e0
    // DWARF: bool Validate<GameCore::AI::Diplomatic>(const GameCore::AI::Diplomatic & controller) const;
    bool Validate(const GameCore::AI::Diplomatic & controller, xp2::Specialization<"GameCore::AI::Diplomatic">) const;
    // XP2 declaration 0x200e9f0
    // DWARF: bool Validate<GameCore::AI::Research>(const GameCore::AI::Research & controller) const;
    bool Validate(const GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">) const;
    // XP2 declaration 0x200ea00
    // DWARF: void LogContract<GameCore::AI::Research>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller, xp2::Specialization<"GameCore::AI::Research">) const;
    // XP2 declaration 0x200f460
    // DWARF: bool Execute<GameCore::AI::CityBuild>(GameCore::AI::CityBuild & controller);
    bool Execute(GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">);
    // XP2 declaration 0x200f470
    // DWARF: bool Execute<GameCore::AI::Economic>(GameCore::AI::Economic & controller);
    bool Execute(GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">);
    // XP2 declaration 0x200f480
    // DWARF: bool Execute<GameCore::AI::Religious>(GameCore::AI::Religious & controller);
    bool Execute(GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">);
    // XP2 declaration 0x200f490
    // DWARF: bool Update<GameCore::AI::CityBuild>(const GameCore::AI::CityBuild & controller);
    bool Update(const GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">);
    // XP2 declaration 0x200f4a0
    // DWARF: bool Update<GameCore::AI::Economic>(const GameCore::AI::Economic & controller);
    bool Update(const GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">);
    // XP2 declaration 0x200f4b0
    // DWARF: bool Update<GameCore::AI::Religious>(const GameCore::AI::Religious & controller);
    bool Update(const GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">);
    // XP2 declaration 0x200f4c0
    // DWARF: bool Validate<GameCore::AI::CityBuild>(const GameCore::AI::CityBuild & controller) const;
    bool Validate(const GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">) const;
    // XP2 declaration 0x200f4d0
    // DWARF: bool Validate<GameCore::AI::Economic>(const GameCore::AI::Economic & controller) const;
    bool Validate(const GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">) const;
    // XP2 declaration 0x200f4e0
    // DWARF: bool Validate<GameCore::AI::Religious>(const GameCore::AI::Religious & controller) const;
    bool Validate(const GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">) const;
    // XP2 declaration 0x200f4f0
    // DWARF: void LogContract<GameCore::AI::CityBuild>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller, xp2::Specialization<"GameCore::AI::CityBuild">) const;
protected:
    // XP2 declaration 0x20185c0
    Contract();
public:
    // XP2 declaration 0x2018960
    // XP2 declaration 0x2018ac0
    virtual ~Contract();
protected:
    // XP2 declaration 0x2018ae0
    GameCore::AI::Control::Handle InitializeBase(GameCore::PlayerTypes player, GameCore::IDType systemOwner, int priority);
private:
    // XP2 declaration 0x2018b80
    void InitArchive();
protected:
    // XP2 declaration 0x2018bd0
    // DWARF: const char * GetStatusString(GameCore::AI::Control::Contract::ContractProgress progress) const;
    const char * GetStatusString(xp2::Type<"GameCore::AI::Control::Contract::ContractProgress"> progress) const;
    // XP2 declaration 0x2018be0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2018cc0
    virtual void Write(Serialization::OStream & stream) const;
private:
    // XP2 declaration 0x2018e00
    void AddHandle();
    // XP2 declaration 0x2018e20
    bool RemoveHandle();
public:
    // XP2 declaration 0x2019140
    void Claim(GameCore::IDType owner);
    // XP2 declaration 0x201cd30
    // DWARF: FAutoArchive & GetAutoArchive();
    xp2::Type<"FAutoArchive"> & GetAutoArchive();
    // XP2 declaration 0x2021200
    void SubmitContract();
    // XP2 declaration 0x2021310
    void MarkContractAccepted();
    // XP2 declaration 0x20a8da0
    // DWARF: void LogContract<GameCore::AI::Economic>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Economic & controller) const;
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Economic & controller, xp2::Specialization<"GameCore::AI::Economic">) const;
    // XP2 declaration 0x217a5c0
    // DWARF: void LogContract<GameCore::AI::Religious>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Religious & controller) const;
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Religious & controller, xp2::Specialization<"GameCore::AI::Religious">) const;
    // XP2 declaration 0x26db260
    int TimeEstimate() const;
    // XP2 declaration 0x2702bf0
    void SetTimeLimit(int limit);
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::Control::Contract>"> m_syncArchive;  // 0x8
    GameCore::AI::Control::ContractType m_contractType;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::AI::Control::Contract::ContractProgress, GameCore::AI::Control::Contract>"> m_status;  // 0xa8
    xp2::Type<"FAutoVariable<int, GameCore::AI::Control::Contract>"> m_priority;  // 0xc0
    xp2::Type<"FAutoVariable<int, GameCore::AI::Control::Contract>"> m_timeLimit;  // 0xd8
    xp2::Type<"FAutoVariable<int, GameCore::AI::Control::Contract>"> m_timeEstimate;  // 0xf0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Control::Contract>"> m_id;  // 0x108
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Control::Contract>"> m_owner;  // 0x120
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::Contract>"> m_player;  // 0x138
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Control::Contract>"> m_extraPresentValue;  // 0x150
    int m_numHandles;  // 0x168
};

} // namespace xp2::GameCore::AI::Control
