#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class DiplomaticRelations : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2981860
    // XP2 declaration 0x29819b0
    virtual ~DiplomaticRelations();
    // XP2 declaration 0x29820f0
    void LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, unsigned int alliance);
    // XP2 declaration 0x2982190
    void LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, unsigned int alliance);
    // XP2 declaration 0x2982250
    void LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal);
private:
    // XP2 declaration 0x2983d30
    void LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, String::Basic szEvent, String::Basic szDetails);
    // XP2 declaration 0x2984c20
    String::Basic GetWarTypeString(GameCore::WarTypes war) const;
public:
    // XP2 declaration 0x2985c20
    String::Basic GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x2985c70
    void LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens);
    // XP2 declaration 0x2985d10
    void LogDenouncement(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985db0
    void LogCityConquered(GameCore::PlayerTypes ePrevOwner, const GameCore::City::Instance * pkNewCity);
    // XP2 declaration 0x2985e40
    void LogDelegation(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985ee0
    void LogEmbassy(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985f80
    void LogPromiseMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986070
    void LogPromiseRefused(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986160
    void LogPromiseKept(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986250
    void LogPromiseBroken(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise, bool bPromiseMade);
    // XP2 declaration 0x29863a0
    void LogTeamWarDeclaration(const GameCore::Player::Instance * initiator, GameCore::TeamTypes eTargetTeam, GameCore::WarTypes warType, bool start) const;
    // XP2 declaration 0x2986500
    void GetAllianceTypeLevelEffectText(String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const;
private:
    // XP2 declaration 0x2988110
    // DWARF: GameCore::Game::DiplomaticRelationship<bool> & GetSymmetricDeal<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector);
    xp2::Type<"GameCore::Game::DiplomaticRelationship<bool>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"bool">);
    // XP2 declaration 0x2988140
    // DWARF: const bool GetSymmetricDealValue<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const bool GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"bool">) const;
    // XP2 declaration 0x2988180
    // DWARF: int GetSymmetricDealGameTurn<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"bool">) const;
    // XP2 declaration 0x2988350
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> & GetSymmetricDeal<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::AllianceTypes">);
    // XP2 declaration 0x2988430
    // DWARF: const GameCore::AllianceTypes GetSymmetricDealValue<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::AllianceTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::AllianceTypes">) const;
    // XP2 declaration 0x2988470
    // DWARF: int GetSymmetricDealGameTurn<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::AllianceTypes">) const;
    // XP2 declaration 0x2988500
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> & GetSymmetricDeal<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::TechTypes">);
    // XP2 declaration 0x2988530
    // DWARF: const GameCore::TechTypes GetSymmetricDealValue<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::TechTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::TechTypes">) const;
    // XP2 declaration 0x2988570
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> & GetSymmetricDeal<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">);
    // XP2 declaration 0x29885a0
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> & GetSymmetricDeal<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x29885d0
    // DWARF: const GameCore::WarTypes GetSymmetricDealValue<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::WarTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">) const;
    // XP2 declaration 0x2988610
    // DWARF: const GameCore::PlayerTypes GetSymmetricDealValue<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::PlayerTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::PlayerTypes">) const;
    // XP2 declaration 0x2988650
    // DWARF: int GetSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">) const;
    // XP2 declaration 0x29886e0
    // DWARF: int & EditSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    int & EditSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">);
    // XP2 declaration 0x29887e0
    // DWARF: GameCore::Game::DiplomaticRelationship<int> & GetSymmetricDeal<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector);
    xp2::Type<"GameCore::Game::DiplomaticRelationship<int>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"int">);
    // XP2 declaration 0x2988810
    // DWARF: const int GetSymmetricDealValue<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const int GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"int">) const;
    // XP2 declaration 0x2988850
    // DWARF: int GetSymmetricDealGameTurn<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"int">) const;
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> DIPLOMATIC_SUMMARY;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::DiplomaticRelations>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<int, GameCore::Game::DiplomaticRelations>"> m_maxNumPlayers;  // 0xb0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_hasMet;  // 0xc8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_hasDeclaredFriendship;  // 0xf0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_isPermanentlyAllied;  // 0x118
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_isInDefensivePact;  // 0x140
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_researchAgreementTech;  // 0x168
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_atWar;  // 0x190
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_warInitiator;  // 0x1b8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_jointWarTarget;  // 0x1e0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_TypeofAlliance;  // 0x208
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_SharesSuzerain;  // 0x230
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_AmountOfAlliance;  // 0x258
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_numGrievances;  // 0x280
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_grievanceHolder;  // 0x2a8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_TensionScore;  // 0x2d0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Game::GrievanceLogItem, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::DiplomaticRelations>"> m_GrievanceLog;  // 0x2f8
    xp2::Type<"FAutoVariable<bool, GameCore::Game::DiplomaticRelations>"> m_alliesShareVis;  // 0x320
    xp2::Type<"GameCore::Message::Handle"> m_allianceStartsHandle;  // 0x338
    xp2::Type<"GameCore::Message::Handle"> m_allianceEndsHandle;  // 0x348
    xp2::Type<"GameCore::Message::Handle"> m_gaveInfluenceHandle;  // 0x358
    xp2::Type<"GameCore::Message::Handle"> m_dealOfferedHandle;  // 0x368
    xp2::Type<"GameCore::Message::Handle"> m_denouncedHandle;  // 0x378
    xp2::Type<"GameCore::Message::Handle"> m_cityConqueredHandle;  // 0x388
    xp2::Type<"GameCore::Message::Handle"> m_delegationHandle;  // 0x398
    xp2::Type<"GameCore::Message::Handle"> m_embassyHandle;  // 0x3a8
};

} // namespace xp2::GameCore::Game
