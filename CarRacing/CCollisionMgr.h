#pragma once
#include "CSingleton.h"
class CCollisionMgr :
    public CSingleton<CCollisionMgr>
{
private:

public:
    bool CheckCollision(class CPlayer* _player, class CEnemy* _enemy); // Player와 Enemy들의 충돌 검사를 진행함
 
public:
    void Init();
    void Tick();

private:
    CCollisionMgr();
    CCollisionMgr(const CCollisionMgr& _origin) = delete;
    ~CCollisionMgr();

    friend class CSingleton<CCollisionMgr>;

};

