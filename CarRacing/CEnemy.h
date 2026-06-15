#pragma once
#include "CGameObject.h"
class CEnemy :
    public CGameObject
{
private:
    UINT m_level;  
    // Enemy의 maxLevel = 4
    // Enemy의 Level이 인덱스
    int m_MaxSpeed[4];

    bool bFirstGoInRange; // true : 맨 처음 스폰되고 화면 안으로 가고 있음, false: 처음이 아닌 상태

private:
    // Enemy의 포지션을 랜덤으로 잡아줌
    // X는 양 끝의 가장자리 두 부분 중 랜덤으로 하나,
    // Y는 맵 일정 범위 사이에 랜덤으로
    Vec2 SetRandomSpawnPos();

public:
    UINT GetLevel() { return m_level; }

public:
    virtual void Tick() override;
    virtual void Init() override;
    virtual void OnCollision(CGameObject* _colGO) override;

public:
    CEnemy(UINT _Level);
    virtual ~CEnemy();
};

