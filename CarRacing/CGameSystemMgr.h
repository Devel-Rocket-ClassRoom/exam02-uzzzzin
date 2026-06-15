#pragma once
#include "CSingleton.h"

class CGameSystemMgr :
    public CSingleton<CGameSystemMgr>
{
private:
    GAME_STATE m_gameState;
    Vec2 m_fishMoveRange_TopLeft; // topLeft 좌표
    Vec2 m_fishMoveRange_DownRight; // downRight 좌표
    Vec2 m_fishMoveRange; // Player, Enemy의 움직일 수 있는 범위

    // 벡터 : 현재 레벨(인덱스)에 죽여야 하는 몬스터 개수 배열을 담고 있음
    // 배열 : 각각 인덱스 자리에 1,2,3 레벨의 몬스터 죽여야 하는 개수가 담겨져 있음
    vector<array<int, 4>>  haveEatEnemy_GoLevelUP;

    float m_accTime;
    float m_duration;

    // Event 처리
    std::queue<tEventType> m_Events; // 이벤트들이 모여있음

private:
    void stage1();
    void stage2();
    void stage3();
    void UI();

    void PlayerAttackEnemy(const tEventType& _event);
    void PlayerLevelUp();
    void PlayerDie();
    void PlayerWin();

public:
    GAME_STATE GetGameState() { return m_gameState; }
    Vec2 GetFishMoveRange() const { return m_fishMoveRange; }
    Vec2 GetFishMoveRangeTopLeft() const { return m_fishMoveRange_TopLeft; }
    Vec2 GetFishMoveRangeDownRight() const { return m_fishMoveRange_DownRight; }

    void AddEvent(tEventType _event) { m_Events.push(_event); }
    void HandleEvent();
public:
    void Init();
    void Tick();

private:
    CGameSystemMgr();
    CGameSystemMgr(const CGameSystemMgr& _origin) = delete;
    ~CGameSystemMgr();

    friend class CSingleton<CGameSystemMgr>;
};

