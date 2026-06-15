#include "pch.h"
#include "CPlayer.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CGameSystemMgr.h"
#include "CRenderComponent.h"
#include "CTransform.h"
#include "CMovement.h"
#include "CEnemy.h"

CPlayer::CPlayer()
	: CGameObject(OBJECT_DRAW_TYPE::PLAYER)
	, m_level(1)
	, m_maxHP(3)
	, m_curHP(3)
	, m_accTime(0)
	, m_CollisionTime(1.f)
{
	SetCurState(PLAYER_IDLE);
	//GET_TRANSFORM->SetDir(MOVE_LEFT);
	//GET_RENDER->SetRenderDir(MOVE_LEFT);
}

CPlayer::CPlayer(const CPlayer& _origin)
	: CGameObject(OBJECT_DRAW_TYPE::PLAYER)
	, m_maxHP(3)
	, m_curHP(_origin.m_curHP)
{
	m_level = _origin.m_level + 1;
	SetCurState(GetCurState());

	AddComponent(COMPONENT_TYPE::TRANSFORM);
	CTransform* pTrs = (CTransform*)_origin.GetComponent(COMPONENT_TYPE::TRANSFORM);
	GET_TRANSFORM->SetPos(pTrs->GetPos());
	GET_TRANSFORM->SetDir(pTrs->GetDir());

	AddComponent(COMPONENT_TYPE::MOVEMENT);
	CMovement* pMv = (CMovement*)_origin.GetComponent(COMPONENT_TYPE::MOVEMENT);
	GET_MOVEMENT->SetVelocity(pMv->GetVelocity());
	GET_MOVEMENT->SetMaxSpeed(pMv->GetMaxSpeed());

	AddComponent(COMPONENT_TYPE::RENDER);
	CRenderComponent* pRD = (CRenderComponent*)_origin.GetComponent(COMPONENT_TYPE::RENDER);
	GET_RENDER->SetRenderDir(pRD->GetRenderDir());
}

CPlayer::~CPlayer()
{
}

