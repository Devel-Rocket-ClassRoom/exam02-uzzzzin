#pragma once
#include "CComponent.h"
class CTransform :
    public CComponent
{
private:
    // 이동 방향
    int m_Dir; // (Enum)MOVE_DIR 이용
    int m_prevDir;

    // 중심 좌표
    Vec2 m_position;
    Vec2 m_prevPosition; // 직전 프레임의 좌표

public:
    void SetPos(Vec2 _pos) { m_position = _pos; }
    Vec2 GetPos() { return m_position; }

    Vec2 GetPrevPosition() { return m_prevPosition; }

    int GetPrevDir() { return m_prevDir; }
    int GetDir() { return m_Dir; }
    void SetDir(int _dir) { m_Dir = _dir; }
    void AddDir(int _dir) { m_Dir |= _dir; }
    void SubDir(int _dir) { m_Dir &= ~_dir; }

public:
    virtual void Init() override;
    virtual void Tick() override;
public:
    CTransform();
    virtual ~CTransform();
};

