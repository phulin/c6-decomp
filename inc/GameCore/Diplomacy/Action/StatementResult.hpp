#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::Statement { class Instance; }

#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Action/Types/Type.hpp"
#include "GameCore/Diplomacy/Statement/ParameterMap.hpp"

namespace GameCore::Diplomacy::Action {

class StatementResult : public GameCore::Diplomacy::Action::Instance {
protected:
    GameCore::Diplomacy::Statement::ParameterMap m_kStatement;
public:
    // XP2 declaration 0x2910df0
    virtual bool IsValid() const;
    // XP2 declaration 0x2910d40
    virtual void Process();
    // XP2 declaration 0x2910e00
    virtual bool TestProcess(::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2910c60
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x2910cf0
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x2910e10
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x2910e80
    static GameCore::Diplomacy::Action::StatementResult * Create(const GameCore::Diplomacy::Statement::Instance & kStatement);
    // XP2 declaration 0x2910f30
    static GameCore::Diplomacy::Action::StatementResult * Create(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x2911000
    static void Register();
protected:
    // XP2 declaration 0x2910c20
    StatementResult(GameCore::Diplomacy::Action::Types::Type eType);
};

} // namespace GameCore::Diplomacy::Action