void CPlayer::Init()
{
	//! 무조건 부모의 Init 전에 해줘야 함, RenderComponent에서 준비가 되어 있어야 하기 때문
	//! 1.
	SetStateSize(UINT(PLAYER_STATE_END));

	CGameObject::Init();

	// 기존 데이터 세팅
	tCellRenderData desc;

	if(1 == m_level)
	{
		// PLAYER_IDLE : LEFT <><
		desc = { Vec2(0, 0), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		// PLAYER_IDLE : RIGHT ><>
		desc = { Vec2(0, 0), FG_ORANGE, L' ' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, 0), FG_BRIGHT_WHITE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 0), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		// PLAYER_MOVE : LEFT <>< ~
		desc = { Vec2(0, 0), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(4, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		// RIGHT ~ ><>
		desc = { Vec2(0, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, 0), FG_BRIGHT_WHITE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 0), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
	}
	else if (2 == m_level)
	{
		// PLAYER_IDLE : LEFT
		//  __
		// /o \/|
		// \__/\|
		desc = { Vec2(1, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(2, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'o' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(3, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(4, 0), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(5, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(1, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(2, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(3, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(4, 1), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		// PLAYER_IDLE : RIGHT
		//    __
		// |\/ o\
		// |/\__/
		desc = { Vec2(3, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 0), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 0), FG_BRIGHT_WHITE, L'o' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 1), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, 1	), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		// PLAYER_MOVE : LEFT
		//  __
		// /o \/| ~
		// \__/\|
		desc = { Vec2(1, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(2, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'o' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(3, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(4, 0), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(5, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(7, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(1, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(2, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(3, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(4, 1), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		// PLAYER_MOVE : RIGHT
		//      __
		// ~ |\/ o\
		//   |/\__/
		desc = { Vec2(3, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);

		desc = { Vec2(-2, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 0), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 0), FG_BRIGHT_WHITE, L'o' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 1), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);

	}
	else if(3 == m_level)
	{
		// PLAYER_IDLE : LEFT
		//  ___)|__
		// / o  >> \/|
		// \___>>__/\|
		desc = { Vec2(1, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(2, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(3, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(4, -1), FG_BRIGHT_WHITE, L')' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(5, -1), FG_ORANGE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(6, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(7, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'o' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(5, 0), FG_BRIGHT_WHITE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(6, 0), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(8, 0), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(9, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(10, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(1, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(2, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(3, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(4, 1), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'>' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(6, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(7, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(8, 1), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(9, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE, desc);
		desc = { Vec2(10, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE, desc);

		// PLAYER_IDLE : RIGHT
		//    __|(___
		// |\/ <<  o \
		// |/\__<<___/
		desc = { Vec2(3, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, -1), FG_ORANGE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(6, -1), FG_BRIGHT_WHITE, L'(' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(7, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(8, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(9, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 0), FG_BRIGHT_WHITE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 0), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(8, 0), FG_ORANGE, L'o' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(10, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 1), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 1), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(6, 1), FG_BRIGHT_WHITE, L'<' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(7, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(8, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(9, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);
		desc = { Vec2(10, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_IDLE + PLAYER_STATE_END, desc);

		// PLAYER_MOVE : LEFT
		//  ___)|__
		// / o  >> \/|  ~
		// \___>>__/\|
		desc = { Vec2(1, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(2, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(3, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(4, -1), FG_BRIGHT_WHITE, L')' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(5, -1), FG_ORANGE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(6, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(7, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'o' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(5, 0), FG_BRIGHT_WHITE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(6, 0), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(8, 0), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(9, 0), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(10, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(13, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(1, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(2, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(3, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(4, 1), FG_ORANGE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'>' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(6, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(7, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(8, 1), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(9, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE, desc);
		desc = { Vec2(10, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE, desc);

		// PLAYER_MOVE : RIGHT
		//    __|(___
		// |\/ <<  o \
		// |/\__<<___/
		desc = { Vec2(-3, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, -1), FG_ORANGE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(6, -1), FG_BRIGHT_WHITE, L'(' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(7, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(8, -1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(9, -1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 0), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 0), FG_ORANGE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 0), FG_BRIGHT_WHITE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 0), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(8, 0), FG_ORANGE, L'o' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(10, 0), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);

		desc = { Vec2(0, 1), FG_BRIGHT_WHITE, L'|' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(1, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(2, 1), FG_ORANGE, L'\\' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(3, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(4, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(5, 1), FG_ORANGE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(6, 1), FG_BRIGHT_WHITE, L'<' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(7, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(8, 1), FG_BRIGHT_WHITE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(9, 1), FG_ORANGE, L'_' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
		desc = { Vec2(10, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(PLAYER_MOVE + PLAYER_STATE_END, desc);
	}

	// Player 초기 세팅
	//SetCurState(PLAYER_IDLE);
	//GET_TRANSFORM->SetDir(MOVE_LEFT);
	//GET_RENDER->SetRenderDir(MOVE_LEFT);
	//static_cast<CTransform*>(GetComponent(TRANSFORM))->SetPos(Vec2(70, 20));
	//m_curHP = 3;
}

void CPlayer::Tick()
{
	CGameObject::Tick();

	UpdateKeyControl();

	HandleBoundary();

	//if (m_accTime >= m_CollisionTime)
	m_accTime += DT;
}

void CPlayer::OnCollision(CGameObject* _colGO)
{
	if (m_accTime >= m_CollisionTime) // 충돌 후 쿨타임이 지났다면?
	{
		CEnemy* pEnemy = static_cast<CEnemy*>(_colGO);

		// 부딪힌 적이 나보다 레벨이 높다면?
		if (pEnemy->GetLevel() > m_level)
			TakeDamage();
		else
		{
			int iEnemyLevel = pEnemy->GetLevel();
			pEnemy->Destroy();

			tEventType tEvent;
			tEvent.eventType = EVENT_TYPE::PLAYER_ATTACK_ENEMY;
			tEvent.param0 = (DWORD_PTR)this;
			tEvent.param1 = iEnemyLevel;
			CGameSystemMgr::GetInst()->AddEvent(tEvent);
		}
	}

	m_accTime = 0;
}

void CPlayer::TakeDamage()
{
	m_curHP -= 1;

	if (m_curHP <= 0)
		Die();
}

void CPlayer::Die()
{
	tEventType tEvent;
	tEvent.eventType = EVENT_TYPE::PLAYER_DIE;
	CGameSystemMgr::GetInst()->AddEvent(tEvent);
}

void CPlayer::UpdateKeyControl()
{
	// 방향키를 누르면 움직여야 해요
	// IDLE -> MOVE
	if (KEY_PRESSED(KEY::LEFT) && KEY_NONE(KEY::RIGHT))
	{
		SetCurState(PLAYER_MOVE);
		GET_TRANSFORM->AddDir(MOVE_LEFT);
		GET_RENDER->SetRenderDir(MOVE_LEFT);
	}
	if (KEY_PRESSED(KEY::RIGHT) && KEY_NONE(KEY::LEFT))
	{
		SetCurState(PLAYER_MOVE);
		GET_TRANSFORM->AddDir(MOVE_RIGHT);
		GET_RENDER->SetRenderDir(MOVE_RIGHT);
	}
	if (KEY_PRESSED(KEY::UP) && KEY_NONE(KEY::DOWN))
	{
		SetCurState(PLAYER_MOVE);
		GET_TRANSFORM->AddDir(MOVE_UP);
	}
	if (KEY_PRESSED(KEY::DOWN) && KEY_NONE(KEY::UP))
	{
		SetCurState(PLAYER_MOVE);
		GET_TRANSFORM->AddDir(MOVE_DOWN);
	}

	// 좌,우 키를 떼면 움직임을 멈춰야해요
	// MOVE -> LEFT
	if (KEY_RELEASED(KEY::LEFT))
	{
		SetCurState(PLAYER_IDLE);
		GET_TRANSFORM->SubDir(MOVE_LEFT);
	}

	if (KEY_RELEASED(KEY::RIGHT))
	{
		SetCurState(PLAYER_IDLE);
		GET_TRANSFORM->SubDir(MOVE_RIGHT);
	}

	if (KEY_RELEASED(KEY::UP))
	{
		SetCurState(PLAYER_IDLE);
		GET_TRANSFORM->SubDir(MOVE_UP);
	}

	if (KEY_RELEASED(KEY::DOWN))
	{
		SetCurState(PLAYER_IDLE);
		GET_TRANSFORM->SubDir(MOVE_DOWN);
	}
}


void CPlayer::HandleBoundary()
{
	Vec2 vCurPos = GET_TRANSFORM->GetPos();

	Vec2 vTopLeftRange = CGameSystemMgr::GetInst()->GetFishMoveRangeTopLeft();
	Vec2 vDownRightRange = CGameSystemMgr::GetInst()->GetFishMoveRangeDownRight();

	if (vCurPos.x >= vDownRightRange.x - 2)
	{
		vCurPos.x = vDownRightRange.x - 2;
		// 제일 오른쪽에 닿음 -> 움직임 방향 변경
		GET_RENDER->SetRenderDir(MOVE_LEFT);
	}

	if (vCurPos.x <= vTopLeftRange.x)
	{
		vCurPos.x = vTopLeftRange.x;
		// 제일 왼쪽에 닿음 -> 움직임 방향 변경
		GET_RENDER->SetRenderDir(MOVE_RIGHT);
	}

	if (vCurPos.y >= vDownRightRange.y - 1)
		vCurPos.y = vDownRightRange.y - 1 ;

	if (vCurPos.y <= vTopLeftRange.y - 1)
		vCurPos.y = vTopLeftRange.y - 1;

	GET_TRANSFORM->SetPos(vCurPos);
}