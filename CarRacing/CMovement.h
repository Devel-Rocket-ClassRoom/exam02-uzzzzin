#pragma once
#include "CComponent.h"
class CMovement :
    public CComponent
{
private:
    Vec2 m_velocity;    // 속력
    float m_accel;      // 가속
    float m_decel;      // 감속
    float m_maxSpeed;   // 최고 속력

    // 중력은 따로 고려하지 않음
public:
    void SetVelocity(Vec2 _velocity) { m_velocity = _velocity; }
    void SetAccel(float _accel) { m_accel = _accel; }
    void SetDecel(float _decel) { m_decel = _decel; }
    void SetMaxSpeed(float _maxSpeed) { m_maxSpeed = _maxSpeed; }

    Vec2 GetVelocity() { return m_velocity; }
    float GetMaxSpeed() { return m_maxSpeed; }

    
    // 목표 방향으로 향하는 함수
    // tick()에서 프레임 마다 실행됨
    // (현재 방향, 목표 방향, 매 프레임마다 움직일 수 있는 최대 크기)
    Vec2 ApproachTargetVelocity(Vec2 _cur, Vec2 _target, float _maxMoveAmount);

private:
    // Transform이 들고 있는 MoveDir을 Vec2 방향값으로 변경하는 함수
    Vec2 DirToVec2(int _dir);

public:
    virtual void Tick() override;
    virtual void Init() override;

public:
    CMovement();
    virtual ~CMovement();
};

