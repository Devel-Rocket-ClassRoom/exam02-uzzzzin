#pragma once
#include "CGameObject.h"
class CPlayer :
    public CGameObject
{
private:
    UINT m_level; // 플레이어 레벨
    UINT m_maxHP;
    UINT m_curHP;

    // 충돌 후 다음 충돌까지의 쿨타임
    float m_accTime;
    float m_CollisionTime;

public:
    virtual void Init() override;
    virtual void Tick() override;
    virtual void OnCollision(CGameObject* _colGO) override;


public:
    UINT GetLevel() { return m_level; }
    int GetHP() { return m_curHP; }

    void TakeDamage();
    void Die();

    // tick()에서 진행하는 Key Input 관련 내용
    void UpdateKeyControl();

    // 벽 바운딩 범위에 닿으면 방향 변경 처리
    void HandleBoundary();
public:
    CPlayer();
    CPlayer(const CPlayer& _origin);
    ~CPlayer();
};

