#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Control::CivicResearchContract
namespace GameCore::AI::Control {
class CivicResearchContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200e760
    // XP2 declaration 0x200e7a0
    virtual ~CivicResearchContract();  // virtual slot 0
    // XP2 declaration 0x200c9d0
    CivicResearchContract();
    // XP2 declaration 0x200cac0
    GameCore::AI::Control::Handle Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200cb50
    virtual bool Execute(GameCore::AI::CultureAi & controller);  // virtual slot 4
    // XP2 declaration 0x200cb90
    virtual bool Update(const GameCore::AI::CultureAi & controller);  // virtual slot 10
    // XP2 declaration 0x200cc30
    virtual bool Validate(const GameCore::AI::CultureAi & controller) const;  // virtual slot 16
    // XP2 declaration 0x26d16a0
    GameCore::CivicTypes GetCivic() const;
    // No separate body
    void SetNextCivic(GameCore::CivicTypes);
    // No separate body
    GameCore::CivicTypes GetNextCivic() const;
protected:
    // XP2 declaration 0x200cc90
    virtual void Read(Serialization::IStream & stream);  // virtual slot 23
    // XP2 declaration 0x200cd10
    virtual void Write(Serialization::OStream & stream) const;  // virtual slot 24
private:
    FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_goalCivic;  // offset 0x170
    FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_nextCivic;  // offset 0x188
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::DiplomaticActionContract
namespace GameCore::AI::Control {
class DiplomaticActionContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200e810
    // XP2 declaration 0x200e850
    virtual ~DiplomaticActionContract();  // virtual slot 0
    // XP2 declaration 0x200cf40
    DiplomaticActionContract();
    // XP2 declaration 0x200d030
    GameCore::AI::Control::Handle Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200d0a0
    virtual bool Execute(GameCore::AI::Diplomatic & controller);  // virtual slot 5
    // XP2 declaration 0x200d0f0
    virtual bool Update(const GameCore::AI::Diplomatic & controller);  // virtual slot 11
    // XP2 declaration 0x200d250
    virtual bool Validate(const GameCore::AI::Diplomatic & controller) const;  // virtual slot 17
protected:
    // XP2 declaration 0x200d2a0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 23
    // XP2 declaration 0x200d330
    virtual void Write(Serialization::OStream & stream) const;  // virtual slot 24
private:
    FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> m_enemy;  // offset 0x170
    FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> m_action;  // offset 0x188
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::PurchasePlotContract
namespace GameCore::AI::Control {
class PurchasePlotContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200e7c0
    // XP2 declaration 0x200e7f0
    virtual ~PurchasePlotContract();  // virtual slot 0
    // XP2 declaration 0x200cd80
    PurchasePlotContract();
    // XP2 declaration 0x200ce00
    GameCore::AI::Control::Handle Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200ce50
    virtual bool Execute(GameCore::AI::Economic & controller);  // virtual slot 6
    // XP2 declaration 0x200ce70
    virtual bool Update(const GameCore::AI::Economic & controller);  // virtual slot 12
    // XP2 declaration 0x200cea0
    virtual bool Validate(const GameCore::AI::Economic & controller) const;  // virtual slot 18
protected:
    // XP2 declaration 0x200cec0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 23
    // XP2 declaration 0x200cf00
    virtual void Write(Serialization::OStream & stream) const;  // virtual slot 24
private:
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> m_purchasePlot;  // offset 0x170
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::TechResearchContract
namespace GameCore::AI::Control {
class TechResearchContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200e660
    // XP2 declaration 0x200e6a0
    virtual ~TechResearchContract();  // virtual slot 0
    // XP2 declaration 0x200c310
    TechResearchContract();
    // XP2 declaration 0x200c460
    GameCore::AI::Control::Handle Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200c4e0
    virtual bool Execute(GameCore::AI::Research & controller);  // virtual slot 8
    // XP2 declaration 0x200c520
    virtual bool Update(const GameCore::AI::Research & controller);  // virtual slot 14
    // XP2 declaration 0x200c740
    virtual bool Validate(const GameCore::AI::Research & controller) const;  // virtual slot 20
    // XP2 declaration 0x26d1680
    GameCore::TechTypes GetTech() const;
    // No separate body
    void SetNextTech(GameCore::TechTypes);
    // No separate body
    GameCore::TechTypes GetNextTech() const;
    // XP2 declaration 0x200c7a0
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;  // virtual slot 22
protected:
    // XP2 declaration 0x200c860
    virtual void Read(Serialization::IStream & stream);  // virtual slot 23
    // XP2 declaration 0x200c950
    virtual void Write(Serialization::OStream & stream) const;  // virtual slot 24
private:
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_goalTech;  // offset 0x170
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_nextTech;  // offset 0x188
    FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> m_bestController;  // offset 0x1a0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::UnitRequestContract
namespace GameCore::AI::Control {
class UnitRequestContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x2009b70
    // XP2 declaration 0x2009cf0
    virtual ~UnitRequestContract();  // virtual slot 0
    // XP2 declaration 0x2009d10
    virtual void InitializePostLoad();  // virtual slot 2
    // XP2 declaration 0x200a0e0
    GameCore::AI::Control::Handle Initialize(GameCore::UnitTypes unit, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity, bool keepControl);
    // XP2 declaration 0x200a210
    GameCore::AI::Control::Handle Initialize(GameCore::BuildingTypes building, GameCore::PlotCoord location, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity);
    // XP2 declaration 0x200a2e0
    GameCore::AI::Control::Handle Initialize(GameCore::DistrictTypes district, GameCore::PlotCoord location, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity);
    // XP2 declaration 0x200a3b0
    virtual bool Execute(GameCore::AI::CityBuild & controller);  // virtual slot 3
    // XP2 declaration 0x200aa00
    virtual bool Update(const GameCore::AI::CityBuild & controller);  // virtual slot 9
    // XP2 declaration 0x200ad20
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;  // virtual slot 15
    // XP2 declaration 0x200b480
    virtual bool Execute(GameCore::AI::Economic & controller);  // virtual slot 6
    // XP2 declaration 0x200b7f0
    virtual bool Update(const GameCore::AI::Economic & controller);  // virtual slot 12
    // XP2 declaration 0x200b800
    virtual bool Validate(const GameCore::AI::Economic & controller) const;  // virtual slot 18
    // XP2 declaration 0x200b8d0
    virtual bool Execute(GameCore::AI::Religious & controller);  // virtual slot 7
    // XP2 declaration 0x200bd40
    virtual bool Update(const GameCore::AI::Religious & controller);  // virtual slot 13
    // XP2 declaration 0x200bd50
    virtual bool Validate(const GameCore::AI::Religious & controller) const;  // virtual slot 19
    // XP2 declaration 0x200bf70
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;  // virtual slot 21
    // XP2 declaration 0x1fe4c10
    GameCore::UnitTypes GetUnit() const;
    // XP2 declaration 0x1fe4c40
    GameCore::BuildingTypes GetBuilding() const;
    // XP2 declaration 0x1fe4c60
    GameCore::DistrictTypes GetDistrict() const;
protected:
    // XP2 declaration 0x200c1a0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 23
    // XP2 declaration 0x200c260
    virtual void Write(Serialization::OStream & stream) const;  // virtual slot 24
private:
    // XP2 declaration 0x2009fb0
    void UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId);
    // XP2 declaration 0x2009f70
    void BuildingCreated(GameCore::BuildingTypes building, GameCore::IDType cityId);
    // XP2 declaration 0x200a0a0
    void DistrictCreated(GameCore::DistrictTypes district, GameCore::IDType cityId);
    // XP2 declaration 0x2009890
    UnitRequestContract();
    FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract> m_desiredUnit;  // offset 0x170
    FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract> m_desiredBuilding;  // offset 0x188
    FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract> m_desiredDistrict;  // offset 0x1a0
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> m_desiredLocation;  // offset 0x1b8
    FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> m_requiredCity;  // offset 0x1d0
    FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> m_keepControl;  // offset 0x1e8
    GameCore::Message::Handle m_unitCreatedHandle;  // offset 0x200
    GameCore::Message::Handle m_buildingCreatedHandle;  // offset 0x210
    GameCore::Message::Handle m_districtCreatedHandle;  // offset 0x220
};
}
#endif // XP2 scaffold
