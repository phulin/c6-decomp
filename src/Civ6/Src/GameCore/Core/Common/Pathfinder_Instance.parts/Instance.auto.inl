#pragma once
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
inline GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::GetLastNode() { return m_pBest; }
inline int GameCore::Pathfinder::Instance::GetHeight() const { return m_iRows; }
inline int GameCore::Pathfinder::Instance::GetWidth() const { return m_iColumns; }
inline bool GameCore::Pathfinder::Instance::IsWrapX() const { return m_bWrapX; }
inline bool GameCore::Pathfinder::Instance::IsWrapY() const { return m_bWrapY; }
inline int GameCore::Pathfinder::Instance::GetStartX() const { return m_iXstart; }
inline int GameCore::Pathfinder::Instance::GetStartY() const { return m_iYstart; }
inline int GameCore::Pathfinder::Instance::GetDestX() const { return m_iXdest; }
inline int GameCore::Pathfinder::Instance::GetDestY() const { return m_iYdest; }
inline int GameCore::Pathfinder::Instance::GetInfo() const { return m_iInfo; }
inline void GameCore::Pathfinder::Instance::ForceReset() { m_bForceReset = true; }
inline void GameCore::Pathfinder::Instance::SetAbort(bool value) { this->m_bAbort = value; }
inline void * GameCore::Pathfinder::Instance::GetScratchPointer1() { return m_pScratchPtr1; }
inline GameCore::Pathfinder::APointDelegate GameCore::Pathfinder::Instance::SetIsPathDestDelegate(
        GameCore::Pathfinder::APointDelegate value) {
    GameCore::Pathfinder::APointDelegate previous(udIsPathDest);
    udIsPathDest = value;
    return previous;
}
inline GameCore::Pathfinder::AValidDelegate GameCore::Pathfinder::Instance::SetValidDelegate(
        GameCore::Pathfinder::AValidDelegate value) {
    GameCore::Pathfinder::AValidDelegate previous(udValid);
    udValid = value;
    return previous;
}
inline GameCore::Pathfinder::ANotifyListDelegate GameCore::Pathfinder::Instance::SetNotifyListDelegate(
        GameCore::Pathfinder::ANotifyListDelegate value) {
    GameCore::Pathfinder::ANotifyListDelegate previous(udNotifyList);
    udNotifyList = value;
    return previous;
}
inline GameCore::Pathfinder::ANotifyChildDelegate GameCore::Pathfinder::Instance::SetNotifyChildDelegate(
        GameCore::Pathfinder::ANotifyChildDelegate value) {
    GameCore::Pathfinder::ANotifyChildDelegate previous(udNotifyChild);
    udNotifyChild = value;
    return previous;
}
inline GameCore::Pathfinder::APointDelegate GameCore::Pathfinder::Instance::SetDestValidDelegate(
        GameCore::Pathfinder::APointDelegate value) {
    GameCore::Pathfinder::APointDelegate previous(udDestValid);
    udDestValid = value;
    return previous;
}
inline GameCore::Pathfinder::ABeginDelegate GameCore::Pathfinder::Instance::GetInitializeDelegate() {
    return udInitializeDelegate;
}
inline GameCore::Pathfinder::ABeginDelegate GameCore::Pathfinder::Instance::SetInitializeDelegate(
        GameCore::Pathfinder::ABeginDelegate value) {
    GameCore::Pathfinder::ABeginDelegate previous(udInitializeDelegate);
    udInitializeDelegate = value;
    return previous;
}
inline GameCore::Pathfinder::AHeuristicDelegate GameCore::Pathfinder::Instance::SetHeuristicDelegate(
        GameCore::Pathfinder::AHeuristicDelegate value) {
    GameCore::Pathfinder::AHeuristicDelegate previous(udHeuristic);
    udHeuristic = value;
    return previous;
}
inline void * GameCore::Pathfinder::Instance::GetScratchBuffer() {
    return m_ScratchBuffer;
}
inline void GameCore::Pathfinder::Instance::SetWrap(bool x, bool y) {
    m_bWrapX = x;
    m_bWrapY = y;
}
inline bool GameCore::Pathfinder::Instance::IsPathDest(int x, int y) {
    if (udIsPathDest) {
        if (udIsPathDest(x, y, m_pData, this)) return true;
    }
    return false;
}
inline void GameCore::Pathfinder::Instance::SetData(const void * data) {
    if (m_bDataChangeInvalidatesCache && m_pData != data) m_bForceReset = true;
    m_pData = data;
}
inline void GameCore::Pathfinder::Instance::GetLock() { m_kLock.Enter(); }
inline void GameCore::Pathfinder::Instance::Push(WorkingNode * node) {
    WorkingNode ** it = m_kStack.begin();
    WorkingNode ** end = m_kStack.end();
    while (it != end) {
        if (*it == node) return;
        ++it;
    }
    m_kStack.push_back(node);
}
inline GameCore::Pathfinder::WorkingNode * GameCore::Pathfinder::Instance::Pop() {
    if (m_kStack.empty()) return nullptr;
    WorkingNode * node = m_kStack.back();
    m_kStack.pop_back();
    return node;
}
inline GameCore::FixedPoint GameCore::Pathfinder::Instance::udFunc(
        GameCore::Pathfinder::AValidDelegate & func, GameCore::Pathfinder::WorkingNode * parent,
        GameCore::Pathfinder::WorkingNode * child, int data, const void * cb) {
    const int result = func.empty() ? 1 : func(parent, child, data, cb, this);
    return GameCore::FixedPoint(result);
}
inline GameCore::FixedPoint GameCore::Pathfinder::Instance::udFunc(
        GameCore::Pathfinder::ACostDelegate & func, GameCore::Pathfinder::WorkingNode * parent,
        GameCore::Pathfinder::WorkingNode * child, int data, const void * cb) {
    if (!func.empty()) return func(parent, child, data, cb, this);
    return GameCore::FixedPoint(1);
}
