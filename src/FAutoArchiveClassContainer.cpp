#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/Congress.hpp"

template const AutoVariableString* FAutoArchiveClassContainerBase<GameCore::Player::Congress>::getVariableName(const FAutoVariableBase&) const;
template void FAutoArchiveClassContainerBase<GameCore::Player::Congress>::setVariableName(const FAutoVariableBase&, const AutoVariableString&);
template AutoVariableNameMap* FAutoArchiveClassContainerBase<GameCore::Player::Congress>::getNames() const;
template AutoVariableString FAutoArchiveClassContainer<GameCore::Player::Congress>::debugDump(const FAutoVariableBase&) const;
template AutoVariableString FAutoArchiveClassContainer<GameCore::Player::Congress>::stackTraceRemark(const FAutoVariableBase&) const;
