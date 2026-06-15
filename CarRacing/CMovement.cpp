#include "pch.h"
#include "CMovement.h"

#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CGameObject.h"
#include "CTransform.h"


CMovement::CMovement()
	: CComponent(COMPONENT_TYPE::MOVEMENT)
	, m_velocity(Vec2(0,0))
	, m_accel(40.f)
	, m_decel(1000.f)
	, m_maxSpeed(25.f)
{
}

CMovement::~CMovement()
{
}

void CMovement::Init()
{
}

void CMovement::Tick()
{
	Vec2 vDir = DirToVec2(GET_OWNER_TRANSFORM->GetDir());

	// 움직일 방향이 있는 상태
	if (vDir.Length() > 0)
	{
		// 해당 방향으로 점점 속도를 높여서 가줘야 함
		vDir.Normalize();

		Vec2 vTargetVelocity = vDir * m_maxSpeed; // 향할 방향의 최대
		m_velocity = ApproachTargetVelocity(m_velocity, vTargetVelocity, m_accel *DT);

	}
	// 움직이지 않음
	else
	{
		Vec2 vTargetVelocity = Vec2(0, 0);
		m_velocity = ApproachTargetVelocity(m_velocity, vTargetVelocity, m_decel *DT);
		// 점점 속도를 줄이고 멈춰야 함
	}

	Vec2 vPos = GET_OWNER_TRANSFORM->GetPos();
	vPos += m_velocity * DT;
	GET_OWNER_TRANSFORM->SetPos(vPos);

}

Vec2 CMovement::DirToVec2(int _dir)
{
	Vec2 Dir = {0, 0};
	
	if (MOVE_LEFT & _dir)
		Dir.x -= 1;

	if (MOVE_RIGHT & _dir)
		Dir.x += 1;

	if (MOVE_UP & _dir)
		Dir.y -= 1;
	
	if (MOVE_DOWN & _dir)
		Dir.y += 1;

	return Dir;
}

Vec2 CMovement::ApproachTargetVelocity(Vec2 _cur, Vec2 _target, float _maxMoveAmount)
{
	Vec2 vGoDir = _target - _cur;

	float dist = vGoDir.Length();

	if (0.00001f >= dist || _maxMoveAmount >= dist)
		return _target;

	vGoDir.Normalize();

	Vec2 vNewDir = _cur + vGoDir * _maxMoveAmount;

	return vNewDir;
}